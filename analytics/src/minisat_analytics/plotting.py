"""Noninteractive report figure."""

from __future__ import annotations

from pathlib import Path

import matplotlib

matplotlib.use("Agg")
import matplotlib.pyplot as plt
import pandas as pd

from .ingest import features
from .synthetic import ScenarioData


def plot_soc(data: ScenarioData, detections: pd.Series, path: Path) -> Path:
    wide = features(data.telemetry)
    fig, axis = plt.subplots(figsize=(9, 3.6))
    axis.plot(wide.index, wide["BatterySoC"], color="#1764a3", label="Battery SoC")
    for index, fault in enumerate(data.faults):
        axis.axvspan(
            fault.start_time,
            fault.start_time + fault.duration,
            color="#dc7861",
            alpha=0.22,
            label="Injected fault window" if index == 0 else None,
        )
    alarm_times = detections.index[detections]
    axis.scatter(
        alarm_times,
        wide.loc[alarm_times, "BatterySoC"],
        marker="x",
        color="#9d1c36",
        s=24,
        label="Ground alarm",
    )
    axis.set(xlabel="Wall time (s)", ylabel="Battery SoC (%)", ylim=(0, 100))
    axis.grid(alpha=0.25)
    axis.legend(loc="best", fontsize=8)
    fig.tight_layout()
    path.parent.mkdir(parents=True, exist_ok=True)
    fig.savefig(path, dpi=130)
    plt.close(fig)
    return path
