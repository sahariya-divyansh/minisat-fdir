# ADR 0002: Use an FPP state machine for FDIR modes

Status: Accepted for the simulated deployment.

F Prime v4.4.2 includes internal FPP state machines, generated component action
handlers, and unit tests in its pinned source. The [v4.4 state-machine guide](https://fprime.jpl.nasa.gov/v4.4.0/docs/user-manual/framework/state-machines/)
documents their execution model. ModeManager therefore defines BOOT, NOMINAL,
LOW_POWER, and SAFE in `ModeMachine.fpp`. Its active component queue serializes
sensor updates, commands, and state-machine signals. C++ maintains sampled
debounce and hysteresis counters, then sends only eligible signals to the FPP
machine. Entry actions issue typed load-control port calls and emit transitions.

The trade-off is one or more queue dispatches between a sample and its mode
transition. At the 1 Hz scheduler rate, the sensor sample, debounced decision,
and transition must be considered together when specifying response time.
The initial BOOT entry action cannot use output ports because F Prime initializes
state machines before topology connections; it only updates local state.
