# SimEnvironment software design

The component is active; scheduler advances one nominal wall second.

## Parameters

OrbitPeriodSeconds (s) 5520; EclipseFraction (ratio) 0.35; TimeAcceleration (simulated s/wall s) 60

## Model

Mission time advances by TimeAcceleration per tick. Phase is elapsed time modulo period divided by period. Eclipse occupies the last EclipseFraction of each orbit. Sun factor is a half sine over the illuminated arc and zero in eclipse.

## Verification

Requirement MSAT-ENV-001 is covered by the component GTest harness. The deployment topology will connect the ports in the next integration step.
