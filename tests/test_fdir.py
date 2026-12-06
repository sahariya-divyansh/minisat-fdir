"""Exercise the flight FDIR loop through the installed F Prime GDS test API."""

import time


COMMANDER = "CdhCore.cmdDisp"


def command(api, name, *args):
    api.send_and_assert_command("MiniSat." + name, list(args), commander=COMMANDER, timeout=30)


def mode_after(api, expected, start, timeout):
    sample = api.assert_telemetry(
        "modeManager.CurrentMode", value=expected, start=start, timeout=timeout
    )
    assert sample.get_val() == expected


def test_fault_injection_and_recovery(fprime_test_api):
    api = fprime_test_api
    mode_after(api, "NOMINAL", 0, 30)

    # Solar loss is detectable without immediately changing mode at high SoC.
    start = api.event_history.size()
    command(api, "faultInjector.INJECT_FAULT", 1, 0.9, 5)
    api.assert_event("faultInjector.FaultInjected", start=start, timeout=10)
    api.assert_telemetry("faultInjector.InjectedFaultMask", value=2, timeout=10)
    command(api, "faultInjector.CLEAR_FAULT")

    start = api.telemetry_history.size()
    events = api.event_history.size()
    command(api, "faultInjector.INJECT_FAULT", 3, 10.0, 0)
    mode_after(api, "SAFE", start, 15)
    api.assert_event("modeManager.FaultDetected", start=events, timeout=5)
    api.assert_event("modeManager.ModeChanged", start=events, timeout=5)
    command(api, "faultInjector.CLEAR_FAULT")
    start = api.telemetry_history.size()
    mode_after(api, "NOMINAL", start, 20)

    start = api.telemetry_history.size()
    events = api.event_history.size()
    command(api, "faultInjector.INJECT_FAULT", 2, 1000.0, 0)
    mode_after(api, "SAFE", start, 15)
    api.assert_event("modeManager.FaultDetected", start=events, timeout=5)
    api.assert_event("modeManager.ModeChanged", start=events, timeout=5)
    command(api, "faultInjector.CLEAR_FAULT")
    start = api.telemetry_history.size()
    mode_after(api, "NOMINAL", start, 45)

    start = api.telemetry_history.size()
    events = api.event_history.size()
    command(api, "faultInjector.INJECT_FAULT", 0, 200.0, 0)
    mode_after(api, "LOW_POWER", start, 90)
    api.assert_event("modeManager.FaultDetected", start=events, timeout=5)
    api.assert_event("modeManager.ModeChanged", start=events, timeout=5)
    start = api.telemetry_history.size()
    events = api.event_history.size()
    mode_after(api, "SAFE", start, 30)
    api.assert_event("modeManager.FaultDetected", start=events, timeout=5)
    api.assert_event("modeManager.ModeChanged", start=events, timeout=5)
    command(api, "faultInjector.CLEAR_FAULT")
    command(api, "faultInjector.SET_BATTERY_SOC", 30.0)
    time.sleep(3)
    api.assert_telemetry("modeManager.CurrentMode", value="SAFE", start="NOW", timeout=3)
    command(api, "faultInjector.SET_BATTERY_SOC", 40.0)
    start = api.telemetry_history.size()
    mode_after(api, "NOMINAL", start, 15)
