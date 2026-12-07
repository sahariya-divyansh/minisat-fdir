"""Regenerate the curated, deterministic combined-fault figure."""

from __future__ import annotations

from pathlib import Path

from minisat_analytics.evaluation import evaluate
from minisat_analytics.plotting import plot_soc
from minisat_analytics.scenarios import load_scenario


def main() -> None:
    root = Path(__file__).resolve().parents[1]
    _, detections, data = evaluate(load_scenario("combined_fault"))
    path = plot_soc(
        data, detections["RateOfChange"], root / "docs" / "img" / "combined_fault.png"
    )
    print(path)


if __name__ == "__main__":
    main()
