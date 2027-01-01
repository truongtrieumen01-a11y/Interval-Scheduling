"""Pure-Python SVG chart generator for Erlebach & Spieksma (2003) verification
and the FOSDEM 2026 real-world scheduling application.
Requires only Python 3 standard library.
"""
import csv
import math
import statistics
from collections import defaultdict
from pathlib import Path
from xml.sax.saxutils import escape

ROOT = Path(__file__).resolve().parent.parent
DATA_DIR = ROOT / "data"
FIG_DIR = ROOT / "report" / "figures"

REGIMES = [
    ("uniform", "Uniform Times"),
    ("clustered", "Clustered Times"),
    ("long_tail", "Long-Tail Durations"),
]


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
        d = r + 1.1
        pts = f"{x:.2f},{y - d:.2f} {x + d:.2f},{y:.2f} {x:.2f},{y + d:.2f} {x - d:.2f},{y:.2f}"
        return f'<polygon points="{pts}" fill="{color}" stroke="#fff" stroke-width="0.9"/>'
    return ""


def write_erlebach_wis_svg(out_path):
    grouped = defaultdict(list)
    with open(DATA_DIR / "erlebach_verify_wis.csv", newline="", encoding="utf-8") as f:
        for row in csv.DictReader(f):
            grouped[(row["regime"], int(row["n"]))].append(
                (float(row["ratio_no_preempt"]), float(row["ratio_alpha_0_5"]))
            )

    ns = [50, 100, 200, 300, 400, 500]
    stats = {}
    raw_max = 4.2
    for reg, _ in REGIMES:
        stats[reg] = []
        for n in ns:
            vals = grouped[(reg, n)]
            r0 = [x[0] for x in vals]
            rh = [x[1] for x in vals]
            item = {
                "n": n,
                "r0_max": max(r0),
                "r0_med": statistics.median(r0),
                "rh_max": max(rh),
                "rh_med": statistics.median(rh),
            }
            raw_max = max(raw_max, item["r0_max"])
            stats[reg].append(item)

    y_max = math.ceil(raw_max)
    w, h = 1320, 480
    top_pad, bot_pad, left_pad, right_pad = 78, 72, 68, 28
    gap_between = 48
    panel_w = (w - left_pad - right_pad - 2 * gap_between) / 3.0
    panel_h = h - top_pad - bot_pad

    series = [
        ("r0_max", "GREEDY_0 (No Preempt) Max", "#D95F02", "circle", ""),
        ("r0_med", "GREEDY_0 (No Preempt) Median", "#E69F00", "square", "5,4"),
        ("rh_max", "GREEDY_0.5 (Preemptive) Max", "#1B9E77", "diamond", ""),
        ("rh_med", "GREEDY_0.5 (Preemptive) Median", "#2B5C8F", "circle", "5,4"),
    ]

    lines = [
        f'<svg xmlns="http://www.w3.org/2000/svg" width="{w}" height="{h}" viewBox="0 0 {w} {h}">',
        '<rect width="100%" height="100%" fill="#FFFFFF"/>',
        f'<text x="{w/2:.1f}" y="30" text-anchor="middle" font-family="Segoe UI, Arial, sans-serif" '
        f'font-size="18" font-weight="bold" fill="#1F4E79">Erlebach &amp; Spieksma (2003) WIS Verification: OPT / ALG Ratio vs n</text>',
        f'<text x="{w/2:.1f}" y="50" text-anchor="middle" font-family="Segoe UI, Arial, sans-serif" '
        f'font-size="12" fill="#555555">540 trials (30 per regime x n) | Theoretical bound for GREEDY_0.5 on WIS: OPT / ALG &lt;= 4.0 (0 violations)</text>',
    ]

    for idx, (rkey, rlabel) in enumerate(REGIMES):
        px = left_pad + idx * (panel_w + gap_between)
        py = top_pad
        rows = stats[rkey]

        def sx(nv):
            return px + (nv - 50.0) / 450.0 * panel_w

        def sy(yv):
            return py + panel_h - (yv / y_max) * panel_h

        lines.append(
            f'<rect x="{px:.2f}" y="{py:.2f}" width="{panel_w:.2f}" height="{panel_h:.2f}" '
            f'fill="#FAFAFA" stroke="#CCCCCC" stroke-width="1"/>'
        )
        lines.append(
            f'<text x="{px + panel_w/2:.2f}" y="{py - 10:.2f}" text-anchor="middle" '
            f'font-family="Segoe UI, Arial, sans-serif" font-size="13.5" font-weight="bold" fill="#222222">'
            f'{escape(rlabel)}</text>'
        )

        for yv in range(0, int(y_max) + 1):
            yy = sy(yv)
            lines.append(
                f'<line x1="{px:.2f}" y1="{yy:.2f}" x2="{px + panel_w:.2f}" y2="{yy:.2f}" '
                f'stroke="#E6E6E6" stroke-width="1"/>'
            )
            if idx == 0:
                lines.append(
                    f'<text x="{px - 8:.2f}" y="{yy + 4:.2f}" text-anchor="end" '
                    f'font-family="Segoe UI, Arial, sans-serif" font-size="11" fill="#444444">{yv}.0</text>'
                )

        y_bound = sy(4.0)
        lines.append(
            f'<line x1="{px:.2f}" y1="{y_bound:.2f}" x2="{px + panel_w:.2f}" y2="{y_bound:.2f}" '
            f'stroke="#B2182B" stroke-width="1.8" stroke-dasharray="7,4"/>'
        )
        lines.append(
            f'<text x="{px + panel_w - 6:.2f}" y="{y_bound - 6:.2f}" text-anchor="end" '
            f'font-family="Segoe UI, Arial, sans-serif" font-size="10.5" font-weight="bold" fill="#B2182B">'
            f'Bound = 4.0</text>'
        )

        for nv in ns:
            xx = sx(nv)
            lines.append(
                f'<line x1="{xx:.2f}" y1="{py:.2f}" x2="{xx:.2f}" y2="{py + panel_h:.2f}" '
                f'stroke="#EFEFEF" stroke-width="1"/>'
            )
            lines.append(
                f'<text x="{xx:.2f}" y="{py + panel_h + 18:.2f}" text-anchor="middle" '
                f'font-family="Segoe UI, Arial, sans-serif" font-size="10.5" fill="#444444">{nv}</text>'
            )

        for key, _, color, mk, dash in series:
            pts = " ".join(f"{sx(d['n']):.2f},{sy(d[key]):.2f}" for d in rows)
            dash_attr = f' stroke-dasharray="{dash}"' if dash else ""
            lines.append(
                f'<polyline fill="none" stroke="{color}" stroke-width="2.1"{dash_attr} points="{pts}"/>'
            )
            for d in rows:
                lines.append(marker_svg(mk, sx(d["n"]), sy(d[key]), color))

        lines.append(
            f'<text x="{px + panel_w/2:.2f}" y="{py + panel_h + 38:.2f}" text-anchor="middle" '
            f'font-family="Segoe UI, Arial, sans-serif" font-size="11.5" fill="#333333">n (intervals)</text>'
        )

    lines.append(
        f'<text x="20" y="{top_pad + panel_h/2:.2f}" text-anchor="middle" '
        f'transform="rotate(-90 20 {top_pad + panel_h/2:.2f})" '
        f'font-family="Segoe UI, Arial, sans-serif" font-size="12" fill="#333333">OPT / ALG Ratio</text>'
    )

    lx = 150
    ly = h - 18
    for key, label, color, mk, dash in series:
        dash_attr = f' stroke-dasharray="{dash}"' if dash else ""
        lines.append(
            f'<line x1="{lx}" y1="{ly - 4}" x2="{lx + 24}" y2="{ly - 4}" stroke="{color}" stroke-width="2.4"{dash_attr}/>'
        )
        lines.append(marker_svg(mk, lx + 12, ly - 4, color))
        lines.append(
            f'<text x="{lx + 30}" y="{ly}" font-family="Segoe UI, Arial, sans-serif" font-size="11.5" fill="#222222">{escape(label)}</text>'
        )
        lx += 265

    lines.append("</svg>")
    out_path.write_text("\n".join(lines), encoding="utf-8")


def write_erlebach_wjisp_svg(out_path):
    grouped = defaultdict(list)
    with open(DATA_DIR / "erlebach_verify_wjisp.csv", newline="", encoding="utf-8") as f:
        for row in csv.DictReader(f):
            grouped[(row["variant"], row["regime"])].append(float(row["ratio"]))

    variants = [
        ("unit_jisp", "Unit-Weight JISP (GREEDY_0)", 2.0, 2.3),
        ("arb_wjisp", "Arbitrary-Weight WJISP (GREEDY_0.5)", 8.0, 9.0),
    ]

    w, h = 1160, 470
    top_pad, bot_pad, left_pad, right_pad = 78, 76, 68, 32
    gap_between = 64
    panel_w = (w - left_pad - right_pad - gap_between) / 2.0
    panel_h = h - top_pad - bot_pad

    lines = [
        f'<svg xmlns="http://www.w3.org/2000/svg" width="{w}" height="{h}" viewBox="0 0 {w} {h}">',
        '<rect width="100%" height="100%" fill="#FFFFFF"/>',
        f'<text x="{w/2:.1f}" y="30" text-anchor="middle" font-family="Segoe UI, Arial, sans-serif" '
        f'font-size="18" font-weight="bold" fill="#1F4E79">Erlebach &amp; Spieksma (2003) WJISP Exact Verification (600 Trials)</text>',
        f'<text x="{w/2:.1f}" y="50" text-anchor="middle" font-family="Segoe UI, Arial, sans-serif" '
        f'font-size="12" fill="#555555">num_jobs = 8, k = 2..3 intervals/job | Exact branch-and-bound OPT vs GREEDY_alpha (0 violations)</text>',
    ]

    for idx, (vkey, vtitle, bound, y_max) in enumerate(variants):
        px = left_pad + idx * (panel_w + gap_between)
        py = top_pad

        def sy(yv):
            return py + panel_h - (yv / y_max) * panel_h

        lines.append(
            f'<rect x="{px:.2f}" y="{py:.2f}" width="{panel_w:.2f}" height="{panel_h:.2f}" '
            f'fill="#FAFAFA" stroke="#CCCCCC" stroke-width="1"/>'
        )
        lines.append(
            f'<text x="{px + panel_w/2:.2f}" y="{py - 10:.2f}" text-anchor="middle" '
            f'font-family="Segoe UI, Arial, sans-serif" font-size="13.5" font-weight="bold" fill="#222222">'
            f'{escape(vtitle)}</text>'
        )

        ticks = 5
        for ti in range(ticks + 1):
            yv = y_max * ti / ticks
            yy = sy(yv)
            lines.append(
                f'<line x1="{px:.2f}" y1="{yy:.2f}" x2="{px + panel_w:.2f}" y2="{yy:.2f}" stroke="#E6E6E6" stroke-width="1"/>'
            )
            lines.append(
                f'<text x="{px - 8:.2f}" y="{yy + 4:.2f}" text-anchor="end" '
                f'font-family="Segoe UI, Arial, sans-serif" font-size="11" fill="#444444">{yv:.1f}</text>'
            )

        y_bound = sy(bound)
        lines.append(
            f'<line x1="{px:.2f}" y1="{y_bound:.2f}" x2="{px + panel_w:.2f}" y2="{y_bound:.2f}" '
            f'stroke="#B2182B" stroke-width="2.0" stroke-dasharray="7,4"/>'
        )
        lines.append(
            f'<text x="{px + panel_w - 8:.2f}" y="{y_bound - 6:.2f}" text-anchor="end" '
            f'font-family="Segoe UI, Arial, sans-serif" font-size="11" font-weight="bold" fill="#B2182B">'
            f'Theoretical Bound = {bound:.1f}</text>'
        )

        slot_w = panel_w / 3.0
        bar_w = 42.0
        for ridx, (rkey, rlabel) in enumerate(REGIMES):
            vals = grouped[(vkey, rkey)]
            med_v = statistics.median(vals)
            max_v = max(vals)
            cx = px + (ridx + 0.5) * slot_w

            for off, val, color in [(-bar_w * 0.58, med_v, "#1B9E77"), (bar_w * 0.58, max_v, "#D95F02")]:
                bx = cx + off - bar_w / 2.0
                by = sy(val)
                bh = (py + panel_h) - by
                lines.append(
                    f'<rect x="{bx:.2f}" y="{by:.2f}" width="{bar_w:.2f}" height="{bh:.2f}" fill="{color}" rx="2"/>'
                )
                lines.append(
                    f'<text x="{bx + bar_w/2:.2f}" y="{by - 5:.2f}" text-anchor="middle" '
                    f'font-family="Segoe UI, Arial, sans-serif" font-size="10.5" font-weight="bold" fill="#222222">{val:.3f}</text>'
                )

            lines.append(
                f'<text x="{cx:.2f}" y="{py + panel_h + 20:.2f}" text-anchor="middle" '
                f'font-family="Segoe UI, Arial, sans-serif" font-size="11.5" fill="#333333">{escape(rlabel)}</text>'
            )

        lines.append(
            f'<text x="{px - 42:.2f}" y="{py + panel_h/2:.2f}" text-anchor="middle" '
            f'transform="rotate(-90 {px - 42:.2f} {py + panel_h/2:.2f})" '
            f'font-family="Segoe UI, Arial, sans-serif" font-size="11.5" fill="#333333">OPT / ALG Ratio</text>'
        )

    lx = 330
    ly = h - 20
    for color, label in [
        ("#1B9E77", "Empirical Median (100 trials/regime)"),
        ("#D95F02", "Empirical Max (100 trials/regime)"),
        ("#B2182B", "Theoretical Upper Bound"),
    ]:
        if color == "#B2182B":
            lines.append(f'<line x1="{lx}" y1="{ly - 4}" x2="{lx + 22}" y2="{ly - 4}" stroke="{color}" stroke-width="2.2" stroke-dasharray="6,3"/>')
        else:
            lines.append(f'<rect x="{lx}" y="{ly - 11}" width="18" height="12" fill="{color}" rx="2"/>')
        lines.append(
            f'<text x="{lx + 26}" y="{ly}" font-family="Segoe UI, Arial, sans-serif" font-size="11.5" fill="#222222">{escape(label)}</text>'
        )
        lx += 245

    lines.append("</svg>")
    out_path.write_text("\n".join(lines), encoding="utf-8")


def write_fosdem_svg(out_path):
    rows_by_scen = defaultdict(dict)
    with open(DATA_DIR / "app_results.csv", newline="", encoding="utf-8") as f:
        for row in csv.DictReader(f):
            rows_by_scen[row["scenario"]][row["algorithm"]] = {
                "count": int(row["selected_count"]),
                "weight": int(row["total_weight"]),
                "gap": float(row["gap_vs_opt"]),
            }

    algos = [
        ("Greedy_EFT", "Greedy EFT", "#D95F02"),
        ("Greedy_MaxWeight", "Max-Weight", "#7570B3"),
        ("Greedy_MaxDensity", "Max-Density", "#66A61E"),
        ("GREEDY_alpha_0.5", "GREEDY_0.5", "#1B9E77"),
        ("Weighted_DP_OPT", "DP (OPT)", "#1F4E79"),
    ]
    scenarios = [
        ("weight_duration_min", "Duration-Weighted (minutes)", 60, 620),
        ("weight_num_speakers", "Speaker-Weighted (speakers)", 60, 110),
    ]

    w, h = 1220, 680
    top_pad, bot_pad, left_pad, right_pad = 80, 68, 72, 32
    col_gap, row_gap = 66, 72
    panel_w = (w - left_pad - right_pad - col_gap) / 2.0
    panel_h = (h - top_pad - bot_pad - row_gap) / 2.0

    lines = [
        f'<svg xmlns="http://www.w3.org/2000/svg" width="{w}" height="{h}" viewBox="0 0 {w} {h}">',
        '<rect width="100%" height="100%" fill="#FFFFFF"/>',
        f'<text x="{w/2:.1f}" y="30" text-anchor="middle" font-family="Segoe UI, Arial, sans-serif" '
        f'font-size="18" font-weight="bold" fill="#1F4E79">FOSDEM 2026 Real Schedule (n = 553): Selected Count vs Total Weight</text>',
        f'<text x="{w/2:.1f}" y="50" text-anchor="middle" font-family="Segoe UI, Arial, sans-serif" '
        f'font-size="12" fill="#555555">Unweighted baseline: all 5 algorithms select 52 events | Weighted scenarios expose count-vs-value tradeoff</text>',
    ]

    for r_idx, (skey, stitle, c_max, w_max) in enumerate(scenarios):
        py = top_pad + r_idx * (panel_h + row_gap)
        panels = [
            (0, "count", f"{stitle} — Selected Event Count", "Selected Events", c_max),
            (1, "weight", f"{stitle} — Total Weight Achieved", "Total Weight", w_max),
        ]
        for c_idx, metric, ptitle, ylabel, y_max in panels:
            px = left_pad + c_idx * (panel_w + col_gap)

            def sy(yv):
                return py + panel_h - (yv / y_max) * panel_h

            lines.append(
                f'<rect x="{px:.2f}" y="{py:.2f}" width="{panel_w:.2f}" height="{panel_h:.2f}" '
                f'fill="#FAFAFA" stroke="#CCCCCC" stroke-width="1"/>'
            )
            lines.append(
                f'<text x="{px + panel_w/2:.2f}" y="{py - 10:.2f}" text-anchor="middle" '
                f'font-family="Segoe UI, Arial, sans-serif" font-size="13" font-weight="bold" fill="#222222">'
                f'{escape(ptitle)}</text>'
            )

            for ti in range(6):
                yv = y_max * ti / 5.0
                yy = sy(yv)
                lines.append(
                    f'<line x1="{px:.2f}" y1="{yy:.2f}" x2="{px + panel_w:.2f}" y2="{yy:.2f}" stroke="#E6E6E6" stroke-width="1"/>'
                )
                lines.append(
                    f'<text x="{px - 8:.2f}" y="{yy + 4:.2f}" text-anchor="end" '
                    f'font-family="Segoe UI, Arial, sans-serif" font-size="10.5" fill="#444444">{int(round(yv))}</text>'
                )

            slot_w = panel_w / len(algos)
            bar_w = slot_w * 0.56
            for a_idx, (akey, alabel, color) in enumerate(algos):
                val = rows_by_scen[skey][akey][metric]
                cx = px + (a_idx + 0.5) * slot_w
                bx = cx - bar_w / 2.0
                by = sy(val)
                bh = (py + panel_h) - by
                lines.append(
                    f'<rect x="{bx:.2f}" y="{by:.2f}" width="{bar_w:.2f}" height="{bh:.2f}" fill="{color}" rx="2"/>'
                )
                lbl = f"{val}"
                if metric == "weight" and akey != "Weighted_DP_OPT":
                    lbl = f"{val} ({rows_by_scen[skey][akey]['gap']*100:.1f}%)"
                lines.append(
                    f'<text x="{cx:.2f}" y="{by - 6:.2f}" text-anchor="middle" '
                    f'font-family="Segoe UI, Arial, sans-serif" font-size="10.5" font-weight="bold" fill="#222222">{lbl}</text>'
                )
                lines.append(
                    f'<text x="{cx:.2f}" y="{py + panel_h + 18:.2f}" text-anchor="middle" '
                    f'font-family="Segoe UI, Arial, sans-serif" font-size="10.5" fill="#333333">{escape(alabel)}</text>'
                )

            lines.append(
                f'<text x="{px - 52:.2f}" y="{py + panel_h/2:.2f}" text-anchor="middle" '
                f'transform="rotate(-90 {px - 52:.2f} {py + panel_h/2:.2f})" '
                f'font-family="Segoe UI, Arial, sans-serif" font-size="11" fill="#333333">{escape(ylabel)}</text>'
            )

    lines.append(
        f'<text x="{w/2:.1f}" y="{h - 18}" text-anchor="middle" font-family="Segoe UI, Arial, sans-serif" '
        f'font-size="11.5" fill="#555555">Percentage in parentheses on Total Weight bars denotes optimality gap: optimal / greedy - 1.</text>'
    )
    lines.append("</svg>")
    out_path.write_text("\n".join(lines), encoding="utf-8")


def main():
    FIG_DIR.mkdir(parents=True, exist_ok=True)
    write_erlebach_wis_svg(FIG_DIR / "erlebach_wis_ratios.svg")
    write_erlebach_wjisp_svg(FIG_DIR / "erlebach_wjisp_bounds.svg")
    write_fosdem_svg(FIG_DIR / "fosdem_count_vs_weight.svg")
    print("Generated SVG charts in report/figures/: erlebach_wis_ratios.svg, erlebach_wjisp_bounds.svg, fosdem_count_vs_weight.svg")


if __name__ == "__main__":
    main()
