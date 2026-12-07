# Ground analytics

The `minisat-analytics` package is an independent ground-side demonstration. Its
reported results come from seeded synthetic telemetry, **not flight data or a
measured operational ground system**. No C++ build is needed for the CLI or CI
analytics job.

## Input and scenarios

The pinned F Prime v4.4 [GDS integration test API](https://fprime.jpl.nasa.gov/v4.4.0/docs/user-manual/gds/gds-test-api-guide/)
documents command sending and telemetry histories. The installed v4.4.0
`IntegrationTestAPI.get_telemetry_test_history().retrieve()` supplies `ChData`
objects; their template name, value, and FSW timestamp are used by
`scripts/live_capture_case.py`. The runner writes JSON lines with `timestamp`,
`channel`, and `value`, which `load_jsonl` normalizes to a pandas DataFrame.
Full GDS channel names are preserved; feature extraction maps their final name
segment to the modeled channels. There is no assumed CSV schema.

Run `make run` in one Linux/WSL terminal, then
`python scripts/run_scenario.py --scenario gyro_tumble` in another with the
project virtualenv active. The live runner uses the documented GDS pytest
fixture, sends the scenario's injection commands, and records telemetry. It is
best effort: it requires a running GDS and flight deployment, wall-clock
scheduling can jitter, and this path is not exercised in CI. Captures are saved
under ignored `analytics/reports/`. Evaluate one with
`minisat-analytics evaluate --scenario gyro_tumble --input analytics/reports/gyro_tumble-live.jsonl`.
The synthetic generator is the tested CI
path and uses seed 42, 1 Hz wall-time samples, 60 simulated seconds per sample,
and documented subsystem defaults. The six JSON scenarios under `scenarios/`
contain fault type, magnitude, start, duration, expected final mode, and an
expected detection window. A duration is in wall seconds.

## Detectors and metrics

- `RollingZScoreDetector` compares each point with a 12-sample prior rolling
  mean and standard deviation. Its threshold is 3.5 standard deviations.
- `RateOfChangeDetector` compares slopes with limits of 2% SoC/s, 5 °C/s,
  3 deg/s² angular-rate change, and 0.25/s solar-efficiency change.
- `IsolationForestDetector` fits only the nominal trace, then scores SoC,
  voltage, battery temperature, angular-rate magnitude, and derived solar
  efficiency. It uses a fixed random seed and 2% nominal contamination.

Solar efficiency divides measured solar power by the expected sinusoidal
illumination from orbit phase and 20 W panel capacity. Near eclipse, it is set
to 1 to avoid division by near-zero power. This feature uses simulation
knowledge and should be recalibrated for any real panel.

Each fault window is a true event. Recall is the fraction of windows with an
alarm before the expected detection deadline. Precision is those detected
windows divided by detected windows plus contiguous false alarm episodes
outside fault windows. Delay is the first qualifying alarm minus fault start.
The nominal alarm rate is the fraction of nominal samples flagged. The onboard
delay uses the first transition to LOW_POWER or SAFE after a fault starts;
ground minus onboard is reported only for windows with both reactions. Positive
values mean the ground detector is slower. A fault with no onboard mode
transition shows `n/a` rather than implying a zero reaction time. For synthetic
traces, the mode timeline is a simplified replica of ModeManager's rules; for
live JSONL input, it comes from captured `CurrentMode` telemetry.

## Reproduction

```sh
make analytics-setup
make analytics-lint analytics-test
minisat-analytics list-scenarios
minisat-analytics evaluate --scenario combined_fault
minisat-analytics plot --scenario battery_drain
```

The CLI writes PNG plots to ignored `analytics/reports/`. One curated example
is checked in at [combined fault plot](img/combined_fault.png).
Regenerate the [SoC plot](img/combined_fault.png),
[per-fault delay plot](img/detection_delays.png), and
[evaluation table](img/combined_fault_results.md) with `make figures`. The
script uses the seeded combined scenario and all three detector alarm series.
Both plots are labelled as simulated data. The
[social preview](img/social-preview.png) is a scripted architecture motif,
not a GDS capture. [Screenshot instructions](img/README.md) list the real GDS
screenshots a maintainer can capture manually.
The delay plot counts the first alarm inside each expected detection window,
using the same rule as the evaluation table. Combined-scenario fault windows
overlap, so these plotted delays do not establish causal attribution to an
individual fault.

## Synthetic results

`minisat-analytics evaluate --scenario combined_fault` on the seeded 160-second
trace produces the following event-window metrics (four injected faults). Times
are wall seconds. In this synthetic path there is **no modeled GDS transport or
operator delay**, so zero-second ground alarms mean the detector flags the same
sample as injection, not that a real ground station reacts instantly.

| Detector | Precision | Recall | Ground delay (s) | Onboard delay (s) | Ground - onboard (s) | Nominal alarm rate |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| RollingZScore | 0.80 | 1.00 | 0.00 | 10.00 | -10.00 | 0.01 |
| RateOfChange | 0.80 | 1.00 | 0.00 | 10.00 | -10.00 | 0.00 |
| IsolationForest | 0.60 | 0.75 | 1.67 | 10.00 | -7.50 | 0.03 |

The onboard mean includes only fault windows that caused a **new** LOW_POWER or
SAFE transition; later faults while already SAFE have no separate reaction.
The ground-minus-onboard figure uses paired windows only. On individual traces,
RateOfChange detects battery drain at injection versus onboard LOW_POWER 15 s
later, and thermal spike and gyro tumble at injection versus onboard SAFE 2 s
later. Solar degradation is detected at injection but causes no onboard mode
change. Isolation Forest misses solar degradation, thermal spike, and gyro
tumble as single faults despite onboard SAFE for the latter two. Its miss is a
ground-side failure, and its 3% nominal alarm rate is noisier than the rate
detector's zero nominal alarms in this trace.

## Limitations

Nominal-only Isolation Forest training can flag prolonged post-fault recovery
as extra alarms; precision therefore depends on the event-window convention.
The nominal alarm rate is measured on the same nominal trace used to fit
Isolation Forest, so it is optimistic for unseen operating conditions.
The synthetic model shares assumptions with the onboard simulator and is not
an independent physical validation. The live capture runner has not established
GDS transport latency or synchronized its clock to the flight scheduler. The
results below should be used to compare detector behavior in this model only.
