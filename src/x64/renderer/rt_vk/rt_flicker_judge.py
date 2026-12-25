r"""rt_flicker_judge.py RUNS_DIR - verdict of rt_flicker_game.sh: RUNS_DIR/<variant>[_N]/flicker.json (flicker_frames.py --json; t2 = mean temporal
2nd difference of 8-bit luma on a box). Every RT level must flicker no more than RT off, within the noise from run to run:
  s     = pooled relative standard deviation of the base repeats (of ln t2, over the boxes; dof = boxes * (repeats - 1))
  limit = geometric mean of base * exp(t99(dof) * s * sqrt(1 + 1 / repeats))   (one-sided 99 % prediction limit of one more base run)
At least 2 base runs, all with a burst; a level with several runs is judged by its geometric mean.
Plant: the first base burst with a checker that flips every frame on 3 % of the quietest box's pixels (flicker_frames.planted) takes the place of the
RT level: it must fail the same limits. Second plant: the first frame repeated (a picture that stands still) must be refused as "no picture": 23.12 a
package without its shaders drew white frames, t2 0.000 on every box, and that had passed.
Prints a table, 'RT FLICKER GAME PASS|FAIL', 'RT FLICKER GAME PLANT CAUGHT|MISSED'; exit 0 = PASS + CAUGHT."""
import glob, json, math, os, sys

T99 = {1: 31.82, 2: 6.965, 3: 4.541, 4: 3.747, 5: 3.365, 6: 3.143, 7: 2.998, 8: 2.896, 9: 2.821, 10: 2.764, 12: 2.681, 15: 2.602, 20: 2.528, 30: 2.457}


def t99(d): return T99[max(k for k in T99 if k <= d)]


def limits(base):
    """base: list of {box: t2}; -> {box: (mean, limit)}, s, dof"""
    n = len(base); boxes = list(base[0]); g, ss = {}, 0.0
    for b in boxes:
        x = [math.log(max(r[b], 1e-3)) for r in base]; m = sum(x) / n; g[b] = m; ss += sum((v - m) ** 2 for v in x)
    dof = len(boxes) * (n - 1); s = math.sqrt(ss / dof); k = math.exp(t99(dof) * s * math.sqrt(1 + 1 / n))
    return {b: (math.exp(g[b]), math.exp(g[b]) * k) for b in boxes}, s, dof


def over(r, L): return ['%s %.3f > %.3f' % (b, r[b], L[b][1]) for b in L if r[b] > L[b][1]]


def dead(result):
    """boxes that show no living picture: ships at rest still bob and the 8-bit luma of a rock moves by ~0.04 a frame; 0 = frozen, white or black"""
    return ['%s (t2 %.3f, mean luma %.0f)' % (b, x['t2'], x['mean']) for b, x in result.items() if x['t2'] < 0.005 or not 2 < x['mean'] < 250]


def main():
    d = sys.argv[1]; runs = {}
    for f in sorted(glob.glob(os.path.join(d, '*', 'flicker.json'))):
        j = json.load(open(f)); v = os.path.basename(os.path.dirname(f)); r = j['result']
        if any(x is None for x in r.values()): print('RT FLICKER GAME FAIL: %s has a box without ship pixels' % v); return 1
        if dead(r): print('RT FLICKER GAME FAIL: %s has no picture: %s' % (v, ', '.join(dead(r)))); return 1
        runs[v] = dict(t2={b: x['t2'] for b, x in r.items()}, spark={b: x['spark'] for b, x in r.items()}, frames=j['frames'], boxes=j['boxes'])
    asked = [os.path.basename(p) for p in glob.glob(os.path.join(d, '*')) if os.path.isdir(p)]
    lost = sorted(set(asked) - set(runs)); level = lambda v: v.split('_')[0]
    base = [runs[v]['t2'] for v in runs if level(v) == 'base']; rt = {}
    for v in runs:
        if level(v) != 'base': rt.setdefault(level(v), []).append(runs[v]['t2'])
    if len(base) < 2 or not rt or lost: print('RT FLICKER GAME FAIL: %d base runs (2 needed), %d RT levels, no burst from: %s' % (len(base), len(rt), ' '.join(lost) or '-')); return 1
    L, s, dof = limits(base); boxes = list(L)
    print('%-9s %6s  %s' % ('t2(spark)', 'frames', ' '.join('%15s' % b for b in boxes)))
    for v in sorted(runs): print('%-9s %6d  %s' % (v, runs[v]['frames'], ' '.join('%7.3f(%5.2f%%)' % (runs[v]['t2'][b], runs[v]['spark'][b]) for b in boxes)))
    print('%-9s %6s  %s' % ('limit', '', ' '.join('%7.3f        ' % L[b][1] for b in boxes)) + '  (base noise %.1f %%, dof %d)' % (s * 100, dof))
    bad = []
    for l, rr in sorted(rt.items()):
        m = {b: math.exp(sum(math.log(max(r[b], 1e-3)) for r in rr) / len(rr)) for b in boxes}; o = over(m, L)
        print('%-9s %s  x base: %s' % (l, 'FAIL' if o else 'ok  ', ' '.join('%s %.2f' % (b, m[b] / L[b][0]) for b in boxes)))
        if o: bad.append('%s (%s)' % (l, ', '.join(o)))
    print('RT FLICKER GAME %s%s' % ('FAIL: ' if bad else 'PASS', '; '.join(bad)))
    import flicker_frames as ff
    P = []
    for v in sorted(runs):
        if level(v) == 'base' and not P: P = ff.frames(os.path.join(d, v, 'shots')); bx = runs[v]['boxes']
    caught = False
    if len(P) >= 3:
        P = P[:40]; b0 = min(boxes, key=lambda b: L[b][0]); box = tuple(bx[b0]); q = ff.planted(P, box); r = ff.measure(q, {b0: box})[b0]; o = over({b0: r['t2']}, {b0: L[b0]}); import shutil; shutil.rmtree(os.path.dirname(q[0][1]), ignore_errors=True)
        still = dead(ff.measure([P[0]] * 5, {b0: box})); caught = bool(o) and bool(still)
        print('RT FLICKER GAME PLANT %s (flipping checker on %s of a base burst: t2 %.3f, limit %.3f; picture that stands still: %s)' % ('CAUGHT' if caught else 'MISSED', b0, r['t2'], L[b0][1], 'refused' if still else 'NOT refused'))
    else: print('RT FLICKER GAME PLANT MISSED: no base burst kept')
    return 0 if caught and not bad else 1


if __name__ == '__main__': sys.exit(main())
