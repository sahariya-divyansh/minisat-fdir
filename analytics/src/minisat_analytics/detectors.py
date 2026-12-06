"""Three detectors sharing fit, score, and detect semantics."""

from __future__ import annotations

from typing import Protocol

import pandas as pd
from sklearn.ensemble import IsolationForest
from sklearn.preprocessing import StandardScaler


class Detector(Protocol):
    def fit(self, nominal: pd.DataFrame) -> Detector: ...
    def score(self, samples: pd.DataFrame) -> pd.Series: ...
    def detect(self, samples: pd.DataFrame) -> pd.Series: ...


class RollingZScoreDetector:
    def __init__(self, window: int = 12, threshold: float = 3.5) -> None:
        if window < 3 or threshold <= 0:
            raise ValueError("window must be >= 3 and threshold must be positive")
        self.window = window
        self.threshold = threshold
        self.channels = ("BatterySoC", "BatteryTemp", "AngularRateMagnitude", "SolarEfficiency")

    def fit(self, nominal: pd.DataFrame) -> RollingZScoreDetector:
        if not set(self.channels) <= set(nominal.columns):
            raise ValueError("nominal telemetry lacks required channels")
        return self

    def score(self, samples: pd.DataFrame) -> pd.Series:
        scores: list[pd.Series] = []
        for channel in self.channels:
            series = samples[channel].astype(float)
            baseline = series.shift(1).rolling(self.window, min_periods=3)
            mean = baseline.mean()
            deviation = baseline.std().clip(lower=0.05)
            scores.append(((series - mean).abs() / deviation).fillna(0.0))
        return pd.concat(scores, axis=1).max(axis=1)

    def detect(self, samples: pd.DataFrame) -> pd.Series:
        return self.score(samples) > self.threshold


class RateOfChangeDetector:
    def __init__(self, limits: dict[str, float] | None = None) -> None:
        self.limits = limits or {
            "BatterySoC": 2.0,
            "BatteryTemp": 5.0,
            "AngularRateMagnitude": 3.0,
            "SolarEfficiency": 0.25,
        }
        if any(limit <= 0 for limit in self.limits.values()):
            raise ValueError("rate limits must be positive")

    def fit(self, nominal: pd.DataFrame) -> RateOfChangeDetector:
        if not set(self.limits) <= set(nominal.columns):
            raise ValueError("nominal telemetry lacks required channels")
        return self

    def score(self, samples: pd.DataFrame) -> pd.Series:
        rates = [
            (samples[channel].diff().abs() / samples.index.to_series().diff() / limit).fillna(0.0)
            for channel, limit in self.limits.items()
        ]
        return pd.concat(rates, axis=1).max(axis=1)

    def detect(self, samples: pd.DataFrame) -> pd.Series:
        return self.score(samples) > 1.0


class IsolationForestDetector:
    def __init__(self, contamination: float = 0.02, seed: int = 42) -> None:
        if not 0 < contamination <= 0.5:
            raise ValueError("contamination must be in (0, 0.5]")
        self.channels = (
            "BatterySoC",
            "BatteryVoltage",
            "BatteryTemp",
            "AngularRateMagnitude",
            "SolarEfficiency",
        )
        self.contamination = contamination
        self.model = IsolationForest(
            contamination=contamination, random_state=seed, n_estimators=100
        )
        self.scaler = StandardScaler()
        self.fitted = False

    def fit(self, nominal: pd.DataFrame) -> IsolationForestDetector:
        matrix = nominal.loc[:, self.channels].to_numpy(dtype=float)
        self.model.fit(self.scaler.fit_transform(matrix))
        self.fitted = True
        return self

    def score(self, samples: pd.DataFrame) -> pd.Series:
        if not self.fitted:
            raise ValueError("fit nominal data before scoring")
        matrix = self.scaler.transform(samples.loc[:, self.channels].to_numpy(dtype=float))
        return pd.Series(-self.model.decision_function(matrix), index=samples.index)

    def detect(self, samples: pd.DataFrame) -> pd.Series:
        return self.score(samples) > 0.0
