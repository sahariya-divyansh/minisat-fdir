# AttitudeSensor software design

The component is active; scheduler samples once per tick.

## Parameters

NoiseAmplitude (deg/s) 0.05; NoiseSeed (unitless) 1; TumblingRate (deg/s) 10; HighRateThreshold (deg/s) 5

## Model

A fixed seed drives a deterministic bounded pseudorandom sequence. Tumbling adds a fixed rate. High rate event fires on threshold crossing.

## Verification

Requirement MSAT-ATT-001 is covered by the component GTest harness. The deployment topology will connect the ports in the next integration step.
