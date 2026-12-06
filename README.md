# Quick start

MiniSatFdir is a simulated CubeSat FDIR project using F Prime v4.4.2.
Use Linux or WSL2 with Git, GCC/G++, Make, and Python 3.12+ with venv support.

```sh
git clone --recurse-submodules https://github.com/sahariya-divyansh/minisat-fdir.git
cd minisat-fdir
make setup
make build
make test
make run
```

Open the GDS at <http://localhost:5000>; stop it with Ctrl+C.
Run `make help` for targets and see [development notes](docs/development.md)
for prerequisites, exact commands, and validation scope.
