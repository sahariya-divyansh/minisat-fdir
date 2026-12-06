# PowerManager software design

The component is active; each scheduler tick advances 60 simulated seconds by default.

## Parameters

TimeStepSeconds (s/tick) 60.

PanelMaxPower (W) 20; Capacity (Wh) 100; InitialSoC (%) 80; ChargeEfficiency (ratio) 0.9; DischargeEfficiency (ratio) 0.9; BaselineLoad (W) 5; PayloadLoad (W) 8; RadioLoad (W) 5; VoltageEmpty (V) 6; VoltageFull (V) 8.4; LowThreshold (%) 25; CriticalThreshold (%) 10; DebounceSamples (samples) 3

## Model

Solar input is panel maximum times sun factor outside eclipse. Battery energy integrates net power with separate charge/discharge efficiency and clamps to [0, capacity]. Voltage is linear from empty to full. Low and critical events fire once after consecutive samples below threshold and rearm above threshold.

Per tick, net power is solar minus baseline, payload, and radio loads. Positive
net power adds `net * ChargeEfficiency * TimeStepSeconds / 3600` Wh; negative
net power removes `-net / DischargeEfficiency * TimeStepSeconds / 3600` Wh.
`BatteryVoltage = VoltageEmpty + (VoltageFull - VoltageEmpty) * BatterySoC / 100`.
`SET_LOAD` uses load 0 for payload and 1 for radio; other values receive a
validation error. `shedLoads` disables both switchable loads. Threshold counters
reset when SoC rises above the corresponding threshold.
The test-only battery drain adds to electrical load but is outside the battery
enclosure, so the heat port reports bus loads without that injected drain.

## Verification

Requirement MSAT-PWR-001 is covered by the component GTest harness and the
deployment topology connects its state and control ports.
