"""Event-window metrics and onboard versus ground reaction comparison."""

from __future__ import annotations

from dataclasses import dataclass

import pandas as pd

from .detectors import (
    Detector,
    IsolationForestDetector,
    RateOfChangeDetector,
    RollingZScoreDetector,
)
from .ingest import features
from .scenarios import Fault, Scenario
from .synthetic import ScenarioData, generate


@dataclass(frozen=True)
class Result:
    detector: str
    precision: float
    recall: float
    mean_delay: float | None
    onboard_delay: float | None
    ground_minus_onboard: float | None
    false_alarm_rate: float


def _onboard_delay(modes: pd.DataFrame, fault: Fault) -> float | None:
    changed = modes["mode"].ne(modes["mode"].shift())
    reactions = modes[
        changed
        & modes["mode"].isin(["LOW_POWER", "SAFE"])
        & (modes["timestamp"] >= fault.start_time)
        & (modes["timestamp"] < fault.start_time + fault.duration)
    ]
    return float(reactions.iloc[0]["timestamp"] - fault.start_time) if not reactions.empty else None


def _measure(detected: pd.Series, data: ScenarioData, name: str, nominal: pd.Series) -> Result:
    starts = detected.index[detected].to_numpy(dtype=float)
    delays: list[float] = []
    onboard_delays: list[float] = []
    paired_differences: list[float] = []
    for fault in data.faults:
        onboard = _onboard_delay(data.modes, fault)
        if onboard is not None:
            onboard_delays.append(onboard)
        candidates = starts[
            (starts >= fault.start_time)
            & (starts <= fault.start_time + min(fault.duration, fault.expected_detection_window))
        ]
        if len(candidates):
            delay = float(candidates[0] - fault.start_time)
            delays.append(delay)
            if onboard is not None:
                paired_differences.append(delay - onboard)
    outside = detected.copy()
    for fault in data.faults:
        outside.loc[
            (outside.index >= fault.start_time)
            & (outside.index < fault.start_time + fault.duration)
        ] = False
    # Count contiguous false alarm episodes, rather than repeated samples of one alarm.
    false_episodes = int((outside & ~outside.shift(1, fill_value=False)).sum())
    true_episodes = len(delays)
    precision = (
        true_episodes / (true_episodes + false_episodes) if true_episodes + false_episodes else 1.0
    )
    recall = true_episodes / len(data.faults) if data.faults else 1.0
    ground_delay = sum(delays) / len(delays) if delays else None
    onboard_delay = sum(onboard_delays) / len(onboard_delays) if onboard_delays else None
    difference = sum(paired_differences) / len(paired_differences) if paired_differences else None
    return Result(
        name,
        precision,
        recall,
        ground_delay,
        onboard_delay,
        difference,
        float(nominal.mean()),
    )


def evaluate(
    scenario: Scenario, captured: pd.DataFrame | None = None
) -> tuple[pd.DataFrame, dict[str, pd.Series], ScenarioData]:
    nominal_scenario = Scenario("nominal_orbit", scenario.duration, "NOMINAL", ())
    nominal = features(generate(nominal_scenario).telemetry)
    if captured is None:
        data = generate(scenario)
    else:
        mode_rows = captured[captured["channel"].str.rsplit(".", n=1).str[-1] == "CurrentMode"]
        if mode_rows.empty:
            raise ValueError("captured telemetry needs CurrentMode for onboard comparison")
        modes = mode_rows[["timestamp", "value"]].rename(columns={"value": "mode"})
        data = ScenarioData(captured, modes, scenario.faults)
    samples = features(data.telemetry)
    detectors: dict[str, Detector] = {
        "RollingZScore": RollingZScoreDetector(),
        "RateOfChange": RateOfChangeDetector(),
        "IsolationForest": IsolationForestDetector(),
    }
    flags: dict[str, pd.Series] = {}
    results: list[Result] = []
    for name, detector in detectors.items():
        detector.fit(nominal)
        flags[name] = detector.detect(samples)
        results.append(_measure(flags[name], data, name, detector.detect(nominal)))
    return pd.DataFrame([result.__dict__ for result in results]), flags, data


def markdown(results: pd.DataFrame) -> str:
    columns = [
        "detector",
        "precision",
        "recall",
        "mean_delay",
        "onboard_delay",
        "ground_minus_onboard",
        "false_alarm_rate",
    ]
    headers = [
        "Detector",
        "Precision",
        "Recall",
        "Ground delay (s)",
        "Onboard delay (s)",
        "Ground - onboard (s)",
        "Nominal alarm rate",
    ]
    lines = ["| " + " | ".join(headers) + " |", "| " + " | ".join(["---"] * len(headers)) + " |"]
    for _, row in results.iterrows():
        cells = [str(row["detector"])]
        for column in columns[1:]:
            value = row[column]
            cells.append("n/a" if pd.isna(value) else f"{float(value):.2f}")
        lines.append("| " + " | ".join(cells) + " |")
    return "\n".join(lines)
