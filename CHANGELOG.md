# Changelog

All notable changes to this project will be documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.1.0/),
and this project follows [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

## [Unreleased]

### Added

- Installable ground analytics package with deterministic scenario evaluation,
  anomaly detectors, plots, and a best-effort GDS capture runner.

- Autonomous FPP mode control, timed test fault injection, and full mission
  component topology with 1 Hz sampling and GDS verification.

- Simulated orbit, power, thermal, and attitude components with typed ports,
  configurable parameters, telemetry, events, and component unit tests.

- MiniSatFdir project with F Prime v4.4.2 pinned as a submodule.
- MiniSat native Linux deployment using standard framework services.
- Make targets and CI for reproducible setup and builds.
- Architecture sketch, requirements register, framework decision record, and
  contributor and agent conventions.
