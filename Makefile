.DEFAULT_GOAL := help
SHELL := /bin/sh

PYTHON ?= python3
JOBS ?= 4
export VIRTUAL_ENV := $(CURDIR)/.venv
export PATH := $(VIRTUAL_ENV)/bin:$(PATH)

.PHONY: help setup generate build test unit-test run dashboard-test site-build clean format lint figures analytics-setup analytics-test analytics-lint analytics-eval

help:
	@printf '%s\n' \
	  'setup     Initialize submodules and install dependencies in .venv' \
	  'generate  Generate the native MiniSat build' \
	  'build     Generate and compile MiniSat (JOBS=4 by default)' \
	  'test      Run component and deployment validation' \
	  'unit-test Build and run mission component GTest suites' \
	  'run       Launch MiniSat, GDS (:5000), and the simple dashboard (:8000)' \
	  'dashboard-test Run the local dashboard adapter tests' \
	  'site-build Build the static Vercel project preview' \
	  'clean     Remove deployment build outputs' \
	  'format    Format project C++ and Python sources' \
	  'lint      Check C++ formatting, Python lint/types, and local doc links' \
	  'figures   Regenerate seeded README plots and social preview' \
	  'analytics-setup Install pinned ground analytics dependencies' \
	  'analytics-test  Run synthetic analytics tests' \
	  'analytics-lint  Run Ruff and mypy on analytics code' \
	  'analytics-eval  Evaluate and plot the combined fault scenario' \
	  'help      List targets (default)'

setup:
	git submodule update --init --recursive
	test -x .venv/bin/python || $(PYTHON) -m venv .venv
	.venv/bin/python -m pip install -r requirements.txt

generate:
	cd MiniSat && (test -f ../build-fprime-automatic-native/CMakeCache.txt || fprime-util generate)

build: generate
	cd MiniSat && fprime-util build -j $(JOBS)

unit-test:
	cd MiniSatFdir/Components/SimEnvironment && (test -f ../../../build-fprime-automatic-native-ut/CMakeCache.txt || fprime-util generate --ut)
	@for component in SimEnvironment PowerManager ThermalManager AttitudeSensor ModeManager FaultInjector; do \
	  (cd MiniSatFdir/Components/$$component && fprime-util build --ut -j $(JOBS) --target MiniSatFdir_Components_$${component}_ut_exe) || exit 1; \
	  ./build-fprime-automatic-native-ut/bin/Linux/MiniSatFdir_Components_$${component}_ut_exe || exit 1; \
	done

dashboard-test:
	python3 -m unittest discover -s dashboard/tests -v

site-build:
	sh scripts/build_dashboard_site.sh

test: build unit-test dashboard-test
	cd MiniSat && python3 -m pytest ../tests -q

run:
	@python3 scripts/run_local.py

clean:
	cd MiniSat && fprime-util purge -f

format: analytics-setup
	find MiniSatFdir/Components -maxdepth 2 \( -name '*.cpp' -o -name '*.hpp' \) -print0 | xargs -0 clang-format -i
	ruff format analytics/src analytics/tests analytics/main.py scripts

lint: analytics-setup analytics-lint
	find MiniSatFdir/Components -maxdepth 2 \( -name '*.cpp' -o -name '*.hpp' \) -print0 | xargs -0 clang-format --dry-run --Werror
	python3 scripts/check_docs_links.py
	python3 scripts/check_readme_images.py

figures: analytics-setup
	.venv/bin/python scripts/make_figures.py

analytics-setup:
	test -x .venv/bin/python || $(PYTHON) -m venv .venv
	.venv/bin/python -m pip install -r analytics/requirements.txt
	.venv/bin/python -m pip install --no-deps -e analytics

analytics-test:
	python3 -m pytest analytics/tests -q -p no:cacheprovider

analytics-lint:
	ruff check analytics/src analytics/tests analytics/main.py scripts dashboard
	mypy --config-file analytics/pyproject.toml analytics/src analytics/tests analytics/main.py scripts dashboard

analytics-eval:
	minisat-analytics evaluate --scenario combined_fault
