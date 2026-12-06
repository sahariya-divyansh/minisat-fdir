# Architecture

MiniSatFdir is a simulated CubeSat fault detection, isolation, and recovery
project. The foundation contains a native Linux deployment, `MiniSat`, with
standard F Prime services and no mission components. It is not flight-qualified.

## Mission component data flow

The four components are reusable libraries and are not yet instantiated in the
MiniSat topology. The next integration step will connect their ports.

```mermaid
flowchart LR
    Clock[1 Hz scheduler] --> SimEnvironment
    Clock --> PowerManager
    Clock --> ThermalManager
    Clock --> AttitudeSensor
    SimEnvironment -->|Illumination: eclipse and sun factor| PowerManager
    SimEnvironment -->|Illumination: eclipse and sun factor| ThermalManager
    PowerManager -->|HeatInput: load watts| ThermalManager
    ModeManager[Future ModeManager] -->|ShedLoads| PowerManager
```

At default settings a scheduler tick advances 60 simulated seconds, so a
92-minute orbit takes 92 wall seconds at 1 Hz. The environment acceleration and
power/thermal step parameters must remain aligned when wired. ThermalManager
is passive because synchronous calls suffice for its short calculation.
The [subsystem behavior reference](subsystems.md) lists commands, telemetry,
events, and links to each component's parameter SDD.

## Future integration

ModeManager will consume subsystem health and use PowerManager's shedLoads input to disable nonessential loads. Its recovery policy and deployment wiring are outside this component change.
