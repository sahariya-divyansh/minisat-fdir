"""argparse entry point for reproducible synthetic evaluations."""

from __future__ import annotations

import argparse
from pathlib import Path

from .evaluation import evaluate, markdown
from .ingest import load_jsonl
from .plotting import plot_soc
from .scenarios import list_scenarios, load_scenario, scenario_dir


def main() -> None:
    parser = argparse.ArgumentParser(prog="minisat-analytics")
    commands = parser.add_subparsers(dest="command", required=True)
    commands.add_parser("list-scenarios")
    for command in ("evaluate", "plot"):
        child = commands.add_parser(command)
        child.add_argument("--scenario", choices=list_scenarios(), required=True)
        child.add_argument("--input", type=Path, help="GDS JSONL capture; synthetic if omitted")
    args = parser.parse_args()
    if args.command == "list-scenarios":
        print("\n".join(list_scenarios()))
        return
    scenario = load_scenario(args.scenario)
    captured = load_jsonl(args.input) if args.input else None
    results, detections, data = evaluate(scenario, captured)
    report = scenario_dir().parent / "analytics" / "reports" / f"{scenario.name}.png"
    plot_soc(data, detections["RateOfChange"], report)
    if args.command == "evaluate":
        print(markdown(results))
    print(f"Plot: {Path(report)}")


if __name__ == "__main__":
    main()
