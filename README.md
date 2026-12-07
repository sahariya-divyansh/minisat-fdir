<div align="center">
  <h1>MiniSatFdir</h1>
  <p>Simulated CubeSat autonomy and fault recovery with F Prime v4.4.2.</p>
  <p>
    <a href="https://github.com/sahariya-divyansh/minisat-fdir/actions/workflows/ci.yml"><img src="https://github.com/sahariya-divyansh/minisat-fdir/actions/workflows/ci.yml/badge.svg" alt="CI status"></a>
    <a href="LICENSE"><img src="https://img.shields.io/badge/license-Apache--2.0-blue.svg" alt="Apache 2.0 license"></a>
    <a href="https://github.com/nasa/fprime/releases/tag/v4.4.2"><img src="https://img.shields.io/badge/F%20Prime-v4.4.2-green.svg" alt="F Prime v4.4.2"></a>
    <a href="analytics/pyproject.toml"><img src="https://img.shields.io/badge/analytics%20Python-3.9%2B-blue.svg" alt="Analytics supports Python 3.9 and newer"></a>
  </p>
</div>

## Contents

- [Why this exists](#why-this-exists)
- [Highlights](#highlights)
- [FDIR modes](#fdir-modes)
- [Quick start](#quick-start)
- [Deploy the public preview](#deploy-the-public-preview)
- [Simple mission dashboard](#simple-mission-dashboard)
- [Battery-drain demo](#battery-drain-demo)
- [Results](#results)
- [Limitations and non-goals](#limitations-and-non-goals)

## Why this exists

This is a learning and portfolio project demonstrating flight-software architecture and FDIR using NASA JPL's open-source F Prime framework. It connects a deterministic orbit and subsystem simulation to an onboard mode controller. A separate Python package evaluates ground-side anomaly detectors against seeded fault scenarios. The models and results are intentionally small enough to inspect and reproduce.

```mermaid
flowchart LR
    Timer["timer → rateGroupDriver → rateGroup_1Hz"] -->|tick: 1 Hz| Env[simEnvironment]
    Timer -->|tick| Inject[faultInjector]
    Timer -->|tick| Power[powerManager]
    Timer -->|tick| Thermal[thermalManager]
    Timer -->|tick| Attitude[attitudeSensor]
    Timer -->|tick| Mode[modeManager]
    Env -->|illumination 0| Power
    Env -->|illumination 1| Thermal
    Power -->|heat| Thermal
    Power -->|powerState| Mode
    Thermal -->|thermalState| Mode
    Attitude -->|attitudeState| Mode
    Mode -->|setLoad / shedLoads| Power
    Inject -->|powerFault / batteryOverride| Power
    Inject -->|thermalFault| Thermal
    Inject -->|attitudeFault| Attitude
    Power & Thermal & Attitude & Mode -->|telemetry / events| Cdh["CdhCore tlmSend / events"]
    Cdh --> Com["ComCcsds comQueue / comStub"]
    Com --> Driver["comDriver TCP"]
    Driver <--> GDS["F Prime GDS"]
    Driver -->|uplink commands| Router["ComCcsds fprimeRouter"]
    Router --> Disp["CdhCore cmdDisp"]
    Disp --> Inject & Mode
    GDS --> Analytics["ground analytics capture"]
```

This reflects the actual [topology ports and rate group](MiniSat/Top/topology.fpp);
the [architecture notes](docs/architecture.md) explain the ground link.

## Highlights

- `SimEnvironment` drives a configurable orbit and eclipse model at a 1 Hz wall-time scheduler rate.
- `PowerManager`, `ThermalManager`, and `AttitudeSensor` publish typed state to `ModeManager`.
- `ModeManager` debounces faults, sheds payload and radio loads, and uses recovery hysteresis.
- `FaultInjector` provides four command-driven test faults; the GDS integration test exercises the recovery loop.
- `minisat-analytics` evaluates three ground detectors on seeded scenarios; 22 component GTests, 2 deployment tests, 11 analytics tests, and 4 dashboard adapter tests cover the project.

## FDIR modes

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

A major fault is SoC below 10%, battery temperature outside -30..50 °C, or angular
rate above 5 deg/s for 3 consecutive samples. These are the default FPP parameters;
ground overrides have guards. See the [full transition table](docs/fdir-design.md).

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

`make test` runs six component GTest suites, the dashboard adapter tests, and two deployment GDS integration tests. `make run` starts MiniSat, GDS, and the simple dashboard until Ctrl+C. Open <http://localhost:8000> for the mission view or <http://localhost:8000/console> for the matching local engineering console. [Development notes](docs/development.md) cover tool versions and extra targets.

## Simple mission dashboard

The screenshots of Commanding, Events, Channels, and Advanced are **F Prime's stock GDS**. It is the engineering interface used by this project, with many framework controls that a first-time viewer does not need. The project dashboard at <http://localhost:8000> presents live mode, battery, sunlight, temperature, energy use, and mission events in plain language. It uses a fixed cream, deep-green, and lavender palette inspired by Wispr Flow, with no globe illustration or theme switch. Values appear only when real MiniSat telemetry arrives. The engineering console at <http://localhost:8000/console> uses the same palette and hides the theme toggle without editing F Prime. [Dashboard details](docs/dashboard.md) explain its data source and limits.

![Actual MiniSat mission dashboard running locally with NOMINAL mode and live simulated telemetry](docs/img/dashboard-home.png)

*Actual local `make run` capture. The satellite and telemetry are simulated; this is not a flight screenshot.*

## Deploy the public preview

Import this repository into Vercel with the repository root as the project root. The checked-in `vercel.json` defines a static `app` service at `/` and a Python `analytics` service at `/api/analytics/*`. `make site-build` reproduces the static output locally. The analytics API serves only labeled, deterministic synthetic results; it does **not** expose the GDS engineering console or claim a live spacecraft connection. Run `make run` locally for real-time simulation telemetry and commands. The Vercel services deployment has not been verified. See [service details](docs/dashboard.md#vercel-services-preview).

In Vercel's import form, set **Root Directory** to `./` and **Application Preset** to **Services**. Leave Build and Output Settings at their defaults; `vercel.json` defines them for each service. Deploy the latest `main` commit.

After deployment, open the site root for the preview, then open `/api/analytics/scenarios` to check the API. `/api/analytics/evaluate?scenario=combined_fault` returns a synthetic results table. The Vercel project needs no environment variables for this configuration.

## Battery-drain demo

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

This shows the event order, not measured wall-clock timings. The 200 W drain
determines when SoC crosses each threshold; the SoC setters are test-only.

<details>
<summary>Exact GDS commands and expected telemetry</summary>

After `make run` starts, open the styled console at <http://localhost:8000/console> and wait for `MiniSat.modeManager.CurrentMode = NOMINAL`. In a second Linux/WSL terminal:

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

</details>

<!-- Capture these images yourself using docs/img/README.md, then remove this
comment wrapper after the three files exist:
![GDS NOMINAL telemetry showing mode, SoC, and voltage](docs/img/gds-nominal.png)
![GDS events showing battery-drain ModeChanged to SAFE](docs/img/gds-battery-drain-safe.png)
![GDS telemetry showing recovery to NOMINAL](docs/img/gds-recovery-nominal.png)
-->

## Results

`make analytics-setup` then `minisat-analytics evaluate --scenario combined_fault` yields this seeded 160-second **synthetic** result, with four injected fault windows and no modeled GDS transport delay:

<p align="center"><img src="docs/img/combined_fault.png" width="900" alt="Simulated battery SoC over 160 wall seconds, shaded fault windows, mode transitions, and three detector alarm series"></p>

**Simulated data.** Battery SoC, injected fault windows, modeled mode transitions,
and ground detector alarms from the seeded combined-fault scenario.

<p align="center"><img src="docs/img/detection_delays.png" width="900" alt="Simulated first-alarm delay by fault type for RollingZScore, RateOfChange, and IsolationForest, with misses labeled"></p>

**Simulated data.** First alarm within each scenario's expected detection
window; “miss” means no alarm in that window. Fault windows overlap, so an
alarm inside one window is not proof that its fault caused the alarm.

| Detector | Precision | Recall | Ground delay (s) | Onboard delay (s) | Ground - onboard (s) | Nominal alarm rate |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| RollingZScore | 0.80 | 1.00 | 0.00 | 10.00 | -10.00 | 0.01 |
| RateOfChange | 0.80 | 1.00 | 0.00 | 10.00 | -10.00 | 0.00 |
| IsolationForest | 0.60 | 0.75 | 1.67 | 10.00 | -7.50 | 0.03 |

The onboard delay is averaged over fault windows that cause a new mode transition. See [methodology and limits](docs/analytics.md) and the [regenerated plot](docs/img/combined_fault.png).
The [generated Markdown table](docs/img/combined_fault_results.md) is written by
`make figures` from the same evaluation. No GDS screenshots are included;
[`docs/img/README.md`](docs/img/README.md) lists the three to capture manually.

<details>
<summary>Full project structure</summary>

```text
MiniSat/                 Native deployment and topology
MiniSatFdir/Components/  Six F Prime mission and test components
analytics/               Typed Python package and tests
dashboard/               Local live mission view and adapter tests
scenarios/               Reproducible JSON fault descriptions
scripts/                 Live capture and figure generation
tests/                   Deployment GDS integration tests
docs/                    Design, requirements, demo, and test strategy
lib/fprime/              Pinned upstream F Prime submodule
```

</details>

## Limitations and non-goals

This is an educational simulation with simplified orbit, battery, thermal, and attitude physics. It is not flight-qualified, has no hardware-in-the-loop validation, and makes no claim of NASA or ISRO endorsement. Synthetic detector scores do not measure flight performance or real ground-link latency. The live GDS capture path is best effort.

## Roadmap

- Richer attitude dynamics and fault propagation.
- CCSDS framing and hardware-in-the-loop on a development board.
- Delay-tolerant networking experiments.

## Acknowledgements

Thanks to NASA JPL and the F Prime contributors for the open-source framework. This repository is [Apache-2.0 licensed](LICENSE); upstream F Prime remains under its own license in `lib/fprime`.
