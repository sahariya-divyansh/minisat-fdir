# Architecture

MiniSatFdir is a simulated CubeSat fault detection, isolation, and recovery
project. The native Linux deployment, `MiniSat`, combines standard F Prime
services with six mission and test components. It is not flight-qualified.

The [README architecture diagram](../README.md#architecture) is the first-view
summary. The diagram below names the typed mission ports and scheduler path.

## Mission component data flow

The four physical simulation components and ModeManager and FaultInjector are
instantiated in the MiniSat topology. The 1 Hz rate group drives their ticks.

```mermaid
flowchart LR
    Clock[1 Hz scheduler] --> SimEnvironment
    Clock --> PowerManager
    Clock --> ThermalManager
    Clock --> AttitudeSensor
    Clock --> FaultInjector
    Clock --> ModeManager
    SimEnvironment -->|Illumination: eclipse and sun factor| PowerManager
    SimEnvironment -->|Illumination: eclipse and sun factor| ThermalManager
    PowerManager -->|HeatInput: load watts| ThermalManager
    PowerManager -->|PowerState| ModeManager
    ThermalManager -->|ThermalState| ModeManager
    AttitudeSensor -->|AttitudeState| ModeManager
    ModeManager -->|LoadControl and ShedLoads| PowerManager
    FaultInjector -->|test fault ports| PowerManager
    FaultInjector -->|test fault ports| ThermalManager
    FaultInjector -->|test fault ports| AttitudeSensor
```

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
