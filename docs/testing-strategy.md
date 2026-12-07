# Testing strategy

The local dashboard adapter has three isolated Python unit tests under
`dashboard/tests/`. They check dictionary-based channel/event mapping, enum
normalization, and the no-telemetry state. `make dashboard-test` runs them
without a C++ build. The native `make test` target also runs them before the
deployment integration tests. This does not replace a browser-based visual
review of the dashboard.

## Layers

| Layer | Command | Evidence | Boundary |
| --- | --- | --- | --- |
| Component GTests | `make unit-test` | Six F Prime suites cover nominal, bounds, failures, debounce, hysteresis, and timed fault expiry | Isolated component behavior |
| Flight/GDS integration | `make test` | Two pytest cases start GDS and MiniSat and assert command, telemetry, event, and FDIR behavior | Native Linux/WSL deployment |
| Ground analytics | `make analytics-lint analytics-test analytics-eval` | Ruff, mypy, seeded pytest scenarios, and deterministic metrics | Synthetic data; no C++ build |
| Mission dashboard | `make dashboard-test` | Three adapter tests for GDS mapping, enums, and missing data | Browser appearance and live transport remain manual checks |
| Documentation links | `make lint` and CI docs job | Local Markdown links checked offline | External URL availability is not checked |

`make test` includes `make build` and all component GTests. The [requirements matrix](requirements.md) maps each behavior to a test. The [battery-drain walkthrough](demo.md) is a manual demonstration; the automated integration test is the regression check for its mode sequence. CI runs the native and Python jobs separately. Framework upstream tests, flight qualification, hardware-in-the-loop, and real ground-link delay measurement are outside this project's verification scope.
