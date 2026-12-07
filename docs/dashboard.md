# Local mission dashboard

The screenshots showing Commanding, Events, Channels, and Advanced are from
F Prime's stock Ground Data System (GDS). MiniSat uses that console for
engineering commands and detailed telemetry. The separate mission dashboard
is a simpler local view for demonstrations. Run `make build`, then `make run`
and open <http://localhost:8000>. The matching local engineering console is
at <http://localhost:8000/console>; the unmodified GDS remains at
<http://localhost:5000>.

The dashboard reads the installed F Prime GDS v4.4 HTTP `/session`,
`/dictionary/channels`, `/dictionary/events`, `/channels`, and `/events`
endpoints. These routes and their session format were checked against the
installed `fprime_gds/flask` package. It maps dictionary IDs to the actual
MiniSat channel and event names. It binds only to `127.0.0.1`; the mission view
makes no commands, while `/console` forwards GDS command requests. Neither
route edits the framework. The UI shows no sample values when
telemetry is absent or older than five seconds. Its battery graph contains at
most 120 readings received by this dashboard process; reloading the page
does not reset the process history.
Activity times in the dashboard are local receipt times, not spacecraft event
timestamps.

The fixed light theme takes visual cues from the supplied Wispr Flow reference:
cream background, deep-green banner, lavender actions, and editorial serif
headings. It uses no Wispr assets or logos. The dashboard has no globe
illustration or theme switch. The local `/console` route proxies the installed
GDS and injects a small palette stylesheet while omitting its dark-mode script.
The GDS at port 5000 remains unmodified, including its original theme control.

This is a local demo view, not an operations console. It has no fault-injection
buttons: use the GDS or [documented CLI commands](demo.md) for the test-only
fault facility. The dashboard does not model communication delay, validate
telemetry quality, or authenticate remote users. A future public deployment
would require a separately hosted, secured telemetry relay; the local GDS and
native F Prime deployment are long-running processes.

## Vercel services preview

The root `vercel.json` defines two services. `app` builds the static preview in
`dashboard/dist` with a shell-only command. `analytics` runs a read-only Python
WSGI API at `/api/analytics/scenarios` and
`/api/analytics/evaluate?scenario=combined_fault`. The API returns a Markdown
results table in JSON, labeled as deterministic synthetic data. It includes
copies of the six scenario definitions because Vercel builds the `analytics`
directory independently; a test checks they match the canonical `scenarios/` files.

In the Vercel import form, use the repository root (`./`) and select **Services**
for **Application Preset**. Vercel's Services guide says the project framework
must be set to Services as well as having a `services` key in `vercel.json`.
Do not select Python for the whole project; Python is only the `analytics`
service runtime. Leave project-level build settings at their defaults.

Both services have public paths: `/api/analytics/*` routes to `analytics`, and
all other paths route to `app`. There are no service bindings: neither service
calls the other from server-side code. Browser requests must use the public API
path, since bindings are injected into server-side functions only. Vercel's
current Services docs recommend `vercel dev --local` from the repository root
to exercise both services. The installed CLI (50.22.1) does not recognize
`--local`, so this end-to-end check requires an updated CLI.

`make site-build` copies only the HTML, CSS, JavaScript, favicon, and curated
`combined_fault.png` figure. The generated HTML marks itself as a hosted
preview, so it never fetches local GDS telemetry or shows invented live values.
The hosted page labels the plot as simulated data, omits live status cards, and
links to the source instead of a nonfunctional console. Live telemetry and the
engineering console require `make run` locally; no remote command interface is
deployed. The Vercel analytics service installs only its pinned evaluation
dependencies; plotting stays in the local CLI package.
