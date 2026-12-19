"""Pure-Python SVG chart generator for the Interval Scheduling Gap Study and Complexity Scaling.
Requires only Python 3 standard library.
"""
import csv
import math
from pathlib import Path
from xml.sax.saxutils import escape

ROOT = Path(__file__).resolve().parent.parent
DATA_DIR = ROOT / "data"
FIG_DIR = ROOT / "report" / "figures"

SERIES = [
    ("eft", "Weighted EFT Greedy", "#D95F02", "circle", ""),
    ("maxw", "Weighted Max-Weight", "#7570B3", "square", ""),
    ("dens", "Weighted Max-Density", "#1B9E77", "diamond", ""),
    ("unw", "Unweighted EFT (= 0)", "#222222", "none", "5,4"),
]

REGIMES = [
    ("uniform", "Uniform Times"),
    ("clustered", "Clustered Times (3 Peaks)"),
    ("long_tail", "Long-Tail Durations (Pareto)"),
]


def load_gap_summary():
    by_regime = {r: [] for r, _ in REGIMES}
    with open(DATA_DIR / "gap_study_summary.csv", newline="", encoding="utf-8") as f:
        for row in csv.DictReader(f):
            by_regime[row["regime"]].append(
                {
                    "n": int(row["n"]),
                    "unw_median": float(row["unw_median_gap"]),
                    "unw_max": float(row["unw_max_gap"]),
                    "eft_median": float(row["eft_median_gap"]),
                    "eft_max": float(row["eft_max_gap"]),
                    "maxw_median": float(row["maxw_median_gap"]),
                    "maxw_max": float(row["maxw_max_gap"]),
                    "dens_median": float(row["dens_median_gap"]),
                    "dens_max": float(row["dens_max_gap"]),
                }
            )
    for r in by_regime:
        by_regime[r].sort(key=lambda d: d["n"])
    return by_regime


def nice_max(val):
    if val <= 0:
        return 0.1
    step = 0.05 if val <= 0.45 else (0.1 if val <= 0.9 else 0.2)
    return math.ceil((val * 1.08) / step) * step


def marker_svg(kind, x, y, color):
    r = 3.5
    if kind == "circle":
        return f'<circle cx="{x:.2f}" cy="{y:.2f}" r="{r}" fill="{color}" stroke="#fff" stroke-width="0.9"/>'
    if kind == "square":
        return (
            f'<rect x="{x - r:.2f}" y="{y - r:.2f}" width="{2*r:.2f}" height="{2*r:.2f}" '
            f'fill="{color}" stroke="#fff" stroke-width="0.9"/>'
        )
    if kind == "diamond":
        d = r + 1.0
        pts = f"{x:.2f},{y - d:.2f} {x + d:.2f},{y:.2f} {x:.2f},{y + d:.2f} {x - d:.2f},{y:.2f}"
        return f'<polygon points="{pts}" fill="{color}" stroke="#fff" stroke-width="0.9"/>'
    return ""


def write_gap_panels_svg(by_regime, metric, title, y_label, out_path):
    w, h = 1320, 480
    top_pad, bot_pad, left_pad, right_pad = 78, 70, 68, 28
    gap_between = 48
    panel_w = (w - left_pad - right_pad - 2 * gap_between) / 3.0
    panel_h = h - top_pad - bot_pad

    raw_max = max(
        d[f"{key}_{metric}"]
        for r, _ in REGIMES
        for d in by_regime[r]
        for key, _, _, _, _ in SERIES
    )
    y_max = nice_max(raw_max)
    n_ticks = 5

    lines = [
        f'<svg xmlns="http://www.w3.org/2000/svg" width="{w}" height="{h}" viewBox="0 0 {w} {h}">',
        '<rect width="100%" height="100%" fill="#FFFFFF"/>',
        f'<text x="{w/2:.1f}" y="30" text-anchor="middle" font-family="Segoe UI, Arial, sans-serif" '
        f'font-size="18" font-weight="bold" fill="#1F4E79">{escape(title)}</text>',
        f'<text x="{w/2:.1f}" y="50" text-anchor="middle" font-family="Segoe UI, Arial, sans-serif" '
        f'font-size="12" fill="#555555">Metric: optimal / greedy - 1 | 100 trials per (regime, n) | base_seed = 20261219</text>',
    ]

    for idx, (rkey, rlabel) in enumerate(REGIMES):
        px = left_pad + idx * (panel_w + gap_between)
        py = top_pad
        rows = by_regime[rkey]
        x_min, x_max = 50, 500

        def sx(nv):
            return px + (nv - x_min) / (x_max - x_min) * panel_w

        def sy(yv):
            return py + panel_h - (yv / y_max) * panel_h

        # Panel frame
        lines.append(
            f'<rect x="{px:.2f}" y="{py:.2f}" width="{panel_w:.2f}" height="{panel_h:.2f}" '
            f'fill="#FAFAFA" stroke="#CCCCCC" stroke-width="1"/>'
        )
        lines.append(
            f'<text x="{px + panel_w/2:.2f}" y="{py - 10:.2f}" text-anchor="middle" '
            f'font-family="Segoe UI, Arial, sans-serif" font-size="13.5" font-weight="bold" fill="#222222">'
            f'{escape(rlabel)}</text>'
        )

        # Horizontal grid + Y ticks
        for ti in range(n_ticks + 1):
            yv = y_max * ti / n_ticks
            yy = sy(yv)
            lines.append(
                f'<line x1="{px:.2f}" y1="{yy:.2f}" x2="{px + panel_w:.2f}" y2="{yy:.2f}" '
                f'stroke="#E2E2E2" stroke-width="1"/>'
            )
            lines.append(
                f'<text x="{px - 8:.2f}" y="{yy + 4:.2f}" text-anchor="end" '
                f'font-family="Segoe UI, Arial, sans-serif" font-size="10.5" fill="#444444">{yv:.2f}</text>'
            )

        # Vertical grid + X ticks
        for nv in (50, 100, 200, 300, 400, 500):
            xx = sx(nv)
            lines.append(
                f'<line x1="{xx:.2f}" y1="{py:.2f}" x2="{xx:.2f}" y2="{py + panel_h:.2f}" '
                f'stroke="#ECECEC" stroke-width="1"/>'
            )
            lines.append(
                f'<text x="{xx:.2f}" y="{py + panel_h + 18:.2f}" text-anchor="middle" '
                f'font-family="Segoe UI, Arial, sans-serif" font-size="10.5" fill="#444444">{nv}</text>'
            )

        lines.append(
            f'<text x="{px + panel_w/2:.2f}" y="{py + panel_h + 38:.2f}" text-anchor="middle" '
            f'font-family="Segoe UI, Arial, sans-serif" font-size="11.5" fill="#333333">n (number of intervals)</text>'
        )

        # Plot series
        for key, _, color, mkind, dash in SERIES:
            pts = [(sx(d["n"]), sy(d[f"{key}_{metric}"])) for d in rows]
            path_d = " ".join(f"{x:.2f},{y:.2f}" for x, y in pts)
            dash_attr = f' stroke-dasharray="{dash}"' if dash else ""
            lines.append(
                f'<polyline fill="none" stroke="{color}" stroke-width="2.2"{dash_attr} points="{path_d}"/>'
            )
            for x, y in pts:
                if mkind != "none":
                    lines.append(marker_svg(mkind, x, y, color))

    # Shared Y axis label
    yc = top_pad + panel_h / 2
    lines.append(
        f'<text x="20" y="{yc:.2f}" text-anchor="middle" font-family="Segoe UI, Arial, sans-serif" '
        f'font-size="12" fill="#333333" transform="rotate(-90 20 {yc:.2f})">{escape(y_label)}</text>'
    )

    # Bottom Legend
    lx = w / 2 - 360
    ly = h - 18
    for i, (_, label, color, mkind, dash) in enumerate(SERIES):
        ox = lx + i * 190
        dash_attr = f' stroke-dasharray="{dash}"' if dash else ""
        lines.append(
            f'<line x1="{ox:.1f}" y1="{ly - 4:.1f}" x2="{ox + 26:.1f}" y2="{ly - 4:.1f}" '
            f'stroke="{color}" stroke-width="2.4"{dash_attr}/>'
        )
        if mkind != "none":
            lines.append(marker_svg(mkind, ox + 13, ly - 4, color))
        lines.append(
            f'<text x="{ox + 33:.1f}" y="{ly:.1f}" font-family="Segoe UI, Arial, sans-serif" '
            f'font-size="11.5" fill="#222222">{escape(label)}</text>'
        )

    lines.append("</svg>")
    out_path.write_text("\n".join(lines), encoding="utf-8")


def write_scaling_svg(out_path):
    by_case = {"uniform": [], "nested_worst": []}
    with open(DATA_DIR / "complexity_scaling.csv", newline="", encoding="utf-8") as f:
        for row in csv.DictReader(f):
            by_case[row["case"]].append(
                {
                    "n": int(row["n"]),
                    "greedy": float(row["greedy_ms"]),
                    "dp_nlogn": float(row["dp_nlogn_ms"]),
                    "dp_n2": float(row["dp_n2_ms"]),
                }
            )
    for k in by_case:
        by_case[k].sort(key=lambda d: d["n"])

    w, h = 1040, 440
    top_pad, bot_pad, left_pad, right_pad = 78, 72, 72, 30
    gap = 64
    panel_w = (w - left_pad - right_pad - gap) / 2.0
    panel_h = h - top_pad - bot_pad

    panels = [
        ("uniform", "Uniform Instances (avg 5 runs)"),
        ("nested_worst", "Nested Worst-Case (every pair overlaps)"),
    ]
    series = [
        ("dp_n2", "DP O(n^2)", "#C0392B", "square"),
        ("dp_nlogn", "DP O(n log n)", "#1F77B4", "circle"),
        ("greedy", "Greedy O(n log n)", "#2CA02C", "diamond"),
    ]

    lines = [
        f'<svg xmlns="http://www.w3.org/2000/svg" width="{w}" height="{h}" viewBox="0 0 {w} {h}">',
        '<rect width="100%" height="100%" fill="#FFFFFF"/>',
        f'<text x="{w/2:.1f}" y="30" text-anchor="middle" font-family="Segoe UI, Arial, sans-serif" '
        f'font-size="18" font-weight="bold" fill="#1F4E79">Empirical Runtime Scaling: O(n log n) vs O(n^2)</text>',
        f'<text x="{w/2:.1f}" y="50" text-anchor="middle" font-family="Segoe UI, Arial, sans-serif" '
        f'font-size="12" fill="#555555">Compiled with g++ -std=c++17 -O2 | n = 500 .. 20,000 | base_seed = 20261219</text>',
    ]

    for idx, (ckey, clabel) in enumerate(panels):
        px = left_pad + idx * (panel_w + gap)
        py = top_pad
        rows = by_case[ckey]
        raw_max = max(max(d["greedy"], d["dp_nlogn"], d["dp_n2"]) for d in rows)
        y_max = math.ceil((raw_max * 1.1) / (0.5 if raw_max < 6 else 10.0)) * (0.5 if raw_max < 6 else 10.0)
        x_min, x_max = 0, 20000

        def sx(nv):
            return px + (nv - x_min) / (x_max - x_min) * panel_w

        def sy(yv):
            return py + panel_h - (yv / y_max) * panel_h

        lines.append(
            f'<rect x="{px:.2f}" y="{py:.2f}" width="{panel_w:.2f}" height="{panel_h:.2f}" '
            f'fill="#FAFAFA" stroke="#CCCCCC" stroke-width="1"/>'
        )
        lines.append(
            f'<text x="{px + panel_w/2:.2f}" y="{py - 10:.2f}" text-anchor="middle" '
            f'font-family="Segoe UI, Arial, sans-serif" font-size="13.5" font-weight="bold" fill="#222222">'
            f'{escape(clabel)}</text>'
        )

        for ti in range(6):
            yv = y_max * ti / 5
            yy = sy(yv)
            lines.append(
                f'<line x1="{px:.2f}" y1="{yy:.2f}" x2="{px + panel_w:.2f}" y2="{yy:.2f}" '
                f'stroke="#E2E2E2" stroke-width="1"/>'
            )
            lines.append(
                f'<text x="{px - 8:.2f}" y="{yy + 4:.2f}" text-anchor="end" '
                f'font-family="Segoe UI, Arial, sans-serif" font-size="10.5" fill="#444444">{yv:.1f}</text>'
            )

        for nv in (0, 5000, 10000, 15000, 20000):
            xx = sx(nv)
            lines.append(
                f'<line x1="{xx:.2f}" y1="{py:.2f}" x2="{xx:.2f}" y2="{py + panel_h:.2f}" '
                f'stroke="#ECECEC" stroke-width="1"/>'
            )
            lines.append(
                f'<text x="{xx:.2f}" y="{py + panel_h + 18:.2f}" text-anchor="middle" '
                f'font-family="Segoe UI, Arial, sans-serif" font-size="10.5" fill="#444444">{nv}</text>'
            )

        lines.append(
            f'<text x="{px + panel_w/2:.2f}" y="{py + panel_h + 38:.2f}" text-anchor="middle" '
            f'font-family="Segoe UI, Arial, sans-serif" font-size="11.5" fill="#333333">n (number of intervals)</text>'
        )

        for key, _, color, mkind in series:
            pts = [(sx(d["n"]), sy(d[key])) for d in rows]
            path_d = " ".join(f"{x:.2f},{y:.2f}" for x, y in pts)
            lines.append(f'<polyline fill="none" stroke="{color}" stroke-width="2.4" points="{path_d}"/>')
            for x, y in pts:
                lines.append(marker_svg(mkind, x, y, color))

    yc = top_pad + panel_h / 2
    lines.append(
        f'<text x="20" y="{yc:.2f}" text-anchor="middle" font-family="Segoe UI, Arial, sans-serif" '
        f'font-size="12" fill="#333333" transform="rotate(-90 20 {yc:.2f})">Runtime (ms)</text>'
    )

    lx = w / 2 - 210
    ly = h - 18
    for i, (_, label, color, mkind) in enumerate(series):
        ox = lx + i * 155
        lines.append(
            f'<line x1="{ox:.1f}" y1="{ly - 4:.1f}" x2="{ox + 26:.1f}" y2="{ly - 4:.1f}" '
            f'stroke="{color}" stroke-width="2.4"/>'
        )
        lines.append(marker_svg(mkind, ox + 13, ly - 4, color))
        lines.append(
            f'<text x="{ox + 33:.1f}" y="{ly:.1f}" font-family="Segoe UI, Arial, sans-serif" '
            f'font-size="11.5" fill="#222222">{escape(label)}</text>'
        )

    lines.append("</svg>")
    out_path.write_text("\n".join(lines), encoding="utf-8")


def main():
    FIG_DIR.mkdir(parents=True, exist_ok=True)
    by_regime = load_gap_summary()
    write_gap_panels_svg(
        by_regime,
        "median",
        "Median Optimality Gap vs n across Generation Regimes",
        "Median (OPT / Greedy - 1)",
        FIG_DIR / "gap_median_vs_n.svg",
    )
    write_gap_panels_svg(
        by_regime,
        "max",
        "Maximum Optimality Gap vs n across Generation Regimes",
        "Max (OPT / Greedy - 1)",
        FIG_DIR / "gap_max_vs_n.svg",
    )
    write_scaling_svg(FIG_DIR / "complexity_scaling.svg")
    print("Generated SVG plots in:", FIG_DIR)


if __name__ == "__main__":
    main()
