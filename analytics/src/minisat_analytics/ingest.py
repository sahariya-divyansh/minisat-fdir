"""Normalize captured GDS telemetry JSONL into timestamp/channel/value rows."""

from __future__ import annotations

import json
import math
from collections.abc import Iterable
from pathlib import Path
from typing import Any

import pandas as pd


def normalize(records: Iterable[dict[str, Any]]) -> pd.DataFrame:
    rows: list[dict[str, Any]] = []
    for record in records:
        if not {"timestamp", "channel", "value"} <= record.keys():
            raise ValueError("telemetry records require timestamp, channel, and value")
        rows.append(
            {
                "timestamp": float(record["timestamp"]),
                "channel": str(record["channel"]),
                "value": record["value"],
            }
        )
    frame = pd.DataFrame(rows, columns=["timestamp", "channel", "value"])
    return frame.sort_values(["timestamp", "channel"]).reset_index(drop=True)


def load_jsonl(path: Path) -> pd.DataFrame:
    with path.open(encoding="utf-8") as source:
        return normalize(json.loads(line) for line in source if line.strip())


def features(telemetry: pd.DataFrame) -> pd.DataFrame:
    numeric = telemetry.copy()
    numeric["channel"] = numeric["channel"].str.rsplit(".", n=1).str[-1]
    numeric["value"] = pd.to_numeric(numeric["value"], errors="coerce")
    wide = numeric.pivot_table(index="timestamp", columns="channel", values="value", aggfunc="last")
    wide = wide.sort_index().ffill()
    if "OrbitPhase" in wide and "SolarPower" in wide:
        phase = wide["OrbitPhase"]
        expected = 20.0 * (math.pi * phase / 0.65).map(math.sin)
        expected = expected.where(phase < 0.65, 0.0)
        wide["SolarEfficiency"] = (wide["SolarPower"] / expected.where(expected > 2.0)).fillna(1.0)
    return wide
