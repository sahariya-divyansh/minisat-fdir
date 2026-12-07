# Simulated subsystems

These component libraries are built and tested independently and are also
connected in the MiniSat deployment. At a
1 Hz scheduler rate, each default tick represents 60 simulated seconds.

| Component | Input and output behavior | Telemetry and events | Detailed design |
| --- | --- | --- | --- |
| SimEnvironment | `tick` advances mission time. Two `illumination` outputs carry eclipse state and a 0..1 sun factor. The 5520 s orbit spends 35% in eclipse by default. | `OrbitPhase`, `InEclipse`, `MissionElapsedTime`; `EclipseEntry`, `EclipseExit` on transitions. | [SDD](../MiniSatFdir/Components/SimEnvironment/docs/sdd.md) |
| PowerManager | `illumination` sets solar input; `SET_LOAD(0, enabled)` switches payload and `SET_LOAD(1, enabled)` switches radio. Invalid load IDs receive a validation error. `shedLoads` disables both. `heat` outputs electrical load in watts. | `BatteryVoltage`, `BatterySoC`, `SolarPower`, `TotalLoad`, `PayloadEnabled`, `RadioEnabled`; debounced `BatteryLow` and `BatteryCritical` events. | [SDD](../MiniSatFdir/Components/PowerManager/docs/sdd.md) |
| ThermalManager | Synchronous `illumination` and `heat` inputs set the first order temperature targets. Its synchronous `tick` updates both bodies. | `BatteryTemp`, `PanelTemp`; `OverTemp` and `UnderTemp` on threshold crossings. | [SDD](../MiniSatFdir/Components/ThermalManager/docs/sdd.md) |
| AttitudeSensor | `tick` samples a fixed seed bounded gyro sequence. `SET_TUMBLING(enabled)` toggles the simulated tumbling fault. | `GyroX`, `GyroY`, `GyroZ`, `AngularRateMagnitude`; `HighAngularRate` on a threshold crossing. | [SDD](../MiniSatFdir/Components/AttitudeSensor/docs/sdd.md) |

The models are deterministic by default and intended for fault handling demos,
not spacecraft performance prediction. The SDDs list every parameter and unit.
The injected battery drain changes electrical load but is excluded from the
thermal `heat` port because the test load is modeled outside the enclosure.
