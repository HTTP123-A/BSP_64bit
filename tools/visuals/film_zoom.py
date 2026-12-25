#!/usr/bin/env python3
"""film_zoom.py RUN_DIR|SHOTS_DIR [..] | --plant : does the picture follow the zoom of a film camera?
Fault (25.12, Linux before branch portdef): the film's step wrote its angle only into the old 32-bit camera; the picture is drawn from
optics::CameraLens, so every ["zoom"] of a mission film was lost and the ship stood small at the normal 40 degrees.
Scene: film_zoom_tail.lua: the same place with zoom 1 (clock 40..46) and zoom 3 (46..52), fight stopped, burning ship in the middle.
Judge: the middle third of the zoom 1 picture, made 3 x larger, must be more like the zoom 3 picture than the whole zoom 1 picture is.
exit 0 = every run follows the zoom, 1 = one does not, 2 = no pictures. --plant: made pictures, one right, one with the zoom lost (must FAIL)."""
import glob, os, re, sys
import numpy as np
from PIL import Image, ImageDraw
ONE, THREE = (43, 46), (49, 52)   # mission clock of the pictures (names frame_*_clock<10 x s>.png)


def edges(im):
    """Outline strength, small shifts blurred away: the ship and its smoke count, not the light."""
    a = np.asarray(im.convert('L').resize((320, 180), Image.LANCZOS), float)
    g = np.hypot(*np.gradient(a))
    return np.asarray(Image.fromarray(g.clip(0, 60) * 4).convert('L').resize((40, 23), Image.BOX), float)


def like(a, b): return float(np.corrcoef(edges(a).ravel(), edges(b).ravel())[0, 1])


def judge(one, three):
    w, h = one.size
    mid = one.crop((w // 3, h // 3, w - w // 3, h - h // 3)).resize((w, h), Image.LANCZOS)
    return like(mid, three), like(one, three)


def shots(d):
    r = {}
    for f in glob.glob(os.path.join(d, 'shots', '*_clock*.png')) or glob.glob(os.path.join(d, '*_clock*.png')):
        r[int(re.search(r'_clock(\d+)', f)[1]) / 10] = f
    pick = lambda lo, hi: next((r[k] for k in sorted(r) if lo <= k < hi), None)
    return pick(*ONE), pick(*THREE)


def verdict(name, one, three):
    z, n = judge(one, three)
    ok = z > n
    print('%s %s: like the zoomed middle %.2f, like the unzoomed picture %.2f' % ('PASS' if ok else 'FAIL', name, z, n))
    return ok


def plant():
    def ship(k):
        im = Image.new('RGB', (1280, 720), (90, 110, 120)); d = ImageDraw.Draw(im); p = lambda x, y: (640 + x * k, 360 + y * k)
        d.rectangle([p(-900, 60), p(900, 400)], fill=(40, 70, 80))
        d.polygon([p(-120, 10), p(120, 10), p(100, 30), p(-105, 30)], fill=(200, 200, 200))
        for x in (-60, -20, 25, 70): d.rectangle([p(x, -25), p(x + 12, 10)], fill=(20, 20, 20))
        return im
    good, lost = verdict('made picture, zoom right', ship(1), ship(3)), verdict('PLANT zoom lost', ship(1), ship(1))
    print('PLANT', 'caught' if good and not lost else 'NOT CAUGHT'); return good and not lost


if __name__ == '__main__':
    if sys.argv[1:] == ['--plant']: sys.exit(0 if plant() else 1)
    if not sys.argv[1:]: print(__doc__); sys.exit(2)
    bad = 0
    for d in sys.argv[1:]:
        a, b = shots(d)
        if not a or not b: print('INFRA no pictures of clock %s and %s in %s' % (ONE, THREE, d)); sys.exit(2)
        bad += not verdict(d, Image.open(a), Image.open(b))
    sys.exit(1 if bad else 0)
