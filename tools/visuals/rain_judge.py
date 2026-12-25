"""rain_judge.py RUN [--rings OFF_RUN] [--v] - what falling rain looks like (RAIN_* jobs, any held camera), or the rain rings on the sea. One line: PASS / FAIL / INCONCLUSIVE.
Falling rain (no --rings), pictures of 1080 lines, mission clock 9 s and later:
  a streak = a bright long spot: picture - its local median (31 x 31 px of the half-size picture) >= 20 of 255 (wave detail: 14), at least 14 px long, 3 x as long as wide,
             lying along the common direction of the picture (+-20 degrees) and not along the horizon (wave crests).
  width    = area / length: median <= 2.2 px, p90 <= 4.2 px. The game's drops are 100 mm wide: 3.7 and 5.4 px or more (24.12); streaks: 1.3 and 1.8 - 3.3 px.
  contrast = median over the streak of (picture - median); p90 <= 60 of 255: faint.
  number   = streaks per picture (median) >= 60: there is rain at all (scene with >= 1000 drops). A picture without rain has 8 - 39 (ship's gear, foam).
Rings (--rings OFF_RUN: the same job with rain_rings=0; both without storm and without drops, see RAIN_M*): the same moment of both flights, fine detail (picture - Gauss
  2 px, clipped at 10) of the sea in the lowest fifth, RUN / OFF_RUN >= 1.15; and in the far sea (a pose near the horizon, just below the ship) <= 1.05: no sparkle."""
import os, re, sys
from concurrent.futures import ThreadPoolExecutor
import numpy as np
from PIL import Image, ImageFilter
from scipy import ndimage
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from sun_judge import health, shots
LUMA = np.array([.299, .587, .114], np.float32)

LEAST = 20
def streaks(path):
    m = Image.open(path).convert('L'); s = m.size[1] / 1080.0
    a = np.asarray(m, np.float32); small = m.resize((m.size[0] // 2, m.size[1] // 2), Image.BOX)
    bg = np.asarray(small.filter(ImageFilter.MedianFilter(15)).resize(m.size, Image.BILINEAR), np.float32); d = a - bg
    lab, n = ndimage.label(d >= LEAST, np.ones((3, 3))); out = []
    if not n: return out
    for i, sl in enumerate(ndimage.find_objects(lab), 1):
        h, w = sl[0].stop - sl[0].start, sl[1].stop - sl[1].start
        if max(h, w) < 9 * s or h * w > 250000: continue
        on = lab[sl] == i; y, x = np.nonzero(on); area = len(y)
        if area < 12: continue
        c = np.cov(np.stack([x, y]).astype(np.float32)); e, v = np.linalg.eigh(c); long = float(np.sqrt(12 * max(e[1], 1e-3)) + 1)
        width = area / long
        if long < 14 * s or long < 3 * width: continue
        ang = np.degrees(np.arctan2(v[1, 1], v[0, 1])) % 180
        out.append((ang, long / s, width / s, float(np.median(d[sl][on]))))
    out = [q for q in out if 25 < q[0] < 155]                             # wave crests lie along the horizon
    if len(out) < 6: return []
    A = np.array(out); two = np.radians(2 * A[:, 0]); best = max(np.arange(0, 180, 5), key=lambda q: np.sum(np.cos(two - np.radians(2 * q)) > np.cos(np.radians(40))))
    return A[np.cos(two - np.radians(2 * best)) > np.cos(np.radians(40))].tolist()

def fine(path):
    m = Image.open(path).convert('RGB'); a = np.asarray(m, np.float32) @ LUMA; b = np.asarray(m.filter(ImageFilter.GaussianBlur(2)), np.float32) @ LUMA
    f = np.minimum(np.abs(a - b), 10); H = f.shape[0]
    return float(f[H * 4 // 5:].mean()), float(f[H * 56 // 100:H * 64 // 100, :f.shape[1] // 4].mean())

def main():
    a = sys.argv[1:]; v = '--v' in a; a = [x for x in a if x != '--v']; ref = a[2] if len(a) == 3 and a[1] == '--rings' else None
    if not a or (len(a) != 1 and not ref): print(__doc__); return 2
    d = a[0]; name = os.path.basename(os.path.normpath(d)); w, inc = health(d); S = sorted((c, p) for c, p in shots(d).items() if c >= 90)
    with ThreadPoolExecutor(8) as x:
        if ref:
            wr, ir = health(ref); inc += ['ref: ' + q for q in wr + ir]; R = shots(ref); P = [(c, p, R[min(R, key=lambda k: abs(k - c))]) for c, p in S if R and min(abs(k - c) for k in R) <= 1]
            A, B = list(x.map(fine, [q[1] for q in P])), list(x.map(fine, [q[2] for q in P])); C = [q[0] for q in P]
            near = [i for i, c in enumerate(C) if 90 <= c < 165]; far = [i for i, c in enumerate(C) if c >= 185]
            if len(near) < 4 or len(far) < 4: inc.append('too few pictures')
            else:
                n = float(np.median([A[i][0] / B[i][0] for i in near])); f = float(np.median([A[i][1] / B[i][1] for i in far])); said = 'rings: near detail x %.2f (>= 1.15), far detail x %.2f (<= 1.05), %d + %d pictures' % (n, f, len(near), len(far))
                if not n >= 1.15: w.append('rings do not show near the camera')
                if not f <= 1.05: w.append('the far sea sparkles')
        else:
            T = list(x.map(streaks, [p for _, p in S])); K = np.array([q for t in T for q in t])
            if len(S) < 6: inc.append('too few pictures')
            elif not len(K): w.append('no rain to be seen'); said = '0 streaks'
            else:
                n, mid, wd, co = float(np.median([len(t) for t in T])), float(np.median(K[:, 2])), float(np.percentile(K[:, 2], 90)), float(np.percentile(K[:, 3], 90))
                worst = max(np.median([q[3] for q in t]) for t in T if len(t)); said = 'streaks: %.0f per picture (>= 60), width median %.1f px (<= 2.2) p90 %.1f (<= 4.2), contrast p90 %.0f (<= 60; brightest picture %.0f), length median %.0f px, %d pictures' % (n, mid, wd, co, worst, np.median(K[:, 1]), len(S))
                if n < 60: w.append('hardly any rain')
                if mid > 2.2 or wd > 4.2: w.append('drops, not streaks')
                if co > 60: w.append('too bright')
                if v:
                    for (c, _), t in zip(S, T): print('  clock %4d: %3d streaks, width p90 %.1f, contrast median %.0f' % (c, len(t), np.percentile([q[2] for q in t], 90) if t else 0, np.median([q[3] for q in t]) if t else 0))
    r = 'FAIL' if w else 'INCONCLUSIVE' if inc else 'PASS'
    print('RAIN %s %s: %s%s' % (r, name, said if 'said' in locals() else 'nothing measured', ''.join('; ' + q for q in w + inc))); return {'PASS': 0, 'FAIL': 1}.get(r, 2)
if __name__ == '__main__': sys.exit(main())
