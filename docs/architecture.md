# Architecture

MiniSatFdir is a simulated CubeSat fault detection, isolation, and recovery
project. The native Linux deployment, `MiniSat`, combines standard F Prime
services with six mission and test components. It is not flight-qualified.

The [README architecture diagram](../README.md#why-this-exists) is the first-view
summary. The diagram below names the typed mission ports and scheduler path.

## Mission component data flow

The four physical simulation components and ModeManager and FaultInjector are
instantiated in the MiniSat topology. The 1 Hz rate group drives their ticks.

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
    GDS -->|read-only HTTP history| Dashboard["local mission dashboard :8000"]
    Dashboard -->|local console command proxy| GDS
```

The direct mission port edges and 1 Hz members above come from
[`MiniSat/Top/topology.fpp`](../MiniSat/Top/topology.fpp).
`MiniSatTopology.cpp` sets the base interval to one second and the rate-group
divisors to 1, 2, and 4. ComCcsds and CdhCore provide the ground link; the
analytics package consumes captured telemetry and does not command the flight
deployment.

At default settings a scheduler tick advances 60 simulated seconds, so a
92-minute orbit takes 92 wall seconds at 1 Hz. The environment acceleration and
power/thermal step parameters must remain aligned when wired. ThermalManager
is passive because synchronous calls suffice for its short calculation.
The project overrides `ActiveRateGroupOutputPorts` from 10 to 12 for the 1 Hz
group; the framework submodule is unchanged.
The [subsystem behavior reference](subsystems.md) lists commands, telemetry,
events, and links to each component's parameter SDD.

The [FDIR design](fdir-design.md) defines modes, thresholds, transition actions,
fault injection, and rate group assignments. FaultInjector is a test facility.

The [ground analytics package](analytics.md) consumes captured GDS telemetry or
seeded scenario telemetry, runs three anomaly detectors, and compares their
alarms with the onboard mode timeline. It does not command the spacecraft.
See the [demo](demo.md) for the observed FDIR sequence and the
[testing strategy](testing-strategy.md) for its verification boundary.
