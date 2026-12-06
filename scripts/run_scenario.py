"""Best-effort live scenario capture; requires a running MiniSat GDS."""

from __future__ import annotations

import argparse
import os
import subprocess
import sys
from pathlib import Path

from minisat_analytics.scenarios import list_scenarios


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--scenario", choices=list_scenarios(), required=True)
    parser.add_argument("--output", type=Path)
    args = parser.parse_args()
    root = Path(__file__).resolve().parents[1]
    output = (
        args.output or root / "analytics" / "reports" / f"{args.scenario}-live.jsonl"
    )
    output.parent.mkdir(parents=True, exist_ok=True)
    environment = os.environ.copy()
    environment["MINISAT_SCENARIO"] = args.scenario
    environment["MINISAT_CAPTURE"] = str(output.resolve())
    case = Path(__file__).with_name("live_capture_case.py")
    result = subprocess.run(
        [sys.executable, "-m", "pytest", str(case), "-q", "-s"],
        cwd=root / "MiniSat",
        env=environment,
        check=False,
    )
    if result.returncode:
        raise SystemExit(result.returncode)
    print(f"Captured telemetry: {output}")


if __name__ == "__main__":
    main()
