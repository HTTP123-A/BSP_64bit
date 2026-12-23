# foam_grid.py - J1 (22/12, owner: battleship wake / bow foam blocky, pixelated): proof that the sea PS's read of the foam history
# (ocean_v5_game.hlsl, V5_WAKE) no longer shows the history's texel grid. No game, no GPU (numpy port of the read + the foam look).
#   history : CS_WakeFoam (seed_cs = the current wkSeed) on the Iowa hard turn of wake_turn_render (R 600 m, 30 -> 24 kn), r thick / g breaking / b slick + alpha = course
#             axis (angle / pi, mod 1) of the ship that laid the foam, all stored in 8 bits like the RGBA8 texture
#   read    : old = bilinear r/g/b + NEAREST texel alpha (v7 Load); new = world-fixed warp +-0.6 texel, cubic B-spline r/g/b, alpha = the 4
#             bilinear texels' axes blended as doubled-angle vectors weighted by their foam (wkAxisBlend); plant = new with the nearest alpha back
#   look    : the PS's thresholds (Dt = 0.7 Ft^1.6, wkCover smoothstep) of a froth pattern drawn along the course axis (wkStreakAged, 4 fixed
#             axes blended) - the two causes of the blocks: thresholds of a bilinear field, streak axis turning at texel edges
#   metric  : texel-edge energy (edge_energy): the share of the squared differences across pixel pairs whose READ points fall in
#             different history texels, minus the share of those pairs (0 = the grid is invisible). A = 2nd differences of the read r (bilinear kinks, cause A),
#             B = 1st differences of the foam picture (jumps of the streak axis, cause B). Read points include the warp: the plant's wavy
#             blocks are found too.
#   pass    : hull crop A(old, 2 m) / A(new, 2 m) >= 5; crossing crop B(old) / B(new) >= 5; and the
#             plant (nearest-texel course axis back, all else new) gives a ratio < 5 on the crossing (caught).
# usage: python -B foam_grid.py <out dir> [--res 0.1] [--size 64] [--tex 2,1.5] [--u 0.2] [--cases hull,cross]          exit 0 = pass
import sys, os, math, time
import numpy as np
from PIL import Image, ImageDraw
sys.argv, _argv = sys.argv[:1] + [os.path.join(os.environ.get('TEMP', '.'), 'wake_turn_scratch')], sys.argv   # wake_turn_render takes argv[1] as its out dir
import wake_turn_render as w
sys.argv = _argv
OUT = sys.argv[1] if len(sys.argv) > 1 and not sys.argv[1].startswith('--') else 'foam_grid_out'
RES = float(sys.argv[sys.argv.index('--res') + 1]) if '--res' in sys.argv else 0.1
SIZE = float(sys.argv[sys.argv.index('--size') + 1]) if '--size' in sys.argv else 64.0
CROP_U = float(sys.argv[sys.argv.index('--u') + 1]) if '--u' in sys.argv else 0.2   # crop centre: metres behind the bow / L
CASES = tuple(sys.argv[sys.argv.index('--cases') + 1].split(',')) if '--cases' in sys.argv else ('hull', 'cross')
TEXELS = tuple(float(x) for x in sys.argv[sys.argv.index('--tex') + 1].split(',')) if '--tex' in sys.argv else (2.0, 1.5)   # the first must be 2 (the release)
os.makedirs(OUT, exist_ok=True)
w.STYLE = 'v11'

def seed_cs(p, px, pz):   # wkSeed of the CURRENT wake_foam_cs.hlsl (v12: narrow hull-side band + stem cushion in g, wash / quarter / skid in r);
    # the slope foam ("thin", needs wkShip) is left out. wake_turn_render.seed is the older, wider v11 seed.
    L, B = w.L, w.B; sb, sw, pl, tf = p['sb'], p['sw'], p['plane'], p['turn']
    u, v, F, n = w.hull_uv(p, px, pz); av = np.abs(v)
    m = (u > -0.2 * L) & (u < 1.2 * L) & (av < 2.5 * B + 0.4 * L)
    out = np.maximum(av - w.halfbeam(u), 0)
    bu = (u + 0.01 * L) / (0.04 * L + 0.25 * B); bv = v / (0.6 * B); cushion = sb * np.exp(-bu * bu - bv * bv)
    so = 0.12 * B + 0.3; side = sb * 0.7 * np.exp(-(out * out) / (so * so)) * w.sm(-0.02 * L, 0.05 * L, u) * (1 - w.sm(0.45 * L, 0.75 * L, u))
    sq = 0.15 * B + 0.3; uq = (u - 0.88 * L) / (0.1 * L); quarter = 0.5 * sw * np.exp(-(out * out) / (sq * sq) - uq * uq)
    outer = (p['Rs'] != 0) & (np.where(v >= 0, 1, -1) != (1 if p['Rs'] > 0 else -1))
    side = side * np.where(outer, 1 + 1.5 * tf, 1 - 0.6 * tf)
    sk = 0.25 * B + 0.5 + min(0.15 * tf, 0.25) * np.maximum(u - 0.3 * L, 0)
    skid = tf * sw * np.exp(-(out * out) / (sk * sk)) * w.sm(0.25 * L, 0.5 * L, u) * (1 - w.sm(0.95 * L, 1.1 * L, u)) * outer
    vw = v / (0.35 * B * (1 + 0.5 * pl)); wash = sw * (1 + 0.8 * pl) * w.sm(0.9 * L, L, u) * (1 - w.sm(1.06 * L, 1.15 * L, u)) * np.exp(-vw * vw)
    brk = np.clip(np.maximum(cushion, side), 0, 1) * np.exp(-(np.maximum(out - 0.15 * B, 0) / (0.12 * B)) ** 2)
    thick = np.clip(np.maximum(0.5 * quarter, np.maximum(skid, wash)), 0, 1); slick = np.maximum(thick, np.clip(wash * 1.2, 0, 1))
    return thick * m, 0.8 * brk * m, slick * m
w.seed = seed_cs

class HistA(w.Hist):   # + alpha: the course axis of the ship whose seed is strongest (CS: m > 0.05 and m > best), kept, never spread
    def __init__(self, x0, z0, n, tex):
        super().__init__(x0, z0, n, tex); self.a = np.zeros((n, n), np.float32)
    def step(self, p, dt, decay=True):
        super().step(p, dt, decay)
        cx, cz = p['bx'] - p['fx'] * 1.25 * w.L, p['bz'] - p['fz'] * 1.25 * w.L; rr = 1.7 * w.L + w.B
        i0 = max(int((cx - rr - self.x0) / self.tex), 0); i1 = min(int((cx + rr - self.x0) / self.tex) + 1, self.n)
        j0 = max(int((cz - rr - self.z0) / self.tex), 0); j1 = min(int((cz + rr - self.z0) / self.tex) + 1, self.n)
        if i1 <= i0 or j1 <= j0: return
        gx, gz = np.meshgrid(self.x0 + (np.arange(i0, i1) + 0.5) * self.tex, self.z0 + (np.arange(j0, j1) + 0.5) * self.tex)
        th, br, sl = w.seed(p, gx, gz); m = np.maximum(th, br) > 0.05
        A = self.a[j0:j1, i0:i1]; A[m] = (math.atan2(p['fz'], p['fx']) / math.pi + 1.0) % 1.0

IOWA, DD = (270.0, 33.0, 45000.0), (115.0, 12.0, 2500.0)
def use(c): w.L, w.B, w.MASS = c

def scene(tex, case, t_shot=110.0):
    """the Iowa hard turn of v11_render.turn_scene (history: the last 60 s round the crop, 0.2 s steps). case 'hull': crop on the outer hull
    side at CROP_U L aft of the bow (bow cushion + hull band, ~2 texels wide: cause A). case 'cross': a destroyer at 30 kn crosses the
    Iowa's stern race at 60 deg 8 s before the shot (two courses meet in the history: cause B); crop on the crossing.
    Returns the Iowa's prep, the history, the crop centre."""
    use(IOWA)
    xs, zs, ps, Vs = w.manoeuvre(t_shot); snd = w.Sender(); path = None
    F = np.array([math.cos(ps[-1]), math.sin(ps[-1])]); n = np.array([F[1], -F[0]])
    if case == 'hull': c = np.array([xs[-1], zs[-1]]) + F * (0.5 - CROP_U) * w.L - n * 0.5 * w.B   # (the turn is to the left: outer side = -n)
    else: c = np.array([xs[-1], zs[-1]]) - F * 0.9 * w.L
    D = SIZE + 160.0
    hist = HistA(math.floor((c[0] - D / 2) / 6.0) * 6.0, math.floor((c[1] - D / 2) / 6.0) * 6.0, int(round(D / tex)), tex)
    a = ps[-1] + math.radians(60.0); Fd = (math.cos(a), math.sin(a)); Vd = 30 * 0.5144; tq = t_shot - 8.0; dpath = None
    for i in range(len(xs)):
        t = i * w.DT; x, z, psi, V = xs[i], zs[i], ps[i], Vs[i]; fx, fz = math.cos(psi), math.sin(psi)
        use(IOWA); om = snd.yaw(x, z, fx, fz, V)
        if path is None: path = w.Path(x, z, fx, fz, V, t)
        else: path.step(x, z, fx, fz, t)
        p = w.prep(x, z, fx, fz, V, om, path, t, old=False)
        if t <= t_shot - 60.0: continue
        if case == 'cross':   # the destroyer's midship passes c at tq
            use(DD); dx, dz = c[0] + Fd[0] * Vd * (t - tq), c[1] + Fd[1] * Vd * (t - tq)
            if dpath is None: dpath = w.Path(dx, dz, Fd[0], Fd[1], Vd, t)
            else: dpath.step(dx, dz, Fd[0], Fd[1], t)
            pd = w.prep(dx, dz, Fd[0], Fd[1], Vd, 0.0, dpath, t, old=False)
        if i % 6 == 0:
            use(IOWA); hist.step(p, 6 * w.DT)
            if case == 'cross': use(DD); hist.step(pd, 6 * w.DT, decay=False)
    use(IOWA)
    q8 = lambda t: np.round(np.clip(t, 0, 1) * 255.0) / 255.0   # RGBA8
    hist.r, hist.g, hist.b, hist.a = q8(hist.r), q8(hist.g), q8(hist.b), np.round(hist.a * 255.0) % 255.0 / 255.0
    return p, hist, c

# ---- the reads (texel centres at x0 + (k + 0.5) tex; fi = continuous index - 0.5)
def idx(h, px, pz): return (px - h.x0) / h.tex - 0.5, (pz - h.z0) / h.tex - 0.5
def tap(t, i, j, n): return t[np.clip(j, 0, n - 1), np.clip(i, 0, n - 1)]
def bilinear(h, t, px, pz):
    fi, fj = idx(h, px, pz); i, j = np.floor(fi).astype(int), np.floor(fj).astype(int); a, b = fi - i, fj - j
    return (tap(t, i, j, h.n) * (1 - a) + tap(t, i + 1, j, h.n) * a) * (1 - b) + (tap(t, i, j + 1, h.n) * (1 - a) + tap(t, i + 1, j + 1, h.n) * a) * b
def bspline_w(f):
    f2, f3 = f * f, f * f * f
    return [(1 - 3 * f + 3 * f2 - f3) / 6, (4 - 6 * f2 + 3 * f3) / 6, (1 + 3 * f + 3 * f2 - 3 * f3) / 6, f3 / 6]
def cubic(h, t, px, pz):   # = wkFoamCubic (4 bilinear taps are exactly this 4 x 4 B-spline)
    fi, fj = idx(h, px, pz); i, j = np.floor(fi).astype(int), np.floor(fj).astype(int); wx, wz = bspline_w(fi - i), bspline_w(fj - j)
    return sum(wz[b] * sum(wx[a] * tap(t, i + a - 1, j + b - 1, h.n) for a in range(4)) for b in range(4))
def nearest(h, t, px, pz):   # the v7 Load: the texel that contains the point
    return tap(t, np.floor((px - h.x0) / h.tex).astype(int), np.floor((pz - h.z0) / h.tex).astype(int), h.n)
def axis_blend(h, px, pz):   # = wkFoamAxis: bilinear weights x (max(r, g) + 0.004), doubled-angle vectors
    fi, fj = idx(h, px, pz); i, j = np.floor(fi).astype(int), np.floor(fj).astype(int); a, b = fi - i, fj - j
    c = np.zeros_like(px); s = np.zeros_like(px)
    for di, dj, wt in ((0, 0, (1 - a) * (1 - b)), (1, 0, a * (1 - b)), (0, 1, (1 - a) * b), (1, 1, a * b)):
        amt = np.maximum(tap(h.r, i + di, j + dj, h.n), tap(h.g, i + di, j + dj, h.n)) + 0.004
        an = tap(h.a, i + di, j + dj, h.n) * 2 * math.pi; c += wt * amt * np.cos(an); s += wt * amt * np.sin(an)
    return (np.arctan2(s, c + 1e-7) / (2 * math.pi) + 1.0) % 1.0
def warp(h, px, pz):   # = wkFoamWarp x 1.2 texel
    qx, qz = px / (3.7 * h.tex), pz / (3.7 * h.tex)
    return px + (w.noised(qx + 2.3, qz + 2.3)[0] - 0.5) * 1.2 * h.tex, pz + (w.noised(qz + 7.9, qx + 7.9)[0] - 0.5) * 1.2 * h.tex

# ---- the foam look of the PS (wkStreakAged on 4 fixed axes, Dt, wkCover)
def streak_axis(px, pz, ang, fp, stretch):
    a = (math.cos(ang), math.sin(ang)); qx = (px * a[0] + pz * a[1]) * stretch; qz = (-px * a[1] + pz * a[0]) + 3.0 * (w.noised(px / 9 + 40, pz / 9 + 40)[0] - 0.5)
    n1 = w.noised(qx / 2.5 + 1, qz / 2.5 + 1)[0]; n2 = w.noised(qx / 1.1 + 8.3, qz / 1.1 + 8.3)[0]; n3 = w.noised(qx / 0.5 + 14.1, qz / 0.5 + 14.1)[0]
    o2, o3 = w.sm(fp, 3 * fp, 1.1), w.sm(fp, 3 * fp, 0.5)
    return 0.45 * n1 + 0.28 * (0.5 + (n2 - 0.5) * o2) + 0.16 * (0.5 + (n3 - 0.5) * o3) + 0.11 * 0.5
def streak_aged(px, pz, th, fp, age, cache):
    k = (th % 1.0) * 4.0; i0 = np.floor(k).astype(int); wt = k - i0
    for st in (0.3, 0.1):
        if st not in cache: cache[st] = [streak_axis(px, pz, q * math.pi / 4, fp, st) for q in range(5)]
    S = {st: np.stack(cache[st]) for st in (0.3, 0.1)}
    pick = lambda A, q: np.take_along_axis(A, q[None], 0)[0]
    nF = pick(S[0.3], i0) * (1 - wt) + pick(S[0.3], i0 + 1) * wt; nO = pick(S[0.1], i0) * (1 - wt) + pick(S[0.1], i0 + 1) * wt
    nf = 0.5 + ((1 - age) * (nF - 0.5) + age * (nO - 0.5)) / np.sqrt((1 - age) ** 2 + age ** 2)
    return np.clip((nf - 0.5) * 2.98 + 0.5, 0, 1)
def cover(D, P, fp, cell, soft):   # wkCover
    far = w.sm(0.25 * cell, cell, fp); wd = soft + 0.12 * far; a = w.sm(1 - D - wd, 1 - D + wd, P); a = a * (1 - far) + np.clip(D * 0.9, 0, 1) * far
    return a * w.sm(0.03, 0.22 + 2 * (soft - 0.12), D)
def look(fr, fg, fb, th, px, pz, fp, cache):
    age = np.clip(1 - fr / np.maximum(fb, 0.02), 0, 1); s1 = streak_aged(px, pz, th, fp, age, cache)
    Dt = 0.7 * np.clip(fr, 0, 1) ** 1.6 * (1 - 0.4 * age) * (0.85 + 0.15 * np.clip(3 * age, 0, 1))
    vt = cover(Dt, s1, fp, 2.4, 0.28) * (0.55 + 0.37 * w.sm(0.3, 0.7, Dt * (0.6 + 0.8 * s1)))
    vn = cover(np.clip(fg * 0.9, 0, 1), np.clip(0.55 * s1 + 0.45 * (1 - s1) * 0.6, 0, 1), fp, 1.2, 0.12)
    return np.minimum(np.maximum(vt, vn), 0.9)

def render(h, px, pz, mode, cache):
    if mode == 'old': qx, qz = px, pz
    else: qx, qz = warp(h, px, pz)
    rd = bilinear if mode == 'old' else cubic
    fr, fg, fb = rd(h, h.r, qx, qz), rd(h, h.g, qx, qz), rd(h, h.b, qx, qz)
    th = nearest(h, h.a, qx, qz) if mode in ('old', 'plant') else axis_blend(h, qx, qz)
    return look(fr, fg, fb, th, px, pz, RES, cache), fr, qx, qz

def edge_energy(v, qx, qz, h, order, mask):
    """excess energy of the picture where the READ point crosses a history texel line: the share of the energy of the differences (order
    1 or 2, squared) on the pixel pairs / triples whose read points lie in different texels, minus the share of such pairs (0 = the grid
    is invisible; 1 - share = all of it on the grid).
    order 1 (the foam picture): jumps = cause B (the course axis from the nearest texel); order 2 (the read field r before the
    thresholds): kinks = cause A (a bilinear field is linear between texel centres and kinks on the centre lines; a cubic B-spline is C2)."""
    o = 0.0 if order == 1 else 0.5   # a nearest read jumps on the texel edges, a bilinear read kinks on the lines through the texel centres
    cx = np.floor((qx - h.x0) / h.tex - o).astype(int); cz = np.floor((qz - h.z0) / h.tex - o).astype(int); num = den = 0.0; nx = no = 0
    for ax in (0, 1):
        sl = lambda a, k, m: (a[:, k:a.shape[1] - m] if ax else a[k:a.shape[0] - m, :])
        if order == 1: d = sl(v, 1, 0) - sl(v, 0, 1); cr = (sl(cx, 1, 0) != sl(cx, 0, 1)) | (sl(cz, 1, 0) != sl(cz, 0, 1)); mk = sl(mask, 1, 0) | sl(mask, 0, 1)
        else: d = sl(v, 2, 0) - 2 * sl(v, 1, 1) + sl(v, 0, 2); cr = (sl(cx, 2, 0) != sl(cx, 0, 2)) | (sl(cz, 2, 0) != sl(cz, 0, 2)); mk = sl(mask, 1, 1)
        e = d * d; a = cr & mk; b = ~cr & mk
        num += e[a].sum(); nx += a.sum(); den += e[b].sum(); no += b.sum()
    return float(num / max(num + den, 1e-30) - nx / max(nx + no, 1))   # share of the difference energy on the texel lines - their share of the pairs

def to_img(f, fr, label):
    sea = np.array([0.06, 0.20, 0.27]); col = sea[None, None] * (1 + 0.6 * np.clip(fr, 0, 1)[..., None] * (1 - f[..., None])) * (1 - f[..., None]) + np.array([0.86, 0.88, 0.86])[None, None] * f[..., None]
    im = Image.fromarray((np.clip(col, 0, 1) ** (1 / 1.4) * 255).astype(np.uint8)); ImageDraw.Draw(im).text((6, 4), label, fill=(255, 255, 0)); return im

def main():
    t0 = time.time(); rows = []; imgs = {}
    for case in CASES:
        for tex in TEXELS:
            p, h, c = scene(tex, case)
            n = int(SIZE / RES); x0 = math.floor((c[0] - SIZE / 2) / 2.0) * 2.0; z0 = math.floor((c[1] - SIZE / 2) / 2.0) * 2.0
            px, pz = np.meshgrid(x0 + (np.arange(n) + 0.5) * RES, z0 + SIZE - (np.arange(n) + 0.5) * RES)
            cache = {}
            for mode in (('old', 'new', 'plant') if tex == 2.0 else ('old', 'new')):
                f, fr, qx, qz = render(h, px, pz, mode, cache); mask = (fr > 0.02) | (f > 0.02)
                eB = edge_energy(f, qx, qz, h, 1, mask); eA = edge_energy(fr, qx, qz, h, 2, mask)
                rows.append((case, tex, mode, eA, eB, float(f.mean())))
                what = 'Iowa hard turn, outer hull side %g L aft of the bow' % CROP_U if case == 'hull' else 'DD 30 kn crossing the Iowa race at 60 deg'
                imgs[(case, tex, mode)] = to_img(f, fr, f'{mode}: history {tex:g} m texel, {what}, {SIZE:.0f} m @ {RES:g} m/px, edge energy A {eA:.2f} B {eB:.2f}')
                print(f'{case:5s} tex {tex:4.2f} m {mode:5s}: texel-edge energy A (kinks of r) {eA:7.4f}  B (jumps of the foam) {eB:7.4f}, mean foam {f.mean():.3f}   [{time.time() - t0:.0f} s]', flush=True)
    E = {(cs, t, m): (a, b) for cs, t, m, a, b, _ in rows}; fl = 2e-3   # floor of the excess share (8-bit history, noise)
    q = lambda k, x, y, i: max(E[k + (x,)][i], fl) / max(E[k + (y,)][i], fl)
    ok = True; lines = [f'foam_grid (J1): excess energy at the history texel edges (0 = grid invisible), crops {SIZE:.0f} m @ {RES:g} m/px; A = kinks of the read r (cause A), B = jumps of the foam picture (cause B)']
    lines += [f'  {cs:5s} tex {t:4.2f} m  {m:5s}  A {a:7.4f}  B {b:7.4f}  mean foam {mf:.3f}' for cs, t, m, a, b, mf in rows]
    for cs in CASES:
        i = 0 if cs == 'hull' else 1; ratio = q((cs, 2.0), 'old', 'new', i); ok &= ratio >= 5.0
        lines.append(f'  {cs}: {"A" if i == 0 else "B"} old / new at 2 m {ratio:.1f}x (need >= 5); other: {q((cs, 2.0), "old", "new", 1 - i):.1f}x'
                     + ''.join(f'; old 2 m / new {t:g} m {max(E[(cs, 2.0, "old")][i], fl) / max(E[(cs, t, "new")][i], fl):.1f}x' for t in TEXELS[1:]))
    if 'cross' in CASES:
        pl = q(('cross', 2.0), 'old', 'plant', 1); caught = pl < 5.0; ok &= caught
        lines.append(f'  cross: plant (nearest-texel course axis back, rest new): B old / plant {pl:.1f}x -> {"CAUGHT" if caught else "NOT CAUGHT"}')
    lines.append('  ' + ('PASS' if ok else 'FAIL'))
    open(os.path.join(OUT, 'foam_grid.txt'), 'w').write('\n'.join(lines) + '\n'); print('\n'.join(lines))
    for k, im in imgs.items(): im.save(os.path.join(OUT, 'foam_%s_%g_%s.png' % k))
    for cs in CASES:
        row = [imgs[(cs, 2.0, m)] for m in ('old', 'new', 'plant')] + [imgs[(cs, t, 'new')] for t in TEXELS[1:]]
        W = row[0].width; sh = Image.new('RGB', (W * len(row), W))
        for k, im in enumerate(row): sh.paste(im, (k * W, 0))
        sh.save(os.path.join(OUT, f'{cs}_sheet.png'))
        ba = Image.new('RGB', (W * 2, W)); ba.paste(row[0], (0, 0)); ba.paste(row[1], (W, 0)); ba.save(os.path.join(OUT, f'{cs}_before_after_2m.png'))
    return 0 if ok else 1

if __name__ == '__main__':
    sys.exit(main())
