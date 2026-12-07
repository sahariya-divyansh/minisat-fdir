"""Deterministic, publication-style figures for seeded scenario telemetry."""

from __future__ import annotations

from collections.abc import Mapping
from pathlib import Path

import matplotlib

matplotlib.use("Agg")
import matplotlib.pyplot as plt
import numpy as np
import pandas as pd
from matplotlib.patches import FancyArrowPatch, FancyBboxPatch

from .ingest import features
from .synthetic import ScenarioData

DETECTOR_COLORS = {
    "RollingZScore": "#0072B2",
    "RateOfChange": "#D55E00",
    "IsolationForest": "#009E73",
}
DETECTOR_MARKERS = {"RollingZScore": "o", "RateOfChange": "x", "IsolationForest": "^"}
FAULT_SHADE = "#E69F00"
MODE_COLOR = "#6A3D9A"


def _save(fig: plt.Figure, path: Path, dpi: int = 180) -> Path:
    path.parent.mkdir(parents=True, exist_ok=True)
    fig.savefig(path, dpi=dpi, facecolor="white", metadata={"Software": "MiniSatFdir"})
    plt.close(fig)
    return path


def plot_soc(
    data: ScenarioData, detections: Mapping[str, pd.Series] | pd.Series, path: Path
) -> Path:
    """Plot SoC, injected windows, modeled mode transitions, and detector alarms."""
    wide = features(data.telemetry)
    flags = {"RateOfChange": detections} if isinstance(detections, pd.Series) else detections
    fig, axis = plt.subplots(figsize=(10.8, 4.8))
    axis.plot(wide.index, wide["BatterySoC"], color="#0072B2", linewidth=2, label="Battery SoC")
    for index, fault in enumerate(data.faults):
        axis.axvspan(
            fault.start_time,
            fault.start_time + fault.duration,
            color=FAULT_SHADE,
            alpha=0.18,
            label="Injected fault window" if index == 0 else None,
        )
    changed = data.modes["mode"].ne(data.modes["mode"].shift()) & (data.modes.index > 0)
    for index, row in enumerate(data.modes.loc[changed].itertuples(index=False)):
        axis.axvline(
            row.timestamp,
            color=MODE_COLOR,
            linestyle="--",
            linewidth=1.2,
            label="Mode transition" if index == 0 else None,
        )
        axis.text(
            row.timestamp + 0.6,
            97,
            str(row.mode),
            color=MODE_COLOR,
            rotation=90,
            va="top",
            fontsize=8,
        )
    for name, detected in flags.items():
        alarm_times = detected.index[detected]
        axis.scatter(
            alarm_times,
            wide.loc[alarm_times, "BatterySoC"],
            marker=DETECTOR_MARKERS[name],
            color=DETECTOR_COLORS[name],
            s=24,
            linewidths=1.2,
            label=f"{name} alarm",
            zorder=5,
        )
    axis.set(
        title="Combined-fault battery state of charge — simulated data",
        xlabel="Wall time (s)",
        ylabel="Battery state of charge (%)",
        ylim=(0, 100),
        xlim=(0, float(wide.index.max())),
    )
    axis.grid(alpha=0.2)
    axis.legend(loc="upper right", fontsize=8, ncol=3, framealpha=0.95)
    fig.tight_layout()
    return _save(fig, path)


def plot_detection_delays(
    data: ScenarioData, detections: Mapping[str, pd.Series], path: Path
) -> Path:
    """Use the evaluator's event-window deadline for each first alarm."""
    fig, axis = plt.subplots(figsize=(10.8, 4.8))
    x = np.arange(len(data.faults), dtype=float)
    width = 0.25
    delays: dict[str, list[float | None]] = {}
    for name, detected in detections.items():
        alarm_times = detected.index[detected].to_numpy(dtype=float)
        delays[name] = []
        for fault in data.faults:
            deadline = fault.start_time + min(fault.duration, fault.expected_detection_window)
            candidates = alarm_times[
                (alarm_times >= fault.start_time) & (alarm_times <= deadline)
            ]
            delays[name].append(
                float(candidates[0] - fault.start_time) if len(candidates) else None
            )
    observed = [
        delay for per_detector in delays.values() for delay in per_detector if delay is not None
    ]
    top = max([1.0, *observed]) + 1.0
    for detector_index, name in enumerate(detections):
        positions = x + (detector_index - 1) * width
        for position, delay in zip(positions, delays[name]):
            if delay is not None:
                axis.bar(
                    position,
                    delay,
                    width,
                    color=DETECTOR_COLORS[name],
                    label=name if position == positions[0] else None,
                )
                if delay == 0:
                    axis.scatter(position, 0, color=DETECTOR_COLORS[name], marker="D", s=32)
            else:
                axis.text(position, top * 0.72, "miss", ha="center", rotation=90, fontsize=8)
    axis.set(
        title="First alarm in each fault window — simulated data",
        xlabel="Injected fault type",
        ylabel="Detection delay (wall s)",
        xticks=x,
        xticklabels=[fault.type.replace("_", " ") for fault in data.faults],
        ylim=(0, top),
    )
    axis.grid(axis="y", alpha=0.2)
    axis.legend(loc="upper right", fontsize=8, ncol=3)
    fig.tight_layout()
    return _save(fig, path)


def plot_social_preview(path: Path) -> Path:
    """Draw a code-aligned architecture motif at GitHub's 1280 × 640 size."""
    fig = plt.figure(figsize=(12.8, 6.4), dpi=100, facecolor="#0B1F33")
    axis = fig.add_axes((0, 0, 1, 1))
    axis.set(xlim=(0, 1), ylim=(0, 1))
    axis.axis("off")
    axis.text(0.07, 0.83, "MiniSatFdir", color="white", fontsize=43, weight="bold")
    axis.text(
        0.07,
        0.73,
        "Simulated CubeSat autonomy with F Prime",
        color="#B8D9F0",
        fontsize=20,
    )
    boxes = [
        (0.07, "Orbit +\nfault injection"),
        (0.30, "Power · thermal\n· attitude"),
        (0.53, "ModeManager\nFDIR"),
        (0.76, "GDS + ground\nanalytics"),
    ]
    for x_pos, label in boxes:
        axis.add_patch(
            FancyBboxPatch(
                (x_pos, 0.33),
                0.17,
                0.19,
                boxstyle="round,pad=0.02",
                linewidth=1.4,
                edgecolor="#65B9D9",
                facecolor="#163A57",
            )
        )
        axis.text(x_pos + 0.085, 0.425, label, color="white", ha="center", va="center", fontsize=14)
    for x_pos in (0.24, 0.47, 0.70):
        axis.add_patch(
            FancyArrowPatch(
                (x_pos, 0.425),
                (x_pos + 0.06, 0.425),
                arrowstyle="-|>",
                mutation_scale=18,
                color="#E69F00",
                linewidth=2,
            )
        )
    axis.add_patch(
        FancyArrowPatch(
            (0.615, 0.31),
            (0.39, 0.31),
            arrowstyle="-|>",
            mutation_scale=15,
            connectionstyle="arc3,rad=0.25",
            color="#009E73",
            linewidth=2,
        )
    )
    axis.text(0.50, 0.19, "FDIR load-shedding feedback", color="#A8E2D1", ha="center", fontsize=14)
    axis.text(0.07, 0.075, "Educational simulation · F Prime v4.4.2", color="#B8D9F0", fontsize=13)
    path.parent.mkdir(parents=True, exist_ok=True)
    fig.savefig(path, dpi=100, facecolor="#0B1F33", metadata={"Software": "MiniSatFdir"})
    plt.close(fig)
    return path
