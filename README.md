# MiniSatFdir

An educational CubeSat simulation with onboard fault detection, isolation, and recovery (FDIR) built with F Prime v4.4.2.

[![CI](https://github.com/sahariya-divyansh/minisat-fdir/actions/workflows/ci.yml/badge.svg)](https://github.com/sahariya-divyansh/minisat-fdir/actions/workflows/ci.yml) [![License: Apache-2.0](https://img.shields.io/badge/license-Apache--2.0-blue.svg)](LICENSE) [![F Prime: v4.4.2](https://img.shields.io/badge/F%20Prime-v4.4.2-green.svg)](https://github.com/nasa/fprime/releases/tag/v4.4.2)

## Why this exists

This is a learning and portfolio project demonstrating flight-software architecture and FDIR using NASA JPL's open-source F Prime framework. It connects a deterministic orbit and subsystem simulation to an onboard mode controller. A separate Python package evaluates ground-side anomaly detectors against seeded fault scenarios. The models and results are intentionally small enough to inspect and reproduce.

## Architecture

```mermaid
flowchart LR
    Clock[1 Hz rate group] --> Env[SimEnvironment]
    Clock --> Power[PowerManager]
    Clock --> Thermal[ThermalManager]
    Clock --> Gyro[AttitudeSensor]
    Clock --> FDIR[ModeManager]
    Clock --> Inject[FaultInjector: test facility]
    Env --> Power & Thermal
    Power --> Thermal & FDIR
    Thermal --> FDIR
    Gyro --> FDIR
    FDIR -->|load shedding| Power
    Inject --> Power & Thermal & Gyro
    Power & Thermal & Gyro & FDIR --> GDS[F Prime GDS]
    GDS --> Analytics[Ground analytics]
```

```mermaid
stateDiagram-v2
    [*] --> BOOT
    BOOT --> NOMINAL: first tick, healthy
    BOOT --> SAFE: critical fault
    NOMINAL --> LOW_POWER: low SoC for N samples
    NOMINAL --> SAFE: critical fault for N samples
    LOW_POWER --> SAFE: critical fault for N samples
    LOW_POWER --> NOMINAL: recovered for M samples
    SAFE --> NOMINAL: recovered for M samples
    NOMINAL --> BOOT: RESET_FDIR
    LOW_POWER --> BOOT: RESET_FDIR
    SAFE --> BOOT: RESET_FDIR
```

Ground `SET_MODE` also allows guarded transitions; see the complete [transition table](docs/fdir-design.md).

## Features

- `SimEnvironment`: accelerated 92-minute orbit with configurable eclipse and illumination.
- `PowerManager`: battery and solar model, switchable loads, threshold events.
- `ThermalManager` and `AttitudeSensor`: first-order temperatures and deterministic gyro samples.
- `ModeManager`: debounced faults, hysteresis, mode events, and load-shedding ports.
- `FaultInjector`: command-controlled **test facility** for four simulated faults.
- `minisat-analytics`: synthetic and captured telemetry ingestion, three detectors, event-window metrics, and plots.

## Quick start

Use Linux or WSL2 with Git, GCC/G++, GNU Make, CMake, Python 3.12+ with venv support, and network access for setup. Native Windows builds are unsupported.

```sh
git clone --recurse-submodules https://github.com/sahariya-divyansh/minisat-fdir.git
cd minisat-fdir
make setup
make build
make test
make run
```

`make test` runs six component GTest suites and two deployment GDS integration tests; `make run` starts GDS at <http://localhost:5000> until Ctrl+C. [Development notes](docs/development.md) cover tool versions and extra targets.

## Battery-drain demo

After `make run` starts, open <http://localhost:5000> and wait for `MiniSat.modeManager.CurrentMode = NOMINAL`. In a second Linux/WSL terminal:

```sh
cd minisat-fdir
. .venv/bin/activate
fprime-cli command-send MiniSat.faultInjector.INJECT_FAULT --arguments 0 200 0
```

Watch `MiniSat.powerManager.BatterySoC` fall and `MiniSat.modeManager.CurrentMode` progress through `LOW_POWER` to `SAFE`. The deployment integration test checks `FaultInjected`, `FaultDetected`, and `ModeChanged` and both mode transitions. Then run:

```sh
fprime-cli command-send MiniSat.faultInjector.CLEAR_FAULT
fprime-cli command-send MiniSat.faultInjector.SET_BATTERY_SOC --arguments 30
```

At 30% SoC the mode remains `SAFE`. Set the test battery state above the 35% recovery threshold:

```sh
fprime-cli command-send MiniSat.faultInjector.SET_BATTERY_SOC --arguments 40
```

After five healthy 1 Hz samples, `CurrentMode` returns to `NOMINAL`. In a live CLI run, channel readback showed `SAFE` after the drain, `SAFE` after the 30% setter, and `NOMINAL` after the 40% setter. The intermediate `LOW_POWER` transition is checked by the deployment integration test. See [demo notes](docs/demo.md) for guards and timing limits. No GDS screenshots are claimed.

## Ground analytics results

`make analytics-setup` then `minisat-analytics evaluate --scenario combined_fault` yields this seeded 160-second **synthetic** result, with four injected fault windows and no modeled GDS transport delay:

| Detector | Precision | Recall | Ground delay (s) | Onboard delay (s) | Ground - onboard (s) | Nominal alarm rate |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| RollingZScore | 0.80 | 1.00 | 0.00 | 10.00 | -10.00 | 0.01 |
| RateOfChange | 0.80 | 1.00 | 0.00 | 10.00 | -10.00 | 0.00 |
| IsolationForest | 0.60 | 0.75 | 1.67 | 10.00 | -7.50 | 0.03 |

The onboard delay is averaged over fault windows that cause a new mode transition. See [methodology and limits](docs/analytics.md) and the [regenerated plot](docs/img/combined_fault.png).

## Project structure

```text
MiniSat/                 Native deployment and topology
MiniSatFdir/Components/  Six F Prime mission and test components
analytics/               Typed Python package and tests
scenarios/               Reproducible JSON fault descriptions
scripts/                 Live capture and figure generation
tests/                   Deployment GDS integration tests
docs/                    Design, requirements, demo, and test strategy
lib/fprime/              Pinned upstream F Prime submodule
```

## Limitations and non-goals

This is an educational simulation with simplified orbit, battery, thermal, and attitude physics. It is not flight-qualified, has no hardware-in-the-loop validation, and makes no claim of NASA or ISRO endorsement. Synthetic detector scores do not measure flight performance or real ground-link latency. The live GDS capture path is best effort.

## Roadmap

- Richer attitude dynamics and fault propagation.
- CCSDS framing and hardware-in-the-loop on a development board.
- Delay-tolerant networking experiments.

## Acknowledgements

Thanks to NASA JPL and the F Prime contributors for the open-source framework. This repository is [Apache-2.0 licensed](LICENSE); upstream F Prime remains under its own license in `lib/fprime`.
