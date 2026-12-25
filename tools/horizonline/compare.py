#!/usr/bin/env python3
"""compare.py OLD NEW [--noise OLD2] [--sheet OUT.jpg] - ng2_horizonline: judges two rounds of fly.sh, on the machine that flew them (python3, numpy, PIL).

Per picture (scene and pose, scenes.py): the horizon_line verdict of both rounds; the widest cloud band ("cut": a sharp step that runs level in red - blue through >= 8 % of the
width, twice within 80 rows, with opposite signs); "px at
horizon": in the fixed far views, whose cut row is known, the columns cut there (old > new; >= 32 px = cut; clean pictures 0): horizon_line, which does not
know the row, misses some of those cuts; the mean difference of the whole picture (levels of 255); and the 120 x 120 px blocks that differ.
Smoke, waves and rain are random: with --noise OLD2 (the old package flown again) a block counts as changed only when NEW differs from BOTH old rounds by
more than 2 x what they differ from each other there (+ 3 levels), on block means and on 1/8 pictures. Without --noise all blocks over 6 levels are listed.
A cut in NEW = FAIL. A spray picture that differs everywhere by > 25 levels is a lightning flash in one round. Changes are listed, not judged: look at them (--sheet: old left, new right). Exit 0 no strip in NEW, 1 a strip in NEW, 2 pictures missing."""
import argparse, os, sys
from concurrent.futures import ProcessPoolExecutor as Pool
os.environ.setdefault('OPENBLAS_NUM_THREADS', '1')   # one maths thread per worker: 8 workers with full thread sets ran a 24 GB PC out of memory (24/12)
import numpy as np
from PIL import Image, ImageDraw
H = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, H)
import horizon_line as L, scenes
from sheet import pick
B = 120; STEP, WIDE = 6.0, 0.08   # bands(): levels of red - blue over 3 rows, share of the width
CUT = 6.0
HORIZON = {('day', 'far%d' % i): (285, 4) for i in (1, 2, 3, 4)} | {('night', 'far%d' % i): (285, 4) for i in (1, 2, 3, 4)} | {('day2', 'far5'): (365, 3)}   # (row, rows) of the old build's cut in the fixed views
SWAY = {('binoc', 'x4'): (380, 432, (2, 3)), ('binoc', 'x8'): (230, 400, (5, 6, 7, 8, 9, 10))}   # the ship pitches and the horizon with it: (first, last row, heights) searched, right of the scale and above the lamps
ROWS = {'binoc': 640}   # rows judged by horizon_line: the binoculars' own ruler (row 674) is a level line


def cut_at(a, y, n):
    """columns (px) in which the n rows from y differ by >= CUT levels, the same way, from the rows right above and right below, while those two agree
    (<= half of that) and the n rows are alike (<= a third of it); only stretches of 32 px and more count (sea texture gives single specks)"""
    k = 8; b = a[y - 3:y + n + 3, : a.shape[1] // k * k].reshape(n + 6, -1, k).mean(2); r = b[3:3 + n]; s = r.mean(0); u = b[0:2].mean(0); d = b[n + 4:n + 6].mean(0)
    A, D = s - u, s - d; c = np.minimum(np.abs(A), np.abs(D)); m = (c >= CUT) & (A * D > 0) & (np.abs(u - d) <= .5 * c) & (r.max(0) - r.min(0) <= c / 3)
    return sum((x1 - x0) * k for x0, x1 in L.runs(m, 1) if x1 - x0 >= 4)
def level(a, pose):
    """(px cut at the pose's known horizon row, the most at any of 28 control places 20..60 rows above it): without a cut both are about the same"""
    if pose in SWAY: y0, y1, N = SWAY[pose]; return max(cut_at(a[:, 464:1560], y, m) for y in range(y0, y1) for m in N), 0
    y0, n0 = HORIZON[pose]; return max(cut_at(a, y0 + e, m) for e in (-1, 0, 1) for m in (n0, n0 + 1)), max(cut_at(a, y0 + e, m) for e in range(-60, -19, 3) for m in (n0, n0 + 1))


def bands(p):
    """level cut through a cloud: (first row, rows, columns, first column) of the widest pair of level steps, or None. Judged on red - blue: cloud and the
    haze behind it are equally bright (steps of 1..4 levels) and differ in colour (18..22 levels, 24.12 old build)."""
    a = np.asarray(Image.open(p).convert('RGB')).astype(np.float32); a = a[..., 0] - a[..., 2]; h, w = a.shape; k = 16
    s = a[:, : w // k * k].reshape(h, -1, k).mean(2); d = s[3:] - s[:-3]; e = {1: [], -1: []}   # d[y]: row y+3 less row y
    for g in e:
        for y in np.flatnonzero((d * g > STEP).sum(1) * k >= WIDE * w): e[g] += [(int(y) + 2, x0, x1) for x0, x1 in L.runs(d[y] * g > STEP, 1) if (x1 - x0) * k >= WIDE * w]
    best = None
    for g in e:
        for y, x0, x1 in e[g]:
            for y2, u0, u1 in e[-g]:
                n = (min(x1, u1) - max(x0, u0)) * k
                if 14 <= y2 - y <= 80 and n >= WIDE * w and (best is None or n > best[2]): best = (y, y2 - y, n, max(x0, u0) * k)
    return best


def one(j):
    s, n, po, pn, p2 = j; r = dict(scene=s, pose=n); I = {}
    for t, p in (('old', po), ('new', pn), ('old2', p2)):
        if not p: continue
        try: a = L.luma(p)
        except Exception as e: r['bad'] = '%s: %s' % (t, e); return r
        hit, _ = L.judge(a[: ROWS.get(s, a.shape[0])]); r[t] = ('strip %d+%d x%d-%d' % (hit['row'], hit['rows'], hit['x0'], hit['x1'])) if hit else 'ok'
        r[t + '_band'] = bands(p) if s == 'cloud' else None; h, w = a.shape; I[t] = a[: h // 8 * 8, : w // 8 * 8].reshape(h // 8, 8, -1, 8).mean((1, 3)); I[t + 'f'] = a
        if (s, n) in HORIZON or (s, n) in SWAY: r[t + '_px'] = level(a, (s, n))
    q = B // 8; h, w = I['old'].shape; bl = lambda d: d[: h // q * q, : w // q * q].reshape(h // q, q, -1, q).mean((1, 3))
    dn = np.abs(I['newf'] - I['oldf']); r['diff'] = float(dn.mean()); D = bl(np.abs(I['new'] - I['old']))
    if 'old2' in I:
        N = bl(np.abs(I['old2'] - I['old'])); D2 = bl(np.abs(I['new'] - I['old2'])); r['noise'] = float(np.abs(I['old2f'] - I['oldf']).mean()); ch = np.minimum(D, D2) > 2 * N + 3
    else: ch = D > 6
    o = np.argsort(-(D * ch), None)[: int(ch.sum())]; r['nblocks'] = int(ch.sum()); r['of'] = int(ch.size)
    r['where'] = ' '.join('(%d,%d)%+.0f' % (i % D.shape[1] * B, i // D.shape[1] * B, bl(I['new'] - I['old']).flat[i]) for i in o[:4])
    return r


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter); ap.add_argument('old'); ap.add_argument('new'); ap.add_argument('--noise'); ap.add_argument('--sheet'); ap.add_argument('--jobs', type=int, default=16)
    o = ap.parse_args(); J = []; miss = []
    for s in scenes.SCENES:
        P = {t: {n: p for n, _, _, p in pick(t, s)} for t in (o.old, o.new, o.noise) if t}
        for n, _ in scenes.shots(s):
            a, b, c = P[o.old].get(n), P[o.new].get(n), P[o.noise].get(n) if o.noise else None
            if a and b and (c or not o.noise): J.append((s, n, a, b, c))
            else: miss.append(s + '/' + n)
    with Pool(o.jobs) as ex: R = list(ex.map(one, J))
    f = lambda b: '-' if not b else 'cut %d+%d %dpx' % b[:3]; bad = [r for r in R if 'bad' in r]; R = [r for r in R if 'bad' not in r]
    print('%-6s %-6s %-22s %-22s %-13s %6s %6s %-8s %s' % ('scene', 'pose', o.old, o.new, 'px at horizon', 'diff', 'noise', 'changed', 'where (x,y)levels'))
    for r in R: print('%-6s %-6s %-22s %-22s %-13s %6.2f %6s %3d/%-4d %s' % (r['scene'], r['pose'], f(r['old_band']) if r['old_band'] else r['old'], f(r['new_band']) if r['new_band'] else r['new'], '%d > %d' % (r['old_px'][0], r['new_px'][0]) if 'old_px' in r else '-', r['diff'], '%.2f' % r['noise'] if 'noise' in r else '-', r['nblocks'], r['of'], r['where']))
    if o.sheet and J:
        S = Image.new('RGB', (1610, 454 * len(J)))
        for i, j in enumerate(J):
            for k in (0, 1): im = Image.open(j[2 + k]).convert('RGB').resize((800, 450), Image.LANCZOS); ImageDraw.Draw(im).text((250, 6), '%s %s %s' % ((o.old, o.new)[k], j[0], j[1]), fill=(255, 255, 0)); S.paste(im, (810 * k, 454 * i))
        S.save(o.sheet, quality=82)
    cut = lambda r, t: r[t] != 'ok' or bool(r[t + '_band']) or r.get(t + '_px', (0, 0))[0] >= 32; so = sum(cut(r, 'old') for r in R); sn = sum(cut(r, 'new') for r in R); rc = 2 if miss or bad or not R else 1 if sn else 0
    print('compare: %d pictures, cut in %s: %d, cut in %s: %d%s: %s' % (len(R), o.old, so, o.new, sn, '; missing or unreadable ' + ' '.join(miss + [r['scene'] + '/' + r['pose'] for r in bad]) if miss or bad else '', ('PASS', 'FAIL', 'INFRA')[rc]))
    return rc


if __name__ == '__main__': sys.exit(main())
