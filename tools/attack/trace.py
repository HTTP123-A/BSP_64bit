"""Summarize ATTACK records in a guest log. Distances are metres."""
import ctypes
if hasattr(ctypes, "windll"):
    ctypes.windll.kernel32.SetErrorMode(3)

import argparse
import math
from pathlib import Path


def attacks(lines):
    groups, active = [], {}
    ticks = {}
    for line in lines:
        _, marker, payload = line.partition("ATTACK ")
        if not marker:
            continue
        row = dict(token.split("=", 1) for token in payload.split() if "=" in token)
        plane = row.get("plane")
        if not plane:
            continue
        try:
            now = float(row["t"])
        except (KeyError, ValueError):
            continue
        if row.get("event") in ("order_left", "order_changed"):
            active.pop(plane, None)
            ticks.pop(plane, None)
            continue
        if plane not in ticks or ticks[plane][0] != now:
            ticks[plane] = now, []
        events = ticks[plane][1]
        if row.get("event") != "sample":
            events.append(row)
            continue
        row["events"] = events
        try:
            for key in ("t", "range", "height", "x", "z"):
                row[key] = float(row[key])
            if not all(math.isfinite(row[k]) for k in ("t", "range", "height", "x", "z")):
                continue
            key = row["order"], row["target"]
        except (KeyError, ValueError):
            continue
        previous = active.get(plane)
        if previous is None or previous[0] != key or row["t"] < previous[1][-1]["t"]:
            group = []
            active[plane] = key, group
            groups.append(group)
        active[plane][1].append(row)
    return groups


def picture(rows, path):
    # Use cumulative horizontal travel so the climb out never folds over the dive.
    travel = [0.]
    for a, b in zip(rows, rows[1:]):
        travel.append(travel[-1] + math.hypot(b["x"] - a["x"], b["z"] - a["z"]))
    nearest = min(range(len(rows)), key=lambda i: rows[i]["range"])
    svg = ['<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 960 360">',
           '<rect width="960" height="360" fill="#f5f7fa"/>',
           '<g font-family="sans-serif" fill="#18374c">',
           '<text x="24" y="30">Side · distance flown / altitude (m)</text>',
           '<text x="504" y="30">Top · world X / Z (m)</text>']
    for left, xs, ys in [(24, travel, [r["height"] for r in rows]),
                         (504, [r["x"] for r in rows], [r["z"] for r in rows])]:
        w, h = max(xs) - min(xs), max(ys) - min(ys)
        scale = min(408 / max(w, 1), 216 / max(h, 1))
        cx, cy = (max(xs) + min(xs)) / 2, (max(ys) + min(ys)) / 2
        points = [(left + 216 + (x - cx) * scale, 170 - (y - cy) * scale)
                  for x, y in zip(xs, ys)]
        coords = " ".join(f"{x:.2f},{y:.2f}" for x, y in points)
        svg.append(f'<rect x="{left}" y="48" width="432" height="244" fill="white"/>')
        svg.append(f'<polyline points="{coords}" fill="none" stroke="#176b89" stroke-width="2"/>')
        for i, color in [(0, "#299565"), (nearest, "#da5023")]:
            x, y = points[i]
            svg.append(f'<circle cx="{x:.2f}" cy="{y:.2f}" r="5" fill="{color}"/>')
        svg.append(f'<text x="{left}" y="315" font-size="13">Horizontal {min(xs):.1f} to {max(xs):.1f} · Vertical {min(ys):.1f} to {max(ys):.1f}</text>')
    svg.append('<text x="24" y="342" font-size="13">Green start · Orange closest sampled approach</text></g></svg>')
    path.write_text("\n".join(svg), encoding="utf-8")


def report(rows, path):
    picture(rows, path)
    near = min(rows, key=lambda r: r["range"])
    tests = [k for k in near if k.startswith("test.")]
    failed = [k[5:] for k in tests if near[k] == "0"]
    events = near["events"]
    requested = any(e.get("event") == "request" for e in events)
    if requested and not failed:
        # Idle racks on the same plane can report no pending request.
        for e in events:
            kind, reason = e.get("event"), e.get("result")
            if kind == "pending" and reason and reason != "set":
                failed.append(f"pending.{reason}")
                break
            if kind in ("gun", "rack") and reason and reason not in ("pending", "dispatch"):
                failed.append(f"{kind}.{reason}")
                break
    result = ", ".join(failed) if failed else "none" if tests else "unknown (no gate recorded)"
    first = failed[0] if failed else result
    return (f"plane {near['plane']} order {near['order']} target {near['target']} "
            f"{near.get('task', '?')} at {near['t']:g}s, {near['range']:g} m\n"
            f"  False at closest approach: {result}\n"
            f"  First test to change in gate order: {first}\n  {path}")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("log", type=Path)
    parser.add_argument("-o", "--output", type=Path, default=Path("out/trace"))
    args = parser.parse_args()
    args.output.mkdir(parents=True, exist_ok=True)
    with args.log.open(encoding="utf-8", errors="replace") as stream:
        groups = attacks(stream)
    if not groups:
        parser.error("no complete attack samples")
    for index, rows in enumerate(groups, 1):
        print(report(rows, args.output / f"attack-{index:03}.svg"))


if __name__ == "__main__":
    main()
