#!/usr/bin/env python3
"""
Plot every TH_results/ttest_*.csv on one chart: |t| statistic vs number of measurements.

Each CSV is expected to have a header row "t,measurements".
The plot is written to TH_plot/<name>.png (folder is created if missing) and <name>
is used as the plot title. If no name is given on the command line, you are prompted for one.

Paths are resolved relative to this script's location, so it can be run from anywhere:
    python3 plot_ttests.py my_plot          # linear y-axis
    python3 plot_ttests.py my_plot --logy   # log y-axis (useful when one test explodes)
    python3 plot_ttests.py my_plot --logx   # log x-axis (spreads out the dense early points)
    python3 plot_ttests.py                  # asks for the name
"""

import argparse
import csv
import re
from pathlib import Path

import matplotlib

matplotlib.use("Agg")  # no display needed, just write the file
import matplotlib.pyplot as plt

ROOT = Path(__file__).resolve().parent
RESULTS_DIR = ROOT / "TH_results"
PLOT_DIR = ROOT / "TH_plot"

# Thresholds used by dudect (see lib_dudect/dudect.h)
T_THRESHOLD_PANKAJ = 4.5
T_THRESHOLD_MODERATE = 10


def load_csv(path):
    """Return (measurements, abs_t) lists from one ttest CSV."""
    xs, ys = [], []
    with path.open(newline="") as f:
        for row in csv.DictReader(f):
            try:
                xs.append(int(row["measurements"]))
                ys.append(abs(float(row["t"])))
            except (KeyError, ValueError, TypeError):
                continue  # skip malformed / partial rows
    return xs, ys


def crop_percent(path):
    """Extract the crop percentile from 'ttest_93.750_crop.csv' -> 93.75, else None."""
    m = re.match(r"ttest_([\d.]+)_crop$", path.stem)
    return float(m.group(1)) if m else None


def label_for(path):
    p = crop_percent(path)
    if p is not None:
        return f"crop {p:g}%"
    return path.stem.removeprefix("ttest_").replace("_", " ")


def main():
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[1])
    parser.add_argument("name", nargs="?", help="plot name: used as the title and as TH_plot/<name>.png")
    parser.add_argument("--logy", action="store_true", help="use a logarithmic y-axis")
    parser.add_argument("--logx", action="store_true", help="use a logarithmic x-axis (spreads out the dense early points)")
    args = parser.parse_args()

    name = args.name if args.name is not None else input("Plot name: ")
    name = name.strip()
    if name.lower().endswith(".png"):
        name = name[:-4]
    if not name or "/" in name or name.startswith("."):
        raise SystemExit(f"Invalid plot name: {name!r} (must be non-empty, no '/', not starting with '.')")

    files = sorted(RESULTS_DIR.glob("ttest_*.csv"))
    if not files:
        raise SystemExit(f"No ttest_*.csv files found in {RESULTS_DIR}")

    # Cropped tests are ordered, so color them along a sequential colormap (light -> dark
    # as cropping gets less aggressive). Non-cropped tests get their own distinct styles.
    crops = sorted((f for f in files if crop_percent(f) is not None), key=crop_percent)
    others = [f for f in files if crop_percent(f) is None]
    cmap = plt.get_cmap("viridis")
    special_styles = {
        "ttest_full": dict(color="black", linewidth=2.2),
        "ttest_second_order": dict(color="#d62728", linewidth=2.2, linestyle="--"),
    }

    fig, ax = plt.subplots(figsize=(12, 7))

    for i, path in enumerate(crops):
        xs, ys = load_csv(path)
        color = cmap(0.9 - 0.8 * i / max(len(crops) - 1, 1))
        ax.plot(xs, ys, color=color, linewidth=1.2, label=label_for(path))

    for path in others:
        xs, ys = load_csv(path)
        style = special_styles.get(path.stem, dict(linewidth=2))
        ax.plot(xs, ys, label=label_for(path), **style)

    ax.axhline(T_THRESHOLD_PANKAJ, color="gray", linestyle=":", linewidth=1)
    ax.axhline(T_THRESHOLD_MODERATE, color="gray", linestyle="-.", linewidth=1)
    ax.text(1.0, T_THRESHOLD_PANKAJ, f" |t| = {T_THRESHOLD_PANKAJ}", transform=ax.get_yaxis_transform(),
            va="center", ha="left", fontsize=9, color="dimgray")
    ax.text(1.0, T_THRESHOLD_MODERATE, f" |t| = {T_THRESHOLD_MODERATE}", transform=ax.get_yaxis_transform(),
            va="center", ha="left", fontsize=9, color="dimgray")

    if args.logy:
        ax.set_yscale("log")
    else:
        ax.set_ylim(bottom=0)
    if args.logx:
        ax.set_xscale("log")
    else:
        ax.set_xlim(left=0)

    ax.set_xlabel("Number of measurements")
    ax.set_ylabel("|t| statistic")
    ax.set_title(name, fontsize=14, fontweight="bold")
    ax.grid(True, color="0.9", linewidth=0.8)
    ax.set_axisbelow(True)
    for side in ("top", "right"):
        ax.spines[side].set_visible(False)
    ax.legend(loc="upper left", bbox_to_anchor=(1.08, 1), frameon=False, fontsize=9)

    fig.tight_layout()
    PLOT_DIR.mkdir(exist_ok=True)
    out = PLOT_DIR / f"{name}.png"
    if out.exists():
        print(f"Note: overwriting existing {out.relative_to(ROOT)}")
    fig.savefig(out, dpi=150)
    print(f"Plotted {len(files)} files -> {out.relative_to(ROOT)}")


if __name__ == "__main__":
    main()
