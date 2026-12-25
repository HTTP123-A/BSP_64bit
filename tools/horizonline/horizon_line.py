#!/usr/bin/env python3
"""horizon_line.py - the smoke (or cloud) must not be cut by a thin level strip at the horizon (owner 24.12, ng2_horizonline).

The fault: a few pixel rows where the smoke is missing and the plain background shows through (4 rows at 1080p in PW02, clock 200 s).
What it looks like, and what is measured (luma, 0..255), for every strip of 1..12 rows (at 1080p; scaled with the height) and every row:
  1 contrast  the strip is lighter than the rows above AND below, or darker than both, by at least CONTRAST levels;
  2 agree     the rows above and below agree with each other (difference <= AGREE x contrast): a plain horizon (sky / sea) does not;
  3 run       this holds over one connected run of columns (gaps <= GAP px, 85 % of the columns), at least RUN of the picture's width;
  4 see-through  the strip has the colour of what is BEHIND: at one end of the run at least its colour goes on unchanged (<= SEE x contrast; or the run
              reaches the picture's edge), and at one end at least the rows above and below are again as the strip's rows are there (<= BACK x contrast):
              the smoke has ended, or the cut has (an island nearer than the sea's far edge). HUD plates and beach lines go on without that;
  5 flat      the strip's rows (the median one), along the whole run, are as smooth as fog: 15 px means, less a square curve, spread <= FLAT x contrast, 3 levels at least
              (10th..90th percentile). Hulls, foam, beach lines and HUD plates are 2 to 20 times rougher.
Pictures with the game's old-film layer (grain, scratches: BlackBars(true)) are too rough for 5: take them without it, as look_scene.lua does.
The row does not have to be known. PASS = no strip meets 1-5.

Usage: horizon_line.py PICTURE|FOLDER ...  [--min-clock T] [--clocks 1800,2000] [--json F] [-v]     exit 0 PASS, 1 FAIL, 2 no picture / unreadable
       horizon_line.py --row Y PICTURE [--cols X0:X1]     the profile of the rows around Y (no verdict)
       horizon_line.py --plant PICTURE_WITH_SMOKE ...     paints a background strip of 1, 2 and 4 rows into a CLEAN picture: every one must be
                                                          caught and the picture itself must pass (exit 0 = the check works)
"""
import argparse, glob, json, os, re, sys
from concurrent.futures import ProcessPoolExecutor
os.environ.setdefault('OPENBLAS_NUM_THREADS', '1')   # one maths thread per worker: 8 workers with full thread sets ran a 24 GB PC out of memory (24/12)
import numpy as np
from PIL import Image

CONTRAST, AGREE, RUN, GAP, SEE, BACK, FLAT, ROWS = 10.0, 0.5, 0.05, 8, 0.05, 0.25, 0.03, 12
DIAL = (0.76, 0.85)   # the HUD's speed dial and unit plate: right of / below these shares of the picture nothing is judged   # RUN = share of the width (96 px of 1920)


def luma(path):
    return np.asarray(Image.open(path).convert('L'), dtype=np.float32)


def runs(ok, gap):
    """connected runs [x0, x1) of a bool row, gaps <= gap bridged"""
    x = np.flatnonzero(ok)
    if not len(x): return []
    cut = np.flatnonzero(np.diff(x) > gap + 1)
    return list(zip(x[np.r_[0, cut + 1]], x[np.r_[cut, len(x) - 1]] + 1))


def strips(a, min_run=None):
    """every (score, dict) strip that meets 1-3, with see-through measured; best first"""
    h, w = a.shape; k = h / 1080.0; need = max(24, int(RUN * w)) if min_run is None else min_run; m = max(16, int(0.02 * w))
    cs = np.vstack([np.zeros((1, w), np.float32), np.cumsum(a, 0, dtype=np.float64)]).astype(np.float64); out = []
    for n in range(1, max(1, int(round(ROWS * k))) + 1):
        y = np.arange(2, h - n - 2)
        s = (cs[y + n] - cs[y]) / n; up = (cs[y] - cs[y - 2]) / 2; dn = (cs[y + n + 2] - cs[y + n]) / 2
        da, db = s - up, s - dn; c = np.where(da * db > 0, np.minimum(np.abs(da), np.abs(db)), 0.0)
        ok = (c >= CONTRAST) & (np.abs(up - dn) <= AGREE * c)
        for i in np.flatnonzero(ok.sum(1) >= 0.85 * need):
            for x0, x1 in runs(ok[i], GAP):
                L = int(x1 - x0)
                if x0 > DIAL[0] * w and y[i] > DIAL[1] * h: continue
                if L < need or ok[i, x0:x1].mean() < 0.85: continue
                con = float(np.median(c[i, x0:x1][ok[i, x0:x1]])); see = 9.0; back = 9.0; ends = 0; q = max(8, L // 8)
                for inside, outside, nb in ((slice(x0, x0 + q), slice(max(0, x0 - m), x0), 0), (slice(x1 - q, x1), slice(x1, min(w, x1 + m)), 1)):
                    if outside.stop - outside.start < m // 2: see = 0.0; continue   # the run reaches the picture's edge: nothing to compare there
                    ends += 1; o = np.median(s[i, outside])
                    see = min(see, abs(float(o - np.median(s[i, inside]))) / con)                                   # the strip goes on past the end
                    back = min(back, abs(float(o - np.median((up[i, outside] + dn[i, outside]) / 2))) / con)       # and there the rows above / below have its colour
                P = np.pad(a[y[i]:y[i] + n], ((0, 0), (7, 7)), 'edge'); q15 = np.cumsum(np.pad(P, ((0, 0), (1, 0))), 1, dtype=np.float64)   # every row of the strip, 15 px means along it
                v = ((q15[:, 15:] - q15[:, :-15]) / 15)[:, x0:x1]; t = np.linspace(-1, 1, L); v = v - np.polynomial.polynomial.polyval(t, np.polynomial.polynomial.polyfit(t, v.T, 2))
                flat = float(np.median(np.percentile(v, 90, 1) - np.percentile(v, 10, 1))) / max(con, 100.0)
                out.append((L * con, dict(row=int(y[i]), rows=n, x0=int(x0), x1=int(x1), run=L, contrast=round(con, 1), see=round(see, 3), flat=round(flat, 3), back=round(back, 2), ends=ends)))
    return sorted(out, key=lambda t: -t[0])


def score(d):
    """<= 1 is a fault; how near a strip is to it"""
    return max(d['see'] / SEE, d['flat'] / FLAT, d['back'] / BACK) if d['ends'] else 99.0


def judge(a):
    found = strips(a); hit = [d for _, d in found if score(d) <= 1]
    return (hit[0] if hit else None), (min((d for _, d in found), key=lambda d: score(d)) if found else None)


def one(path):
    try: a = luma(path)
    except Exception as e: return path, None, None, 'unreadable: %s' % e
    if a.max() - a.min() < 8: return path, None, None, 'blank'
    hit, near = judge(a); return path, hit, near, ''


def text(d):
    return 'rows %d-%d, columns %d-%d (%d px), contrast %.1f levels, see-through %.2f, back %.2f, flat %.2f' % (d['row'], d['row'] + d['rows'] - 1, d['x0'], d['x1'] - 1, d['run'], d['contrast'], d['see'], d['back'], d['flat'])


def pictures(args, lo, clocks):
    out = []
    for p in args:
        for f in (sorted(glob.glob(os.path.join(p, '**', '*.png'), recursive=True)) if os.path.isdir(p) else [p]):
            c = re.search(r'clock(\d+)\.png$', f); c = int(c.group(1)) if c else None
            if c is not None and (c < lo or clocks and not any(abs(c - k) <= 5 for k in clocks)): continue
            out.append(f)
    return out


def plant(path):
    """the darkest long stretch of smoke against a lighter surrounding = where the strip goes; it gets the colour of the background beside it"""
    a = luma(path); h, w = a.shape; hit, _ = judge(a); res = [('clean', hit)]
    if hit: return res
    best = None; b = a[:, : w // 8 * 8].reshape(h, -1, 8).mean(2)
    for y in range(int(.12 * h), int(.36 * h), 6):
        r = b[y - 3:y + 9].mean(0); bg = np.percentile(r, 85); dark = r < bg - 30
        for x0, x1 in runs(dark, 1):
            if x0 > 6 and x1 < len(r) - 6 and (best is None or x1 - x0 > best[0]): best = (x1 - x0, y, x0 * 8, x1 * 8)
    if not best: return res + [('no smoke found', None)]
    _, y, x0, x1 = best; x0 -= 40; x1 += 40
    for n in (1, 2, 4):
        p = a.copy(); l, r = np.median(a[y:y + n, max(0, x0 - 30):x0]), np.median(a[y:y + n, x1:x1 + 30]); p[y:y + n, x0:x1] = np.linspace(l, r, x1 - x0)[None]
        d, _ = judge(p); res.append((n, d if d and abs(d['row'] - y) <= 2 else None))
    return res + [('at', (y, x0, x1))]


def main():
    ap = argparse.ArgumentParser(); ap.add_argument('pictures', nargs='+'); ap.add_argument('--row', type=int); ap.add_argument('--cols'); ap.add_argument('--plant', action='store_true')
    ap.add_argument('--min-clock', type=int, default=0); ap.add_argument('--clocks', default=''); ap.add_argument('--json'); ap.add_argument('--jobs', type=int, default=8); ap.add_argument('-v', action='store_true'); o = ap.parse_args()
    fs = pictures(o.pictures, o.min_clock, [int(x) for x in o.clocks.split(',') if x])
    if not fs: print('horizon_line: no pictures'); return 2
    if o.row is not None:
        a = luma(fs[0]); x0, x1 = (int(x) for x in o.cols.split(':')) if o.cols else (0, a.shape[1])
        for y in range(max(0, o.row - 8), min(a.shape[0], o.row + 9)): print('%s row %4d  mean %6.1f  min %5.0f  max %5.0f' % ('>' if y == o.row else ' ', y, a[y, x0:x1].mean(), a[y, x0:x1].min(), a[y, x0:x1].max()))
        return 0
    with ProcessPoolExecutor(min(o.jobs, len(fs))) as ex:
        if o.plant:
            bad = 0
            for f, r in zip(fs, ex.map(plant, fs)):
                at = dict((k, v) for k, v in r if k == 'at').get('at')
                line = ['picture itself ' + ('FAILS (not clean)' if r[0][1] else 'passes')] + ['%d row(s): %s' % (k, 'caught, ' + text(v) if v else 'NOT CAUGHT') for k, v in r if isinstance(k, int)]
                ok = not r[0][1] and at is not None and all(v for k, v in r if isinstance(k, int)); bad += not ok
                print('PLANT %s %s at %s\n    %s' % ('ok  ' if ok else 'BAD ', os.path.basename(f), at, '\n    '.join(line)))
            print('horizon_line --plant: %d picture(s), %s' % (len(fs), 'every planted strip caught: PASS' if not bad else '%d BAD: FAIL' % bad)); return 1 if bad else 0
        res = list(ex.map(one, fs))
    err = [r for r in res if r[3]]; hits = [r for r in res if r[1]]
    for f, hit, near, e in res:
        if e: print('  ??   %s: %s' % (f, e))
        elif hit: print('  FAIL %s: %s' % (f, text(hit)))
        elif o.v: print('  pass %s%s' % (f, ': nearest strip ' + text(near) if near else ': no strip'))
    print('horizon_line: %d picture(s), %d cut by a strip%s: %s' % (len(fs), len(hits), ', %d unreadable or blank' % len(err) if err else '', 'FAIL' if hits else 'INFRA' if len(err) == len(fs) else 'PASS'))
    if o.json: json.dump([dict(picture=f, hit=h, nearest=n, error=e) for f, h, n, e in res], open(o.json, 'w'), indent=1)
    return 1 if hits else 2 if len(err) == len(fs) else 0


if __name__ == '__main__': sys.exit(main())
