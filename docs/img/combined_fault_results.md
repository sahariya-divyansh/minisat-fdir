# Combined-fault evaluation (simulated data)

Seeded 160-second trace, four injected fault windows. Times are wall seconds.

| Detector | Precision | Recall | Ground delay (s) | Onboard delay (s) | Ground - onboard (s) | Nominal alarm rate |
| --- | --- | --- | --- | --- | --- | --- |
| RollingZScore | 0.80 | 1.00 | 0.00 | 10.00 | -10.00 | 0.01 |
| RateOfChange | 0.80 | 1.00 | 0.00 | 10.00 | -10.00 | 0.00 |
| IsolationForest | 0.60 | 0.75 | 1.67 | 10.00 | -7.50 | 0.03 |
