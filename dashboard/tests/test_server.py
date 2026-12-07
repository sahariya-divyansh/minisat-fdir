"""Behavior checks for the local GDS adapter."""

from __future__ import annotations

import unittest
from unittest.mock import patch

from dashboard.server import GdsClient, normalize_value, style_console_html


class DashboardTests(unittest.TestCase):
    def test_nominal_telemetry_and_events_use_dictionary_names(self) -> None:
        client = GdsClient()
        responses = {
            "/session": {"session": "dashboard-test"},
            "/dictionary/channels": {
                "dictionary": {
                    "1": {"full_name": "MiniSat.modeManager.CurrentMode"},
                    "2": {"full_name": "MiniSat.powerManager.BatterySoC"},
                }
            },
            "/dictionary/events": {"dictionary": {"3": {"name": "ModeChanged"}}},
            "/channels": {
                "history": [
                    {"id": 1, "val": {"value": "MiniSatFdir.Mode.NOMINAL"}},
                    {"id": 2, "val": 74.5},
                ]
            },
            "/events": {"history": [{"id": 3, "display_text": "Mode changed to NOMINAL"}]},
        }
        with patch.object(client, "_get", side_effect=lambda path, **query: responses[path]):
            state = client.snapshot()
        self.assertTrue(state["live"])
        self.assertEqual(state["values"]["mode"], "NOMINAL")
        self.assertEqual(state["values"]["soc"], 74.5)
        self.assertEqual(state["events"][0]["name"], "Mode changed")
        self.assertEqual(len(state["socHistory"]), 1)

    def test_offline_does_not_display_cached_values_as_live(self) -> None:
        client = GdsClient()
        client.values["soc"] = 75.0
        client.last_sample = 1.0
        with patch("dashboard.server.time.monotonic", return_value=100.0):
            with patch.object(client, "_get", side_effect=OSError("GDS offline")):
                state = client.snapshot()
        self.assertFalse(state["live"])
        self.assertEqual(state["values"], {})
        self.assertEqual(state["events"], [])

    def test_unwrap_enum_without_changing_numbers(self) -> None:
        self.assertEqual(normalize_value({"value": "Mode.SAFE"}), "SAFE")
        self.assertEqual(normalize_value(25.0), 25.0)

    def test_console_skin_removes_theme_script_without_touching_gds(self) -> None:
        source = b'<head><script src="js/darkmode.js"></script></head><body></body>'
        styled = style_console_html(source)
        self.assertIn(b'/console-theme.css', styled)
        self.assertNotIn(b'darkmode.js', styled)
        self.assertIn(b'darkmode.js', source)


if __name__ == "__main__":
    unittest.main()
