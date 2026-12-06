"""Run the real GDS and deployment for baseline integration tests."""

import os
from pathlib import Path
import signal
import subprocess
import time
from urllib.error import URLError
from urllib.request import urlopen

import pytest
import shutil


@pytest.fixture(scope="session", autouse=True)
def running_gds():
    """Start the same GDS command as make run and always shut it down."""
    deployment = Path(__file__).resolve().parents[1] / "MiniSat"
    log_dir = deployment / "logs"
    log_dir.mkdir(exist_ok=True)
    with (log_dir / "baseline-test.log").open("w") as output:
        gds = shutil.which("fprime-gds")
        if not gds:
            pytest.fail("fprime-gds is not on PATH; run make setup")
        process = subprocess.Popen(
            [gds],
            cwd=deployment,
            stdout=output,
            stderr=subprocess.STDOUT,
            start_new_session=True,
        )
        try:
            deadline = time.monotonic() + 90
            while time.monotonic() < deadline:
                if process.poll() is not None:
                    pytest.fail("GDS exited; see MiniSat/logs/baseline-test.log")
                try:
                    with urlopen("http://127.0.0.1:5000", timeout=1) as response:
                        if response.status == 200:
                            break
                except (URLError, TimeoutError):
                    pass
                time.sleep(0.5)
            else:
                pytest.fail("GDS HTTP startup timed out; see MiniSat/logs/baseline-test.log")
            yield process
            assert process.poll() is None, "GDS exited during integration testing"
        finally:
            if process.poll() is None:
                os.killpg(process.pid, signal.SIGINT)
                try:
                    process.wait(timeout=20)
                except subprocess.TimeoutExpired:
                    os.killpg(process.pid, signal.SIGKILL)
                    process.wait(timeout=5)
