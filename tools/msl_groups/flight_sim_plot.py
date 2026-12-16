"""flight_sim_plot.py CSV OUTDIR: one PNG per launcher from flight_sim.csv (flight_sim.cpp): left = top view (x starboard, z bow; the four
bearings and the far target), right = side view (distance flown over the sea, height). The launching ship sits at the origin, bow up (+z).
PIL only (no matplotlib on the hosts)."""
import csv
import math
import os
import sys
from collections import defaultdict

from PIL import Image, ImageDraw

COLORS = [(200, 40, 40), (30, 110, 200), (20, 150, 60), (200, 130, 0), (130, 50, 170)]


def main():
    src, out = sys.argv[1], sys.argv[2]
    os.makedirs(out, exist_ok=True)
    runs = defaultdict(list)
    with open(src, newline="") as f:
        for r in csv.DictReader(f):
            runs[r["case"]].append({k: float(v) for k, v in r.items() if k != "case"})
    groups = defaultdict(dict)
    for case, pts in runs.items():
        base = case.rsplit("_b", 1)[0] if "_b" in case else case
        if case.endswith("_receding"):
            base = case
        groups[base][case] = pts
    for base, cases in groups.items():
        draw_group(base, cases, os.path.join(out, base + ".png"))
        print("wrote", os.path.join(out, base + ".png"))


def draw_group(title, cases, path):
    W, H, pad = 1400, 700, 50
    img = Image.new("RGB", (W, H), (250, 250, 248))
    d = ImageDraw.Draw(img)
    allp = [p for pts in cases.values() for p in pts]
    span = max(max(abs(p["x"]), abs(p["z"]), abs(p["tx"]), abs(p["tz"])) for p in allp) * 1.05 + 50
    # top view
    tw = (W // 2 - 2 * pad)
    ox, oy = pad + tw / 2, pad + (H - 2 * pad) / 2
    sc = min(tw, H - 2 * pad) / (2 * span)
    d.rectangle([pad, pad, pad + tw, H - pad], outline=(160, 160, 160))
    d.text((pad, 15), f"{title}: top view (bow up), {span:.0f} m half width", fill=(0, 0, 0))
    d.polygon([(ox - 3, oy + 8), (ox + 3, oy + 8), (ox, oy - 10)], fill=(0, 0, 0))
    # side view
    sx0 = W // 2 + pad
    sw = W - sx0 - pad
    maxd = max(math.hypot(p["x"], p["z"]) for p in allp) * 1.05 + 50
    maxy = max(max(p["y"], p["ty"]) for p in allp) * 1.15 + 30
    d.rectangle([sx0, pad, sx0 + sw, H - pad], outline=(160, 160, 160))
    d.text((sx0, 15), f"side: distance (0..{maxd:.0f} m) vs height (0..{maxy:.0f} m)", fill=(0, 0, 0))
    sea = H - pad
    for i, (case, pts) in enumerate(sorted(cases.items())):
        c = COLORS[i % len(COLORS)]
        top = [(ox + p["x"] * sc, oy - p["z"] * sc) for p in pts]
        if len(top) > 1:
            d.line(top, fill=c, width=2)
        t = pts[-1]
        d.ellipse([ox + t["tx"] * sc - 4, oy - t["tz"] * sc - 4, ox + t["tx"] * sc + 4, oy - t["tz"] * sc + 4], outline=c, width=2)
        side = [(sx0 + math.hypot(p["x"], p["z"]) / maxd * sw, sea - p["y"] / maxy * (H - 2 * pad)) for p in pts]
        if len(side) > 1:
            d.line(side, fill=c, width=2)
        d.text((pad + 5, pad + 5 + 14 * i), f"{case}  ({pts[-1]['t']:.1f} s)", fill=c)
    img.save(path)


if __name__ == "__main__":
    main()
