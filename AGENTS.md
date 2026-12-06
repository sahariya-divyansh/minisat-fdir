# Agent conventions

## Layout

- Root: project CMake files, `settings.ini`, Python requirements, and Makefile.
- `MiniSat/`: native Linux deployment, main program, and topology.
- `MiniSatFdir/Components/`: reusable mission components (initially empty).
- `lib/fprime/`: upstream framework submodule pinned to v4.4.2; do not edit it.
- `docs/`: public behavior, requirements, development guide, and decisions.
- `.venv/`, `build-artifacts-*`, and `build-fprime-automatic-*`: ignored local output.

## Engineering rules

- Never invent F Prime APIs, commands, or file formats. Check the
  [official docs](https://fprime.jpl.nasa.gov/) and the pinned source and installed
  templates. State explicitly when a fact cannot be verified.
- Use PascalCase component/type names, lowerCamelCase instances and ports,
  descriptive FPP annotations (`@`), explicit port directions and types, and
  four-space indentation. Follow the pinned templates for FPP structure.
- Every component needs unit tests, including nominal, boundary, and failure
  behavior. Do not treat a successful build as behavioral verification.
- Every public behavior must be documented in `docs/`. Keep requirement IDs,
  verification evidence, and architecture decisions traceable.
- Keep changes minimal. Use the repository `.clang-format` for C++.
- Never commit build products, generated code, virtualenvs, logs, or secrets.

## Workflow and validation

Create a branch per feature. Use small Conventional Commits (`feat:`, `fix:`,
`docs:`, `build:`, `ci:`, `chore:`, `test:`), then open a pull request to `main`.
Do not rewrite unrelated history or modify the framework pin incidentally.

From the repository root in Linux or WSL2:

```sh
make setup
make generate
make build
make test
make run
```

`make build` includes generation. `make test` starts GDS and MiniSat and checks
the baseline no-op command round trip. `make run` launches the GDS and MiniSat;
stop it with Ctrl+C. See `docs/development.md` for the underlying commands,
test scope, and tool versions. Run build and test before reporting completion;
report unavailable checks and failures honestly. Update `CHANGELOG.md` for
public changes.
