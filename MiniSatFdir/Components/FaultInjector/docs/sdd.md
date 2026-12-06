# FaultInjector software design

This component is a test facility. See [FDIR design](../../../../docs/fdir-design.md)
for type and magnitude units, duration semantics, and emitted events. One
injection per type can be active at a time; replacing a type resets its duration.
It has no physical constants or thresholds. The scheduler tick represents one
wall second, and active faults are republished on each tick so late subscribers
receive current values. CLEAR_FAULT removes all types together.
