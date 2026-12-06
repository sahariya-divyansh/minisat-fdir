# ThermalManager software design

The component is passive; a synchronous tick advances 60 simulated seconds by default.

## Parameters

TimeStepSeconds (s/tick) 60.

SpaceTemp (deg C) -20; BatteryTau (s) 600; PanelTau (s) 300; SunHeating (deg C) 60; LoadHeatingPerWatt (deg C/W) 0.5; OverTempThreshold (deg C) 50; UnderTempThreshold (deg C) -10

## Model

Each temperature follows a first order relaxation toward its environmental target. Battery target adds load heating; panel target adds sun heating. Threshold events fire on crossings.

For each body, `T_next = T + (T_target - T) * (1 - exp(-TimeStepSeconds / Tau))`.
The panel target is `SpaceTemp + SunHeating * sunFactor`, and the battery target
is `SpaceTemp + LoadHeatingPerWatt * loadWatts`. Eclipse sets sun factor to zero.
The initial temperature equals SpaceTemp. The component emits an initial
UnderTemp event if that temperature is below the configured threshold.

## Verification

Requirement MSAT-THM-001 is covered by the component GTest harness. The deployment topology will connect the ports in the next integration step.
