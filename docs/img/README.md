# GDS screenshots to capture manually

These files are intentionally absent. Capture them from your own `make run`
session in the F Prime GDS at <http://localhost:5000>. Use the
[battery-drain demo](../demo.md); show the GDS time and channel/event names in
each crop. Do not use synthetic plot images as substitutes.

1. `gds-nominal.png` — telemetry panel with
   `MiniSat.modeManager.CurrentMode = NOMINAL`,
   `MiniSat.powerManager.BatterySoC`, and
   `MiniSat.powerManager.BatteryVoltage` visible before injection.
2. `gds-battery-drain-safe.png` — events panel after
   `INJECT_FAULT(0, 200, 0)`, showing
   `MiniSat.modeManager.ModeChanged` to `SAFE` and the matching
   `FaultDetected` event. Include `CurrentMode = SAFE` if the UI layout
   permits.
3. `gds-recovery-nominal.png` — telemetry panel after `CLEAR_FAULT` and
   the test-only 40% SoC setter, showing `CurrentMode = NOMINAL` and
   `BatterySoC` above the 35% recovery threshold.

Keep the PNGs reasonably cropped and readable. The README contains an HTML
comment with ready-to-paste Markdown for these names; uncomment it only after
all three files exist.

The generated `social-preview.png` is separate from these screenshots. Upload
it manually in the repository's **GitHub Settings → Social preview**; the
repository cannot set that image through a Markdown file.
