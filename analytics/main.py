"""Read-only HTTP access to reproducible, synthetic analytics reports."""

from __future__ import annotations

import json
from collections.abc import Callable, Iterable
from typing import Any
from urllib.parse import parse_qs

from minisat_analytics.evaluation import evaluate, markdown
from minisat_analytics.scenarios import list_scenarios, load_scenario

StartResponse = Callable[[str, list[tuple[str, str]]], Any]


def _json_response(
    start_response: StartResponse, status: str, payload: dict[str, object]
) -> Iterable[bytes]:
    body = json.dumps(payload, separators=(",", ":")).encode("utf-8")
    start_response(
        status,
        [
            ("Content-Type", "application/json; charset=utf-8"),
            ("Content-Length", str(len(body))),
            ("Cache-Control", "public, max-age=3600" if status.startswith("200") else "no-store"),
        ],
    )
    return [body]


def app(environ: dict[str, Any], start_response: StartResponse) -> Iterable[bytes]:
    """Serve only deterministic scenario metadata and evaluation results."""
    if environ.get("REQUEST_METHOD") != "GET":
        return _json_response(start_response, "405 Method Not Allowed", {"error": "GET required"})

    path = environ.get("PATH_INFO", "")
    if path == "/api/analytics/scenarios":
        return _json_response(
            start_response,
            "200 OK",
            {"source": "deterministic synthetic data", "scenarios": list_scenarios()},
        )
    if path == "/api/analytics/evaluate":
        names = parse_qs(environ.get("QUERY_STRING", "")).get("scenario", [])
        if len(names) != 1 or names[0] not in list_scenarios():
            return _json_response(start_response, "400 Bad Request", {"error": "unknown scenario"})
        results, _, _ = evaluate(load_scenario(names[0]))
        return _json_response(
            start_response,
            "200 OK",
            {
                "source": "deterministic synthetic data",
                "scenario": names[0],
                "results_markdown": markdown(results),
            },
        )
    return _json_response(start_response, "404 Not Found", {"error": "not found"})
