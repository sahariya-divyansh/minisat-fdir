"""HTTP contract for the Vercel analytics service."""

from __future__ import annotations

import json
from typing import Any

from analytics.main import app


def request(path: str, query: str = "", method: str = "GET") -> tuple[str, dict[str, Any]]:
    response: dict[str, Any] = {}

    def start_response(status: str, headers: list[tuple[str, str]]) -> None:
        response["status"] = status

    body = b"".join(
        app({"REQUEST_METHOD": method, "PATH_INFO": path, "QUERY_STRING": query}, start_response)
    )
    return response["status"], json.loads(body)


def test_scenario_list_is_labeled_synthetic() -> None:
    status, body = request("/api/analytics/scenarios")
    assert status == "200 OK"
    assert "combined_fault" in body["scenarios"]
    assert "synthetic" in body["source"]


def test_evaluation_and_error_paths() -> None:
    status, body = request("/api/analytics/evaluate", "scenario=nominal_orbit")
    assert status == "200 OK"
    assert "IsolationForest" in body["results_markdown"]
    assert request("/api/analytics/evaluate", "scenario=missing")[0] == "400 Bad Request"
    assert request("/api/analytics/unknown")[0] == "404 Not Found"
    assert request("/api/analytics/scenarios", method="POST")[0] == "405 Method Not Allowed"


def test_service_scenarios_match_repository() -> None:
    from pathlib import Path

    root = Path(__file__).resolve().parents[2]
    for original in (root / "scenarios").glob("*.json"):
        data = root / "analytics" / "src" / "minisat_analytics" / "data" / "scenarios"
        deployed = data / original.name
        assert original.read_bytes() == deployed.read_bytes()
