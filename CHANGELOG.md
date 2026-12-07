# Changelog

All notable changes to this project will be documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.1.0/),
and this project follows [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

## [Unreleased]

### Added

- Vercel Services configuration for the static preview and a read-only
  synthetic analytics API.
- Wispr Flow-inspired fixed palette for the mission view and local GDS console,
  a real dashboard screenshot, and a static Vercel preview build.

### Fixed

- Omit the static Vercel service's optional framework field; Services rejects
  `null` for this field, and document the required Services application preset.
- Stop local GDS and dashboard process groups together on Ctrl+C so later
  integration runs start with a fresh satellite.
- Local, read-only mission dashboard with plain-language status, battery trend,
  mission event list, fixed light theme, and live GDS telemetry adapter.
- Topology-derived README diagrams, reproducible simulated analytics plots,
  a scripted social preview, and manual GDS screenshot instructions.
- README image validation in local lint and CI.

## [0.1.0] - 2026-12-07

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
- Release documentation, reproducible demo guide, test strategy, contributor
  templates, citation, and documentation link checks.

[Unreleased]: https://github.com/sahariya-divyansh/minisat-fdir/compare/v0.1.0...HEAD
[0.1.0]: https://github.com/sahariya-divyansh/minisat-fdir/releases/tag/v0.1.0
