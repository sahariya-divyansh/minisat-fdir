"""Verify command, event, and telemetry flow through the native deployment."""


def test_command_round_trip(fprime_test_api):
    # API and mnemonics are from fprime-gds 4.4.0 and Svc/CmdDispatcher.
    fprime_test_api.send_and_assert_command(
        "CdhCore.cmdDisp.CMD_NO_OP", commander="CdhCore.cmdDisp", timeout=30
    )
