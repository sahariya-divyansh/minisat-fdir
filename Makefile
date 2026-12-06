.DEFAULT_GOAL := help
SHELL := /bin/sh

PYTHON ?= python3
JOBS ?= 4
export VIRTUAL_ENV := $(CURDIR)/.venv
export PATH := $(VIRTUAL_ENV)/bin:$(PATH)

.PHONY: help setup generate build test run clean

help:
	@printf '%s\n' \
	  'setup     Initialize submodules and install dependencies in .venv' \
	  'generate  Generate the native MiniSat build' \
	  'build     Generate and compile MiniSat (JOBS=4 by default)' \
	  'test      Run baseline validation' \
	  'run       Launch MiniSat with the GDS at http://localhost:5000' \
	  'clean     Remove deployment build outputs' \
	  'help      List targets (default)'

setup:
	git submodule update --init --recursive
	test -x .venv/bin/python || $(PYTHON) -m venv .venv
	.venv/bin/python -m pip install -r requirements.txt
	.venv/bin/python -m pip check

generate:
	cd MiniSat && (test -f ../build-fprime-automatic-native/CMakeCache.txt || fprime-util generate)

build: generate
	cd MiniSat && fprime-util build -j $(JOBS)

test: build
	cd MiniSat && python3 -m pytest ../tests -q

run:
	cd MiniSat && fprime-gds

clean:
	cd MiniSat && fprime-util purge -f
