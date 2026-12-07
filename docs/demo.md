# Reproducible battery-drain demo

## Fault and recovery timeline

```mermaid
sequenceDiagram
    participant G as GDS
    participant F as faultInjector
    participant P as powerManager
    participant M as modeManager
    G->>F: INJECT_FAULT(0, 200 W, indefinite)
    F->>P: powerFault(extra 200 W)
    P-->>M: powerState(SoC) each 1 Hz tick
    Note over M: SoC below 25% for 3 samples
    M->>P: setLoad(payload, false)
    M-->>G: ModeChanged(NOMINAL, LOW_POWER, 1)
    Note over M: SoC below 10% for 3 samples
    M->>P: shedLoads
    M-->>G: ModeChanged(LOW_POWER, SAFE, 2)
    G->>F: CLEAR_FAULT
    G->>F: SET_BATTERY_SOC(30%)
    F->>P: batteryOverride(30%)
    Note over M: SAFE persists below 35% recovery threshold
    G->>F: SET_BATTERY_SOC(40%)
    F->>P: batteryOverride(40%)
    Note over M: SoC above 35%, no active fault for 5 samples
    M->>P: setLoad(payload and radio, true)
    M-->>G: ModeChanged(SAFE, NOMINAL, 0)
```

This is an event order, not a wall-clock trace. Active component queues can
add cycles; the 200 W drain determines when SoC crosses each threshold. The
recovery setters are test-only. The diagram follows
[`tests/test_fdir.py`](../tests/test_fdir.py), the FPP ports, and
[`ModeManager.cpp`](../MiniSatFdir/Components/ModeManager/ModeManager.cpp).

This is a software simulation. Commands below target the running MiniSat deployment; `FaultInjector` is a test facility. Linux or WSL2 and a completed [quick start](../README.md#quick-start) are required.

1. In terminal A, run `make run` from the repository root and open the styled engineering console at <http://localhost:8000/console>. Wait for `MiniSat.modeManager.CurrentMode = NOMINAL`.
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

   After five healthy 1 Hz samples, `CurrentMode` becomes `NOMINAL`; `ModeChanged` identifies recovery. Stop terminal A with Ctrl+C.

The flight/GDS integration test [`tests/test_fdir.py`](../tests/test_fdir.py) exercises these commands through F Prime's documented Python API and checks the mode and event sequence. A separate live CLI run observed `SAFE` after drain, `SAFE` at the 30% setter, and `NOMINAL` after the 40% setter. Telemetry timing depends on scheduler and queue latency. [Full FDIR design](fdir-design.md) gives all fault types and guards.
