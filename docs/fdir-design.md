# Autonomous FDIR design

The operator-facing [battery-drain demo](demo.md) reproduces the guarded
LOW_POWER to SAFE to NOMINAL path. [ADR 0002](adr/0002-fpp-mode-machine.md)
records why the FPP state machine is used.

ModeManager is an active F Prime component with an internal FPP state machine.
The 1 Hz rate group schedules SimEnvironment, FaultInjector, PowerManager,
ThermalManager, AttitudeSensor, then ModeManager. Active components queue work;
the sample seen by ModeManager can lag the rate group by one cycle. All duration
and debounce counts below are 1 Hz wall-time samples.

```mermaid
stateDiagram-v2
    [*] --> BOOT
    BOOT --> NOMINAL: first tick without qualified major fault
    BOOT --> SAFE: qualified major fault or SET_MODE(3)
    NOMINAL --> LOW_POWER: SoC below 25% for 3 samples or guarded SET_MODE(2)
    NOMINAL --> SAFE: major fault for 3 samples or SET_MODE(3)
    LOW_POWER --> SAFE: major fault for 3 samples or SET_MODE(3)
    LOW_POWER --> NOMINAL: SoC above 35%, no fault for 5 samples or guarded SET_MODE(1)
    SAFE --> NOMINAL: SoC above 35%, no fault for 5 samples or guarded SET_MODE(1)
    SAFE --> LOW_POWER: guarded SET_MODE(2)
    NOMINAL --> BOOT: RESET_FDIR
    LOW_POWER --> BOOT: RESET_FDIR
    SAFE --> BOOT: RESET_FDIR
```

At the default parameters, a **major fault** is SoC below 10%, battery temperature
outside -30..50 °C, or angular rate above 5 deg/s, each for 3 consecutive 1 Hz
samples. Ground `SET_MODE(1)` additionally requires SoC above 35% and no active
fault; `SET_MODE(2)` requires no active major fault. `SET_MODE(3)` is allowed
from any other mode. These numeric defaults come from
[`ModeManager.fpp`](../MiniSatFdir/Components/ModeManager/ModeManager.fpp);
signal edges come from
[`ModeMachine.fpp`](../MiniSatFdir/Components/ModeManager/ModeMachine.fpp).

| From | To | Trigger | Guard | Action |
| --- | --- | --- | --- | --- |
| BOOT | NOMINAL | First scheduler tick | None | Enable payload and radio; ModeChanged |
| NOMINAL | LOW_POWER | SoC below LowThreshold | FaultSamples consecutive samples | Disable payload; ModeChanged reason 1 |
| NOMINAL, LOW_POWER, BOOT | SAFE | SoC below CriticalThreshold, temperature outside TempMin..TempMax, or rate above RateLimit | FaultSamples consecutive samples | Shed payload and radio; ModeChanged with fault-bit reason |
| LOW_POWER, SAFE | NOMINAL | Healthy samples | SoC above RecoveryThreshold and no active fault for RecoverySamples consecutive samples | Enable payload and radio; ModeChanged |
| NOMINAL, LOW_POWER, SAFE | BOOT | RESET_FDIR | None | Clear counters; ModeChanged reason 101; evaluate again next tick |
| BOOT, NOMINAL, LOW_POWER | SAFE | SET_MODE(3) | Target differs from current mode | Shed loads; ModeChanged reason 100 |
| NOMINAL, SAFE | LOW_POWER | SET_MODE(2) | No critical, thermal, or rate fault | Disable payload; ModeChanged reason 100 |
| LOW_POWER, SAFE | NOMINAL | SET_MODE(1) | SoC above RecoveryThreshold and no active fault | Enable loads; ModeChanged reason 100 |

Other SET_MODE requests, including BOOT and out-of-range values, produce
InvalidTransition and a validation-error command response. CLEAR_FAULTS resets
latched fault bits and counters; a persistent bad sample is detected again after
FaultSamples ticks. FaultDetected and FaultCleared carry bits 1 low SoC, 2
critical SoC, 4 temperature, and 8 angular rate. FaultCount counts detection
episodes. CurrentMode, ActiveFaultMask, FaultCount, and TimeInMode are reported
at each scheduler tick, with mode updates also reported on transitions.

Defaults: LowThreshold 25% SoC, CriticalThreshold 10%, RecoveryThreshold 35%,
FaultSamples 3, RecoverySamples 5, TempMin -30 °C, TempMax 50 °C, and RateLimit
5 deg/s. The -30 °C minimum accommodates the thermal model's -20 °C startup.
ModeManager rejects non-finite temperature and rate samples as faults. Critical,
thermal, and rate detections have priority over low-power and recovery requests.
No beacon load is modelled: SAFE switches off payload and radio while retaining
the baseline bus load and command/telemetry services.

## Test-only fault injection

FaultInjector is a ground-command test facility, not an autonomous recovery
component. `INJECT_FAULT(type, magnitude, duration)` accepts: 0 battery drain
(extra W), 1 solar degradation (fraction 0..1 lost), 2 thermal spike (°C added
to battery target), and 3 gyro tumble (deg/s). Magnitudes must be positive;
duration is a count of 1 Hz ticks, with zero meaning indefinite. CLEAR_FAULT
removes all injected faults. FaultInjected, FaultRemoved, InvalidFault, and
InjectedFaultMask expose its status. A timed fault expires after its specified
number of ticks, restoring nominal input values.
The injected battery drain is modeled outside the battery enclosure: it changes
electrical discharge but does not add heat to the thermal model's bus-load input.
The test-only `SET_BATTERY_SOC(soc)` command accepts 0..100% and sets the
simulated battery state through a typed port. It is used to demonstrate
recovery hysteresis without waiting for natural solar charging.

## Rate groups and verification

The existing 0.5 Hz and 0.25 Hz services remain unchanged. The 1 Hz group
schedules the six mission components after the existing service members.
Component GTests cover transitions, debouncing, hysteresis, command validation,
fault injection, and expiry. The GDS integration test checks command dispatch,
mode telemetry, and fault events with the flight deployment running.

## GDS demonstration

Run `make run` from the repository root and open `http://localhost:5000`.
In another Linux or WSL terminal, activate `.venv` and use the installed
`fprime-cli command-send` interface:

```sh
. .venv/bin/activate
fprime-cli command-send MiniSat.faultInjector.INJECT_FAULT --arguments 1 0.9 5
fprime-cli command-send MiniSat.faultInjector.INJECT_FAULT --arguments 3 10 0
fprime-cli command-send MiniSat.faultInjector.CLEAR_FAULT
fprime-cli command-send MiniSat.faultInjector.INJECT_FAULT --arguments 2 1000 0
fprime-cli command-send MiniSat.faultInjector.CLEAR_FAULT
fprime-cli command-send MiniSat.faultInjector.INJECT_FAULT --arguments 0 200 0
fprime-cli command-send MiniSat.faultInjector.CLEAR_FAULT
fprime-cli command-send MiniSat.faultInjector.SET_BATTERY_SOC --arguments 40
```

Observe `faultInjector.InjectedFaultMask`, `powerManager.BatterySoC`, and
`modeManager.CurrentMode` in GDS. SOLAR_DEGRADATION lowers SolarPower while
remaining NOMINAL at high SoC. GYRO_TUMBLE and THERMAL_SPIKE lead to SAFE after
three fault samples; FaultDetected and ModeChanged identify the cause. A 200 W
BATTERY_DRAIN first drives LOW_POWER then SAFE. Clearing the drain and setting
SoC above 35% allows NOMINAL only after five healthy samples. The UI shows
FaultInjected and FaultRemoved events for the test facility. Clear each fault
before injecting the next; wait for NOMINAL after thermal cooling.
