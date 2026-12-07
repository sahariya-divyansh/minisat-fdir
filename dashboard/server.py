"""Small local, read-only view of the installed F Prime GDS HTTP history API."""

from __future__ import annotations

import argparse
import json
import threading
import time
from collections import deque
from datetime import datetime, timezone
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
from pathlib import Path
from typing import Any
from urllib.error import HTTPError, URLError
from urllib.parse import urlencode, urlparse
from urllib.request import urlopen

ROOT = Path(__file__).resolve().parent
CHANNELS = {
    "mode": "MiniSat.modeManager.CurrentMode",
    "soc": "MiniSat.powerManager.BatterySoC",
    "voltage": "MiniSat.powerManager.BatteryVoltage",
    "solar": "MiniSat.powerManager.SolarPower",
    "load": "MiniSat.powerManager.TotalLoad",
    "payload": "MiniSat.powerManager.PayloadEnabled",
    "radio": "MiniSat.powerManager.RadioEnabled",
    "batteryTemp": "MiniSat.thermalManager.BatteryTemp",
    "panelTemp": "MiniSat.thermalManager.PanelTemp",
    "angularRate": "MiniSat.attitudeSensor.AngularRateMagnitude",
    "eclipse": "MiniSat.simEnvironment.InEclipse",
    "orbitPhase": "MiniSat.simEnvironment.OrbitPhase",
    "missionTime": "MiniSat.simEnvironment.MissionElapsedTime",
    "faultMask": "MiniSat.modeManager.ActiveFaultMask",
}
EVENTS = {
    "ModeChanged": "Mode changed",
    "FaultDetected": "Fault detected",
    "FaultCleared": "Fault cleared",
    "FaultInjected": "Test fault injected",
    "FaultExpired": "Test fault expired",
    "EclipseEntry": "Entered eclipse",
    "EclipseExit": "Entered sunlight",
}


def normalize_value(value: Any) -> Any:
    """Unwrap F Prime enum JSON without inventing a value for missing data."""
    if isinstance(value, dict) and "value" in value:
        value = value["value"]
    if isinstance(value, str):
        return value.rsplit(".", 1)[-1] if "." in value else value
    return value


def channel_name(entry: dict[str, Any]) -> str:
    return str(entry.get("full_name") or entry.get("name") or "")


class GdsClient:
    """Poll one independent GDS session and retain a short display history."""

    def __init__(self, base_url: str = "http://127.0.0.1:5000") -> None:
        self.base_url = base_url.rstrip("/")
        self.session: str | None = None
        self.channel_names: dict[str, str] = {}
        self.event_names: dict[str, str] = {}
        self.values: dict[str, Any] = {}
        self.events: deque[dict[str, str]] = deque(maxlen=12)
        self.soc_history: deque[dict[str, Any]] = deque(maxlen=120)
        self.last_sample: float | None = None
        self.last_sample_at: str | None = None
        self.last_poll = 0.0
        self.lock = threading.Lock()

    def _get(self, path: str, **query: str) -> dict[str, Any]:
        url = self.base_url + path
        if query:
            url += "?" + urlencode(query)
        with urlopen(url, timeout=2.5) as response:
            data: dict[str, Any] = json.load(response)
        return data

    def _connect(self) -> None:
        self.session = str(self._get("/session")["session"])
        channels = self._get("/dictionary/channels")["dictionary"]
        events = self._get("/dictionary/events")["dictionary"]
        self.channel_names = {str(key): channel_name(entry) for key, entry in channels.items()}
        self.event_names = {
            str(key): str(entry.get("name", "")) for key, entry in events.items()
        }
        self.values.clear()
        self.events.clear()
        self.soc_history.clear()
        self.last_sample = None
        self.last_sample_at = None

    def _ingest_channels(self, readings: list[dict[str, Any]]) -> None:
        reverse = {name: key for key, name in CHANNELS.items()}
        for reading in readings:
            name = self.channel_names.get(str(reading.get("id")), "")
            key = reverse.get(name)
            if key is None:
                continue
            value = normalize_value(reading.get("val"))
            self.values[key] = value
            self.last_sample = time.monotonic()
            self.last_sample_at = datetime.now(timezone.utc).isoformat()
            if key == "soc" and isinstance(value, (int, float)):
                self.soc_history.append({"at": datetime.now(timezone.utc).isoformat(), "value": value})

    def _ingest_events(self, readings: list[dict[str, Any]]) -> None:
        for reading in readings:
            name = self.event_names.get(str(reading.get("id")), "")
            short_name = name.rsplit(".", 1)[-1]
            if short_name not in EVENTS:
                continue
            self.events.appendleft(
                {
                    "name": EVENTS[short_name],
                    "detail": str(reading.get("display_text", "")),
                    "at": datetime.now(timezone.utc).isoformat(),
                }
            )

    def snapshot(self) -> dict[str, Any]:
        with self.lock:
            if time.monotonic() - self.last_poll >= 0.8:
                self.last_poll = time.monotonic()
                try:
                    if self.session is None:
                        self._connect()
                    assert self.session is not None
                    channels = self._get("/channels", session=self.session, limit="2000")
                    events = self._get("/events", session=self.session, limit="2000")
                    self._ingest_channels(channels.get("history", []))
                    self._ingest_events(events.get("history", []))
                except (OSError, HTTPError, URLError, KeyError, ValueError, TypeError):
                    self.session = None
                    self.last_sample = None
            live = self.last_sample is not None and time.monotonic() - self.last_sample < 5
            return {
                "live": live,
                "values": self.values if live else {},
                "events": list(self.events) if live else [],
                "socHistory": list(self.soc_history) if live else [],
                "lastSampleAt": self.last_sample_at if live else None,
            }


class Handler(BaseHTTPRequestHandler):
    client: GdsClient

    def do_GET(self) -> None:
        path = urlparse(self.path).path
        if path == "/api/state":
            data = json.dumps(self.client.snapshot()).encode("utf-8")
            content_type = "application/json; charset=utf-8"
        elif path in ("/", "/index.html", "/app.js", "/style.css"):
            filename = "index.html" if path == "/" else path.lstrip("/")
            data = (ROOT / filename).read_bytes()
            content_type = {
                "index.html": "text/html; charset=utf-8",
                "app.js": "text/javascript; charset=utf-8",
                "style.css": "text/css; charset=utf-8",
            }[filename]
        else:
            self.send_error(404)
            return
        self.send_response(200)
        self.send_header("Content-Type", content_type)
        self.send_header("Cache-Control", "no-store")
        self.send_header("Content-Length", str(len(data)))
        self.end_headers()
        self.wfile.write(data)


def main() -> None:
    parser = argparse.ArgumentParser(description="Local MiniSat mission dashboard")
    parser.add_argument("--port", type=int, default=8000)
    parser.add_argument("--gds-url", default="http://127.0.0.1:5000")
    args = parser.parse_args()
    Handler.client = GdsClient(args.gds_url)
    with ThreadingHTTPServer(("127.0.0.1", args.port), Handler) as server:
        print(f"MiniSat dashboard: http://127.0.0.1:{args.port}", flush=True)
        server.serve_forever()


if __name__ == "__main__":
    main()
