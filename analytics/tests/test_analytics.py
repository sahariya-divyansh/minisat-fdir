"""Behavioral checks on deterministic, build-independent mission traces."""

from __future__ import annotations

import json
from pathlib import Path

import pandas as pd
import pytest

from minisat_analytics.detectors import (
    IsolationForestDetector,
    RateOfChangeDetector,
    RollingZScoreDetector,
)
from minisat_analytics.evaluation import evaluate
from minisat_analytics.ingest import features, load_jsonl, normalize
from minisat_analytics.scenarios import list_scenarios, load_scenario
from minisat_analytics.synthetic import generate


def test_scenarios_and_seeded_data() -> None:
    assert len(list_scenarios()) == 6
    scenario = load_scenario("nominal_orbit")
    first = generate(scenario, seed=7)
    second = generate(scenario, seed=7)
    pd.testing.assert_frame_equal(first.telemetry, second.telemetry)
    assert first.modes.iloc[-1]["mode"] == scenario.expected_final_mode
    with pytest.raises(ValueError, match="unknown scenario"):
        load_scenario("missing")


def test_gds_jsonl_normalization(tmp_path: Path) -> None:
    path = tmp_path / "telemetry.jsonl"
    path.write_text(
        json.dumps({"timestamp": 2, "channel": "MiniSat.powerManager.BatterySoC", "value": 55})
        + "\n"
        + json.dumps(
            {"timestamp": 1, "channel": "MiniSat.modeManager.CurrentMode", "value": "SAFE"}
        )
        + "\n",
        encoding="utf-8",
    )
    frame = load_jsonl(path)
    assert frame["timestamp"].tolist() == [1.0, 2.0]
    assert frame["channel"].tolist() == [
        "MiniSat.modeManager.CurrentMode",
        "MiniSat.powerManager.BatterySoC",
    ]
    with pytest.raises(ValueError, match="timestamp"):
        normalize([{"channel": "BatterySoC", "value": 1}])


def test_nominal_false_alarm_rate() -> None:
    nominal = features(generate(load_scenario("nominal_orbit")).telemetry)
    detectors = (RollingZScoreDetector(), RateOfChangeDetector(), IsolationForestDetector())
    for detector in detectors:
        assert float(detector.fit(nominal).detect(nominal).mean()) <= 0.05


def test_evaluate_captured_telemetry() -> None:
    scenario = load_scenario("gyro_tumble")
    generated = generate(scenario)
    mode_rows = generated.modes.rename(columns={"mode": "value"}).assign(channel="CurrentMode")
    captured = pd.concat([generated.telemetry, mode_rows], ignore_index=True)
    results, _, _ = evaluate(scenario, captured)
    assert results.loc[results["detector"] == "RateOfChange", "recall"].iloc[0] == 1.0
    with pytest.raises(ValueError, match="CurrentMode"):
        evaluate(scenario, generated.telemetry)


def test_ground_and_onboard_delay_are_not_conflated() -> None:
    drain, _, _ = evaluate(load_scenario("battery_drain"))
    rate = drain[drain["detector"] == "RateOfChange"].iloc[0]
    assert rate["ground_minus_onboard"] < 0
    solar, _, _ = evaluate(load_scenario("solar_degradation"))
    assert pd.isna(solar.iloc[0]["onboard_delay"])
    forest = solar[solar["detector"] == "IsolationForest"].iloc[0]
    assert forest["recall"] == 0.0


@pytest.mark.parametrize(  # type: ignore[untyped-decorator]
    "name", ["battery_drain", "solar_degradation", "thermal_spike", "gyro_tumble", "combined_fault"]
)
def test_each_fault_detected_in_window(name: str) -> None:
    scenario = load_scenario(name)
    results, flags, data = evaluate(scenario)
    assert data.modes.iloc[-1]["mode"] == scenario.expected_final_mode
    rate_flags = flags["RateOfChange"]
    for fault in scenario.faults:
        interval = rate_flags.loc[
            (rate_flags.index >= fault.start_time)
            & (rate_flags.index <= fault.start_time + fault.expected_detection_window)
        ]
        assert interval.any(), fault.type
    assert (results["false_alarm_rate"] <= 0.05).all()
