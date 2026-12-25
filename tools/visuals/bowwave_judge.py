"""bowwave_judge.py RUN [-v] - the bow waves of a fast, a slow and a resting ship, destroyer and battleship, in one run folder of either platform. One line PASS /
FAIL / INCONCLUSIVE. The flight: bowwave_tail.lua (jobs BW_BOW_*), 1920 x 1080 burst pictures. Judged are the views 'above' (camera over the stem, looking down, parented
to the hull: the picture is a chart of the bow) of the ships dd / bb (fast), ddslow / bbslow, rest. No spray particles: job INI heel.spray=0 sea_fx.green_water=0.
White water = brighter than 2.2 x the open sea of the picture, neither green nor blue; box round the bow without the deck (the game's own white sprite at the stem lies
within 2 % of the picture's width of the deck: left out). Median over the pictures of a view; m^2 per metre of beam, so one gate serves both classes.
 even   the largest closed white patch without any texture (spread of the brightness < 5 % over 0.9 m)          <= EVEN
 crease the longest step of brightness with even white on both sides (before 25.12: the edge of the ship's own shadow on the sheet), m per m of beam   <= CREASE
 ahead  white water ahead of the ship: a bow wave starts at the stem                                           <= AHEAD
 grain  spread of the brightness inside the white over 1.5 m, share of its mean: torn foam                      >= GRAIN (destroyer only: from
        130 m over the battleship a pixel is 0.16 m, the finest lace is lost: 0.14 .. 0.20 before, 0.17 .. 0.31 after; 9 = no patch to measure)
 amount white water beside the bow: fast >= LEAST; the slow ship <= SLOW of the fast one; the ship at rest <= REST of it (a storm's whitecaps drift through its view)
 bar    the water that peels off the stem (BowParticle, Effects[371] / [372]), from the views 'side' and 'low' of the fast ships: share of the box along the hull behind
        the stem that is brighter than GLOW x the brightest tenth of the foam seen from above                    <= BAR
        plant: the game's own splash_orrhullam*.pes (job without save/) in the storm: 14 % (dd) and 7 % (bb), ours 0. (dd and bb both use 371.) On the calm sunny sea it cannot fail: the sun lights
        the foam to 210 .. 235 of 255, as white as the bar; there look at the pictures
The sea of 8c47ad683 is the plant: storm (IJN23) and calm (IJN17), both ships fail even and ahead, the destroyer grain too; crease in the storm on both."""
import glob, os, re, sys
import numpy as np
from PIL import Image
EVEN, CREASE, AHEAD, GRAIN, LEAST, SLOW, REST = 0.3, 0.15, 2.0, 0.16, 0.8, 0.6, 0.5
GLOW, BAR = 1.45, 0.005
STEM = {('dd', 'side'): (.28, .60, .70, .66), ('dd', 'low'): (.22, .50, .72, .68), ('bb', 'side'): (.45, .55, .74, .68), ('bb', 'low'): (.45, .60, .70, .72)}   # box: left, top, right, bottom
BEAM = {'dd': 10.4, 'bb': 39.0}; HIGH = {'dd': 62.0, 'bb': 130.0}              # m; camera above the water (BW.views 'above')
SPAN = 0.65                                                                  # height of the picture on the water / height of the camera (36 degrees)
HULL = {'dd': ((.64, .0), (.665, .012), (.76, .024), (.88, .036), (1.0, .048)), 'bb': ((.515, .02), (.54, .026), (.60, .032), (.77, .042), (1.0, .062))}   # deck: row, half width


def box_mean(a, r):
    p = np.pad(a, ((r + 1, r), (r + 1, r)), mode='edge').astype(np.float64).cumsum(0).cumsum(1); k = 2 * r + 1
    return (p[k:, k:] - p[:-k, k:] - p[k:, :-k] + p[:-k, :-k]) / (k * k)


def spread(l, r):
    m = box_mean(l, r); return np.sqrt(np.maximum(box_mean(l * l, r) - m * m, 0)) / np.maximum(m, 1e-3)


def patches(mask):
    """4-connected patches: (cells, rows, columns)"""
    seen = ~mask; H, W = mask.shape; out = [(0, 0, 0)]
    for y, x in zip(*np.nonzero(mask)):
        if seen[y, x]: continue
        seen[y, x] = True; st = [(y, x)]; c = []
        while st:
            a, b = st.pop(); c.append((a, b))
            for u, v in ((a + 1, b), (a - 1, b), (a, b + 1), (a, b - 1)):
                if 0 <= u < H and 0 <= v < W and not seen[u, v]: seen[u, v] = True; st.append((u, v))
        c = np.array(c); out.append((len(c), int(np.ptp(c[:, 0])) + 1, int(np.ptp(c[:, 1])) + 1))
    return out


def picture(path, k):
    im = np.asarray(Image.open(path).convert('RGB').reduce(2), np.float32); H, W = im.shape[:2]; m = HIGH[k] * SPAN / H; b = BEAM[k]
    l = im.mean(2); white = (l > 2.2 * np.median(l)) & (im.max(2) - im.min(2) < 0.25 * l + 6)
    y, x = (np.arange(H) + .5) / H, abs((np.arange(W) + .5) / W - .5); top = HULL[k][0][0]
    hw = np.interp(y, [a for a, _ in HULL[k]], [w for _, w in HULL[k]]) + .022
    hull = (x[None] < hw[:, None]) & (y[:, None] > top - .01); box = (x[None] < .13) & (y[:, None] > .3) & ~hull; w = white & box
    sp = spread(l, max(1, round(.45 / m))); even = w & (sp < .05)
    s = 4; step = np.zeros_like(w); e = white & (spread(l, 2) < .04)
    for ax in (0, 1):                                                        # even white on both sides, 4 pixels away, and a step of 10 % between them
        p, q = np.roll(l, s, ax), np.roll(l, -s, ax); step |= np.roll(e, s, ax) & np.roll(e, -s, ax) & (abs(p - q) > .1 * np.maximum(p, q))
    crease = max(max(r, c) for _, r, c in patches(step & box)); core = w & (box_mean(white.astype(np.float32), max(1, round(.75 / m))) > .6)
    beside = w & (y[:, None] > top + .03) & (x[None] < (hw + .06)[:, None])
    return dict(even=max(n for n, _, _ in patches(even)) * m * m / b, crease=crease * m / b, ahead=(w & (y[:, None] < top - .01)).sum() * m * m / b,
                grain=float(np.median(spread(l, max(1, round(.75 / m)))[core])) if core.sum() > 50 else 9.0, amount=beside.sum() * m * m / b,
                foam=float(np.percentile(l[w & (x[None] > .06)], 90)) if (w & (x[None] > .06)).sum() > 50 else 0.0)


def bar(path, box, foam):
    l = np.asarray(Image.open(path).convert('RGB').reduce(2), np.float32).mean(2); H, W = l.shape; a, b, c, d = box
    return float((l[int(b * H):int(d * H), int(a * W):int(c * W)] > GLOW * foam).mean())


def main(d, verbose=False):
    name = os.path.basename(os.path.normpath(d)); log = ''.join(open(p, encoding='utf-8', errors='replace').read() for n in ('engine.log', 'guest64.log') for p in glob.glob(os.path.join(d, n)) + glob.glob(os.path.join(d, 'run', n)))
    inc, bad, facts = [], [], []
    if 'MISSION loaded' not in log: inc.append('mission not loaded')
    if re.search(r'BW ERROR|[Ll]ua error|LUA ERR', log): bad.append('Lua error')
    if re.search(r'guest fault|STOP:', log): bad.append('guest fault')
    env = ''.join(open(p).read() for p in glob.glob(os.path.join(d, 'job.env')) + glob.glob(os.path.join(d, 'job', 'job.env')))
    if 'ocean_v5_debug' in env: inc.append('pictures of a debug term')
    speed = {}
    for t, n, v in re.findall(r'BW t (\d+) (\w+) at \S+ \S+ ([\d.]+) m/s', log): speed.setdefault(n, []).append((float(t), float(v)))
    shots = [(int(re.search(r'clock(\d+)', p)[1]) / 10, p) for p in sorted(glob.glob(os.path.join(d, 'shots', '*clock*.png')))]; R = {}
    for t, n, u in dict.fromkeys(re.findall(r'BW pose \d+ t ([\d.]+) (\w+) above until ([\d.]+): true', log)):
        P = [picture(p, 'bb' if n.startswith('bb') else 'dd') for c, p in shots if float(t) + 1 <= c < float(u) - .05]
        if len(P) < 2: continue
        R[n] = {q: float(np.median([p[q] for p in P if p[q] < 9] or [9.0])) if q == 'grain' else float(np.median([p[q] for p in P])) for q in P[0]}; R[n]['v'] = min(speed.get(n, [(0, 0)]), key=lambda s: abs(s[0] - float(t)))[1]
        if verbose: print(n, '%.1f m/s' % R[n]['v'], {q: round(v, 2) for q, v in R[n].items()}, len(P), 'pictures')
    for n, view, t, u in dict.fromkeys((n, v, t, u) for t, n, v, u in re.findall(r'BW pose \d+ t ([\d.]+) (dd|bb) (side|low) until ([\d.]+): true', log)):
        P = [p for c, p in shots if float(t) + 1 <= c < float(u) - .05]
        if len(P) >= 2 and R.get(n, {}).get('foam'): R[n]['bar'] = max(R[n].get('bar', 0.0), float(np.median([bar(p, STEM[n, view], R[n]['foam']) for p in P])))
    miss = [n for n in ('dd', 'bb', 'ddslow', 'bbslow', 'rest') if n not in R]
    if miss: inc.append('no pictures from above of ' + ' '.join(miss))
    for n, least in (('dd', 15), ('bb', 8)):
        if n in R and R[n]['v'] < least: inc.append('%s ran only %.1f m/s' % (n, R[n]['v']))
    if not inc:
        for n in ('dd', 'bb'):
            r = R[n]
            if r['even'] > EVEN: bad.append('%s: an even white sheet of %.0f m^2 (gate %.0f)' % (n, r['even'] * BEAM[n], EVEN * BEAM[n]))
            if r['crease'] > CREASE: bad.append('%s: a hard crease of %.1f m in it (gate %.1f)' % (n, r['crease'] * BEAM[n], CREASE * BEAM[n]))
            if r['ahead'] > AHEAD: bad.append('%s: %.0f m^2 of white ahead of the ship (gate %.0f)' % (n, r['ahead'] * BEAM[n], AHEAD * BEAM[n]))
            if n == 'dd' and r['grain'] < GRAIN: bad.append('%s: foam without texture (%.2f < %.2f)' % (n, r['grain'], GRAIN))
            if r.get('bar', 0) > BAR: bad.append('%s: a glowing bar along the stem, %.1f %% of its box brighter than %.2f x the foam (gate %.1f %%)' % (n, 100 * r['bar'], GLOW, 100 * BAR))
            if r['amount'] < LEAST: bad.append('%s: hardly any white water at %.0f m/s (%.1f < %.1f)' % (n, r['v'], r['amount'], LEAST))
            for o, g in ((n + 'slow', SLOW), ('rest', REST)):
                if (n, o) != ('bb', 'rest') and R[o]['amount'] > g * r['amount']: bad.append('%s at %.0f m/s has %.0f %% of the white water of %s (gate %.0f %%)' % (o, R[o]['v'], 100 * R[o]['amount'] / max(r['amount'], 1e-6), n, 100 * g))
    for n in R: facts.append('%s %.0f m/s: even %.2f crease %.2f ahead %.1f amount %.2f' % ((n,) + tuple(R[n][q] for q in ('v', 'even', 'crease', 'ahead', 'amount'))) + (' grain %.2f' % R[n]['grain'] if R[n]['grain'] < 9 else '') + (' bar %.2f%%' % (100 * R[n]['bar']) if 'bar' in R[n] else ''))
    v = 'INCONCLUSIVE' if inc else 'FAIL' if bad else 'PASS'
    print('BOWWAVE %s %s | %s | %s' % (v, name, '; '.join(inc + bad) or 'torn foam from the stem on, no sheet, no crease, more with speed, none at rest', '; '.join(facts))); return {'PASS': 0, 'FAIL': 1}.get(v, 2)


if __name__ == '__main__':
    sys.exit(main(sys.argv[1], '-v' in sys.argv))
