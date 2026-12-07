"""Regenerate the curated, deterministic combined-fault figure."""

from __future__ import annotations

from pathlib import Path

from minisat_analytics.evaluation import evaluate, markdown
from minisat_analytics.plotting import plot_detection_delays, plot_soc, plot_social_preview
from minisat_analytics.scenarios import load_scenario


def main() -> None:
    root = Path(__file__).resolve().parents[1]
    results, detections, data = evaluate(load_scenario("combined_fault"))
    output = root / "docs" / "img"
    print(plot_soc(data, detections, output / "combined_fault.png"))
    print(plot_detection_delays(data, detections, output / "detection_delays.png"))
    print(plot_social_preview(output / "social-preview.png"))
    table = output / "combined_fault_results.md"
    table.write_text(
        "# Combined-fault evaluation (simulated data)\n\n"
        "Seeded 160-second trace, four injected fault windows. Times are wall seconds.\n\n"
        + markdown(results)
        + "\n",
        encoding="utf-8",
    )
    print(table)


if __name__ == "__main__":
    main()
