"""Run the local dashboard and GDS, then stop their process groups together."""

from __future__ import annotations

import os
import signal
import subprocess
import sys
from pathlib import Path


def stop(process: subprocess.Popen[bytes]) -> None:
    if process.poll() is not None:
        return
    os.killpg(process.pid, signal.SIGINT)
    try:
        process.wait(timeout=12)
    except subprocess.TimeoutExpired:
        os.killpg(process.pid, signal.SIGKILL)
        process.wait(timeout=5)


def main() -> int:
    root = Path(__file__).resolve().parents[1]
    dashboard = subprocess.Popen(
        [sys.executable, str(root / "dashboard" / "server.py")],
        cwd=root,
        start_new_session=True,
    )
    try:
        gds = subprocess.Popen(
            ["fprime-gds"], cwd=root / "MiniSat", start_new_session=True
        )
        try:
            return gds.wait()
        except KeyboardInterrupt:
            return 0
        finally:
            stop(gds)
    finally:
        stop(dashboard)


if __name__ == "__main__":
    raise SystemExit(main())
