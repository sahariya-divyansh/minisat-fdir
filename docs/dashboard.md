# Local mission dashboard

The screenshots showing Commanding, Events, Channels, and Advanced are from
F Prime's stock Ground Data System (GDS). MiniSat uses that console for
engineering commands and detailed telemetry. The separate mission dashboard
is a simpler local view for demonstrations. Run `make build`, then `make run`
and open <http://localhost:8000>. The GDS stays at <http://localhost:5000>.

The dashboard reads the installed F Prime GDS v4.4 HTTP `/session`,
`/dictionary/channels`, `/dictionary/events`, `/channels`, and `/events`
endpoints. These routes and their session format were checked against the
installed `fprime_gds/flask` package. It maps dictionary IDs to the actual
MiniSat channel and event names. It binds only to `127.0.0.1`, makes no
commands, and does not edit the framework. The UI shows no sample values when
telemetry is absent or older than five seconds. Its battery graph contains at
most 120 readings received by this dashboard process; reloading the page
does not reset the process history.
Activity times in the dashboard are local receipt times, not spacecraft event
timestamps.

The fixed light theme takes visual cues from Wispr Flow's spacious editorial
layout, warm paper background, and purple accents. It uses no Wispr assets or
logos. There is no theme switch. The F Prime GDS still has its own theme
control because it is upstream software.

This is a local demo view, not an operations console. It has no fault-injection
buttons: use the GDS or [documented CLI commands](demo.md) for the test-only
fault facility. The dashboard does not model communication delay, validate
telemetry quality, or authenticate remote users. A future public deployment
would require a separately hosted, secured telemetry relay; the local GDS and
native F Prime deployment are long-running processes.
