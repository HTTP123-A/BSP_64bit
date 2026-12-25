"""sky_judge.py - judges the fixed sky views of a flight (fly_sky.sh). Runs on the A40 (numpy, PIL, scipy) or anywhere with them.

  sky_judge.py RUN [--ref BEFORE_RUN] [--v] [--json F]      a changed (cloudy) sky. BEFORE_RUN = the stock flight of the same mission: the numbers are printed beside it,
        and a strip / line / haze / seam that the stock pictures have in the same view, at least as strong, is named but not counted
  sky_judge.py RUN --same REF --noise REF REF2 [--v]        a clear mission that must NOT have changed: RUN against REF inside the noise of the repeat REF / REF2
  sky_judge.py --perf RUN [RUN ..]                          GPU times of PERF=1 flights (gpu.csv): sky group and whole frame per view, then the spread over the runs of one name
  sky_judge.py --plant RUN                                  one planted fault per rule, painted into the pictures / written into the log of RUN; exit 0 = the untouched run
                                                            passes the rule and the fault is caught, for every rule
One line per rule, then PASS / FAIL / INCONCLUSIVE (exit 0 / 1 / 2). Brightness = luma 0..255 of the finished picture. Rules (limits: LIM, measured on the stock pictures of
Samar, Komandorski, Indochina, Okinawa, 25.12.2026):
  strip    no thin level strip cuts smoke, cloud or land at the horizon (tools/horizonline/horizon_line.py), views a b c1 d f
  line     no light or dark line along the sea's far edge: rows within 1.5 % of the horizon lighter than both sides (2.5 % away) or darker than both, view f
  haze     the sea's far edge goes into the colour of the sky above it (stock Komandorski fails: a grey sheet with a hard edge at 1500 m): colour step across the horizon, views f (low) and c1 (1500 m)
  ship     no bright ship under a dark sky: ship (80th percentile of its pixels) / sky, view b (lit side); the same for the sea: sea / sky, views b f
  repeat   the sky does not repeat: highest second peak of the autocorrelation of its fine structure, views a b f e1 e2
  seam     no straight step or line across the sky (box edges, roof joints), views e1 e2 (any direction) and b f c1 (upright
           +- 18 deg only: the roof's edge lies 35 deg up, above these views, and cloud layers along the horizon are straight by nature: stock Java Sea 1.87)
  missing  sky there: not one flat colour, not black, no magenta, no black (a missing sky file = the game's
           white ERROR letters on black, NO log line: seen in the planted flight PL_USN16), all views
  clouds   (scenes with our skies sky_201..203 only) the sky has clouds: fine structure, middle one of the views a b f e1 e2, in levels. The flights L1_* of
           25.12 with the layer's 256 texel stand-in skies are the real fault: a smooth grey gradient that every other rule let through
  log      loaded, all views taken, no Lua error, STOP, guest fault, missing texture / cube, shader cache miss; sky and cube
           files that the flown scene names are there, ours in full size (skyfiles.txt of sky_run.sh)
  same     (--same) mean difference of each view, whole picture and sky part, <= 1.5 x repeat noise + 0.4 levels (sky part + 0.15: the sky of two
           flights is equal to 0.00 .. 0.04 levels, 0.4 in rain)
Not judged: whether it is beautiful, whether clouds hide targets, bands of the 8 bit output. A person looks at every picture (sheet.py)."""
import json, os, re, sys
from concurrent.futures import ProcessPoolExecutor
for _k in ('OPENBLAS_NUM_THREADS', 'OMP_NUM_THREADS'): os.environ.setdefault(_k, '1')
import numpy as np
from PIL import Image
from scipy import ndimage as nd
HERE = os.path.dirname(os.path.abspath(__file__)); sys.path[:0] = [HERE, os.path.join(HERE, '..', 'horizonline')]
import horizon_line

VIEWS = ['a', 'b', 'c1', 'c2', 'd', 'f', 'e1', 'e2']; W3 = np.array([.299, .587, .114], np.float32)
SKYROWS = dict(a=.45, b=.55, c1=.40, c2=.12, d=.40, f=.58, e1=1.0, e2=1.0)   # share of the picture from the top that is sky only
HOR = .650    # horizon row of the low views (pitch 6, vertical field of view 38.6 degrees)
VERB = '--v' in sys.argv
LIM = dict(line=9.0, haze=30.0, ship=1.10, sea=.80, repeat=.55, seam=1.0, same_k=1.5, clouds=3.0, same_add=.4, same_sky=.15)


def text(d, n):
    for p in (os.path.join(d, 'run', n), os.path.join(d, n)):
        if os.path.isfile(p): return open(p, encoding='utf-8', errors='replace').read()
    return ''


def load(d, v):
    p = os.path.join(d, 'shots', v + '.png')
    return np.asarray(Image.open(p).convert('RGB'), np.float32) if os.path.isfile(p) else None


def small(a, h=540):
    if a.shape[0] == h: return a
    return np.asarray(Image.fromarray(np.uint8(np.clip(a, 0, 255))).resize((a.shape[1] * h // a.shape[0], h), Image.BOX), np.float32)


def sky(a, v): return a[:int(a.shape[0] * SKYROWS[v])]


def ship_mask(a):
    """pixels right of the middle that differ from the same rows left of it: largest connected piece"""
    H, W = a.shape[:2]; y0, y1 = int(.30 * H), int(.92 * H); L = a[y0:y1]; bg = L[:, :int(.33 * W)]
    m = np.median(bg, 1, keepdims=True); s = np.percentile(np.abs(bg - m), 95, 1, keepdims=True)
    far = (np.abs(L - m) > s * 1.3 + 9).any(2); far[:, :int(.42 * W)] = False
    lab, n = nd.label(nd.binary_closing(nd.binary_opening(far, iterations=1), iterations=3))
    if not n: return None
    k = 1 + int(np.argmax(nd.sum(far, lab, range(1, n + 1)))); out = np.zeros((H, W), bool); out[y0:y1] = (lab == k) & far
    return out if out.sum() > .004 * H * W else None


def r_strip(P):
    bad = []
    for v in ('a', 'b', 'c1', 'd', 'f'):
        hit, _ = horizon_line.judge(np.round(P[v] @ W3))
        if hit: bad.append('%s: %s' % (v, horizon_line.text(hit)))
    return (len(bad), 0, not bad, '; '.join(bad) or 'no strip')


def stock_land(P, Q):
    """True when each strip of P lies on something the stock flight Q shows at the same place with the same fine detail (trees and beach of a flat island, Samar view d), not on haze"""
    n = 0
    for v in ('a', 'b', 'c1', 'd', 'f'):
        hit = horizon_line.judge(np.round(P[v] @ W3))[0]
        if not hit: continue
        if P[v].shape != Q[v].shape: return False
        for h in re.findall(r'rows (\d+)-(\d+), columns (\d+)-(\d+)', horizon_line.text(hit)):
            y0, y1, x0, x1 = map(int, h); n += 1; k = y1 - y0 + 1
            p, q = (l - nd.gaussian_filter1d(l, max(6, k / 2), axis=1) for l in (a[max(0, y0 - k // 2):y1 + 1, x0:x1 + 1] @ W3 for a in (P[v], Q[v])))
            if VERB: print('  land %s: detail %.2f stock %.2f, same %.2f' % (v, p.std(), q.std(), np.corrcoef(p.ravel(), q.ravel())[0, 1]))
            if min(p.std(), q.std()) < .8 or np.corrcoef(p.ravel(), q.ravel())[0, 1] < .5: return False
    return n > 0


def rows_f(P):
    a = P['f'] if P['f'].shape[0] <= 1080 else small(P['f'], 1080); m = np.median(a[:, int(.05 * a.shape[1]):int(.95 * a.shape[1])], 1); H = len(m)
    lum = m @ W3; y0, y1 = int((HOR - .02) * H), int((HOR + .03) * H); s = nd.gaussian_filter1d(lum, max(.6, H / 1080)); y = y0 + int(np.argmin(np.diff(s)[y0:y1]))
    return m, lum, y      # y = the steepest fall of brightness near the horizon = the sea's far edge


def r_line(P):
    m, l, y = rows_f(P); H = len(l); q = int(.015 * H); k = int(.025 * H); t = l[y - q:y + q]; up, dn = l[y - k], l[y + k]
    hi, lo = t.max() - max(up, dn), min(up, dn) - t.min(); v = float(max(hi, lo)); return (v, LIM['line'], v <= LIM['line'], 'light %.1f dark %.1f at row %d' % (hi, lo, y))


def r_haze(P):
    m, l, y = rows_f(P); H = len(l); k = max(2, round(.004 * H)); f = max(float(np.abs(m[q - 2 * k:q - k].mean(0) - m[q + k:q + 2 * k].mean(0)).max()) for q in range(y - 3, y + 4))   # +- 3 rows: the edge found may differ by a row between flights
    up = max(float(l[q + k:q + 2 * k].mean() - l[q - 2 * k:q - k].mean()) for q in range(int((HOR - .02) * H), int((HOR + .03) * H))); f = max(f * 2 / 3, 3 * up)   # a dark sea is normal (stock steps 22 .. 40): 45 levels allowed; a sea brighter than the sky: 10
    c = np.median(P['c1'] if P['c1'].shape[0] <= 1080 else small(P['c1'], 1080), 1); j = H // 2; g = max(float(np.abs(c[i - 4 * k:i - 2 * k].mean(0) - c[i + 2 * k:i + 4 * k].mean(0)).max()) for i in range(j - 4 * k, j + 4 * k)); v = max(f, g)
    return (v, LIM['haze'], v <= LIM['haze'], 'colour step across the horizon f %.1f c1 %.1f (f: 2/3 of the step, or 3 x the levels by which the sea is brighter than the sky)' % (f, g))


def r_ship(P):
    a = P['b']; m = ship_mask(a); s = float(np.median(sky(a, 'b') @ W3))
    if m is None: return (float('nan'), LIM['ship'], None, 'no ship found in view b')
    v = float(np.percentile((a @ W3)[m], 80)) / max(s, 1); return (v, LIM['ship'], v <= LIM['ship'], 'ship %.0f / sky %.0f, %d ship pixels' % (v * s, s, m.sum()))


def r_sea(P):
    o = []
    for v in ('b', 'f'): a = P[v] @ W3; H = a.shape[0]; o.append(float(np.median(a[int(.75 * H):, :a.shape[1] * 2 // 5]) / max(1, np.median(sky(a, v)))))
    return (max(o), LIM['sea'], max(o) <= LIM['sea'], 'sea / sky b %.2f f %.2f' % tuple(o))


def repeat1(a):
    """highest lone autocorrelation peak of the sky's structure at shifts over 8 % of the width"""
    L = small(a, a.shape[0] * 480 // a.shape[1]) @ W3; h, w = L.shape; yy, xx = np.mgrid[-1:1:h * 1j, -1:1:w * 1j]; A = np.stack([xx ** i * yy ** j for i in range(5) for j in range(5 - i)], -1).reshape(-1, 15)
    L = L - (A @ np.linalg.lstsq(A, L.ravel(), rcond=None)[0]).reshape(h, w); d = L - nd.gaussian_filter(L, w / 14); sd = float(d.std()); d = np.clip(d, -3 * sd, 3 * sd)
    if sd < .8: return 0.0, sd
    m = np.ones_like(d); S = (2 * h, 2 * w); F, M, Q = np.fft.rfft2(d, S), np.fft.rfft2(m, S), np.fft.rfft2(d * d, S)
    ac = np.fft.irfft2(F * F.conj(), S); e1 = np.fft.irfft2(Q * M.conj(), S); e2 = np.fft.irfft2(M * Q.conj(), S); n = np.fft.irfft2(M * M.conj(), S)
    r = np.where(n > .4 * h * w, ac / np.sqrt(np.maximum(e1 * e2, 1e-3)), 0); y = np.minimum(np.arange(2 * h), 2 * h - np.arange(2 * h))[:, None]; x = np.minimum(np.arange(2 * w), 2 * w - np.arange(2 * w))[None]
    # a repeat is a lone bump: it must stand above the ring around it; broad smooth agreement (a gradient, long bands) does not
    k = max(2, w // 24); ring = np.stack([np.roll(r, s, (0, 1)) for s in ((k, 0), (-k, 0), (0, k), (0, -k))]).max(0); q = np.minimum(r, 1.4 * (r - ring))
    return float(q[(y ** 2 + x ** 2) > (.08 * w) ** 2].max()), sd


def r_repeat(P):
    o = {v: repeat1(sky(P[v], v)) for v in ('a', 'b', 'f', 'e1', 'e2')}; v = max(x[0] for x in o.values())
    return (v, LIM['repeat'], v <= LIM['repeat'], ' '.join('%s %.2f (structure %.1f)' % (k, *x) for k, x in o.items()))


def lines_at(L, th):
    """for one angle: (levels a straight step or line keeps along its whole length, share of its tenths with the same sign)"""
    h, w = L.shape; k = 6; one = np.ones_like(L)
    R = nd.rotate(L, th, reshape=True, order=1, cval=0) if th else L; M = nd.rotate(one, th, reshape=True, order=1, cval=0) > .999 if th else one > 0; n = R.shape[0]
    if n < 40: return 0.0, 0.0
    at = lambda o: R[k + o:n - k + o]; ok = M[:n - 2 * k] & M[2 * k:] & M[k:n - k]; cnt = ok.sum(1); good = cnt >= min(.30 * w, .80 * h); best = (0.0, 0.0)
    if not good.any(): return best
    st = (at(1) + at(2) - at(-1) - at(-2)) / 2 - (at(5) + at(6) - at(-5) - at(-6)) / 2 * (3 / 11); ln = (at(0) * 2 + at(1) + at(-1)) / 4 - (at(4) + at(5) + at(-4) + at(-5)) / 4
    for q in (st, ln):
        m = np.where(good, (q * ok).sum(1) / np.maximum(cnt, 1), 0); m = m - nd.median_filter(m, 25)
        for y in np.argsort(-np.abs(m))[:8]:
            x = np.flatnonzero(ok[y]) if good[y] else []
            if len(x) < 40: continue
            b = [float(q[y][c].mean()) * np.sign(m[y]) for c in np.array_split(x, 10)]; u = float(min(np.percentile(b, 10), np.mean(b) - 1.3 * np.std(b)))   # evenly along the line: cloud edges are not
            if u > best[0]: best = (u, float(np.mean(np.array(b) > 0)))
    return best


def seam1(a, upright=False):
    """strongest straight step or line across the sky: (levels, share, angle). First every degree at 480 px width, then the 6 best angles at 960 px in quarter degrees"""
    f = lambda w: small(a, max(2, a.shape[0] * w // a.shape[1])).mean(2); A, B = f(480), f(960); c = sorted(((lines_at(A, t)[0], t) for t in range(180)), reverse=True) if not upright else sorted(((lines_at(A, t)[0], t) for t in range(72, 109)), reverse=True)
    best = (0.0, 0.0, 0.0); done = set()
    for _, t in c[:6]:
        for d in (-.75, -.5, -.25, 0, .25, .5, .75):
            if (t + d) in done: continue
            done.add(t + d); r = lines_at(B, t + d)
            if r[0] > best[0]: best = (*r, t + d)
    for t in (best[2] + np.arange(-.2, .21, .05) if best[0] > 0 else []):          # a tenth of a degree is a pixel at the ends of the line
        r = lines_at(B, float(t))
        if r[0] > best[0]: best = (*r, float(t))
    return best


def r_clouds(P):
    o = {v: repeat1(sky(P[v], v))[1] for v in ('a', 'b', 'f', 'e1', 'e2')}; v = float(np.median(list(o.values())))
    return (v, LIM['clouds'], v >= LIM['clouds'], 'structure ' + ' '.join('%s %.1f' % x for x in o.items()))


def r_seam(P):
    o = {v: seam1(sky(P[v], v), v in ('b', 'f', 'c1')) for v in ('e1', 'e2', 'b', 'f', 'c1')}; v = max(x[0] for x in o.values())
    return (v, LIM['seam'], v <= LIM['seam'], ' '.join('%s %.2f (%.1f of the line, %.1f deg)' % (k, *x) for k, x in o.items()))


def r_missing(P):
    bad = []
    for v, a in P.items():
        s = sky(a, v); l = s @ W3; mag = float(((a[..., 0] > 150) & (a[..., 2] > 150) & (a[..., 1] < .55 * a[..., 0])).mean())
        if l.std() < .35: bad.append('%s flat %.2f' % (v, l.std()))
        if (l < 4).mean() > .03: bad.append('%s black %.0f %%' % (v, 100 * (l < 4).mean()))     # the game draws a missing texture as white letters ERROR on black, without any log line
        if mag > .0005: bad.append('%s magenta %.2f %%' % (v, 100 * mag))
    return (len(bad), 0, not bad, ', '.join(bad) or 'sky in every view')


FAULTS = [(r'missing texture: (\S+)', 'missing texture %s'), (r'SHADER CACHE MISS (\S+)', 'shader cache miss %s'), (r'(?i)(lua error[^\n]{0,60}|LUA ERR[^\n]{0,60}|SKY ERROR[^\n]{0,60})', 'Lua: %s'), (r'SKYFILE MISSING (\S+)', 'file %s named by the scene is not there'), (r'SKYFILE SMALL ([^\n]+)', 'stand-in sky %s'), (r'(STOP:[^\n]{0,60}|guest fault[^\n]{0,60})', '%s'),
          (r'(?i)(?:failed|not found|cannot|can.t|missing)[^\n]{0,80}?((?:hdr_)?(?:sky_\d+|rcs_)\w*[^\s,;]*)', 'sky file %s'), (r'(?i)((?:hdr_)?(?:sky_\d+|rcs_)\w*[^\s,;]*)[^\n]{0,60}?(?:failed|not found|cannot|can.t|missing)', 'sky file %s')]


def r_log(t, P):
    bad = [] if 'MISSION loaded' in t else ['mission not loaded']; miss = [v for v in VIEWS if v not in P]; bad += ['no picture of view(s) ' + ' '.join(miss)] if miss else []
    for rx, say in FAULTS: bad += [say % m for m in sorted(set(re.findall(rx, t)))[:4]]
    if re.search(OURS, t) and re.search(r'sky_clouds: level (?:High|Low), \d+ draws of the sky box, 0 of our skies', t): bad.append('sky_clouds does not know our sky: no mark in the textures (sky_mark.py)')
    return (len(bad), 0, not bad, '; '.join(bad) or '0 Lua errors, no missing file')


def logs(d): return text(d, 'skyfiles.txt') + ''.join(text(d, n) for n in ('guest64.log', 'engine.log', 'bsp_r4lib.log')) + text(d, 'out.txt')


def diff(d1, d2, v):
    a, b = load(d1, v), load(d2, v)
    if a is None or b is None or a.shape != b.shape: return None
    q = np.abs(a - b).mean(2); return float(q.mean()), float(sky(q, v).mean()), float(np.percentile(q, 99))


def r_same(d, ref, noise):
    bad, say = [], []
    for v in VIEWS:
        x, n = diff(d, ref, v), diff(noise[0], noise[1], v)
        if x is None or n is None: bad.append(v + ' cannot be compared'); continue
        lim = [LIM['same_k'] * n[0] + LIM['same_add'], LIM['same_k'] * n[1] + LIM['same_sky']]; say.append('%s %.2f/%.2f (noise %.2f/%.2f)' % (v, x[0], x[1], n[0], n[1]))
        if x[0] > lim[0] or x[1] > lim[1]: bad.append(v)
    return (len(bad), 0, not bad, ('changed: %s; ' % ' '.join(bad) if bad else '') + 'picture/sky ' + ', '.join(say))


OURS = r'SKYFILE \w+ models/textures/hdr_sky_20[123]_'      # skyfiles.txt: the scene flies one of our skies
RULES = dict(clouds=r_clouds, strip=r_strip, line=r_line, haze=r_haze, ship=r_ship, sea=r_sea, repeat=r_repeat, seam=r_seam, missing=r_missing)


def run1(j):
    n, P = j; need = dict(strip='abdf', line='f', haze='f', ship='b', sea='bf', repeat='abf', seam='bf').get(n, '')
    if any(v not in P for v in need) or (n in ('repeat', 'seam', 'clouds') and ('e1' not in P or 'e2' not in P)) or (n in ('strip', 'haze', 'seam') and 'c1' not in P): return n, (float('nan'), 0, None, 'views missing')
    return n, RULES[n](P)


def measure(d, ex):
    P = {v: a for v in VIEWS for a in [load(d, v)] if a is not None}; t = logs(d); R = dict(ex.map(run1, [(n, P) for n in RULES if n != 'clouds' or re.search(OURS, t)])); R['log'] = r_log(t, P); return R


def over(n, r):
    """{view: value} of the views over the limit, out of the rule's own text"""
    if n == 'line': return {'f': r[0]}
    if n == 'strip': return {v: 1.0 for v in re.findall(r'(?:^|; )(\w+): rows', r[3])}
    return {v: float(x) for v, x in re.findall(r'\b(a|b|c1|c2|d|f|e1|e2) (\d+\.\d+)', r[3]) if float(x) > r[1]}


def as_stock(n, now, before):
    """every view that is over the limit now was over it in the stock flight, at least as far: a fault in ANOTHER view is a new one"""
    a, b = over(n, now), over(n, before); return bool(a) and all(v in b and x <= 1.02 * b[v] + .05 for v, x in a.items())


def verdict(R): return 'FAIL' if any(r[2] is False for r in R.values()) else 'INCONCLUSIVE' if any(r[2] is None for r in R.values()) else 'PASS'


# ---- planted faults: (rule, what, function on a copy of the pictures / the log)
def plants(P, t):
    H, Wd = P['f'].shape[:2]; out = []; k = H / 1080
    def on(rule, what, v, fn):
        Q = dict(P); a = P[v].copy(); r = fn(a); Q[v] = a if r is None else r; out.append((rule, what, Q))
    yy, xx = np.mgrid[0:H, 0:Wd].astype(np.float32); hy = rows_f(P)[2]
    def smoke(a):
        w = np.clip(1.6 - np.maximum(np.abs(xx / Wd - .5) / .2, np.abs(yy - hy) / (.09 * H)) * 1.6, 0, 1)[..., None]; b = a.copy(); a[:] = a * (1 - w) + 62 * w; s = slice(int(hy - .05 * H), int(hy - .05 * H) + max(2, round(4 * k))); a[s] = b[s]
    on('strip', '4 rows of sky cut through a smoke cloud at the horizon', 'f', smoke)
    def strip(a, n=6, d=22): s = slice(hy - round(n * k), hy); a[s] = np.clip(a[int(hy - .025 * H)].mean(0) + d, 0, 255)
    on('line', 'a light fog strip of 6 rows on the horizon', 'f', strip)
    def fog(a): w = np.exp(-np.maximum(0, yy - hy) / (.03 * H)) * (yy >= hy); a[:] = a * (1 - w[..., None]) + np.array([225, 225, 225], np.float32) * w[..., None]
    on('haze', 'white fog on the sea under the grey sky', 'f', fog)
    def dark(a):
        m = ship_mask(a); q = a.copy(); a[:] = a * .45
        if m is not None: a[m] = np.clip(q[m] * 1.35, 0, 255)
    on('ship', 'sky and sea at 45 %, the ship as bright as in sunshine', 'b', dark)
    def sea(a): a[int(HOR * H):] = np.clip(a[int(HOR * H):] * 2.2 + 25, 0, 255); a[:int(HOR * H)] *= .7
    on('sea', 'bright sea under a darker sky', 'f', sea)
    rng = np.random.default_rng(7); c = sum(nd.gaussian_filter(rng.standard_normal((H // 4, Wd // 4)), (s, 1.6 * s)) * s for s in (3, 6, 12, 24)); c = np.kron(c, np.ones((4, 4)))[:H, :Wd]; c = np.pad(c, ((0, H - c.shape[0]), (0, Wd - c.shape[1])), 'edge'); c *= 9 / c.std()
    def clouds(a): a += nd.gaussian_filter(c, 2)[..., None].astype(np.float32)
    Q = dict(P); q = P['e1'].copy(); clouds(q); Q['e1'] = q; out.append(('repeat', None, Q))                     # control: clouds that do not repeat must pass
    tile = nd.gaussian_filter(c, 2)[:H // 2, :Wd // 3]; T = np.tile(tile, (2, 3)); T = np.pad(T, ((0, H - T.shape[0]), (0, Wd - T.shape[1])), 'wrap')
    def rep(a): a += T[..., None].astype(np.float32)
    on('repeat', 'one cloud picture used 3 x 2 times', 'e1', rep)
    Q = dict(P)
    for x in ('a', 'b', 'f', 'e1', 'e2'): q = P[x].copy(); clouds(q); Q[x] = q
    out.append(('clouds', None, Q)); Q2 = dict(P)
    for x in ('a', 'b', 'f', 'e1', 'e2'): Q2[x] = np.stack([nd.gaussian_filter(P[x][..., c_], 90 * k) for c_ in range(3)], -1)
    out.append(('clouds', 'a smooth grey gradient instead of clouds', Q2))
    ln = (xx * np.sin(.5) - yy * np.cos(.5)) + .15 * Wd * 0 + (.5 * H * np.cos(.5) - .5 * Wd * np.sin(.5))
    def step(a): a += np.where(ln > 0, 2.5, 0)[..., None]
    on('seam', 'a box edge: 2.5 levels brighter behind a slanting line', 'e2', step)
    def thin(a): a -= (np.abs(ln) < 1.5 * k)[..., None] * 6.0
    on('seam', 'a dark line 3 rows thick, 6 levels', 'e2', thin)
    def up(a): a += np.where(xx > .33 * Wd, -3.5, 0)[..., None]
    on('seam', 'an upright box edge, 3.5 levels, seen from 1500 m', 'c1', up)
    Q = dict(P); q = P['e2'].copy(); clouds(q); step(q); Q['e2'] = q; out.append(('seam', 'the same edge under clouds, 2.5 levels', Q))
    def flat(a): a[:] = a.mean((0, 1))
    on('missing', 'no sky, only the clear colour', 'e1', flat); on('missing', 'black sky', 'e2', lambda a: a * .02)
    def mg(a): a[int(.1 * H):int(.3 * H), int(.1 * Wd):int(.4 * Wd)] = (255, 0, 255)
    on('missing', 'magenta sky wall', 'b', mg)
    lines = ['SKYFILE ok models/textures/hdr_sky_202_b.dds <- layer\nsky_clouds: level High, 60324 draws of the sky box, 0 of our skies, 0 cubes', 'SKYFILE SMALL models/textures/hdr_sky_203_b.dds 256x256', 'missing texture: hdr_sky_999_a.dds bound at s0 for ps skybox0F3.pso has no SRV here - drawn magenta', 'SHADER CACHE MISS skybox0T3.pso.hlsl (entry main, ps_5_0, key 1): no entry', 'lua error: attempt to index a nil value', 'STOP: guest fault at 00401000',
             'SKYFILE MISSING models/textures/hdr_sky_202_b.dds', "Can't open file effects/HDR_RCS_ng2_202_180.dds"]
    return out, [(x, t + '\n' + x + '\n') for x in lines]


def perf(runs):
    """per view of each run: ms of the sky group and of the whole GPU frame, mean / median / p95, and frame time; only frames between the first and the last picture of a view"""
    import collections, csv
    tab = collections.defaultdict(list); print('%-22s %-3s %6s | %-24s | %-24s | %s' % ('run', 'at', 'frames', 'sky ms mean / med / p95', 'GPU ms mean / med / p95', 'frame ms med'))
    for d in runs:
        vs = [l.rstrip('\n').split('\t') for l in open(os.path.join(d, 'views.tsv'))]; by = collections.defaultdict(list); [by[r[0]].append(int(r[2])) for r in vs]
        rows = collections.defaultdict(dict)
        for r in csv.reader(open(os.path.join(d, 'gpu.csv'))):
            if len(r) >= 6 and r[0].isdigit(): rows[int(r[0])][r[1]] = (float(r[2]), float(r[4]))
        for v, f in by.items():
            if len(f) < 2: continue
            fr = [k for k in sorted(rows) if min(f) + 5 < k < max(f) - 5 and 'total' in rows[k]]       # between two pictures of the same view: the camera stands still
            if len(fr) < 300: print('%-22s %-3s only %d frames: not judged' % (os.path.basename(d), v, len(fr))); continue
            q = lambda x: (float(np.mean(x)), float(np.median(x)), float(np.percentile(x, 95)))
            s, t, m = q([rows[k].get('sky', (0, 0))[0] for k in fr]), q([rows[k]['total'][0] for k in fr]), float(np.median([rows[k]['total'][1] for k in fr]))
            print('%-22s %-3s %6d | %6.3f / %6.3f / %6.3f | %6.2f / %6.2f / %6.2f | %6.2f' % (os.path.basename(d), v, len(fr), *s, *t, m)); tab[re.sub(r'\d*(?=_|$)', '', os.path.basename(d), count=1), v].append(s + t)
    for (n, v), r in sorted(tab.items()):
        r = np.array(r); print('MEAN %-17s %-3s %d run(s) | sky mean %.3f (runs %.3f .. %.3f) med %.3f (%.3f .. %.3f) p95 %.3f | GPU mean %.2f (%.2f .. %.2f) med %.2f p95 %.2f' % (n, v, len(r), r[:, 0].mean(), r[:, 0].min(), r[:, 0].max(), r[:, 1].mean(), r[:, 1].min(), r[:, 1].max(), r[:, 2].mean(), r[:, 3].mean(), r[:, 3].min(), r[:, 3].max(), r[:, 4].mean(), r[:, 5].mean()))
    return 0


def main():
    a = sys.argv[1:]
    if a[:1] == ['--perf']: return perf(a[1:])
    v = '--v' in a; a = [x for x in a if x != '--v']; js = None
    if '--json' in a: i = a.index('--json'); js = a[i + 1]; del a[i:i + 2]
    if not a: print(__doc__); return 2
    with ProcessPoolExecutor(8) as ex:
        if a[0] == '--plant':
            d = a[1]; P = {x: q for x in VIEWS for q in [load(d, x)] if q is not None}; t = logs(d)
            if len(P) < len(VIEWS): print('PLANT INCONCLUSIVE: views missing in ' + d); return 2
            base = measure(d, ex); base.setdefault('clouds', (0, 0, True, 'not one of our skies')); pic, lg = plants(P, t); bad = 0
            for (rule, what, _), (_, r) in zip(pic, ex.map(run1, [(q[0], q[2]) for q in pic])):
                ok = (r[2] is True) if what is None else (r[2] is False and (base[rule][2] is True or (rule == 'strip' and r[0] > base[rule][0]))); bad += not ok   # strip counts views: one more
                print('PLANT %-4s %-8s %s | untouched %.2f %s, planted %.2f, limit %.2f | %s' % ('ok' if ok else 'BAD', rule, what or '(control: clouds without a repeat must pass)', base[rule][0], 'passes' if base[rule][2] else 'FAILS', r[0], r[1], r[3][:110]))
            for x, tt in lg:
                r = r_log(tt, P); ok = base['log'][2] and r[2] is False; bad += not ok; print('PLANT %-4s log      %s | %s' % ('ok' if ok else 'BAD', x[:70], r[3][:110]))
            x = (2.0, 1.2, False, 'e1 0.10 (1.0 of the line, 3.0 deg) e2 1.60 (1.0 of the line, 9.0 deg) c1 2.00 (1.0 of the line, 90.0 deg)'); y = (2.1, 1.2, False, 'e1 0.10 (1.0 of the line, 3.0 deg) e2 0.20 (1.0 of the line, 9.0 deg) c1 2.10 (1.0 of the line, 90.0 deg)')
            ok = as_stock('seam', y, y) and not as_stock('seam', x, y); bad += not ok; print('PLANT %-4s excuse   a new seam in e2 behind the stock seam in c1 is not excused' % ('ok' if ok else 'BAD'))
            S = dict(next(q[2] for q in pic if q[0] == 'strip' and q[1])); S['a'] = P['b']; T = dict(P); T['a'] = P['b']      # view a out of it: stock has a strip there itself
            ok = r_strip(S)[2] is False and not stock_land(S, T) and not stock_land(S, S); bad += not ok; print('PLANT %-4s land     a new strip where the stock picture has none is not taken for land, nor a light strip that both have' % ('ok' if ok else 'BAD'))
            import tempfile
            with tempfile.TemporaryDirectory() as tmp:
                os.makedirs(tmp + '/x/shots'); [Image.fromarray(np.uint8(P[x])).save('%s/x/shots/%s.png' % (tmp, x), compress_level=1) for x in VIEWS]
                r0 = r_same(tmp + '/x', d, (d, d)); q = P['e1'] * 1.03; Image.fromarray(np.uint8(np.clip(q, 0, 255))).save(tmp + '/x/shots/e1.png'); r = r_same(tmp + '/x', d, (d, d)); ok = r0[2] and not r[2]; bad += not ok
                print('PLANT %-4s same     sky 3 %% brighter in one view | the same pictures %s, planted: %s' % ('ok' if ok else 'BAD', 'pass' if r0[2] else 'FAIL', r[3][:60]))
            print('sky_judge --plant: %s' % ('every planted fault caught: PASS' if not bad else '%d BAD: FAIL' % bad)); return 1 if bad else 0
        d = a[0]; ref = a[a.index('--ref') + 1] if '--ref' in a else None
        if '--same' in a:
            s = a[a.index('--same') + 1]; i = a.index('--noise'); P = {x: q for x in VIEWS for q in [load(d, x)] if q is not None}
            R = dict(same=r_same(d, s, a[i + 1:i + 3]), missing=r_missing(P), log=r_log(logs(d), P)); B = {}
        else: R = measure(d, ex); B = measure(ref, ex) if ref else {}
    for n, r in R.items(): print('  %-4s %-8s %7.2f (limit %.2f%s) %s' % ('ok' if r[2] else '??' if r[2] is None else 'FAIL', n, r[0], r[1], ', before %.2f' % B[n][0] if n in B else '', r[3] if v or not r[2] or n in ('log', 'same') else r[3][:120]))
    # a fault the stock picture has too, at least as strong: said, not counted against the new sky
    old = [n for n, r in R.items() if r[2] is False and n in B and B[n][2] is False and n in ('strip', 'line', 'haze', 'seam') and as_stock(n, r, B[n])]
    for n in old: R[n] = (R[n][0], R[n][1], True, R[n][3]); print('  note %s fails as in the stock flight (%.2f, before %.2f): not counted' % (n, R[n][0], B[n][0]))
    if ref and '--same' not in a and R['strip'][2] is False:
        P, Q = ({x: q for x in VIEWS for q in [load(r, x)] if q is not None} for r in (d, ref))
        if len(P) == len(Q) == len(VIEWS) and stock_land(P, Q): r = R['strip']; R['strip'] = (r[0], r[1], True, r[3]); print('  note strip: the stock flight has the same dark land at that place: not counted')
    s = verdict(R); bad = [n for n, r in R.items() if not r[2]]; print('SKY %s %s%s' % (s, os.path.basename(os.path.normpath(d)), ': ' + ' '.join(bad) if bad else ''))
    if js: json.dump(dict(run=d, verdict=s, rules={k: [None if x != x else x for x in r[:2]] + [r[2], r[3]] for k, r in R.items()}), open(js, 'w'), indent=1, default=lambda o: o.item())
    return dict(PASS=0, FAIL=1, INCONCLUSIVE=2)[s]


if __name__ == '__main__': sys.exit(main())
