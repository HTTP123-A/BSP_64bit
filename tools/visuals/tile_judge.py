"""tile_judge.py RUN [--v] | --selftest - does the white water of a ship repeat itself? One line: PASS / FAIL / INCONCLUSIVE. Flights: jobs BW_WAKE_A (calm,
IJN20, Kii) and BW_WAKE_S (storm, IJN23, Yamato): feat_tail.lua poses of cameras 45 .. 6000 m above the wash and the bow that look straight down.
Foam = where white and water mix (no closed sheet, no brown deck, no black hull). Its fine structure = brightness minus the mean over ~1 m, by the local contrast.
  grid = the sharpest line in the power spectrum (mean of the pictures of one camera), periods 0.35 .. 1.8 m, against the spectrum 0.35 cycles / m round it.
         Cells that keep near a grid give such a line whatever stands in them; streaks and uneven bubbles only a broad hill. Gate 4 (calm: old look 6.2 .. 10.0, new 1.8 .. 3.6; bow in the storm: old 4.6, new 2.2 .. 2.3; the storm wash passes in both).
  tile = the highest single peak of the autocorrelation at 3 .. 30 m, in scatters of the ring at its distance: a texture that comes back. Gate 9 and a
         correlation over 0.12. Proven on a synthetic tile only (--selftest): the old look has no such peak in a flight picture, its grid is what fails it.
  Judged at cameras up to 120 m; from higher up a cell is a few pixels: numbers with --v.
  dots = from 1000 m (a 1.2 m cell is under 2 pixels): share of foam pixels that differ from the mean of their 8 neighbours by more than 14 % of the foam's
         white: single dots are what shimmers when anything moves. Gate 17 (old look 22 .. 24, new 7 .. 10, with the bow wave of 25.12 12 .. 13; until 05:45 guns, deck edges and gun smoke counted too: 18.8 with less foam round them); 4500 m and up and a storm (rain in the air = dots) are only reported.
  Storm flights: RENDER="rain_rings=0": the rings stand in cells of 0.4 m and are no foam."""
import re, sys
import numpy as np
from PIL import Image
GRID, TILE, DOTS = 4.0, 9.0, 17.0
HALF = 0.364   # tan of half the height angle of the script camera: 33 pixels a metre at 45 m and 1080 lines (as wake_judge.py)

def fast(n):
    while True:
        k = n
        for q in (2, 3, 5):
            while k % q == 0: k //= q
        if k == 1: return n
        n += 1
def blur(a, s):   # Gaussian by FFT, zero outside
    p = int(3 * s) + 1; h, w = a.shape; t = (fast(h + p), fast(w + p)); y = np.fft.fftfreq(t[0])[:, None]; x = np.fft.rfftfreq(t[1])[None]
    return np.fft.irfft2(np.fft.rfft2(a, t) * np.exp(-2 * (np.pi * s) ** 2 * (x * x + y * y)), t)[:h, :w]
def foam(a, ppm):
    """(fine structure, mask) of the foam of a picture; ppm = pixels a metre"""
    y = a.mean(2); g = max(1.0 * ppm, 3.0); r, b, top = a[..., 0], a[..., 2], a.max(2)
    sea = np.median(y); white = y > sea + 0.35 * (np.percentile(y, 99.5) - sea); grey = np.abs(r - b) < 0.16 * top + 6
    brown = blur((r > b + 0.16 * top + 6).astype(float), 1.5 * g) > 0.08; c = blur((white & grey).astype(float), 1.5 * g); m = (c > 0.12) & (c < 0.9) & ~brown
    d = y - blur(y, g); sd = np.sqrt(np.maximum(blur(d * d, 2 * g), 0)) + 2.0; return np.clip(d / sd, -3, 3) * m, m.astype(float)
def lines(fs, ppm):
    """(score, period x m, period y m): the sharpest line in the mean power spectrum of the fine structure against its surroundings, periods of 0.35 .. 1.8 m"""
    t = (fast(max(f.shape[0] for f in fs)), fast(max(f.shape[1] for f in fs))); P = sum(np.abs(np.fft.fft2(f, t)) ** 2 for f in fs); P = np.fft.fftshift(P)
    ky, kx = [np.fft.fftshift(np.fft.fftfreq(n)) * ppm for n in t]; n = [int(np.searchsorted(k, 3.6)) - len(k) // 2 for k in (ky, kx)]; c = (t[0] // 2, t[1] // 2)
    sy, sx = [slice(max(c[i] - n[i], 0), c[i] + n[i] + 1) for i in (0, 1)]; P, ky, kx = P[sy, sx], ky[sy], kx[sx]; k = np.hypot(ky[:, None], kx[None])
    w = 0.06; dy, dx = ky[1] - ky[0], kx[1] - kx[0]   # line width 0.06 cycles a metre (foam areas are 10 .. 20 m wide), surroundings 0.35
    def g(a, s):
        p = np.pad(a, [(int(3 * s / dy) + 1,) * 2, (int(3 * s / dx) + 1,) * 2]); y = np.fft.fftfreq(p.shape[0]) / dy; x = np.fft.rfftfreq(p.shape[1]) / dx
        q = np.fft.irfft2(np.fft.rfft2(p) * np.exp(-2 * (np.pi * s) ** 2 * (y[:, None] ** 2 + x[None] ** 2)), p.shape); u, v = int(3 * s / dy) + 1, int(3 * s / dx) + 1
        return q[u:u + a.shape[0], v:v + a.shape[1]]
    near = g(P, w); far = (g(P, 0.35) - (w / 0.35) ** 2 * near) / (1 - (w / 0.35) ** 2); S = np.where((k > 0.55) & (k < 2.9) & (k < 0.42 * ppm), near / np.maximum(far, 1e-9), 0)
    q = np.unravel_index(S.argmax(), S.shape); return float(S[q]), float(kx[q[1]]), float(ky[q[0]])
def tile(fs, ms, ppm):
    """(score, lag x m, lag y m, correlation): the highest single peak of the mean autocorrelation at 3 .. 30 m above the ring at its distance"""
    H, W = max(f.shape[0] for f in fs), max(f.shape[1] for f in fs); t = (fast(2 * H), fast(2 * W)); ac = lambda q: np.fft.irfft2(sum(np.abs(np.fft.rfft2(x, t)) ** 2 for x in q), t)
    A, M = ac(fs), ac(ms); ry, rx = min(H - 1, int(30 * ppm)), min(W - 1, int(30 * ppm)); iy, ix = np.arange(0, ry + 1), np.arange(-rx, rx + 1); A, M = A[np.ix_(iy, ix)], M[np.ix_(iy, ix)]
    ok = M > 0.12 * M[0, rx]; C = blur(np.where(ok, A / np.maximum(M, 1), 0) / (A[0, rx] / M[0, rx]), 0.1 * ppm); d = np.hypot(iy[:, None], ix[None]); best = (0.0, 0.0, 0.0, 0.0); e = 3 * ppm
    while e < 30 * ppm:
        r = ok & (d >= e) & (d < 1.15 * e); e *= 1.15; v = C[r]
        if v.size < 40 * ppm * ppm: continue
        med = np.median(v); z = (v.max() - med) / (1.4826 * np.median(np.abs(v - med)) + 5e-3)
        if z > best[0]: q = np.unravel_index(np.where(r, C, -9).argmax(), C.shape); best = (float(z), ix[q[1]] / ppm, iy[q[0]] / ppm, float(v.max()))
    return best
def far_foam(a, ppm):
    """the foam of a picture from 1000 m without ship, gun smoke and fire: foam is sea mixed with white, its colour lies on the line between the two"""
    y = a.mean(2); sea = np.median(a.reshape(-1, 3), 0); d = a[y > np.percentile(y, 99.7)].mean(0) - sea; t = ((a - sea) @ d) / (d @ d); off = np.linalg.norm(a - sea - t[..., None] * d, axis=2) > 14
    off = sum(np.roll(off, (j, i), (0, 1)) for j in (-1, 0, 1) for i in (-1, 0, 1)) >= 4   # single pixels are no object
    for _ in range(3): off = off | np.roll(off, 1, 0) | np.roll(off, -1, 0) | np.roll(off, 1, 1) | np.roll(off, -1, 1)
    return (foam(a, ppm)[1] > 0) & ~off & ~(blur(off.astype(float), 6 * ppm) > 0.45)
def dots(a, m):
    """% of the foam's pixels that stand out from the mean of their neighbours"""
    y = a.mean(2); n = sum(np.roll(y, (j, i), (0, 1)) for j in (-1, 0, 1) for i in (-1, 0, 1) if i or j) / 8; m[:2] = m[-2:] = False; w = np.percentile(y, 99.7) - np.median(y)
    return 100.0 * float((np.abs(y - n)[m] > 0.14 * w).mean())
def look(pics, ppm):
    """fine structure and mask of the pictures of one camera, cut to the foam; pictures finer than 18 pixels a metre are halved"""
    fs, ms = [], []
    for a in pics:
        k = 2 if ppm > 18 else 1
        if k == 2: h, w = a.shape[0] // 2 * 2, a.shape[1] // 2 * 2; a = (a[:h:2, :w:2] + a[1:h:2, :w:2] + a[:h:2, 1:w:2] + a[1:h:2, 1:w:2]) / 4
        f, m = foam(a, ppm / k); y, x = np.nonzero(m)
        if len(y): b = (slice(y.min(), y.max() + 1), slice(x.min(), x.max() + 1)); fs.append(f[b]); ms.append(m[b])
    return fs, ms, ppm / k
def selftest():
    r = np.random.default_rng(5); n, ppm = 700, 14.7; y, x = np.mgrid[0:n, 0:n] / ppm; env = np.clip(1.4 - np.abs(x - 24) / 8, 0, 1); bad = 0
    def cells(jit, warp, per=0):   # white with dark holes round jittered points of 1.2 m cells
        T = r.random((64, 64, 2)); X, Y = x / 1.2 + warp * np.sin(y / 3.1 + 1) + warp * np.sin(x / 4.3), y / 1.2 + warp * np.sin(x / 3.7) + warp * np.sin(y / 5.1); f = np.full(x.shape, 9.0)
        for j in (-1, 0, 1):
            for i in (-1, 0, 1):
                cx, cy = np.floor(X) + i, np.floor(Y) + j; q = T[cy.astype(int) % (per or 64), cx.astype(int) % (per or 64)]
                f = np.minimum(f, (X - cx - 0.5 - jit * (q[..., 0] - 0.5)) ** 2 + (Y - cy - 0.5 - jit * (q[..., 1] - 0.5)) ** 2)
        return np.sqrt(f)
    for name, c, want in (('grid of stars (jitter 0.7)', cells(0.7, 0.0), True), ('uneven cells, bent', cells(1.0, 0.5), False), ('tile of 7 cells = 8.4 m, no grid in it', cells(1.0, 0.0, 7), True)):
        w = np.clip((c - 0.62 + 0.45 * env) * 6, 0, 1) * (env > 0); a = np.stack([30 + 190 * w, 70 + 145 * w, 110 + 100 * w], 2) + r.normal(0, 2, (n, n, 1)); fs, ms, p = look([a], ppm); g, t = lines(fs, p), tile(fs, ms, p)
        got = g[0] > GRID or (t[0] > TILE and t[3] > 0.12); bad += got != want; print('  %-40s grid %.1f, tile %.1f (%.2f at %.1f %.1f m): %s%s' % (name, g[0], t[0], t[3], t[1], t[2], 'repeats' if got else 'no repetition', '' if got == want else '  WRONG'))
    print('TILE SELFTEST', 'FAIL' if bad else 'PASS'); sys.exit(bad)
if __name__ == '__main__':
    if '--selftest' in sys.argv: selftest()
    from feat_common import Run, say
    r = Run(sys.argv[1]); inc, bad = [], r.base(); out = []; low = 0; q = [float(x) for x in re.findall(r'sea fold ([\d.]+)', r.r4)]; storm = bool(q) and np.median(q[len(q) // 2:]) >= 0.5
    for p in r.poses:
        c, t = p['cam'], p['tgt']; h = c[1]; f = [q for k, q in r.shots if p['t'] + 1.2 <= k <= p['end'] - 0.05]
        if abs(c[0] - t[0]) > 1 or abs(c[2] - t[2]) > 4 or not f: continue
        pics = [np.asarray(Image.open(q).convert('RGB'), float) for q in f]; ppm = pics[0].shape[0] / 2 / (h * HALF)
        if h > 120:
            if h < 900: continue
            v = [dots(a, m) for a, m in ((a, far_foam(a, ppm)) for a in pics) if m.sum() > 400]
            if v: out.append('%.0f m: dots %.1f %%' % (h, np.median(v))); bad += ['%.0f m: single dots on %.1f %% of the foam (at most %.0f)' % (h, np.median(v), DOTS)] if h < 2000 and not storm and np.median(v) > DOTS else []
            continue
        fs, ms, q = look(pics, ppm); area = sum(m.sum() for m in ms) / q ** 2
        if area < 150: out.append('%.0f m: only %.0f m2 of foam' % (h, area)); continue
        g, a = lines(fs, q), tile(fs, ms, q); low += 1; at = '%.0f m%s' % (h, ' (%+.0f)' % c[2] if p['on'] != 'nil' else '')
        out.append('%s: grid %.1f, tile %.1f' % (at, g[0], a[0]))
        if g[0] > GRID: bad.append('%s: the foam stands on a grid, line %.1f at a period of %.2f m (at most %.0f)' % (at, g[0], 1 / np.hypot(g[1], g[2]), GRID))
        if a[0] > TILE and a[3] > 0.12: bad.append('%s: the foam comes back after %.1f, %.1f m (peak %.1f, correlation %.2f)' % (at, a[1], a[2], a[0], a[3]))
        if '--v' in sys.argv: print('  %s foam %.0f m2 in %d pictures: line %.1f at %.2f %.2f / m, tile %.1f (%.2f at %.1f %.1f m)' % (at, area, len(fs), *g, a[0], a[3], a[1], a[2]))
    if low < 2: inc.append('%d cameras with foam below 120 m (2 needed)' % low)
    say('TILE', r, inc, bad, '; '.join(out))
