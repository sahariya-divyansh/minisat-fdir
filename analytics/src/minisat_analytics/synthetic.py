"""Seeded 1 Hz telemetry model aligned with the documented FDIR defaults."""

from __future__ import annotations

import math
from dataclasses import dataclass

import numpy as np
import pandas as pd

from .ingest import normalize
from .scenarios import Fault, Scenario


@dataclass(frozen=True)
class ScenarioData:
    telemetry: pd.DataFrame
    modes: pd.DataFrame
    faults: tuple[Fault, ...]


def _active(faults: tuple[Fault, ...], kind: str, second: int) -> float:
    return sum(
        fault.magnitude
        for fault in faults
        if fault.type == kind and fault.start_time <= second < fault.start_time + fault.duration
    )


def generate(scenario: Scenario, seed: int = 42) -> ScenarioData:
    """Generate repeatable model data; one wall second represents 60 mission seconds."""
    rng = np.random.default_rng(seed)
    soc = 80.0
    battery_temp = -20.0
    mode = "BOOT"
    low_count = critical_count = temp_count = rate_count = recovery_count = 0
    rows: list[dict[str, object]] = []
    modes: list[dict[str, object]] = []
    for second in range(scenario.duration):
        phase = (second % 92) / 92.0
        sun = math.sin(math.pi * phase / 0.65) if phase < 0.65 else 0.0
        degradation = _active(scenario.faults, "SOLAR_DEGRADATION", second)
        solar = 20.0 * sun * max(0.0, 1.0 - degradation)
        drain = _active(scenario.faults, "BATTERY_DRAIN", second)
        payload = mode == "NOMINAL"
        radio = mode in ("NOMINAL", "LOW_POWER")
        bus_load = 5.0 + (8.0 if payload else 0.0) + (5.0 if radio else 0.0)
        net = solar - bus_load - drain
        efficiency = 0.9 if net >= 0 else 1.0 / 0.9
        soc = float(np.clip(soc + net * efficiency / 60.0, 0.0, 100.0))
        target = -20.0 + bus_load * 0.5 + _active(scenario.faults, "THERMAL_SPIKE", second)
        battery_temp += (target - battery_temp) * (1.0 - math.exp(-0.1))
        gyro = abs(_active(scenario.faults, "GYRO_TUMBLE", second) + rng.uniform(-0.1, 0.1))
        low_count = low_count + 1 if soc < 25.0 else 0
        critical_count = critical_count + 1 if soc < 10.0 else 0
        temp_count = temp_count + 1 if battery_temp < -30.0 or battery_temp > 50.0 else 0
        rate_count = rate_count + 1 if gyro > 5.0 else 0
        critical = critical_count >= 3 or temp_count >= 3 or rate_count >= 3
        low = low_count >= 3
        if mode == "BOOT":
            mode = "SAFE" if critical else "NOMINAL"
        elif critical:
            mode = "SAFE"
        elif mode == "NOMINAL" and low:
            mode = "LOW_POWER"
        healthy = soc > 35.0 and not (low or critical)
        recovery_count = recovery_count + 1 if healthy else 0
        if mode in ("SAFE", "LOW_POWER") and recovery_count >= 5:
            mode = "NOMINAL"
        values = {
            "BatterySoC": soc,
            "BatteryVoltage": 6.0 + 2.4 * soc / 100.0,
            "BatteryTemp": battery_temp,
            "AngularRateMagnitude": gyro,
            "SolarPower": solar,
            "OrbitPhase": phase,
        }
        rows.extend(
            {"timestamp": second, "channel": key, "value": value} for key, value in values.items()
        )
        modes.append({"timestamp": second, "mode": mode})
    return ScenarioData(normalize(rows), pd.DataFrame(modes), scenario.faults)
