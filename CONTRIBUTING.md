# Contributing

Use Linux or WSL2 and follow [the build guide](docs/development.md).
Create a branch per feature (`feat/<name>`, `fix/<name>`, or `docs/<name>`) and
submit a pull request against `main`. Keep commits small and use Conventional
Commits: `feat:`, `fix:`, `docs:`, `build:`, `ci:`, `chore:`, or `test:`.

Use PascalCase component names, explicit FPP port types and directions, and the
installed release's templates. Check the [official documentation](https://fprime.jpl.nasa.gov/)
and `lib/fprime` before using an API or build command. Do not guess interfaces.
Format C++ with the repository's `.clang-format`.

Every component needs unit tests. Every public behavior must be documented in
`docs/`, with requirement and verification links when applicable. Describe
behavior changes, validation commands, results, and remaining limitations in
the pull request. Update `CHANGELOG.md` for user-visible changes.

Run `make build` and `make test` before submitting. Exercise `make run` when
changing topology or ground communications. Do not commit virtual environments,
generated code, build outputs, logs, credentials, or changes inside `lib/fprime`.
Framework upgrades must explicitly update the submodule pin and documentation.

Contributions are licensed under Apache-2.0; preserve upstream notices.
