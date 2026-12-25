"""v5 LOD0 repairs of the Tripo bodies (hook module of refine.py / post.py: cfg v5.hooks, see UNITS). Units that are not named are untouched.
Geometry (before decimation, so every LOD gets it):
- clip: the boxes that take the Tripo running gear away dropped whole triangles by their centre, which left a saw-tooth edge of long shards (Ho-Ki nose,
  Ka-Chi behind the bow and along the tracks). Here the triangles are cut exactly at the box faces and loose scraps next to the box go.
- pads: ribs / handles that stick out through a draped red cross (the decal grid is 6-10 cm, the ribs 1-3 cm) are pressed onto the smooth panel surface.
Texture (paint areas given in metres on the model; a texel belongs to an area through the triangle that shows it):
- flat (col = given paint instead of the panel's own): every texel = colour of the whole panel + its own fine detail (texel - local median), so soft smudges, dark window blobs and the flat fills of
  kill_red / kill_white go, panel lines and rivets stay.
- camo: the Ho-Ki's camouflage was different on each side of every UV seam (torn-paper look). New camouflage from the 3-D position (no seams), Tripo's detail on top."""
import sys as _s5, os as _o5; _s5.path.insert(0, _o5.path.dirname(_o5.path.abspath(__file__)))
import numpy as np
from PIL import Image, ImageDraw
from scipy import ndimage
from paths5 import WORK
# areas: game metres on |x|: lo = (|x|, y, z), hi, n = (axis, sign, min cosine) of the face normal; k = median window (px of the 2048 atlas), clip = kept detail +- (0..255)
UNITS = {
    'jap_ambulance': dict(
        flat=[dict(lo=(0.55, 1.56, -2.95), hi=(1.3, 2.66, 0.62), n=(0, 0, 0.8), k=41, clip=(14, 8)),
              dict(lo=(0.0, 0.75, -3.1), hi=(0.95, 2.62, -2.5), n=(2, -1, 0.8), k=41, clip=(14, 8))],
        pads=[dict(axis=1, sign=-1, c=(0.0, 1.9), size=0.6), dict(axis=0, sign=1, c=(-1.3, 1.85), size=0.75)]),
    'us_ambulance': dict(
        flat=[dict(lo=(0.5, 0.62, -2.12), hi=(1.2, 1.86, 0.06), n=(0, 0, 0.8), k=41, clip=(14, 8)),
              dict(lo=(0.5, 0.55, 0.1), hi=(1.2, 1.28, 1.05), n=(0, 0, 0.8), k=41, clip=(14, 8)),
              dict(lo=(0.0, 1.6, -0.1), hi=(0.9, 2.2, 0.95), n=(1, 1, 0.6), k=41, clip=(12, 8))],
        pads=[dict(axis=2, sign=1, c=(0.0, -1.0), size=0.8)]),
    'us_jeep': dict(flat=[dict(lo=(0.0, 0.8, 0.7), hi=(0.5, 1.3, 1.75), n=(1, 1, 0.85), k=41, clip=(14, 8)),
                          dict(lo=(0.0, 0.8, 0.68), hi=(0.62, 1.3, 1.78), n=(1, 1, 0.45), k=41, clip=(14, 8), col=(96, 93, 66), soft=(0.28, 0.98, 1.52, 0.22))]),      # olive of the sides under the white star, fading out towards the hood edge
    'jap_apc': dict(clip=True, camo=dict(glass=((0.1, 1.46, 1.0), (0.55, 1.78, 2.4), 85), keep=[((0.0, -1.0, -3.0), (1.3, 0.93, 1.9))], side=(0.75, 1.0), lens=((0.66, 0.9, 2.34), (0.9, 1.16, 2.5), 110), k=25, clip=(26, 14))),
    'jap_amphibtank': dict(clip=True),
}

# ------------------------------------------------------------------ geometry
def _boxes(v2):
    b = [v2['tracks']['cut']] if v2.get('tracks') else []
    return [np.array(x, float) for x in b + [c['box'] for c in v2.get('cut', []) if c.get('box') and c.get('mirror', True)]]

def _split(poly, k, v):
    """convex polygon [(p5)] split at coordinate k = v -> (part below, part above); p5 = x y z u v"""
    lo, hi = [], []
    for i in range(len(poly)):
        a, b = poly[i], poly[(i + 1) % len(poly)]; da, db = a[k] - v, b[k] - v
        if da <= 0: lo.append(a)
        if da >= 0: hi.append(a)
        if da * db < 0:
            q = a + (b - a) * (da / (da - db)); q[k] = v; lo.append(q); hi.append(q)
    return lo if len(lo) > 2 else [], hi if len(hi) > 2 else []

def clip_box(P, F, UV, b):
    """remove everything inside the box (game metres on |x|); triangles across a face are cut there. Frame of refine.py: x right, y nose, z up"""
    lo, hi = b[[0, 2, 1]], b[[3, 5, 4]]; n = 0
    for s in (1, -1):
        C = P[F] * [s, 1, 1]; mn, mx = C.min(1), C.max(1); t = ((mx > lo + 1e-6) & (mn < hi - 1e-6)).all(1)
        if not t.any(): continue
        out = []
        for c, uv in zip(C[t], UV[t]):
            rest = [np.r_[p, q] for p, q in zip(c, uv)]
            for k in range(3):
                if rest: o, rest = _split(rest, k, lo[k]); out += [o] if o else []
                if rest: rest, o = _split(rest, k, hi[k]); out += [o] if o else []
        T = np.array([[q[0], q[i], q[i + 1]] for q in out for i in range(1, len(q) - 1)]).reshape(-1, 3, 5)
        A = np.linalg.norm(np.cross(T[:, 1, :3] - T[:, 0, :3], T[:, 2, :3] - T[:, 0, :3]), axis=1); T = T[A > 1e-7]; n += int(t.sum())
        F2 = np.arange(len(T) * 3).reshape(-1, 3) + len(P); P = np.vstack([P, T[..., :3].reshape(-1, 3) * [s, 1, 1]])
        F = np.vstack([F[~t], F2]); UV = np.vstack([UV[~t], T[..., 3:]])
    return P, F, UV, n

def scraps(P, F, boxes, size=0.45, near=0.12):
    """faces of loose pieces smaller than size that lie at a cut box"""
    from refine import comps
    lab = comps(len(P), np.r_[F[:, 0], F[:, 1]], np.r_[F[:, 1], F[:, 2]])[F[:, 0]]; dead = np.zeros(len(F), bool)
    for l in np.unique(lab):
        f = lab == l; q = P[np.unique(F[f])]; a = np.c_[np.abs(q[:, 0]), q[:, 2], q[:, 1]]
        if np.linalg.norm(np.ptp(a, axis=0)) < size and any(((a >= b[:3] - near) & (a <= b[3:] + near)).all(1).any() for b in boxes): dead |= f
    return dead

def after_fit(u, P, F, UV, v2, rep):
    c = UNITS.get(u, {})
    if c.get('clip'):
        from refine import weld, compact
        n = 0
        for b in _boxes(v2): P, F, UV, k = clip_box(P, F, UV, b); n += k
        P, F, ok = weld(P, F); P, F, UV = compact(P, F[ok], UV[ok]); rep['clean5_clipped'] = n
    return P, F, UV

def refine_end(u, P, F, UV, v2, rep):
    c = UNITS.get(u, {}); P = P.copy()
    if c.get('clip'):      # the straightening may have moved a cut edge by a few mm: cut again, then drop the scraps
        from refine import weld, compact
        bx = _boxes(v2)
        for b in bx: P, F, UV, _ = clip_box(P, F, UV, b)
        P, F, ok = weld(P, F); F, UV = F[ok], UV[ok]; d = scraps(P, F, bx); P, F, UV = compact(P, F[~d], UV[~d]); rep['clean5_scraps'] = int(d.sum())
    for q in c.get('pads', []):
        ax, sg = q['axis'], q['sign']; o = [k for k in range(3) if k != ax]; h = q['size'] / 2 + 0.03; tot = 0
        for m in ((1, -1) if ax == 0 else (1,)):
            s = sg * m; d = s * P[:, ax]; a, b = P[:, o[0]] - q['c'][0], P[:, o[1]] - q['c'][1]
            i = np.where((np.abs(a) < h) & (np.abs(b) < h) & (d > 0))[0]; i = i[d[i] > d[i].max() - 0.12]
            if len(i) < 8: continue
            X = np.c_[np.ones(len(i)), a[i], b[i], a[i] ** 2, b[i] ** 2]; w = np.ones(len(i), bool)
            for _ in range(8):     # surface without the ribs: outliers above it leave the fit
                k = np.linalg.lstsq(X[w], d[i][w], rcond=None)[0]; r = d[i] - X @ k; w = r < max(0.004, np.median(r[w]) + 0.004)
                if w.sum() < 8: break
            f = X @ k + 0.003; up = d[i] > f; P[i[up], ax] = s * f[up]; tot += int(up.sum())
        rep.setdefault('clean5_pads', []).append(tot)
    return P, F, UV

# ------------------------------------------------------------------ texture
def _mesh(u):
    q = np.load(WORK + u + '/refined.npz'); V = q['V'].astype(float)[:, [0, 2, 1]]; T = q['F']; UV = q['UV'].astype(float); C = V[T]
    n = np.cross(C[:, 1] - C[:, 0], C[:, 2] - C[:, 0]) * -1; n /= np.maximum(np.linalg.norm(n, axis=1), 1e-12)[:, None]; return C, n, np.stack([UV[..., 0], 1 - UV[..., 1]], -1)

def _mask(uv, sel, size, grow=1):
    im = Image.new('L', size, 0); d = ImageDraw.Draw(im); W, H = size
    for t in uv[sel]: d.polygon([(x * W - 0.5, y * H - 0.5) for x, y in t], fill=255, outline=255)
    m = np.asarray(im) > 0; return ndimage.binary_dilation(m, iterations=grow) if grow else m

def _detail(a, m, k, clip):
    """a - local median inside the mask (texels outside it do not count: filled from the nearest one inside), clipped to -clip[0]..+clip[1]"""
    ii = ndimage.distance_transform_edt(~m, return_distances=False, return_indices=True); ys, xs = np.where(m)
    s = (slice(max(0, ys.min() - k), ys.max() + k + 1), slice(max(0, xs.min() - k), xs.max() + k + 1)); g = a[ii[0], ii[1]].mean(-1)[s]; r = np.zeros(a.shape[:2], 'f4')
    md = ndimage.zoom(ndimage.median_filter(g[::2, ::2], size=k // 2 | 1), 2, order=1)[:g.shape[0], :g.shape[1]]; md = np.pad(md, [(0, g.shape[0] - md.shape[0]), (0, g.shape[1] - md.shape[1])], 'edge')
    r[s] = np.clip(g - md, -clip[0], clip[1]); return r

def _pos(uv, C, size):
    """model position (m) shown by every texel + mask of the texels that are used"""
    W, H = size
    pos = np.zeros(size[::-1] + (3,), 'f4'); m = np.zeros(size[::-1], bool)
    for t, X in zip(uv, C):      # position of every texel (barycentric), 1.5 px over the triangle edge
        p = t * (W, H) - 0.5; x0, y0 = np.maximum(np.floor(p.min(0)).astype(int) - 1, 0); x1, y1 = np.minimum(np.ceil(p.max(0)).astype(int) + 2, (W, H))
        e1, e2 = p[1] - p[0], p[2] - p[0]; D = e1[0] * e2[1] - e1[1] * e2[0]
        if abs(D) < 1e-6 or x1 <= x0 or y1 <= y0: continue
        gx, gy = np.meshgrid(np.arange(x0, x1) - p[0, 0], np.arange(y0, y1) - p[0, 1]); b1 = (gx * e2[1] - gy * e2[0]) / D; b2 = (gy * e1[0] - gx * e1[1]) / D
        e = 1.5 * max(np.linalg.norm(e1), np.linalg.norm(e2), np.linalg.norm(e2 - e1)) / abs(D); core = (b1 >= -1e-3) & (b2 >= -1e-3) & (b1 + b2 <= 1.001)
        wide = (b1 >= -e) & (b2 >= -e) & (b1 + b2 <= 1 + e) & ~m[y0:y1, x0:x1]; w = core | wide
        pos[y0:y1, x0:x1][w] = (X[0] + b1[..., None] * (X[1] - X[0]) + b2[..., None] * (X[2] - X[0]))[w]; m[y0:y1, x0:x1] |= w
    return pos, m

def _camo(p, seed=11):
    """soft-edged three-colour IJA camouflage from the position (|x|, y, z) in metres"""
    rng = np.random.default_rng(seed); f = []
    for j in range(2):
        v = 0
        for w, a in ((2.9, 1.0), (5.5, 0.5), (12.0, 0.18)):
            for _ in range(5): d = rng.normal(size=3); d /= np.linalg.norm(d); v = v + a * np.sin(p @ d * w * rng.uniform(.8, 1.25) + rng.uniform(0, 6.28))
        f.append(v / 2.2)
    s = lambda t: np.clip(t / 0.07 + 0.5, 0, 1)[:, None]; K, B, G = np.array((128, 112, 78.)), np.array((92, 70, 48.)), np.array((74, 78, 52.))
    c = K + (B - K) * s(f[0] - 0.35); return c + (G - c) * s(f[1] - 0.45)

def tex(u, img, v2, pr):
    c = UNITS.get(u, {})
    if not (c.get('flat') or c.get('camo')): return img
    a = np.asarray(img).astype('f4').copy(); size = (a.shape[1], a.shape[0]); C, n, uv = _mesh(u); cen = C.mean(1); cen[:, 0] = np.abs(cen[:, 0]); nn = n.copy(); nn[:, 0] = np.abs(nn[:, 0])
    rng = np.random.default_rng(5); grain = ndimage.gaussian_filter(rng.normal(0, 4, a.shape[:2]), 0.8)
    for r in c.get('flat', []):
        ax, sg, co = r['n']; sel = ((cen >= r['lo']) & (cen <= r['hi'])).all(1) & ((nn[:, ax] * (sg or 1)) > co)
        if not sel.any(): pr.setdefault('clean5_empty', []).append(r['lo']); continue
        m = _mask(uv, sel, size)
        px = a[m]; L = px.mean(1); lo, hi = np.percentile(L, (35, 80)); col = np.median(px[(L >= lo) & (L <= hi)], 0)
        col = np.array(r['col'], 'f4') if r.get('col') else col
        w = 1.0
        if r.get('soft'):      # (half width, z0, z1, fade): full paint inside, fading out over fade metres
            x0, z0, z1, f = r['soft']; p, _ = _pos(uv[sel], C[sel], size); p = p[m]; w = np.clip(1 - np.hypot(np.maximum(np.abs(p[:, 0]) - x0, 0), np.maximum(np.maximum(z0 - p[:, 2], p[:, 2] - z1), 0)) / f, 0, 1); w = (w * w * (3 - 2 * w))[:, None]
        a[m] = a[m] * (1 - w) + w * (col + (_detail(a, m, r['k'], r['clip']) + grain)[m][:, None]); pr.setdefault('clean5_flat', []).append([int(m.sum()), [round(float(x)) for x in col]])
    if c.get('camo'):
        q = c['camo']; keep = np.zeros(len(C), bool)
        for lo, hi in q['keep']: keep |= ((cen >= lo) & (cen <= hi)).all(1)
        W, H = size; lo, hi, dark = q['glass']; mid = np.clip((uv.mean(1) * (W, H)).astype(int), 0, (W - 1, H - 1))
        keep |= ((cen >= lo) & (cen <= hi)).all(1) & (a[mid[:, 1], mid[:, 0]].mean(1) < dark)      # window glass
        keep |= (nn[:, 0] > 0.7) & (cen[:, 0] < q['side'][0]) & (cen[:, 1] < q['side'][1]); lo, hi, lit = q['lens']      # lower hull sides, headlight glass
        keep |= ((cen >= lo) & (cen <= hi)).all(1) & (a[mid[:, 1], mid[:, 0]].mean(1) > lit)
        pos, m = _pos(uv[~keep], C[~keep], size)
        p = pos[m]; p[:, 0] = np.abs(p[:, 0]); a[m] = _camo(p) + (_detail(a, m, q['k'], q['clip']) + grain)[m][:, None]; pr['clean5_camo_px'] = int(m.sum())
    return Image.fromarray(a.clip(0, 255).round().astype('u1'))
