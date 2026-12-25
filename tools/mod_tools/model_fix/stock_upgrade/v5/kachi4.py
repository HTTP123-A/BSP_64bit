"""v4 item 2 hooks for jap_amphibtank (Ka-Chi), called by post.py via cfg v4 "hooks": ["kachi4"]. Game frame: x right, y up, z nose.
tex(u, img, v2, pr)  : tone match of the Tripo atlas area to the stock body texture.
    Reference = stock LOD0 body (no crew, no track boxes), faces that can be seen (normal y > -0.3), PAINTED texels only (luminance >= 6/255;
    the stock map gives its hidden faces - hull bottom, deck slab under the deck plate, track-box insides - pure black, 34 % of the area).
    Tripo side = body_lod0 faces after the v4/v3 cuts (tracks, stack), same face/texel rule, both area-weighted (Dirichlet samples per face).
    1) luminance: monotone quantile curve (2..98 %) applied to a low-pass base, high-pass detail added back 1:1 (weathering contrast kept),
       then a small monotone correction so the body quantiles land on the stock ones;
    2) colour: per-pixel chroma ratio rgb/L shifted by alpha x (stock mean ratio - Tripo mean ratio) -> mean hue/sat towards stock olive,
       per-pixel colour variation kept, luminance re-imposed.
cuts(u, li, ...)  : the Tripo stack (v3 symmetrize merged two stacks into one blob) - box cut on all LODs.
parts(u, li, ...) : raised engine-deck plate over the stack hole + one lathe snorkel (flange, pipe, open cowl with a dark intake ring, domed top)
    at the stock snorkel place (stock comp 'stack' box centre), body paint UV; logged with round3.log (LOD0 36 segments).
cfg v4 "kachi": {"alpha": .., "snorkel": {...}} overrides the defaults below."""
import sys as _s4, os as _o4; _s4.path.insert(0, _o4.path.dirname(_o4.path.abspath(__file__))) if '__file__' in dir() else None
from paths5 import R, WORK, OVL, TAG, T4, merged
import numpy as np, colorsys
from PIL import Image
from scipy import ndimage
STEX = 'C:/BSP/BSP_Source/out/game/models/textures/jap_amphibtank.dds'
STOCK = R + 'before/models/vehicles/jap_amphibtank.mmod'
W709 = np.array([.2126, .7152, .0722]); QS = np.linspace(0.02, 0.98, 49); BLACK = 6.0; S, TOP = 2048, 1792
SNORKEL = dict(r=0.43, rc=0.51, y_hood=3.21, top=3.50, plate=[0.92, 2.33, 2.50, -2.98, -1.74], cut=[0.0, 2.47, -2.75, 0.95, 4.3, -1.75], segs=[36, 16, 10])
ALPHA = 0.85

def kcfg(v2):
    k = v2.get('kachi', {}); sn = dict(SNORKEL); sn.update(k.get('snorkel', {})); return k.get('alpha', ALPHA), sn

def face_n(P, T, N=None):
    n = np.cross(P[T[:, 1]] - P[T[:, 0]], P[T[:, 2]] - P[T[:, 0]]); n = n / np.maximum(np.linalg.norm(n, axis=1), 1e-12)[:, None]
    if N is not None: n *= np.where((n * N[T].mean(1)).sum(1) < 0, -1, 1)[:, None]
    return n

def sample(P, UV, T, img, n=48, seed=1):
    """area-weighted texel samples: n Dirichlet points per face -> colours (k, 3), weights (k,)"""
    A = np.linalg.norm(np.cross(P[T[:, 1]] - P[T[:, 0]], P[T[:, 2]] - P[T[:, 0]]), axis=1) / 2
    B = np.random.default_rng(seed).dirichlet((1, 1, 1), n)
    uv = np.einsum('nj,tjk->tnk', B, UV[T][:, :, :2]).reshape(-1, 2); h, w = img.shape[:2]
    c = img[np.clip((uv[:, 1] % 1 * h).astype(int), 0, h - 1), np.clip((uv[:, 0] % 1 * w).astype(int), 0, w - 1)]
    return c[:, :3].astype('f8'), np.repeat(A / n, n)

def painted(c, W):
    k = c @ W709 >= BLACK; return c[k], W[k]

def wq(L, W, qs=QS):
    o = np.argsort(L); cw = np.cumsum(W[o]); cw /= cw[-1]; return L[o][np.clip(np.searchsorted(cw, qs), 0, len(L) - 1)]

def stats(c, W):
    """luminance p5/25/50/75/95 (0..255 display values), mean RGB, hue (deg) / sat of the mean colour, mean chroma ratio rgb/L"""
    L = c @ W709; m = (c * W[:, None]).sum(0) / W.sum(); h, s, v = colorsys.rgb_to_hsv(*(m / 255))
    return dict(p=[float(x) for x in wq(L, W, [.05, .25, .5, .75, .95])], meanL=float((L * W).sum() / W.sum()), rgb=[float(x) for x in m],
                hue=h * 360, sat=s, ratio=m / max(float(m @ W709), 1e-6))

_ST = {}
def stock_samples():
    """stock LOD0 body (no crew, no track-box comps), visible faces, painted texels"""
    if 'c' in _ST: return _ST['c'], _ST['W']
    import mmodio, stock
    m = mmodio.Model(STOCK); img = np.asarray(Image.open(STEX).convert('RGB')).astype('f4')
    P, T, tl, comps = stock.body_parts('jap_amphibtank')
    it = next(i for i in m.items if any(m.resources[r].name == 'Mesh' for r in i['res']))
    c = next(m.resources[r] for r in it['res'] if m.resources[r].name == 'Mesh'); st, idx, subs, lods, wm = mmodio.mesh_parts(c); Us, Ns = [], []
    for i in range(lods[0][2], lods[0][3] + 1):        # same traversal as stock.body_parts
        if any(k in subs[i]['tex'][0][1].lower() for k in stock.CREW): continue
        _, a, _, _ = mmodio.decode_stream(*st[subs[i]['stream']]); Us.append(a['u0'][:, :2]); Ns.append(a['n'][:, :3] if 'n' in a else np.zeros((len(a['u0']), 3)))
    UV = np.vstack(Us); trk = [q['id'] for q in comps if abs(q['lo'][0]) > 1.2 and q['hi'][1] < 1.3]
    T = T[~np.isin(tl, trk)]; n = face_n(P, T); T = T[n[:, 1] > -0.3]
    _ST['c'], _ST['W'] = painted(*sample(P, UV, T, img)); return _ST['c'], _ST['W']

def stock_place():
    """stock snorkel: the centred stock component above the deck behind the turret with the lowest base (stack; the hood sits on it)"""
    import stock
    P, T, tl, comps = stock.body_parts('jap_amphibtank')
    c = [q for q in comps if q['lo'][1] > 2.3 and q['hi'][1] > 3.1 and q['hi'][2] < -1.5 and abs(q['lo'][0] + q['hi'][0]) < 0.1]
    st = min(c, key=lambda q: q['lo'][1]); hood = max(c, key=lambda q: q['hi'][1])
    return dict(x=float((st['lo'][0] + st['hi'][0]) / 2), z=float((st['lo'][2] + st['hi'][2]) / 2), lo=st['lo'].tolist(), hi=st['hi'].tolist(), hood_lo=hood['lo'].tolist(), hood_hi=hood['hi'].tolist())

def body_regions(v2):
    sn = kcfg(v2)[1]; reg = [dict(box=sn['cut'], mirror=True)]
    if v2.get('tracks'): reg.append(dict(box=v2['tracks']['cut'], mirror=True))
    return reg

def body_samples(u, img, v2):
    """Tripo body LOD0 after cuts, visible faces, painted texels of img (the 2048 x 1792 Tripo area, top-origin UV)"""
    import round3
    q = dict(np.load(WORK + u + '/body_lod0.npz')); q, _ = round3.cut(q, body_regions(v2), 0); n = face_n(q['P'], q['T'], q['N'])
    return painted(*sample(q['P'], q['UV'], q['T'][n[:, 1] > -0.3], img))

def mono(x, y, lo=0.35, hi=2.5):
    """monotone piecewise-linear curve through quantile pairs, slopes clipped (no posterisation / no blow-up), extended to 0..255"""
    x = np.maximum.accumulate(np.asarray(x, float)); y = np.maximum.accumulate(np.asarray(y, float))
    keep = np.r_[True, np.diff(x) > 0.25]; x, y = x[keep], y[keep]
    s = np.clip(np.diff(y) / np.diff(x), lo, hi); k = len(x) // 2; yy = np.empty_like(x); yy[k] = y[k]
    for i in range(k + 1, len(x)): yy[i] = yy[i - 1] + s[i - 1] * (x[i] - x[i - 1])
    for i in range(k - 1, -1, -1): yy[i] = yy[i + 1] - s[i] * (x[i + 1] - x[i])
    x = np.r_[0, x, 255]; yy = np.r_[max(0, yy[0] - x[1] * s[0]), yy, yy[-1] + (255 - x[-2]) * s[-1]]
    return lambda v: np.interp(v, x, yy)

def tex(u, img, v2, pr):
    alpha, _ = kcfg(v2); a = np.asarray(img).astype('f8'); sc, sw = stock_samples(); S0 = stats(sc, sw); qs = wq(sc @ W709, sw)
    c0, w0 = body_samples(u, a, v2); B0 = stats(c0, w0)
    L = a @ W709; base = ndimage.gaussian_filter(L, 2.5); det = L - base
    f = mono(wq(c0 @ W709, w0), qs); L1 = np.clip(f(base) + det, 0, 255)
    a1 = a * (L1 / np.maximum(L, 1e-3))[..., None]                       # luminance moved, colour ratios unchanged
    c1, w1 = body_samples(u, a1, v2); g = mono(wq(c1 @ W709, w1), qs, 0.6, 1.6); L2 = np.clip(g(L1), 0, 255)   # small residual correction
    ratio = a / np.maximum(L, 4.0)[..., None]; dr = alpha * (S0['ratio'] - B0['ratio']); r2 = np.clip(ratio + dr, 0, None)
    out = r2 * L2[..., None]; out *= (L2 / np.maximum(out @ W709, 1e-3))[..., None]
    out = np.clip(out, 0, 255); c2, w2 = body_samples(u, out, v2); B2 = stats(c2, w2)
    fmt = lambda s_: dict(p=[round(x, 1) for x in s_['p']], meanL=round(s_['meanL'], 1), rgb=[round(x, 1) for x in s_['rgb']], hue=round(s_['hue'], 1), sat=round(s_['sat'], 3))
    pr['kachi4_tex'] = dict(stock=fmt(S0), tripo_in=fmt(B0), tripo_out=fmt(B2), alpha=alpha, note='pre bright_fix; stock = painted visible texels')
    print('KACHI4 tex stock', fmt(S0), '\n  in ', fmt(B0), '\n  out', fmt(B2))
    return Image.fromarray(out.round().astype('u1'))

def cuts(u, li, v2, b0, pr):
    return [dict(box=kcfg(v2)[1]['cut'], mirror=True)]

def deck_plate(sn):
    import apc, post
    px, y0, y1, z0, z1 = sn['plate']; P, N, U, T = apc.box([-px, y0, z0], [px, y1, z1], uv=(1919, 128))
    U = np.array([post.UVT(1919 + 100 * (p[0] / px), 128 + 100 * ((p[2] - (z0 + z1) / 2) / ((z1 - z0) / 2))) for p in P])   # planar in the paint swatch
    return P, N, U, T

def snorkel(sn, place, li):
    """lathe along +y from y_a (plate top - 0.04): flange, pipe, open cowl (dark intake ring under it), domed top"""
    import post, round3
    r, rc = sn['r'], sn['rc']; ya = sn['plate'][2] - 0.04; hb = sn['y_hood'] - ya; ht = sn['top'] - ya; N = sn['segs'][li]
    if li == 0:
        prof = [('paint', [(r + 0.06, 0.02), (r + 0.06, 0.07), (r + 0.01, 0.09), (r, 0.10), (r, hb + 0.06)]),
                ('dark', [(r, hb + 0.06), (rc - 0.015, hb + 0.06), (rc - 0.015, hb)]),
                ('paint', [(rc - 0.015, hb), (rc, hb), (rc, ht - 0.07), (rc - 0.015, ht - 0.04), (rc - 0.09, ht - 0.015), (0.0, ht)])]
    elif li == 1:
        prof = [('paint', [(r + 0.05, 0.02), (r + 0.05, 0.07), (r, 0.09), (r, hb + 0.06)]), ('dark', [(r, hb + 0.06), (rc - 0.015, hb + 0.06), (rc - 0.015, hb)]),
                ('paint', [(rc - 0.015, hb), (rc, hb), (rc, ht - 0.05), (rc - 0.08, ht - 0.01), (0.0, ht)])]
    else:
        prof = [('paint', [(r, 0.02), (r, hb)]), ('dark', [(r, hb), (rc, hb)]), ('paint', [(rc, hb), (rc, ht - 0.03), (0.0, ht)])]
    c = np.array([place['x'], ya, place['z']]); part = post.lathe(prof, N, [0, 0, 0], 1, rc)
    round3.log('snorkel', c + [0, (0.10 + hb + 0.06) / 2, 0], (0, 1, 0), r, hb + 0.06 - 0.10, li)
    round3.log('snorkel_cap', c + [0, (hb + ht - 0.07) / 2, 0], (0, 1, 0), rc, ht - 0.07 - hb, li)
    return round3.place(part, c, (0, 1, 0))

def parts(u, li, v2, b0, pr):
    _, sn = kcfg(v2); pl = stock_place(); place = dict(x=0.0 if abs(pl['x']) < 0.05 else pl['x'], z=pl['z'])
    if li == 0: pr['kachi4_snorkel'] = dict(stock=pl, new=dict(x=place['x'], z=place['z'], r=sn['r'], rc=sn['rc'], base=sn['plate'][2], hood=sn['y_hood'], top=sn['top'], segs=sn['segs']))
    return [deck_plate(sn), snorkel(sn, place, li)]
