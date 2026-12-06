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
| MSAT-FDIR-001 | Enter LOW_POWER after three consecutive 1 Hz samples below 25% SoC and disable the payload. | ModeManager GTest: bootAndLow; GDS fault integration |
| MSAT-FDIR-002 | Enter SAFE within five 1 Hz cycles after SoC falls below 10%, temperature leaves -30..50 °C, or angular rate exceeds 5 deg/s for three samples. | ModeManager GTest: criticalAndRecovery, thermalFault, rateFault, transitionRowsAndClear, bootCritical; GDS fault integration |
| MSAT-FDIR-003 | Recover to NOMINAL only above 35% SoC with no active fault for five consecutive samples. | ModeManager GTest: criticalAndRecovery; GDS recovery integration |
| MSAT-FDIR-004 | Reject invalid ground mode transitions and report the rejection without terminating the deployment. | ModeManager GTest: commandsAndReset, transitionRowsAndClear |
| MSAT-FDIR-005 | Test fault injections shall apply the requested magnitude, expire after a nonzero tick duration, and clear on command. | FaultInjector GTest: injectAndExpire, clearAndReject; GDS fault integration |
