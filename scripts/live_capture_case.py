"""Pytest fixture bridge to the documented F Prime v4.4 GDS integration API."""

from __future__ import annotations

import json
import os
import time
from pathlib import Path
from typing import Any

from minisat_analytics.scenarios import load_scenario


def test_capture(fprime_test_api: Any) -> None:
    scenario = load_scenario(os.environ["MINISAT_SCENARIO"])
    output = Path(os.environ["MINISAT_CAPTURE"])
    marker = fprime_test_api.await_telemetry(
        "modeManager.CurrentMode", start="NOW", timeout=10
    )
    if marker is None:
        raise RuntimeError("GDS did not receive mode telemetry; start make run first")
    flight_start = float(marker.get_time().get_float())
    wall_start = time.monotonic()
    for second in range(scenario.duration):
        for fault in scenario.faults:
            if fault.start_time == second:
                kinds = {
                    "BATTERY_DRAIN": 0,
                    "SOLAR_DEGRADATION": 1,
                    "THERMAL_SPIKE": 2,
                    "GYRO_TUMBLE": 3,
                }
                fprime_test_api.send_and_assert_command(
                    "MiniSat.faultInjector.INJECT_FAULT",
                    [str(kinds[fault.type]), str(fault.magnitude), str(fault.duration)],
                    commander="CdhCore.cmdDisp",
                    timeout=10,
                )
        time.sleep(max(0.0, wall_start + second + 1 - time.monotonic()))
    readings = fprime_test_api.get_telemetry_test_history().retrieve()
    with output.open("w", encoding="utf-8") as sink:
        for sample in readings:
            timestamp = float(sample.get_time().get_float()) - flight_start
            if timestamp < 0:
                continue
            sink.write(
                json.dumps(
                    {
                        "timestamp": timestamp,
                        "channel": sample.get_template().get_full_name(),
                        "value": sample.get_val(),
                    }
                )
                + "\n"
            )
