"""Small, versioned JSON scenario schema shared by tests and the live runner."""

from __future__ import annotations

import json
from dataclasses import dataclass
from pathlib import Path


@dataclass(frozen=True)
class Fault:
    type: str
    magnitude: float
    start_time: int
    duration: int
    expected_detection_window: int


@dataclass(frozen=True)
class Scenario:
    name: str
    duration: int
    expected_final_mode: str
    faults: tuple[Fault, ...]


def scenario_dir() -> Path:
    repository_scenarios = Path(__file__).resolve().parents[3] / "scenarios"
    if repository_scenarios.is_dir():
        return repository_scenarios
    # The packaged copy keeps scenarios available in an independently built service.
    return Path(__file__).resolve().parent / "data" / "scenarios"


def list_scenarios() -> list[str]:
    return sorted(path.stem for path in scenario_dir().glob("*.json"))


def load_scenario(name: str) -> Scenario:
    if name not in list_scenarios():
        raise ValueError(f"unknown scenario: {name}")
    raw = json.loads((scenario_dir() / f"{name}.json").read_text(encoding="utf-8"))
    faults = tuple(Fault(**fault) for fault in raw["faults"])
    return Scenario(name, int(raw["duration"]), str(raw["expected_final_mode"]), faults)
