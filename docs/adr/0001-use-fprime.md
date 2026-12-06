# ADR 0001: Use F Prime

- Status: Accepted
- Date: 2026-12-06

## Context

MiniSatFdir needs a reproducible simulation baseline for exploring CubeSat fault
detection, isolation, and recovery. A custom runtime would add infrastructure
work before any mission behavior could be evaluated.

## Decision

Use NASA JPL's F Prime framework, pinned as a Git submodule at `lib/fprime` to
the stable release **v4.4.2**. Use Linux (including WSL2) for the initial native
deployment. Keep mission components separate from the framework.

F Prime is flight-proven, open source under Apache-2.0, component-based, and
free to use. Its explicit interfaces, code generation, unit-test support, and
ground data system provide a useful foundation for this simulation.

## Consequences

- Reuse framework services and tooling instead of maintaining a custom runtime.
- Learn and follow FPP, topology, component, and build conventions.
- Review framework and Python dependency upgrades explicitly; do not track a
  moving framework branch.
- Framework flight heritage does not qualify this simulation for flight.
- Hardware interfaces, real-time performance, and mission assurance remain
  outside this baseline.

## References

- [F Prime overview and flight heritage](https://fprime.jpl.nasa.gov/)
- [F Prime v4.4.2](https://github.com/nasa/fprime/releases/tag/v4.4.2)
- [Framework license](../../lib/fprime/LICENSE.txt)
