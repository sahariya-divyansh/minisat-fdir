# ModeManager software design

See [FDIR design](../../../../docs/fdir-design.md) for the transition table,
events, fault bits, and state diagram. The component is active so sensor samples,
commands, and state-machine signals are serialized through one queue. All
parameters are F Prime parameters: LowThreshold 25%, CriticalThreshold 10%,
RecoveryThreshold 35%, FaultSamples 3 samples, RecoverySamples 5 samples,
TempMin -30 °C, TempMax 50 °C, and RateLimit 5 deg/s. TimeInMode counts 1 Hz
wall-time ticks. Ground override reason is 100 and reset reason is 101.
