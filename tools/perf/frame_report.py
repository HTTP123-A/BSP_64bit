"""Rank individual alternatives from logs/frame.csv. Overlapping estimates must not be added."""
import ctypes
if hasattr(ctypes, "windll"):
    ctypes.windll.kernel32.SetErrorMode(3)

import argparse
import csv
from collections import Counter
from pathlib import Path

VIEWS = {"main", "depth", "reflection", "other", *(f"shadow{i}" for i in range(4))}
CUTS = ("outside", "fog", "px1", "px2", "px4")


def check(n):
    if min(n.values()) < 0 or n["tested"] > n["draws"] or n["repeats"] > n["sections"]:
        raise ValueError("invalid coverage or submission counts")
    if n["offscreen"] > n["sprites"]:
        raise ValueError("more offscreen sprites than inspected sprites")
    for key in CUTS:
        if n[key] > n["tested"] or n[key + "_tris"] > n["triangles"]:
            raise ValueError(f"{key} exceeds measured work")
    for suffix in ("", "_tris"):
        if not n["px1"+suffix] <= n["px2"+suffix] <= n["px4"+suffix]:
            raise ValueError("inconsistent pixel thresholds")


def report(path):
    total = Counter()
    seen = {}
    with path.open(newline="", encoding="utf-8-sig") as stream:
        for row in csv.DictReader(stream):
            frame, view = int(row["frame"]), row["view"]
            views = seen.setdefault(frame, set())
            if view not in VIEWS or view in views:
                raise ValueError(f"unexpected or duplicate view at frame {frame}")
            views.add(view)
            n = {k: int(v) for k, v in row.items() if k not in ("frame", "view") and not k.endswith("_ms")}
            check(n)
            if n.get("scene_tested", 0):
                scene = {k[6:]: v for k,v in n.items() if k.startswith("scene_")}
                check(dict(n, **scene, draws=n["sections"], triangles=n["submitted_tris"]))
            total.update(n)
    frames = len(seen)
    if not frames or any(v != VIEWS for v in seen.values()):
        raise ValueError("empty or incomplete frame")
    print(f"{frames} frames, bounds tested on {total['tested']}/{total['draws']} draws")
    # One size policy occupies one place. Repeats save submissions only.
    prefix = "" if total["tested"] else "scene_"
    if prefix:
        print(f"No replay boxes. Using {total['scene_tested']} bounded sections as draw estimates.")
    options = [(total[prefix+k], total[prefix+k+"_tris"], k) for k in ("outside", "fog", "px4")]
    options.extend([(total["repeats"], 0, "instance repeated sections"),
                    (0, total["est_foliage_tris"], "partial foliage cells"),
                    (0, 2*total["offscreen"], "offscreen sprites")])
    print("Independent estimates per frame, ranked by draws then triangles. Do not add.")
    for draws, tris, name in sorted(options, reverse=True)[:3]:
        print(f"{name}: {draws/frames:.2f} draws, {tris/frames:.2f} triangles")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("csv", type=Path, nargs="?", default=Path("logs/frame.csv"))
    try:
        report(parser.parse_args().csv)
    except (OSError, KeyError, TypeError, ValueError) as error:
        parser.error(str(error))
