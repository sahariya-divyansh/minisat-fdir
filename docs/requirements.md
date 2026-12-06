# Requirements

The first mission component requirements are below. Each ID links to its
component implementation and F Prime GTest method. The tests exercise the
model before deployment wiring; the 1 Hz reporting rate requires a 1 Hz
topology scheduler when integrated.

| ID | Requirement | Verification method |
| --- | --- | --- |
| MSAT-ENV-001 | Report phase, eclipse state, and elapsed mission time on each scheduler tick. | SimEnvironment GTest: orbitAndEclipse, phaseBounds, invalidConfig |
| MSAT-PWR-001 | Report battery SoC on each scheduler tick at nominal 1 Hz; clamp it to 0..100%. | PowerManager GTest: chargeAndDischarge, socBounds, invalidLoadAndEmptyBattery |
| MSAT-PWR-002 | Emit low and critical battery events once after consecutive samples below threshold. | PowerManager GTest: debounceAndShed |
| MSAT-THM-001 | Report temperatures that converge toward their first order thermal targets. | ThermalManager GTest: converges, thresholds, zeroTimeConstant |
| MSAT-ATT-001 | Report bounded deterministic gyro noise and detect tumbling above the configured rate threshold. | AttitudeSensor GTest: boundedNoise, deterministic, tumblingFault |
