r"""sweep_judge.py SHOTS --order-file F [--asked ID:LEN,...] [--shot 22] [--mask-every 7] [--masks NPZ] [--save-masks NPZ] [--json OUT] [--pics DIR] [--plant] [--plant-noship]
Judge of one sweep_fly.sh flight: how much every ship class shimmers. Ship pixels = the pixels that are magenta in the mask pictures before AND after a run of
pictures (sea, foam, smoke and other ships are out); --masks: the masks of another flight of the same scene (fixed step, same place in the shot) for a package
without the mask switch; they are laid on this flight's ship by the pictures beside them (printed: likeness 0..1 and how far they had to be moved). Measured in each run, on 8-bit luma, d2 = |L_t - (L_t-1 + L_t+1) / 2| (steady motion cancels), as in flicker_frames.py:
  t2 = mean d2 of the ship's own pixels, spark = % of them with d2 > 6.
Limits: LIMIT below, the same for every class and both distances, because the camera stands off in ship lengths, so ships are about the same
number of pixels long there (not boats under 24 m, which are smaller, nor a class whose length in the data is wrong). They are the STRICTER limit of the gate
(flicker_frames.py: hospital ship t2 0.9, spark 2.0 %, still camera, ship at rest) carried over to this scene, where camera and ship move: the middle (geometric)
between the hospital ship of a package that passes the gate (t2 1.43, spark 6.7) and of one that fails it (2.34, 9.1), 25.12. Same flight twice: about +-0.15 / +-0.3,
submarines and boats, which ride the waves differently each time, up to +-0.7 / +-3. Exit 0 = all shots under the limits, 1 = a class over the limit, 2 = INCONCLUSIVE (no pictures, cuts not
found, or a shot without the ship: never a pass).
--plant: +-PLANT levels, sign flipping every picture, on every 8th ship pixel: every class must go over the limit (exit 1; 3 = a class did not).
--plant-noship: the ship is taken out of the first shot's masks: that shot must become INCONCLUSIVE (exit 2; 3 = it did not)."""
import argparse, glob, json, os, re, sys
import numpy as np
from concurrent.futures import ThreadPoolExecutor
from PIL import Image
LIMIT = {2: (1.8, 7.8), 5: (1.8, 7.8)}; PLANT = 24; MINPX = 80
LUM = np.array([0.299, 0.587, 0.114], np.float32)
def magenta(i): r, g, b = (i[..., k].astype(np.int16) for k in range(3)); return (r > 150) & (b > 140) & (np.minimum(r, b) - g > 32) & (abs(r - b) < 40)   # (1, 0, 1) after the tone map is (230, 165, 220)
def pic(f): return np.asarray(Image.open(f).convert('RGB'))
def cuts(small, ismask, P, n):
    """first picture of each of the n judged shots and of the extra last one: a grid of P pictures laid on the picture differences (the extra first shot is a
    few pictures longer than P, so its own cut is only looked for near its place); and the share of the cuts that were seen"""
    K = len(small); sc = np.zeros(K + 1, np.float32); nm = [k for k in range(K) if not ismask[k]]
    for a, b in zip(nm, nm[1:]): sc[a + 1:b + 1] = np.abs(small[b] - small[a]).mean()      # a mask picture between a and b: the cut may lie on either side of it
    med = float(np.median(sc[1:])); c = np.minimum(sc, med + 6); cut = sc > 2.5 * med + 0.3; best = None
    for o in range(P + 1, K - n * P):
        at = [o + k * P for k in range(n + 1)]; lead = cut[max(1, o - P - 6):o - P + 1].any(); s = float(c[at].sum()) + (6 if lead else 0)
        if best is None or s > best[0]: best = (s, at, (float(cut[at].sum()) + lead) / (n + 2))
    return (best[1], best[2]) if best else (None, 0)
def ship(m, f, b=8):
    """of the mask only the ship in the middle of the picture: blocks of b x b pixels joined from the middle outwards"""
    H, W = m.shape; g = m[:H // b * b, :W // b * b].reshape(H // b, b, W // b, b).any((1, 3)); y, x = np.mgrid[0:H // b, 0:W // b]; r = max(2, 0.2 * W / f / b)
    s = g & (np.abs(x - W / b / 2) < r) & (np.abs(y - H / b / 2) < r * 0.6)
    while True:
        p = np.pad(s, 1); t = g & (p[:-2, 1:-1] | p[2:, 1:-1] | p[1:-1, :-2] | p[1:-1, 2:] | p[:-2, :-2] | p[2:, 2:] | p[:-2, 2:] | p[2:, :-2] | s)
        if (t == s).all(): break
        s = t
    o = np.zeros_like(m); o[:H // b * b, :W // b * b] = np.repeat(np.repeat(s, b, 0), b, 1); return m & o
def blur(a, r=2):
    a = np.pad(a.astype(np.float32), ((r + 1, r), (r + 1, r)), mode='edge').cumsum(0, dtype=np.float64).cumsum(1); k = 2 * r + 1; return ((a[k:, k:] - a[:-k, k:] - a[k:, :-k] + a[:-k, :-k]) / (k * k)).astype(np.float32)
def lineup(ref, now, m, R=7):
    """shift (dx, dy) that lays the ship m of picture ref on the same ship in picture now, and the likeness (correlation of the 5x5 mean luma inside m) there:
    0.7 .. 1.0 for the same ship in two flights, below 0.6 for another ship (trial of 12 classes)"""
    H, W = m.shape; y, x = np.nonzero(m); best = (0, 0, 0.0)
    if len(y) < MINPX: return best
    y, x = y[::max(1, len(y) // 5000)], x[::max(1, len(x) // 5000)]; now = blur(now); a = blur(ref)[y, x]; a = a - a.mean(); na = np.sqrt((a * a).sum()) + 1e-6
    for dy in range(-R, R + 1):
        for dx in range(-R, R + 1):
            b = now[np.clip(y + dy, 0, H - 1), np.clip(x + dx, 0, W - 1)]; b = b - b.mean(); c = float((a * b).sum() / na / (np.sqrt((b * b).sum()) + 1e-6))
            if c > best[2]: best = (dx, dy, c)
    return best
def main():
    ap = argparse.ArgumentParser(); ap.add_argument('dir'); ap.add_argument('--order-file', required=True); ap.add_argument('--asked', default=''); ap.add_argument('--shot', type=int, default=22); ap.add_argument('--mask-every', type=int, default=7)
    for k in ('--masks', '--save-masks', '--json', '--pics'): ap.add_argument(k)
    ap.add_argument('--plant', action='store_true'); ap.add_argument('--plant-noship', action='store_true'); a = ap.parse_args()
    F = sorted((int(re.search(r'frame_(\d+)', f)[1]), f) for f in glob.glob(os.path.join(a.dir, 'frame_*.png'))); order = open(a.order_file).read().split(); P = a.shot
    if len(F) < P * 3 or not order: print('SWEEP INCONCLUSIVE %d pictures, %d shots' % (len(F), len(order))); return 2
    ex = ThreadPoolExecutor(6); num = [n for n, _ in F]; ext = np.load(a.masks) if a.masks else None
    def first(f): i = pic(f); return i[::4, ::4].astype(np.float32) @ LUM, magenta(i[::2, ::2]).mean()
    R = list(ex.map(first, [f for _, f in F])); mg = [m > 0.00002 for _, m in R]; E = a.mask_every; own = [False] * len(F)
    if not ext:      # the mask pictures come every E-th picture: the phase from all of them, so that a boat too small to be seen here does not lose its mask
        ph = max(range(E), key=lambda p: sum(m for n, m in zip(num, mg) if n % E == p)); own = [n % E == ph for n in num]; seen = np.mean([m for m, o in zip(mg, own) if o]); stray = np.mean([m for m, o in zip(mg, own) if not o])
        if seen < 0.5 or stray > 0.02 or num[-1] - num[0] != len(num) - 1: print('SWEEP INCONCLUSIVE no regular mask pictures (%.2f of the expected ones are magenta, %.2f of the others)' % (seen, stray)); return 2
    C, hit = cuts([s for s, _ in R], own, P, len(order))
    if C is None or hit < 0.9: print('SWEEP INCONCLUSIVE cuts not found (%d pictures, %d shots asked, %.2f of the cuts seen)' % (len(F), len(order), hit)); return 2
    if ext and str(ext['order']) != ' '.join(order): print('SWEEP INCONCLUSIVE the masks are of another scene:', ext['order']); return 2
    I0 = pic(F[0][1]); H, W = I0.shape[:2]; yy, xx = np.mgrid[0:H, 0:W]; keep = {}; res = {}; rc = 0; nobody = 0; missed = []
    if a.pics: os.makedirs(a.pics, exist_ok=True)
    for s, name in enumerate(order):
        f = float(name.split(':')[1]); lo, hi = C[s] + 2, C[s] + P - 1; ks = list(range(lo, min(hi, len(F)))); I = dict(zip(ks, ex.map(pic, [F[k][1] for k in ks]))); M = [k for k in ks if ('m%d_%d' % (s, k - C[s]) in ext.files if ext else own[k])]; al = None
        near = (np.abs(xx - W / 2) < 0.52 * W / f) & (np.abs(yy - H / 2) < 0.34 * W / f)   # the ship the camera looks at, not others in the picture
        mk = {k: (np.unpackbits(ext['m%d_%d' % (s, k - C[s])])[:H * W].reshape(H, W) > 0) if ext else magenta(I[k]) for k in M}
        for k in M if not ext else []:
            keep['m%d_%d' % (s, k - C[s])] = np.packbits(mk[k])
            if k + 1 in I: keep['r%d_%d' % (s, k - C[s])] = (I[k + 1].astype(np.float32) @ LUM).astype(np.uint8)      # the picture beside it, for lineup()
        if ext:
            al = [(k, lineup(ext['r%d_%d' % (s, k - C[s])], I[k + 1].astype(np.float32) @ LUM, ship(mk[k] & near, f))) for k in M if k + 1 in I and 'r%d_%d' % (s, k - C[s]) in ext.files]
            sh = dict(al)
            for k in M: dx, dy, _ = sh.get(k, al[0][1] if al else (0, 0, 0)); mk[k] = np.roll(mk[k], (dy, dx), (0, 1))
            al = (min(x[1][2] for x in al), max(max(abs(x[1][0]), abs(x[1][1])) for x in al)) if al else (0.0, 0)
            if al[0] < 0.65: print('%-10s INCONCLUSIVE the borrowed masks do not lie on the ship (likeness %.2f)' % (name, al[0])); res[name] = None; nobody += 1; continue
        if a.plant_noship and s == 0: mk = {k: np.zeros((H, W), bool) for k in M}
        nd = 0; t2 = sp = px = de = 0.0; heat = np.zeros((H, W), np.float32); cnt = 0; m0 = np.zeros((H, W), bool)
        for p, q in zip(M, M[1:]):
            run = [k for k in range(p + 1, q) if not own[k]]
            if len(run) < 3 or run[-1] - run[0] != len(run) - 1: continue
            m = ship(mk[p] & mk[q] & near, f)
            if m.sum() < MINPX: continue
            L = np.stack([I[k].astype(np.float32) @ LUM for k in run])
            if a.plant: y, x = np.nonzero(m); y, x = y[::8], x[::8]; L[:, y, x] += (PLANT * (1 - 2 * (np.arange(len(run)) % 2)))[:, None]
            d2 = np.abs(L[1:-1] - 0.5 * (L[:-2] + L[2:])); v = d2[:, m]; t2 += float(v.sum()); sp += float((v > 6).sum()); px += v.size; e = L.mean(0); e = np.pad(e, 1, mode='edge'); e = np.abs(4 * e[1:-1, 1:-1] - e[:-2, 1:-1] - e[2:, 1:-1] - e[1:-1, :-2] - e[1:-1, 2:]) / 4; de += float(e[m].mean()) * v.size; nd += len(run) - 2; heat += np.where(m, d2.sum(0), 0); cnt += 1; m0 |= m
        if not cnt: print('%-10s INCONCLUSIVE no ship pixels (%s)' % (name, ' '.join(str(int((x & near).sum())) for x in mk.values()))); res[name] = None; nobody += 1; continue
        ys, xs = np.nonzero(m0); r = dict(px=int(px / nd), w=int(xs.max() - xs.min() + 1), t2=round(t2 / px, 3), spark=round(sp / px * 100, 2), n=nd, detail=round(de / px, 2)); lt, ls = LIMIT[f]; over = r['t2'] > lt or r['spark'] > ls; r['over'] = bool(over); r.update(dict(like=round(al[0], 3), shift=al[1]) if al else {}); res[name] = r; rc |= over
        if not over: missed.append(name)
        print('%-10s %6d px, %3d wide, t2 %5.2f spark %5.2f (detail %5.2f) %s%s' % (name, r['px'], r['w'], r['t2'], r['spark'], r['detail'], 'masks: likeness %.2f, moved %d px  ' % al if al else '', 'OVER' if over else 'ok'))
        if a.pics:
            x0, x1, y0, y1 = max(0, xs.min() - 12), min(W, xs.max() + 13), max(0, ys.min() - 12), min(H, ys.max() + 13); c = I[M[0] + 1][y0:y1, x0:x1]; h = np.clip(heat[y0:y1, x0:x1] / nd * 16, 0, 255).astype(np.uint8)
            Image.fromarray(np.concatenate([c, np.repeat(h[..., None], 3, 2)], 1)).save(os.path.join(a.pics, '%s.png' % name.replace(':', '_')))
    there = {o.split(':')[0] for o in order}; gone = [c.split(':')[0] for c in a.asked.split(',') if c and c.split(':')[0] not in there]
    for c in gone: print('%-10s INCONCLUSIVE not spawned' % c)
    if a.save_masks and not ext: np.savez_compressed(a.save_masks, order=' '.join(order), **keep)
    if a.json: json.dump(dict(first=num[0], cut=num[C[0]], hit=hit, shots=res, gone=gone), open(a.json, 'w'))
    print('SWEEP %d pictures %d masks%s, first cut at picture %d, cuts seen %.2f | %d shots, %d over the limit, %d without a ship, %d classes not spawned' % (len(F), sum(own), ' (masks borrowed)' if ext else '', num[C[0]], hit, len(order), sum(bool(r and r['over']) for r in res.values()), nobody, len(gone)))
    if a.plant: print('PLANT', 'caught in every class' if not missed else 'MISSED in ' + ' '.join(missed)); return 3 if missed else 1
    if a.plant_noship: ok = res[order[0]] is None; print('PLANT no ship:', 'INCONCLUSIVE as it must' if ok else 'MISSED'); return 2 if ok else 3
    return 2 if nobody or gone else int(rc)
if __name__ == '__main__': sys.exit(main())
