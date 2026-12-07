# Development

## Host and dependencies

Use Linux or WSL2 on x86-64, with Git, GCC/G++, GNU Make, Python 3.12+ and
Python virtualenv support. CI uses Ubuntu 24.04 and Python 3.12. Native Windows
is not a supported build host. In WSL, this checkout is `/mnt/e/minisat-fdir`.
Keep Python and build tools in the same Linux environment.

On Ubuntu, install prerequisites if needed:

```sh
sudo apt-get update
sudo apt-get install build-essential cmake git python3-pip python3-venv
```

The project pins F Prime **v4.4.2** at
`f22ce8f2f2943e641d454e9daa7f129e6c878d32` in `lib/fprime`. Its requirements
select F Prime tools 4.4.0, GDS 4.4.0, FPP 3.4.0, and CMake 3.26.0. Bootstrap
1.6.0 is pinned separately. `make setup` installs dependencies only in `.venv`
and initializes recursive submodules; it does not install system packages.

The initial project was generated with:

```sh
fprime-bootstrap project --no-venv --tag v4.4.2
```

Both the repository-name and namespace prompts were answered `MiniSatFdir`.
The generated scaffold was copied from an ignored staging directory into this
repository. Root `CMakeLists.txt` includes `project.cmake`, which registers the
project's shared components. Bootstrap's separate Git history was not imported.

## Standard workflow

From the repository root:

```sh
make setup
make build
make test
make run
```

See `make help` for individual targets. Build output, Python packages, and GDS
logs are local artifacts and must not be committed. A Git-clean checkout may
contain these ignored files after validation.

The underlying commands, with `.venv` activated, are:

```sh
. .venv/bin/activate
cd MiniSat
fprime-util generate           # Once per clean build cache
fprime-util build -j 4
python -m pytest ../tests -q
fprime-gds                    # Ctrl+C to stop
fprime-util purge -f          # Remove native build caches and artifacts
```

`make run` also starts the [local mission dashboard](dashboard.md) on
<http://localhost:8000>; the standard GDS remains at <http://localhost:5000>.
The dashboard uses Python's standard library and needs no separate setup.
The runner stops both local process groups on Ctrl+C so later integration
tests start with a fresh simulator.

`make generate` configures a cache if one does not exist. `make build` invokes
generation first and then performs an incremental build. Use `make clean` before
regenerating after a framework or toolchain change. Outputs live at the project
root in `build-fprime-automatic-native/` and `build-artifacts/`.

The deployment was created at the project root with `fprime-util new
--deployment`: name `MiniSat`, namespace `MiniSat`, communication driver
`TcpClient`, and registration in `project.cmake` enabled. The GDS acts as its
TCP server. The web interface (5000), flight connection (50000), and GDS
middleware (50050) bind to loopback. Stop other GDS sessions before testing.

## Test scope

`make test` builds MiniSat and runs two deployment integration tests. They start
the real GDS and application, check the baseline no-op command round trip,
then inject faults and check FDIR telemetry and events through the installed
GDS test API. The fixture shuts GDS down afterward. Logs are ignored under
`MiniSat/logs/`.

Six mission component GTest suites cover the environment, power, thermal,
attitude, ModeManager, and FaultInjector. `make test` generates the unit-test
cache if needed, builds and runs each component's generated GTest executable,
then runs deployment integration tests. Framework and autocoder unit tests
remain disabled in `settings.ini`;
this project does not claim to requalify upstream F Prime.

The ground analytics package has separate targets and a separate CI job:

```sh
make analytics-setup
make analytics-lint analytics-test analytics-eval
```

`analytics-test` uses seeded synthetic traces and needs no native build or GDS.
The optional live GDS capture path is described in [analytics.md](analytics.md).

## Sources

- [Official installation guide](https://fprime.jpl.nasa.gov/latest/docs/getting-started/installing-fprime/)
- Pinned release documentation: `lib/fprime/docs/`
- Installed project template: `.venv/lib/python*/site-packages/fprime_bootstrap/templates/`
- Deployment and command options: inspect `fprime-util new --help` and
  `fprime-gds --help` in the activated environment before changing the workflow.
