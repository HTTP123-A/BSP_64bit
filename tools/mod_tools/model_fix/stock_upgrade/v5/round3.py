"""v3 round parts: clean procedural lathe parts replacing faceted Tripo ones (game frame: x right, y up, z nose).
- rot_to / place: build a part on the local x axis (post.lathe / post.wheel convention) and turn it onto any axis
- lamp(): headlight = painted bucket + steel rim + domed glass lens (lens swatch in the atlas strip)
- barrel(): gun barrel with muzzle ring and dark bore
- spare(): spare tyre = post.wheel on any axis
- tracked(): full running gear for tracked units (one band track per side over sprocket, idler, road wheels, return rollers,
  sprocket teeth, a dark hull side plate behind it)
- cut(): remove Tripo triangles (centroid inside boxes / cylinders) where a procedural part takes over
- strip3(): the 256-px atlas strip drawn at 4x and filtered down (anti-aliased swatches), new lens/steel/track-link swatches
Every part is logged in ROUND (kind, c, axis, r, w) for check2's roundness test."""
import numpy as np
from PIL import Image, ImageDraw, ImageFilter
import post, apc
UVT = post.UVT; S = post.S; TOP = post.TOP
ROUND = []

def rot_to(axis):
    a = np.asarray(axis, float); a /= np.linalg.norm(a)
    up = np.array([0, 1.0, 0]) if abs(a[1]) < 0.9 else np.array([1.0, 0, 0])
    c2 = np.cross(a, up); c2 /= np.linalg.norm(c2); c1 = np.cross(c2, a)
    return np.c_[a, c1, c2]          # columns: local x -> axis

def place(part, c, axis):
    P, N, U, T = part; Rm = rot_to(axis)
    return P @ Rm.T + np.asarray(c, float), N @ Rm.T, U, T

def log(kind, c, axis, r, w, lod):
    if lod == 0: ROUND.append(dict(kind=kind, c=[float(x) for x in c], axis=[float(x) for x in np.asarray(axis, float) / np.linalg.norm(axis)], r=float(r), w=float(w)))

def lamp(c_front, r, axis=(0, 0, 1), N=40, lod=0, d=0.17):
    """headlight whose lens front is at c_front, looking along axis"""
    prof = [('paint', [(0.0, -d), (0.55 * r, -d), (0.9 * r, -0.55 * d), (r * 1.0, -0.12 * d), (r * 1.04, 0.0)]),
            ('steel', [(r * 1.04, 0.0), (r * 1.06, 0.012), (r * 0.98, 0.024), (r * 0.9, 0.02)]),
            ('lens', [(r * 0.9, 0.02), (r * 0.65, 0.032), (r * 0.3, 0.039), (0.0, 0.041)])]
    if lod >= 1: prof = [('paint', [(0.0, -d), (r, -0.3 * d), (r * 1.04, 0.0)]), ('steel', [(r * 1.04, 0.0), (r * 0.9, 0.02)]), ('lens', [(r * 0.9, 0.02), (0.0, 0.04)])]
    part = post.lathe(prof, N, [0, 0, 0], 1, r)
    log('lamp', c_front, axis, r * 1.04, 0.04, lod)
    return place(part, c_front, axis)

def barrel(c0, c1, r0, r1, N=32, lod=0, kind='paint'):
    """gun barrel from c0 (breech, inside the mantlet) to c1 (muzzle), radius r0 -> r1"""
    c0, c1 = np.asarray(c0, float), np.asarray(c1, float); ax = c1 - c0; L = np.linalg.norm(ax); rb = r1 * 0.55
    prof = [(kind, [(0.0, 0.0), (r0, 0.0), (r0, 0.08 * L), (r1, L - 0.07), (r1 * 1.28, L - 0.06), (r1 * 1.28, L)]),
            ('dark', [(r1 * 1.28, L), (rb, L), (rb, L - 0.25), (0.0, L - 0.25)])]
    if lod >= 1: prof = [(kind, [(0.0, 0.0), (r0, 0.0), (r1, L - 0.06), (r1 * 1.25, L)]), ('dark', [(r1 * 1.25, L), (0.0, L - 0.02)])]
    part = post.lathe(prof, N, [0, 0, 0], 1, r1 * 1.3)
    log('barrel', (c0 + c1) / 2, ax, r1, L, lod)
    return place(part, c0, ax)

def spare(c, r, w, axis, N=40, lod=0):
    part = post.wheel([0, 0, 0], r, w, 1, N, lod, lugs=(18 if lod == 0 else 0))
    log('spare', c, axis, r, w, lod)
    return place(part, c, axis)

def wheel_x(c, r, w, side, N, lod, kind='wheel', **kw):
    log(kind, c, (1, 0, 0), r, w, lod)
    return post.wheel(c, r, w, side, N, lod, **kw)

def teeth(c, r, w, side, n, h=0.035):
    """sprocket teeth: n boxes around the rim (x axis)"""
    P, N_, T = [], [], []
    for k in range(n):
        a0 = k * 2 * np.pi / n; p_, n_, t_ = post.box_polar(c, side, a0, a0 + 0.45 * 2 * np.pi / n, -w * 0.3, w * 0.3, r - 0.01, r + h)
        T += (np.array(t_) + len(P)).tolist(); P += p_; N_ += n_
    P, N_, T = np.array(P), np.array(N_, float), np.array(T)
    d = (np.cross(P[T[:, 1]] - P[T[:, 0]], P[T[:, 2]] - P[T[:, 0]]) * N_[T].sum(1)).sum(1); T[d < 0] = T[d < 0][:, [0, 2, 1]]
    return P, N_, np.tile(UVT(960, 60), (len(P), 1)), T

def track_band(xc, w, circles, n, th, per):
    """band track over the convex hull of the wheel circles (loop in z-y, axis x): outer tread, inner face, two side walls.
    Quads are split at every texture repeat (s = k * per) so the link texture never wraps backwards across a quad."""
    o, s = apc.hull2d(circles, n)
    ks = np.arange(per, s[-1], per); ss = np.unique(np.r_[s, ks]); o = np.c_[np.interp(ss, s, o[:, 0]), np.interp(ss, s, o[:, 1])]; s = ss
    d = o - o[:-1].mean(0); g = np.gradient(o, axis=0); nrm2 = np.c_[g[:, 1], -g[:, 0]]; nrm2 /= np.linalg.norm(nrm2, axis=1)[:, None] + 1e-12
    if (nrm2 * d).sum(1).mean() < 0: nrm2 = -nrm2
    nrm2[-1] = nrm2[0]; out = o + nrm2 * th; P, N, UV, T = [], [], [], []; h = w / 2
    def quad(p4, n4, uv4):
        b = len(P); P.extend(p4); N.extend(n4); UV.extend(uv4); T.extend([[b, b + 2, b + 1], [b + 1, b + 2, b + 3]])
    for k in range(len(s) - 1):
        rep = np.floor((s[k] + s[k + 1]) / 2 / per); u0 = (s[k] / per - rep) * 1021 + 1; u1 = (s[k + 1] / per - rep) * 1021 + 1
        for curve, flip in ((out, 1), (o, -1)):
            q0, q1 = curve[k], curve[k + 1]; m0, m1 = nrm2[k] * flip, nrm2[k + 1] * flip
            quad([[xc - h, q0[1], q0[0]], [xc + h, q0[1], q0[0]], [xc - h, q1[1], q1[0]], [xc + h, q1[1], q1[0]]],
                 [[0, m0[1], m0[0]], [0, m0[1], m0[0]], [0, m1[1], m1[0]], [0, m1[1], m1[0]]],
                 [((u0 + .5) / S, (TOP + 131 + .5) / S), ((u0 + .5) / S, (TOP + 252 + .5) / S), ((u1 + .5) / S, (TOP + 131 + .5) / S), ((u1 + .5) / S, (TOP + 252 + .5) / S)])
        for sx in (-1, 1):
            x = xc + sx * h
            quad([[x, o[k][1], o[k][0]], [x, out[k][1], out[k][0]], [x, o[k + 1][1], o[k + 1][0]], [x, out[k + 1][1], out[k + 1][0]]], [[sx, 0, 0]] * 4, [UVT(1700, 60)] * 4)
    P, N, T = np.array(P, float), np.array(N, float), np.array(T)
    d = (np.cross(P[T[:, 1]] - P[T[:, 0]], P[T[:, 2]] - P[T[:, 0]]) * N[T].sum(1)).sum(1); T[d < 0] = T[d < 0][:, [0, 2, 1]]
    return P, N, np.array(UV), T

def tracked(tc, lod, Ns):
    """tc: dict(x=[xin, xout], z=[zrear, zfront], sprocket=[z, y, r] (front drive), idler=[z, y, r], road=dict(n, r, z=[z0, z1]),
    rollers=dict(n, r, y), th, per, plate=[x, y0, y1])"""
    parts = []; N = Ns[lod]; th = tc.get('th', 0.045); xi, xo = tc['x']; xc = (xi + xo) / 2; tw = xo - xi
    sp, idl = tc['sprocket'], tc['idler']; rd = tc['road']
    rz = np.linspace(rd['z'][0], rd['z'][1], rd['n']); rr = rd['r']
    circles = [(sp[0], sp[1], sp[2]), (idl[0], idl[1], idl[2])] + [(z, rr + th, rr) for z in rz]
    ro = tc.get('rollers')
    if ro: circles_top = [(z, ro['y'], ro['r']) for z in np.linspace(rz[0] + 0.3, rz[-1] - 0.3, ro['n'])]
    else: circles_top = []
    for s in (-1, 1):
        Pt, Nt, Ut, Tt = track_band(xc, tw, circles + circles_top, (160, 72, 28)[lod], th, tc.get('per', 2.4))
        Pt[:, 0] *= s; Nt[:, 0] *= s
        if s < 0: Tt = Tt[:, [0, 2, 1]]
        parts.append((Pt, Nt, Ut, Tt))
        ww = tw * 0.78
        for k, (z, y, r) in enumerate(circles):
            kind = 'sprocket' if k == 0 else ('idler' if k == 1 else 'road')
            Nr = N if kind != 'road' else (30, 14, 10)[lod]
            parts.append(wheel_x([s * xc, y, z], r, ww, s, Nr, lod, kind, hub=lod == 0, lugs=0, outer_only=kind == 'road'))
            if kind == 'sprocket' and lod < 2: parts.append(teeth([s * xc, y, z], r, ww, s, 12 if lod == 0 else 8))
        for (z, y, r) in circles_top:
            parts.append(wheel_x([s * xc, y, z], r, tw * 0.5, s, (30, 10, 8)[lod], lod, 'roller', hub=False, lugs=0, outer_only=True))
        if tc.get('plate'):     # dark hull side plate behind the running gear (Tripo's hull side was cut away); v5: on LOD2 too, one saw through between the wheels
            px, y0, y1 = tc['plate']; zl = min(idl[0], sp[0]) - 0.1; zh = max(idl[0], sp[0]) + 0.1
            parts.append(apc.box([min(s * px, s * (px + 0.02)), y0, zl], [max(s * px, s * (px + 0.02)), y1, zh], uv=(1600, 60)))
            if lod == 0:   # axle stubs from the plate to each wheel
                for (z, y, r) in circles:
                    a, b = sorted([s * px, s * (xc - ww / 2)]); parts.append(apc.box([a, y - 0.04, z - 0.04], [b, y + 0.04, z + 0.04], uv=(1600, 60)))
    return parts

def cut(q, regions, lod):
    """drop triangles whose centroid is inside a region. region: {'box': [x0,y0,z0,x1,y1,z1], 'mirror': bool} on |x| if mirror,
    or {'cyl': [x,y,z], 'axis': [...], 'r': r, 'a': [a0, a1], 'mirror': bool}; 'lods': [..] (default all)"""
    P, T = q['P'], q['T']; C = P[T].mean(1); kill = np.zeros(len(T), bool)
    for g in regions:
        if lod not in g.get('lods', [0, 1, 2]): continue
        cc = C.copy()
        if g.get('mirror', True): cc[:, 0] = np.abs(cc[:, 0])
        if 'box' in g:
            b = np.asarray(g['box'], float); kill |= ((cc >= b[:3]) & (cc <= b[3:])).all(1)
        else:
            ax = np.asarray(g['axis'], float); ax /= np.linalg.norm(ax); d = cc - np.asarray(g['cyl'], float); a = d @ ax
            rad = np.linalg.norm(d - a[:, None] * ax, axis=1); kill |= (rad <= g['r']) & (a >= g['a'][0]) & (a <= g['a'][1])
    q = dict(q); q['T'] = T[~kill]; return q, int(kill.sum())

def front_of(q, x, y, r):
    """lens front z: highest z of body vertices within 0.7 r of (x, y) on the front"""
    P = q['P']; m = np.hypot(P[:, 0] - x, P[:, 1] - y) < 0.7 * r
    return float(P[m, 2].max()) if m.any() else None

def strip3(body_rgb, K=4):
    """bottom 256-px strip, drawn at K x and LANCZOS-filtered down (no stair-stepped circles). Swatch layout (strip px):
    tread carcass 0..767 x 0..127 | lens 768..895 x 0..127 | steel 896..1023 x 0..127 | track links 0..1023 x 128..255 |
    wheel face 1024..1279 | decal 1280..1535 | chassis dark 1536..1791 x 0..127, lug rubber x 128..255 | body paint 1792..2047"""
    W, H = S * K, (S - TOP) * K; rub = (27, 26, 25); im = Image.new('RGB', (W, H), rub); d = ImageDraw.Draw(im); k = K
    for i in range(72):      # carcass sipes
        x0 = i * 768 / 72; d.line([(x0 * k, 6 * k), ((x0 + 4) * k, 122 * k)], fill=(19, 19, 18), width=2 * k)
    # lens: pale glass with a darker reflector ring and a soft highlight
    lx, ly, lr = 832 * k, 64 * k, 62 * k
    for i in range(40):
        f = i / 39; c = tuple(int(v) for v in np.array((150, 152, 146)) * (1 - f) + np.array((236, 234, 222)) * f)
        rr = lr * (1 - 0.95 * f); d.ellipse([lx - rr, ly - rr, lx + rr, ly + rr], fill=c)
    for i in range(6): d.ellipse([lx - lr * (0.3 + 0.1 * i), ly - lr * (0.3 + 0.1 * i), lx + lr * (0.3 + 0.1 * i), ly + lr * (0.3 + 0.1 * i)], outline=(170, 170, 160), width=k)
    d.ellipse([lx - lr * 0.55, ly - lr * 0.6, lx - lr * 0.15, ly - lr * 0.25], fill=(250, 250, 244))
    for y in range(128):     # steel: brushed grey
        g = int(96 + 30 * np.sin(y / 9.0) + 10 * (y / 127)); d.rectangle([896 * k, y * k, 1023 * k, (y + 1) * k], fill=(g, g, g - 4))
    # track links (Japanese steel track, 18 links per repeat): plates with gaps, centre guide horn, two grouser bars
    y0 = 128 * k; d.rectangle([0, y0, 1024 * k, H], fill=(30, 29, 27)); pitch = 1024 / 18
    for i in range(18):
        x = i * pitch
        d.rectangle([(x + 3) * k, y0 + 4 * k, (x + pitch - 3) * k, y0 + 123 * k], fill=(64, 61, 55))
        d.rectangle([(x + 6) * k, y0 + 10 * k, (x + 12) * k, y0 + 117 * k], fill=(84, 80, 72))
        d.rectangle([(x + pitch - 14) * k, y0 + 10 * k, (x + pitch - 8) * k, y0 + 117 * k], fill=(84, 80, 72))
        d.rectangle([(x + pitch / 2 - 7) * k, y0 + 52 * k, (x + pitch / 2 + 7) * k, y0 + 75 * k], fill=(104, 98, 88))
        for yy in (20, 104): d.ellipse([(x + pitch / 2 - 3) * k, y0 + (yy - 3) * k, (x + pitch / 2 + 3) * k, y0 + (yy + 3) * k], fill=(40, 38, 34))
    # wheel face
    hub = tuple(int(c * 0.62) for c in body_rgb); hubd = tuple(int(c * 0.42) for c in body_rgb)
    cx, cy, rr = (1024 + 128) * k, 128 * k, 126 * k
    d.ellipse([cx - rr, cy - rr, cx + rr, cy + rr], fill=(31, 30, 29))
    for i in range(48):
        a_ = i * np.pi / 24; d.line([(cx + rr * .70 * np.cos(a_), cy + rr * .70 * np.sin(a_)), (cx + rr * .90 * np.cos(a_), cy + rr * .90 * np.sin(a_))], fill=(24, 23, 22), width=2 * k)
    d.ellipse([cx - rr * .62, cy - rr * .62, cx + rr * .62, cy + rr * .62], fill=hub)
    d.ellipse([cx - rr * .58, cy - rr * .58, cx + rr * .58, cy + rr * .58], outline=hubd, width=4 * k)
    for i in range(6):
        a_ = i * np.pi / 3 + 0.5; x, y = cx + rr * .45 * np.cos(a_), cy + rr * .45 * np.sin(a_); d.ellipse([x - 9 * k, y - 9 * k, x + 9 * k, y + 9 * k], fill=(18, 18, 17))
    d.ellipse([cx - rr * .3, cy - rr * .3, cx + rr * .3, cy + rr * .3], fill=tuple(int(c * .7) for c in body_rgb), outline=hubd, width=3 * k)
    for i in range(8):
        a_ = i * np.pi / 4; x, y = cx + rr * .22 * np.cos(a_), cy + rr * .22 * np.sin(a_); d.ellipse([x - 4 * k, y - 4 * k, x + 4 * k, y + 4 * k], fill=hubd)
    d.ellipse([cx - 10 * k, cy - 10 * k, cx + 10 * k, cy + 10 * k], fill=hubd)
    # decal: white square + red cross
    d.rectangle([1280 * k, 0, 1536 * k - 1, 256 * k - 1], fill=(226, 224, 214))
    d.rectangle([(1280 + 96) * k, 28 * k, (1280 + 160) * k, 228 * k], fill=(168, 30, 30)); d.rectangle([(1280 + 28) * k, 96 * k, (1280 + 228) * k, 160 * k], fill=(168, 30, 30))
    d.rectangle([1280 * k, 0, 1536 * k - 1, 256 * k - 1], outline=(90, 90, 80), width=3 * k)
    d.rectangle([1536 * k, 0, 1792 * k - 1, 128 * k - 1], fill=(24, 24, 23)); d.rectangle([1536 * k, 128 * k, 1792 * k - 1, 256 * k - 1], fill=(36, 35, 33))
    d.rectangle([1792 * k, 0, W - 1, H - 1], fill=tuple(int(c * 0.8) for c in body_rgb))
    im = im.resize((S, S - TOP), Image.LANCZOS)
    a = np.asarray(im).astype('f4'); rng = np.random.default_rng(3)
    a[:, 1024:1280] *= 0.94 + 0.06 * rng.random((S - TOP, 256, 1))     # slight cast-metal / rubber grain
    a[128:, :1024] *= 0.92 + 0.08 * rng.random((S - TOP - 128, 1024, 1))
    return Image.fromarray(a.clip(0, 255).astype('u1'))
