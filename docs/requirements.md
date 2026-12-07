# Requirements

This table is the traceability matrix: each requirement maps to its owning
component or ground package and an executable test. See
[testing strategy](testing-strategy.md) for the scope of each test layer.

The first mission component requirements are below. Each ID links to its
component implementation and F Prime GTest method. The full deployment uses a
1 Hz topology scheduler for mission sampling.

| ID | Requirement | Component | Verification method |
| --- | --- | --- | --- |
| MSAT-ENV-001 | Report phase, eclipse state, and elapsed mission time on each scheduler tick. | SimEnvironment | SimEnvironment GTest: orbitAndEclipse, phaseBounds, invalidConfig |
| MSAT-PWR-001 | Report battery SoC on each scheduler tick at nominal 1 Hz; clamp it to 0..100%. | PowerManager | PowerManager GTest: chargeAndDischarge, socBounds, invalidLoadAndEmptyBattery |
| MSAT-PWR-002 | Emit low and critical battery events once after consecutive samples below threshold. | PowerManager | PowerManager GTest: debounceAndShed |
| MSAT-THM-001 | Report temperatures that converge toward their first order thermal targets. | ThermalManager | ThermalManager GTest: converges, thresholds, zeroTimeConstant |
| MSAT-ATT-001 | Report bounded deterministic gyro noise and detect tumbling above the configured rate threshold. | AttitudeSensor | AttitudeSensor GTest: boundedNoise, deterministic, tumblingFault |
| MSAT-FDIR-001 | Enter LOW_POWER after three consecutive 1 Hz samples below 25% SoC and disable the payload. | ModeManager | ModeManager GTest: bootAndLow; GDS fault integration |
| MSAT-FDIR-002 | Enter SAFE within five 1 Hz cycles after SoC falls below 10%, temperature leaves -30..50 °C, or angular rate exceeds 5 deg/s for three samples. | ModeManager | ModeManager GTest: criticalAndRecovery, thermalFault, rateFault, transitionRowsAndClear, bootCritical; GDS fault integration |
| MSAT-FDIR-003 | Recover to NOMINAL only above 35% SoC with no active fault for five consecutive samples. | ModeManager | ModeManager GTest: criticalAndRecovery; GDS recovery integration |
| MSAT-FDIR-004 | Reject invalid ground mode transitions and report the rejection without terminating the deployment. | ModeManager | ModeManager GTest: commandsAndReset, transitionRowsAndClear |
| MSAT-FDIR-005 | Test fault injections shall apply the requested magnitude, expire after a nonzero tick duration, and clear on command. | FaultInjector | FaultInjector GTest: injectAndExpire, clearAndReject; GDS fault integration |
| MSAT-GND-001 | Ground analytics shall normalize captured GDS telemetry to timestamp, channel, and value rows. | Ground analytics | analytics pytest: test_gds_jsonl_normalization |
| MSAT-GND-002 | A seeded scenario generator shall reproduce nominal and injected-fault telemetry without the flight build. | Ground analytics | analytics pytest: test_scenarios_and_seeded_data, test_each_fault_detected_in_window |
| MSAT-GND-003 | The evaluation shall report event-window precision, recall, delay, and ground versus onboard reaction delay. | Ground analytics | analytics pytest: test_each_fault_detected_in_window, test_ground_and_onboard_delay_are_not_conflated; `make analytics-eval` |
| MSAT-UI-001 | The local mission view shall show live MiniSat channels and mission events from GDS, and hide cached readings when telemetry is unavailable. | Dashboard GDS adapter | dashboard unittest: test_nominal_telemetry_and_events_use_dictionary_names, test_offline_does_not_display_cached_values_as_live |
| MSAT-UI-002 | The public static preview shall identify synthetic results and shall not display them as live telemetry. | Dashboard site build | `make site-build`; inspect generated `dashboard/dist/index.html` and hosted UI branch in `dashboard/app.js` |
