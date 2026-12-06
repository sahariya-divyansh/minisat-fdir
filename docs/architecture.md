# Architecture

MiniSatFdir is a simulated CubeSat fault detection, isolation, and recovery
project. The foundation contains a native Linux deployment, `MiniSat`, with
standard F Prime services and no mission components. It is not flight-qualified.

## Planned components

The following diagram describes intent, not implemented ports or connections.
Interfaces, rates, fault thresholds, and recovery policies remain to be designed.

```mermaid
flowchart LR
    SimEnvironment -->|simulated power state| PowerManager
    SimEnvironment -->|simulated temperatures| ThermalManager
    SimEnvironment -->|simulated attitude| AttitudeSensor
    PowerManager -->|health and faults| ModeManager
    ThermalManager -->|health and faults| ModeManager
    AttitudeSensor -->|health and faults| ModeManager
    ModeManager -->|operating mode| SimEnvironment
```

| Component | Planned responsibility |
| --- | --- |
| SimEnvironment | Deterministic simulated environment and fault injection |
| PowerManager | Power monitoring and power fault detection |
| ThermalManager | Thermal monitoring and thermal fault detection |
| AttitudeSensor | Simulated attitude measurements and sensor health |
| ModeManager | Mode transitions and coordinated recovery policy |

Deployment services provide command dispatch, telemetry, events, time, and
ground communications. Mission requirements and tests must precede claims
about fault coverage or recovery behavior.
