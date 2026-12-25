"""v2 post: body LODs (c_lod.py) + procedural wheels at the stock wheel centres + decals + texture atlas/cleanup
-> _work3/<u>/<u>_lod{0,1,2}.npz (build.py input) + <u>_diffuse.png + post.json.   python post.py unit
Atlas: Tripo texture squeezed into the top 2048x1792; bottom 256-px strip = tyre tread | wheel face | decal | dark.
Game frame: x right, y up, z nose."""
import sys as _s4, os as _o4; _s4.path.insert(0, _o4.path.dirname(_o4.path.abspath(__file__))) if '__file__' in dir() else None
from paths5 import R, WORK, OVL, TAG, T4, merged
import sys, os, json, numpy as np
from PIL import Image, ImageDraw, ImageFilter
from scipy import ndimage
R = 'D:/BSP_work/vehtex/'; S = 2048; TOP = 1792; SQ = TOP / S

def strip(body_rgb, decal=None):
    """bottom 256-px atlas strip. Swatches (strip px): tread carcass 0..1023 x 0..127 | wheel face 1024..1279 | decal 1280..1535 |
    chassis dark 1536..1791 x 0..127 | lug rubber 1536..1791 x 128..255 | fender/body paint 1792..2047 (body colour, darkened)"""
    rng = np.random.default_rng(3); rub = (27, 26, 25)
    im = Image.new('RGB', (S, S - TOP), rub); d = ImageDraw.Draw(im)
    for k in range(96):      # fine sipes in the carcass between the geometric lugs
        x0 = k * 1024 / 96; d.line([(x0, 6), (x0 + 4, 122)], fill=(20, 20, 19), width=2)
    dust = (np.array(body_rgb) * 0.55).astype(int)    # worn/dusty rubber: a little road dust towards the shoulders
    for y in range(128):
        f = 0.18 * (abs(y - 64) / 64) ** 2
        row = np.asarray(im.crop((0, y, 1024, y + 1))).astype('f4'); row = row * (1 - f) + dust * f
        im.paste(Image.fromarray(row.clip(0, 255).astype('u1')), (0, y))
    hub = tuple(int(c * 0.62) for c in body_rgb); hubd = tuple(int(c * 0.42) for c in body_rgb)
    cx, cy, rr = 128, 128, 126; f = Image.new('RGB', (256, 256), rub); g = ImageDraw.Draw(f)
    g.ellipse([cx - rr, cy - rr, cx + rr, cy + rr], fill=(31, 30, 29))
    for k in range(36):      # sidewall moulding ribs
        a_ = k * np.pi / 18; g.line([(cx + rr * .70 * np.cos(a_), cy + rr * .70 * np.sin(a_)), (cx + rr * .90 * np.cos(a_), cy + rr * .90 * np.sin(a_))], fill=(25, 24, 23), width=2)
    g.ellipse([cx - rr * .62, cy - rr * .62, cx + rr * .62, cy + rr * .62], fill=hub)
    g.ellipse([cx - rr * .58, cy - rr * .58, cx + rr * .58, cy + rr * .58], outline=hubd, width=4)
    for k in range(6):       # disc lightening holes
        a_ = k * np.pi / 3 + 0.5; x, y = cx + rr * .45 * np.cos(a_), cy + rr * .45 * np.sin(a_); g.ellipse([x - 9, y - 9, x + 9, y + 9], fill=(18, 18, 17))
    g.ellipse([cx - rr * .3, cy - rr * .3, cx + rr * .3, cy + rr * .3], fill=tuple(int(c * .7) for c in body_rgb), outline=hubd, width=3)
    for k in range(8):
        a_ = k * np.pi / 4; x, y = cx + rr * .22 * np.cos(a_), cy + rr * .22 * np.sin(a_); g.ellipse([x - 4, y - 4, x + 4, y + 4], fill=hubd)
    g.ellipse([cx - 10, cy - 10, cx + 10, cy + 10], fill=hubd)
    fa = np.asarray(f).astype('f4') * (0.92 + 0.08 * rng.random((256, 256, 1))); im.paste(Image.fromarray(fa.clip(0, 255).astype('u1')), (1024, 0))
    dc = Image.new('RGB', (256, 256), (226, 224, 214)); g = ImageDraw.Draw(dc)
    g.rectangle([96, 28, 159, 227], fill=(168, 30, 30)); g.rectangle([28, 96, 227, 159], fill=(168, 30, 30))
    g.rectangle([0, 0, 255, 255], outline=(90, 90, 80), width=3)
    n = np.asarray(dc).astype('f4') * (0.94 + 0.06 * np.random.default_rng(1).random((256, 256, 1)))
    im.paste(Image.fromarray(n.clip(0, 255).astype('u1')), (1280, 0))
    d.rectangle([1536, 0, 1791, 127], fill=(24, 24, 23)); d.rectangle([1536, 128, 1791, 255], fill=(36, 35, 33))
    d.rectangle([1792, 0, 2047, 255], fill=tuple(int(c * 0.8) for c in body_rgb))
    d.rectangle([0, 128, 1023, 255], fill=(38, 37, 35))     # us_apc track band area (apc.py paints over it)
    return im

UVT = lambda x, y: ((x + 0.5) / S, (TOP + y + 0.5) / S)     # strip pixel -> game UV (top-origin)

def lathe(prof, N, c, side, r):
    """prof: list of segments, each [(rho, a), (rho, a), ...] with kind 'tread'/'face'/'dark'; axis = x (side = +1 outer at +x)."""
    Ps, Ns, Us, Ts, o = [], [], [], [], 0
    th = np.linspace(0, 2 * np.pi, N + 1)
    for kind, pts in prof:
        pts = np.array(pts, float); m = len(pts)
        # profile normals (in rho/a plane), per point: average of adjacent segment normals
        seg = np.diff(pts, axis=0); sn = np.c_[seg[:, 1], -seg[:, 0]]   # (drho, da) rotated
        sn /= np.linalg.norm(sn, axis=1)[:, None] + 1e-12
        pn = np.zeros((m, 2)); pn[:-1] += sn; pn[1:] += sn; pn /= np.linalg.norm(pn, axis=1)[:, None] + 1e-12
        if pn[np.argmax(pts[:, 0]), 0] < 0 and kind == 'tread': pn = -pn
        L = np.r_[0, np.cumsum(np.linalg.norm(seg, axis=1))]; L /= max(L[-1], 1e-9)
        for i in range(m):
            for j, t in enumerate(th):
                rho, a = pts[i]; dy, dz = np.sin(t), np.cos(t)
                Ps.append([c[0] + side * a, c[1] + rho * dy, c[2] + rho * dz])
                Ns.append([side * pn[i, 1], pn[i, 0] * dy, pn[i, 0] * dz])
                if kind == 'tread': Us.append(UVT(j / N * 767, 4 + L[i] * 119))
                elif kind == 'face': Us.append(UVT(1024 + 128 + 125 * rho / r * dz, 128 - 125 * rho / r * dy))
                elif kind == 'lens': Us.append(UVT(832 + 61 * min(rho / r, 1) * dz, 64 - 61 * min(rho / r, 1) * dy))
                elif kind == 'steel': Us.append(UVT(960, 10 + L[i] * 108))
                elif kind == 'paint': Us.append(UVT(1919 + 100 * dz * min(rho / r, 1), 128 + 100 * dy * min(rho / r, 1)))
                else: Us.append(UVT(1700 + 100 * dz, 128 + 100 * dy))
        for i in range(m - 1):
            for j in range(N):
                a0 = o + i * (N + 1) + j; b0 = a0 + N + 1
                Ts += [[a0, b0, a0 + 1], [a0 + 1, b0, b0 + 1]]
        o += m * (N + 1)
    P = np.array(Ps); Nn = np.array(Ns); Nn /= np.linalg.norm(Nn, axis=1)[:, None] + 1e-12
    T = np.array(Ts); A = np.linalg.norm(np.cross(P[T[:, 1]] - P[T[:, 0]], P[T[:, 2]] - P[T[:, 0]]), axis=1)
    T = T[A > 1e-9]      # rho = 0 rings
    # winding vs normals: build.py also fixes this, keep consistent here
    d = (np.cross(P[T[:, 1]] - P[T[:, 0]], P[T[:, 2]] - P[T[:, 0]]) * Nn[T].sum(1)).sum(1); T[d < 0] = T[d < 0][:, [0, 2, 1]]
    return P, Nn, np.array(Us), T

def box_polar(c, side, a0, a1, x0, x1, r0, r1):
    """one tread lug: angular span a0..a1, axial x0..x1 (outer = +), radial r0..r1; 5 faces (no bottom), flat normals"""
    def p(a, x, r): return [c[0] + side * x, c[1] + r * np.sin(a), c[2] + r * np.cos(a)]
    am = (a0 + a1) / 2; out = np.array([0, np.sin(am), np.cos(am)]); tan = np.array([0, np.cos(am), -np.sin(am)])
    F = [([p(a0, x0, r1), p(a1, x0, r1), p(a1, x1, r1), p(a0, x1, r1)], out),
         ([p(a0, x0, r0), p(a0, x0, r1), p(a0, x1, r1), p(a0, x1, r0)], -tan), ([p(a1, x0, r0), p(a1, x0, r1), p(a1, x1, r1), p(a1, x1, r0)], tan),
         ([p(a0, x0, r0), p(a1, x0, r0), p(a1, x0, r1), p(a0, x0, r1)], np.array([-side, 0, 0])) if x0 < 0 else ([p(a0, x1, r0), p(a1, x1, r0), p(a1, x1, r1), p(a0, x1, r1)], np.array([side, 0, 0]))]   # end face at the tyre edge only
    P, N, T = [], [], []
    for q, n in F:
        b0 = len(P); P += q; N += [n] * 4; T += [[b0, b0 + 1, b0 + 2], [b0, b0 + 2, b0 + 3]]
    return P, N, T

def wheel(c, r, w, side, N, lod, hub=True, lugs=None, inner=False, outer_only=False):
    """road wheel: rubber tyre with rounded (bulged) sidewalls, steel disc + hub recessed, LOD0 geometric tread lugs (2 staggered rows)"""
    h = w / 2; rr = 0.62 * r; ln = lugs if lugs is not None else (20 if lod == 0 else 0); lh = 0.014 if ln else 0; rc = r - lh; bg = min(0.012, 0.06 * w)
    if lod >= 2:
        prof = [('tread', [(rr, -h), (r, -h), (r, h), (rr, h)]), ('face', [(rr, h), (0.0, h - 0.01)]), ('face', [(0.0, -h + 0.01), (rr, -h)])]
    else:
        prof = [('face', [(rr + 0.01, -h + 0.012), (0.78 * r, -h - bg), (0.90 * r, -h - bg * 0.6), (0.965 * rc, -h + 0.08 * w)]),
                ('tread', [(0.965 * rc, -h + 0.08 * w), (rc, -h + 0.2 * w), (rc, h - 0.2 * w), (0.965 * rc, h - 0.08 * w)]),
                ('face', [(0.965 * rc, h - 0.08 * w), (0.90 * r, h + bg * 0.6), (0.78 * r, h + bg), (rr + 0.01, h - 0.012)]),
                ('face', [(rr + 0.01, h - 0.012), (rr, h - 0.03)] + ([(0.3 * r, h - 0.035), (0.28 * r, h - 0.014), (0.0, h - 0.01)] if hub else [(0.0, h - 0.035)])),
                ('face', [(0.0, -h + 0.03), (rr, -h + 0.03), (rr + 0.01, -h + 0.012)])]
    if inner and lod < 2: prof = prof[:2]      # inner twin tyre: its outer side faces the outer tyre (hidden)
    if outer_only and lod < 2: prof = prof[1:4]   # v3 track road wheels: tread + outer face + hub (inner side hidden by the hull plate)
    P, Nn, U, T = lathe(prof, N, c, side, r)
    if ln:
        LP, LN, LT = [], [], []; pitch = 2 * np.pi / ln; aw = 0.5 * pitch
        for k in range(ln):
            for row, (x0, x1) in enumerate(((-h + 0.1 * w, -0.03 * w), (0.03 * w, h - 0.1 * w))):
                a0 = k * pitch + row * pitch / 2; p_, n_, t_ = box_polar(c, side, a0, a0 + aw, x0, x1, rc - 0.004, r)
                t_ = (np.array(t_) + len(LP)).tolist(); LP += p_; LN += n_; LT += t_
        LP, LN, LT = np.array(LP), np.array(LN, float), np.array(LT)
        d = (np.cross(LP[LT[:, 1]] - LP[LT[:, 0]], LP[LT[:, 2]] - LP[LT[:, 0]]) * LN[LT].sum(1)).sum(1); LT[d < 0] = LT[d < 0][:, [0, 2, 1]]
        P = np.vstack([P, LP]); Nn = np.vstack([Nn, LN]); U = np.vstack([U, np.tile(UVT(1660, 190), (len(LP), 1))]); T = np.vstack([T, LT + len(P) - len(LP)])
    return P, Nn, U, T

def plate(prof, x0, x1, uv, th=0.01):
    """two-sided plate extruded along x from a (z, y) polyline (mudguards)"""
    prof = np.array(prof, float); P, N, T = [], [], []
    for sgn in (1, -1):
        for i in range(len(prof) - 1):
            (z0, y0), (z1, y1) = prof[i], prof[i + 1]; t = np.array([0, y1 - y0, z1 - z0]); t /= np.linalg.norm(t); n = np.array([0, t[2], -t[1]]) * sgn
            if sgn < 0: n_off = n * th
            else: n_off = np.zeros(3)
            b0 = len(P); P += [np.array([x0, y0, z0]) + n_off, np.array([x1, y0, z0]) + n_off, np.array([x1, y1, z1]) + n_off, np.array([x0, y1, z1]) + n_off]
            N += [n] * 4; T += [[b0, b0 + 1, b0 + 2], [b0, b0 + 2, b0 + 3]]
    P, N, T = np.array(P), np.array(N), np.array(T)
    d = (np.cross(P[T[:, 1]] - P[T[:, 0]], P[T[:, 2]] - P[T[:, 0]]) * N[T].sum(1)).sum(1); T[d < 0] = T[d < 0][:, [0, 2, 1]]
    return P, N, np.tile(UVT(*uv), (len(P), 1)), T

def running_gear(wl, li):
    """axle beams + differential for every axle; for tandem rear axles also frame rails and one long mudguard per side (Type 94 style)"""
    import apc as _apc
    parts = []; zs = sorted(wl, key=lambda w: w['z'])
    for w in wl:
        xi = w['x'] - w['w'] / 2 - 0.02
        parts.append(_apc.box([-xi, w['y'] - 0.045, w['z'] - 0.045], [xi, w['y'] + 0.045, w['z'] + 0.045], uv=(1600, 60)))
        if li < 2: parts.append(_apc.box([-0.16, w['y'] - 0.13, w['z'] - 0.14], [0.16, w['y'] + 0.12, w['z'] + 0.14], uv=(1600, 60)))
    groups = []
    for w in zs:
        if groups and abs(w['z'] - groups[-1][-1]['z']) < 2.6 * w['r'] and abs(w['r'] - groups[-1][-1]['r']) < 0.05: groups[-1].append(w)
        else: groups.append([w])
    for g in groups:
        if len(g) < 2: continue
        z0, z1 = g[0]['z'], g[-1]['z']; r = max(x['r'] for x in g); x = np.mean([x['x'] for x in g]); wd = max(x['w'] for x in g)
        top = 2 * r + 0.07; prof = [(z0 - r - 0.2, r * 0.95), (z0 - r * 0.75, top), (z1 + r * 0.75, top), (z1 + r + 0.2, r * 0.95)]
        for s in (-1, 1):
            xa, xb = s * (x - wd / 2 - 0.03), s * (x + wd / 2 + 0.05)
            parts.append(plate(prof, min(xa, xb), max(xa, xb), (1900, 60)))
            if li < 2:   # outer valance strip along the mudguard top + frame rail inboard of the tyres
                xo = s * (x + wd / 2 + 0.05); parts.append(_apc.box([min(xo, xo - s * 0.012), top - 0.07, z0 - r * 0.75], [max(xo, xo - s * 0.012), top + 0.01, z1 + r * 0.75], uv=(1900, 60)))
                xr = s * (x - wd / 2 - 0.14); parts.append(_apc.box([min(xr, xr + s * 0.09), r * 0.95, z0 - r - 0.3], [max(xr, xr + s * 0.09), r * 0.95 + 0.17, z1 + r + 0.6], uv=(1600, 60)))
    return parts

def quad(c, nrm, up, size, px):
    up = np.array(up, float); nrm = np.array(nrm, float); rt = np.cross(up, nrm); hs = size / 2
    P = np.array([c - rt * hs - up * hs, c + rt * hs - up * hs, c + rt * hs + up * hs, c - rt * hs + up * hs]) + nrm * 0.006
    x0, x1 = px + 6, px + 249
    U = np.array([UVT(x0, 249), UVT(x1, 249), UVT(x1, 6), UVT(x0, 6)]); T = np.array([[0, 1, 2], [0, 2, 3]])
    d = (np.cross(P[1] - P[0], P[2] - P[0]) * nrm).sum()
    if d < 0: T = T[:, [0, 2, 1]]
    return P, np.tile(nrm, (4, 1)), U, T

def surface(q, pts, axis=1, sign=1):
    """outermost body surface (largest sign*coord along axis) at each 2-D point given in the other two axes (ascending order)"""
    from scipy.spatial import cKDTree
    o = [k for k in range(3) if k != axis]; P = q['P']; t = cKDTree(P[:, o])
    T0 = q['T']; A, B, C = P[T0[:, 0]], P[T0[:, 1]], P[T0[:, 2]]; out = []
    v0 = np.c_[B[:, o[0]] - A[:, o[0]], B[:, o[1]] - A[:, o[1]]]; v1 = np.c_[C[:, o[0]] - A[:, o[0]], C[:, o[1]] - A[:, o[1]]]
    den = v0[:, 0] * v1[:, 1] - v1[:, 0] * v0[:, 1]; ok = np.abs(den) > 1e-12; den = np.where(ok, den, 1)
    for p0, p1 in pts:
        v2 = np.c_[p0 - A[:, o[0]], p1 - A[:, o[1]]]
        b1 = (v2[:, 0] * v1[:, 1] - v1[:, 0] * v2[:, 1]) / den; b2 = (v0[:, 0] * v2[:, 1] - v2[:, 0] * v0[:, 1]) / den
        hit = ok & (b1 >= -1e-4) & (b2 >= -1e-4) & (b1 + b2 <= 1 + 1e-4)   # v5: edge tolerance: a grid point exactly on the mirror seam (x = 0) hit no triangle, fell to the floor and folded the cross
        h = sign * (A[:, axis] + b1 * (B[:, axis] - A[:, axis]) + b2 * (C[:, axis] - A[:, axis]))
        out.append(sign * h[hit].max() if hit.any() else P[t.query([p0, p1])[1], axis])
    return np.array(out)

def surface_y(q, xz): return surface(q, xz, 1, 1)

def decal(q, axis, sign, c, size, n=8, off=0.01, lift=0.0):
    """white square + red cross draped over the body surface facing sign*axis, centred at c (2-D, other axes ascending)"""
    o = [k for k in range(3) if k != axis]; g = np.linspace(-size / 2, size / 2, n + 1); X, Z = np.meshgrid(g, g)
    pts = np.c_[c[0] + X.ravel(), c[1] + Z.ravel()]; h = surface(q, pts, axis, sign) + sign * off
    if lift:     # v5: body relief between the grid points must not stand through the decal: raise the grid there (at most lift m)
        m = 5 * n + 1; gg = np.linspace(-size / 2, size / 2, m); XX, ZZ = np.meshgrid(gg, gg); hs = sign * (surface(q, np.c_[c[0] + XX.ravel(), c[1] + ZZ.ravel()], axis, sign) + sign * off * 0.6).reshape(m, m)
        H = sign * h.reshape(n + 1, n + 1); H0 = H.copy(); f = np.linspace(0, n, m); k = np.minimum(f.astype(int), n - 1); t = f - k; K, J = np.meshgrid(k, k, indexing='ij'); TI, TJ = np.meshgrid(t, t, indexing='ij')
        for _ in range(12):   # the two triangles of a cell: (0,0)-(0,1)-(1,1) and (0,0)-(1,1)-(1,0)
            a_, b_, c_, d_ = H[K, J], H[K, J + 1], H[K + 1, J], H[K + 1, J + 1]
            z = np.where(TJ >= TI, a_ + TJ * (b_ - a_) + TI * (d_ - b_), a_ + TI * (c_ - a_) + TJ * (d_ - c_)); e = np.maximum(hs - z, 0)
            if e.max() < 1e-4: break
            up = np.zeros_like(H)
            for di in (0, 1):
                for dj in (0, 1): np.maximum.at(up, (K + di, J + dj), e)
            H = np.minimum(H + up, H0 + lift)
        h = sign * H.ravel()
    V = np.zeros((len(pts), 3)); V[:, o[0]] = pts[:, 0]; V[:, o[1]] = pts[:, 1]; V[:, axis] = h
    U = np.array([UVT(1286 + (a + size / 2) / size * 243, 6 + (b + size / 2) / size * 243) for a, b in zip(X.ravel(), Z.ravel())]); T = []
    for i in range(n):
        for j in range(n):
            k = i * (n + 1) + j; T += [[k, k + 1, k + n + 2], [k, k + n + 2, k + n + 1]]
    T = np.array(T); nn = np.zeros(3); nn[axis] = sign; N = np.tile(nn, (len(V), 1))
    d = (np.cross(V[T[:, 1]] - V[T[:, 0]], V[T[:, 2]] - V[T[:, 0]]) * nn).sum(1); T[d < 0] = T[d < 0][:, [0, 2, 1]]
    return V, N, U, T

def star(q, cx, cz, size, normal_up=True):
    """white five-point star lying on the body top at (cx, cz) (game x, z), following the surface (max y of nearby body verts)"""
    from scipy.spatial import cKDTree
    P = q['P']; t = cKDTree(P[:, [0, 2]]); a = np.radians(90) + np.arange(10) * np.pi / 5; rr = np.where(np.arange(10) % 2 == 0, size / 2, size / 2 * 0.382)
    xz = np.c_[cx + rr * np.cos(a), cz + rr * np.sin(a)]; xz = np.r_[[[cx, cz]], xz]
    y = surface_y(q, xz) + 0.008
    V = np.c_[xz[:, 0], y, xz[:, 1]]; T = np.array([[0, 1 + i, 1 + (i + 1) % 10] for i in range(10)])
    N = np.tile([0, 1, 0], (len(V), 1)).astype(float); U = np.tile(UVT(1300, 10), (len(V), 1))
    d = (np.cross(V[T[:, 1]] - V[T[:, 0]], V[T[:, 2]] - V[T[:, 0]])[:, 1]); T[d < 0] = T[d < 0][:, [0, 2, 1]]
    return V, N, U, T

def panels(q, axis, sign, zr=None, yr=None):
    """largest flat body region with normal = sign*axis (LOD0, game frame): plane coord + extent of its faces"""
    P, T = q['P'], q['T']; c = np.cross(P[T[:, 1]] - P[T[:, 0]], P[T[:, 2]] - P[T[:, 0]]); A = np.linalg.norm(c, axis=1); n = c / np.maximum(A, 1e-12)[:, None]
    nm = q['N'][T].mean(1); n *= np.sign((n * nm).sum(1))[:, None]
    m = sign * n[:, axis] > 0.97; C = P[T].mean(1)
    if zr: m &= (C[:, 2] > zr[0]) & (C[:, 2] < zr[1])
    if yr: m &= (C[:, 1] > yr[0]) & (C[:, 1] < yr[1])
    v = C[m, axis]; a = A[m]; h, e = np.histogram(v, bins=200, weights=a); k = np.argmax(h); sel = m.copy(); sel[m] = (v >= e[k] - 0.01) & (v <= e[k + 1] + 0.01)
    return float(np.average(C[sel, axis], weights=A[sel])), C[sel].min(0), C[sel].max(0), float(A[sel].sum() / 2)

def tex_ops(img, ops, rep):
    a = np.asarray(img).astype('f4')
    for op in ops:
        if op['op'] == 'kill_red':      # garbled Tripo red-cross patches (red + their white ground) -> paint colour around each patch
            hsv = np.asarray(Image.fromarray(a.clip(0, 255).astype('u1')).convert('HSV')).astype('f4'); H = hsv[..., 0] * 360 / 255; Sa = hsv[..., 1] / 255; Va = hsv[..., 2] / 255
            red = ((H < 22) | (H > 330)) & (Sa > 0.3) & (Va > 0.2)
            lab, n = ndimage.label(red); sz = ndimage.sum(red, lab, np.arange(1, n + 1)); red = np.isin(lab, 1 + np.where(sz >= op.get('min_px', 120))[0])
            light = (Va > 0.4) & (Sa < 0.3)
            m = ndimage.binary_dilation(red, iterations=3) | (light & ndimage.binary_dilation(red, iterations=op.get('reach', 45)))
            m = ndimage.binary_closing(m, iterations=3); m = ndimage.binary_dilation(m, iterations=2)
            lab, n = ndimage.label(m); out = a.copy(); lum = a.mean(-1)
            for k in range(1, n + 1):
                cm = lab == k; sl = ndimage.find_objects(cm.astype(int))[0]; sl = tuple(slice(max(0, x.start - 20), x.stop + 20) for x in sl)
                cs = cm[sl]; ring = ndimage.binary_dilation(cs, iterations=8) & ~m[sl] & (lum[sl] > 35)
                col = np.median(a[sl][ring], 0) if ring.sum() > 10 else np.median(a.reshape(-1, 3), 0)
                out[sl][cs] = col
            noise = ndimage.gaussian_filter(np.random.default_rng(0).normal(0, 7, a.shape[:2]), 1.2)[..., None]
            a = np.where(m[..., None], out + noise, a); rep['kill_red_px'] = int(m.sum())
        elif op['op'] == 'kill_white':    # smeared Tripo white star patches -> paint colour around each patch (a clean star is added as geometry)
            hsv = np.asarray(Image.fromarray(a.clip(0, 255).astype('u1')).convert('HSV')).astype('f4'); Sa = hsv[..., 1] / 255; Va = hsv[..., 2] / 255
            wm = (Va > op.get('v', 0.5)) & (Sa < op.get('s', 0.22)); lab, n = ndimage.label(wm); sz = ndimage.sum(wm, lab, np.arange(1, n + 1))
            m = np.isin(lab, 1 + np.where(sz >= op.get('min_px', 400))[0]); m = ndimage.binary_dilation(ndimage.binary_closing(m, iterations=2), iterations=3)
            lab, n = ndimage.label(m); out = a.copy(); lum = a.mean(-1)
            for k in range(1, n + 1):
                cm = lab == k; sl = ndimage.find_objects(cm.astype(int))[0]; sl = tuple(slice(max(0, x.start - 20), x.stop + 20) for x in sl)
                cs = cm[sl]; ring = ndimage.binary_dilation(cs, iterations=8) & ~m[sl] & (lum[sl] > 35)
                out[sl][cs] = np.median(a[sl][ring], 0) if ring.sum() > 10 else np.median(a.reshape(-1, 3), 0)
            noise = ndimage.gaussian_filter(np.random.default_rng(0).normal(0, 6, a.shape[:2]), 1.2)[..., None]
            a = np.where(m[..., None], out + noise, a); rep['kill_white_px'] = int(m.sum())
        elif op['op'] == 'hue':        # recolour pinkish/red-brown camo patches to period IJA khaki/brown/green
            import colorsys
            hsv = np.asarray(Image.fromarray(a.clip(0, 255).astype('u1')).convert('HSV')).astype('f4')
            H = hsv[..., 0] * 360 / 255; Sa = hsv[..., 1] / 255
            pink = ((H > op.get('from', [300, 25])[0]) | (H < op.get('from', [300, 25])[1])) & (Sa > 0.12)
            tgt = op.get('to', 28); hsv[..., 0] = np.where(pink, tgt * 255 / 360, hsv[..., 0])
            hsv[..., 1] = np.where(pink, np.minimum(hsv[..., 1], op.get('smax', 0.45) * 255), hsv[..., 1])
            a = np.asarray(Image.fromarray(hsv.clip(0, 255).astype('u1'), 'HSV').convert('RGB')).astype('f4'); rep['hue_px'] = int(pink.sum())
        elif op['op'] == 'denoise':    # Tripo speckle: blend towards a 3x3 median (edges stay, single-pixel noise goes)
            md = ndimage.median_filter(a, size=(op.get('k', 3), op.get('k', 3), 1)); a = a * (1 - op.get('mix', 0.5)) + md * op.get('mix', 0.5)
        elif op['op'] == 'sharpen':  # v3: crisp the Tripo texture instead of v2's median blur (unsharp mask, small radius)
            im_ = Image.fromarray(a.clip(0, 255).round().astype('u1')).filter(ImageFilter.UnsharpMask(radius=op.get('r', 1.2), percent=op.get('p', 70), threshold=op.get('t', 2)))
            a = np.asarray(im_).astype('f4')
        elif op['op'] == 'calm':     # v3: calmer camo: large-scale colour/brightness variation reduced, fine detail kept
            lo_ = ndimage.gaussian_filter(a, (op.get('sigma', 10), op.get('sigma', 10), 0)); med = np.median(a.reshape(-1, 3), 0)
            lo2 = med + (lo_ - med) * op.get('k', 0.65); a = lo2 + (a - lo_)
            m = a.mean(-1, keepdims=True); a = m + (a - m) * op.get('sat', 0.8)
        elif op['op'] == 'sat':
            m = a.mean(-1, keepdims=True); a = m + (a - m) * op['f']
    return Image.fromarray(a.clip(0, 255).round().astype('u1'))

def main(u):
    cfg = json.load(open(R + u + '/cfg.json')); v2 = merged(cfg); W = WORK + u; rep = json.load(open(W + '/refine.json')); pr = {}
    import round3, importlib; round3.ROUND.clear()
    HK = [importlib.import_module(m) for m in v2.get('hooks', [])]   # v4: per-unit hook modules (tex / cuts / parts), cfg v4.hooks
    src = W + '/tex4k.png' if os.path.exists(W + '/tex4k.png') else W + '/tex.png'; pr['tex_src'] = src
    tex = Image.open(src).convert('RGB').resize((S, TOP), Image.LANCZOS)      # one resample: Tripo 4K upscale -> 2048 x 1792 atlas area
    tex = tex_ops(tex, v2.get('tex', [{'op': 'denoise'}]), pr)
    for h in HK:
        if hasattr(h, 'tex'): tex = h.tex(u, tex, v2, pr)
    t = np.asarray(tex).reshape(-1, 3); lum = t.mean(1); body_rgb = tuple(int(x) for x in np.median(t[(lum > 40) & (lum < 200)], 0))
    atlas = Image.new('RGB', (S, S)); atlas.paste(tex, (0, 0)); atlas.paste(round3.strip3(body_rgb), (0, TOP))
    atlas.save(W + '/%s_diffuse.png' % u)
    sw = rep['stock_wheels_game']; Ns = v2.get('wheel_segs', [40, 20, 12]); wl = []
    # symmetric wheel set: pair by (z, r), x = mean |x| of the pair
    groups = {}
    for w in sw: groups.setdefault(round(w['z'], 2), []).append(w)
    for z, ws in sorted(groups.items()):
        x = float(np.mean([abs(w['x']) for w in ws])); r = float(np.mean([w['r'] for w in ws])); wd = float(np.mean([w['w'] for w in ws])); y = float(np.mean([w['y'] for w in ws]))
        wl.append(dict(x=x, y=y, z=float(np.mean([w['z'] for w in ws])), r=r, w=wd))
    pr['wheels'] = wl
    for li in range(3):
        q = dict(np.load(W + '/body_lod%d.npz' % li)); q['UV'] = q['UV'].copy(); q['UV'][:, 1] *= SQ
        b0_ = dict(np.load(W + '/body_lod0.npz')); rp = v2.get('round', {}); extra = []; cuts = list(v2.get('cut', []))
        for lp in rp.get('lamps', []):          # [x, y, r] (mirrored to -x), lens front found on the LOD0 body
            zf = lp[3] if len(lp) > 3 else round3.front_of(b0_, lp[0], lp[1], lp[2]); pr.setdefault('lamps', []).append([lp[0], lp[1], lp[2], zf]) if li == 0 else None
            cuts.append(dict(cyl=[lp[0], lp[1], zf], axis=[0, 0, 1], r=lp[2] * 1.2, a=[-0.24, 0.08], lods=[0, 1]))
            if li < 2:
                for sx in ((-1, 1) if abs(lp[0]) > 1e-3 else (1,)): extra.append(round3.lamp([sx * lp[0], lp[1], zf], lp[2], N=(36, 14)[li], lod=li))
        for br in rp.get('barrels', []):        # {c0, c1, r0, r1, cut_r}
            cuts.append(dict(cyl=br['c0'], axis=list(np.subtract(br['c1'], br['c0'])), r=br.get('cut_r', br['r0'] * 1.6), a=[br.get('cut_from', 0.0), float(np.linalg.norm(np.subtract(br['c1'], br['c0']))) + 0.05], mirror=False, lods=[0, 1]))
            if li < 2: extra.append(round3.barrel(br['c0'], br['c1'], br['r0'], br['r1'], N=(32, 12)[li], lod=li, kind=br.get('kind', 'paint')))
        for sp_ in rp.get('spares', []):        # {c, r, w, axis, cut: box}
            if sp_.get('cut'): cuts.append(dict(box=sp_['cut'], mirror=True))
            extra.append(round3.spare(sp_['c'], sp_['r'], sp_['w'], sp_['axis'], N=Ns[li], lod=li))
        if v2.get('tracks'):
            tc = v2['tracks']; cuts.append(dict(box=tc['cut'], mirror=True)); extra += round3.tracked(tc, li, Ns)
        for h in HK:
            if hasattr(h, 'cuts'): cuts += h.cuts(u, li, v2, b0_, pr)
            if hasattr(h, 'parts'): extra += h.parts(u, li, v2, b0_, pr)
        q, nk = round3.cut(q, cuts, li); pr['cut_tris_lod%d' % li] = nk
        import check_lod5
        for _ in range(4):     # v5: thin rods that the decimation collapsed to free-standing spikes go (same rule as the gate, check_lod5.spikes)
            k = check_lod5.spikes(q['P'].astype(float), q['T'])[0]
            if not len(k): break
            q['T'] = np.delete(q['T'], k, 0); pr['spikes_removed_lod%d' % li] = pr.get('spikes_removed_lod%d' % li, 0) + len(k)
        parts = [(q['P'], q['N'], q['UV'], q['T'])] + extra
        for w in wl:
            for s in (-1, 1):
                if w['w'] > 0.3:   # twin tyres
                    tw = w['w'] / 2 - 0.01
                    parts.append(round3.wheel_x([s * (w['x'] + w['w'] / 4), w['y'], w['z']], w['r'], tw, s, Ns[li], li))
                    if li < 2: parts.append(wheel([s * (w['x'] - w['w'] / 4), w['y'], w['z']], w['r'], tw, s, Ns[li], li, hub=False, lugs=0, inner=True))
                else: parts.append(round3.wheel_x([s * w['x'], w['y'], w['z']], w['r'], w['w'], s, Ns[li], li))
        if wl and v2.get('running_gear', True): parts += running_gear(wl, li)
        if li == 0: pr['body_tris'] = len(q['T'])
        if v2.get('deck') and li < 2:     # raised deck under the kept stock gun/ammo (stock bed floor is higher than the Tripo bed floor)
            sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); import stock as _st
            Sp, St, tl, comps = _st.body_parts(u); kv = Sp[np.unique(St[np.isin(tl, cfg['keep_comps'])])]; y0 = kv[:, 1].min()
            ft = kv[kv[:, 1] < y0 + 0.12]; lo = ft.min(0) - 0.06; hi = ft.max(0) + 0.06
            b0 = dict(np.load(W + '/body_lod0.npz')); inside = (np.abs(b0['P'][:, 0]) < hi[0]) & (b0['P'][:, 2] > lo[2]) & (b0['P'][:, 2] < hi[2]) & (b0['P'][:, 1] < y0)
            fy = float(np.percentile(b0['P'][inside, 1], 60)) if inside.any() else y0 - 0.3
            k = np.argmin(np.linalg.norm(b0['P'] - [0, fy, (lo[2] + hi[2]) / 2], axis=1)); uvw = b0['UV'][k] * [1, SQ]
            lo[0], hi[0] = min(lo[0], -hi[0]), max(hi[0], -lo[0])
            sd = b0['P'][(b0['P'][:, 2] > lo[2]) & (b0['P'][:, 2] < hi[2]) & (b0['P'][:, 1] > fy + 0.05) & (b0['P'][:, 1] < y0)]
            if len(sd): hw = float(np.percentile(np.abs(sd[:, 0]), 97)) - 0.05; lo[0], hi[0] = max(lo[0], -hw), min(hi[0], hw)
            import apc as _apc
            Pd, Nd, Ud, Td = _apc.box([lo[0], fy - 0.02, lo[2]], [hi[0], y0 + 0.005, hi[2]]); Ud[:] = uvw; parts.append((Pd, Nd, Ud, Td)); pr['deck'] = [lo.tolist(), hi.tolist(), fy, float(y0)]
        b0 = dict(np.load(W + '/body_lod0.npz')) if li == 0 else q; gn = (8, 8, 4)[li]     # v5: draped on THIS LOD's own body (v1-v4 used LOD0's: buried on LOD1)
        for st_ in v2.get('stars', []): parts.append(star(b0, *st_))     # [x, z, size] game coords
        for dd in v2.get('decals', []):      # {'at': side|rear|roof, 'c': [2-D centre in the other axes], 'size': m}; v5: on every LOD
            if dd['at'] == 'side':
                for sg in (-1, 1): parts.append(decal(b0, 0, sg, dd['c'], dd['size'], gn, lift=(0.02, 0.06, 0.06)[li]))
            elif dd['at'] == 'rear': parts.append(decal(b0, 2, -1, dd['c'], dd['size'], gn, lift=(0.02, 0.06, 0.06)[li]))
            elif dd['at'] == 'roof': parts.append(decal(b0, 1, 1, dd['c'], dd['size'], gn, lift=(0.02, 0.06, 0.06)[li]))
            pr.setdefault('decals', []).append(dd) if li == 0 else None
        P, N, U, T, o = [], [], [], [], 0
        for p, n, uv, tt in parts: P.append(p); N.append(n); U.append(uv); T.append(tt + o); o += len(p)
        np.savez(W + '/%s_lod%d.npz' % (u, li), P=np.vstack(P).astype('f4'), N=np.vstack(N).astype('f4'), UV=np.vstack(U).astype('f4'), T=np.vstack(T))
        pr['lod%d_tris' % li] = int(sum(len(x) for x in T))
    pr['round'] = round3.ROUND
    json.dump(pr, open(W + '/post.json', 'w'), indent=1, default=float); print('POST', u, {k: v for k, v in pr.items() if 'tris' in k})

if __name__ == '__main__': main(sys.argv[1])
