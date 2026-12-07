# Reproducible battery-drain demo

This is a software simulation. Commands below target the running MiniSat deployment; `FaultInjector` is a test facility. Linux or WSL2 and a completed [quick start](../README.md#quick-start) are required.

1. In terminal A, run `make run` from the repository root and open <http://localhost:5000>. Wait for `MiniSat.modeManager.CurrentMode = NOMINAL`.
2. In terminal B, enter the checkout and activate its environment:

   ```sh
   cd minisat-fdir
   . .venv/bin/activate
   fprime-cli command-send MiniSat.faultInjector.INJECT_FAULT --arguments 0 200 0
   ```

3. Watch `MiniSat.powerManager.BatterySoC` and `MiniSat.modeManager.CurrentMode` in GDS. The 200 W extra drain lowers SoC. The deployment integration test observes `LOW_POWER`, then `SAFE`; `FaultDetected` and `ModeChanged` accompany the mode changes. `FaultInjected` confirms the test command. Under default thresholds, low SoC is below 25%, critical below 10%, each for three samples; active component queues can add a cycle.
4. Clear the drain and demonstrate recovery hysteresis:

   ```sh
   fprime-cli command-send MiniSat.faultInjector.CLEAR_FAULT
   fprime-cli command-send MiniSat.faultInjector.SET_BATTERY_SOC --arguments 30
   ```

   `CurrentMode` remains `SAFE` at 30% SoC. The SoC setter is test-only.

5. Set SoC above the 35% recovery threshold:

   ```sh
   fprime-cli command-send MiniSat.faultInjector.SET_BATTERY_SOC --arguments 40
   ```

   After five healthy 1 Hz samples, `CurrentMode` becomes `NOMINAL`; `FaultCleared` and `ModeChanged` identify recovery. Stop terminal A with Ctrl+C.

The flight/GDS integration test [`tests/test_fdir.py`](../tests/test_fdir.py) exercises these commands through F Prime's documented Python API and checks the mode and event sequence. The interactive CLI path must be checked on a running host before treating this as an operator procedure; telemetry timing depends on scheduler and queue latency. [Full FDIR design](fdir-design.md) gives all fault types and guards.
