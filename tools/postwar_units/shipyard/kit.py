"""kit.py - clean ship geometry from a script: lofted hull, blocks, tubes, lattices, railings, doors, windows, radars, and fittings cut out of the stock ships (stocklib.py).
Axes of the game: x starboard, y up, z bow (left-handed); a face looks to the side of cross(b - a, c - a).  Every ship script is run once per LOD (Kit.L = 0, 1, 2) with the same calls, so an
element has the same key in every LOD and the light map baked for LOD 0 (bake.py) fits all three.  UV0 = strips and sprites of atlas.py, UV1 = one place of its own per element (pack)."""
import math
import numpy as np
import atlas

V = lambda *a: np.array(a, 'f8')
unit = lambda v: np.asarray(v, 'f8') / max(np.linalg.norm(v), 1e-12)
UP = V(0, 1, 0)


# -------------------------------------------------------------------- polygons (x, z)
def area2(p): x, z = p[:, 0], p[:, 1]; return float((x * np.roll(z, -1) - np.roll(x, -1) * z).sum()) / 2
def ccw(p): p = np.asarray(p, 'f8'); return p if area2(p) > 0 else p[::-1]
def rect(x0, z0, x1, z1): return ccw([(x0, z0), (x1, z0), (x1, z1), (x0, z1)])
def sym(right): r = [tuple(p) for p in right]; return ccw(r + [(-x, z) for x, z in r[::-1] if abs(x) > 1e-6])
def circle(cx, cz, r, n, rz=None): a = np.arange(n) * 2 * np.pi / n + np.pi / n; return ccw(np.c_[cx + r * np.cos(a), cz + (rz or r) * np.sin(a)])


def rounded(p, r, n=3):
    """polygon with the corners rounded (r one number or one per corner; 0 = sharp)"""
    p = ccw(p); m = len(p); R = np.broadcast_to(r, m); out = []
    for i in range(m):
        a, b, c = p[i - 1], p[i], p[(i + 1) % m]; u, w = unit(a - b), unit(c - b); q = math.acos(np.clip(u @ w, -1, 1))
        if R[i] <= 0 or q > 3.0: out.append(b); continue
        d = min(R[i] / math.tan(q / 2), 0.45 * np.linalg.norm(a - b), 0.45 * np.linalg.norm(c - b)); rr = d * math.tan(q / 2); o = b + unit(u + w) * rr / math.sin(q / 2); s, e = b + u * d - o, b + w * d - o
        a0, a1 = math.atan2(s[1], s[0]), math.atan2(e[1], e[0]); da = (a1 - a0 + np.pi) % (2 * np.pi) - np.pi
        for k in range(n + 1): t = a0 + da * k / n; out.append(o + rr * np.array([math.cos(t), math.sin(t)]))
    return np.array(out)


def offset(p, d):
    """polygon moved outward by d (one number or one per edge i -> i+1)"""
    p = ccw(p); m = len(p); D = np.broadcast_to(d, m); e = np.roll(p, -1, 0) - p; n = np.c_[e[:, 1], -e[:, 0]] / np.maximum(np.linalg.norm(e, axis=1), 1e-9)[:, None]; out = []
    for i in range(m):
        n0, n1, d0, d1 = n[i - 1], n[i], D[i - 1], D[i]; A = np.array([n0, n1])
        out.append(p[i] + (np.linalg.solve(A, [d0, d1]) if abs(np.linalg.det(A)) > 1e-3 else n1 * d1))
    return np.array(out)


def ears(p):
    """triangles of a simple polygon given in the order of ccw()"""
    idx = list(range(len(p))); T = []
    cr = lambda a, b, c: (b[0] - a[0]) * (c[1] - a[1]) - (b[1] - a[1]) * (c[0] - a[0])
    while len(idx) > 3:
        best = None
        for k in range(len(idx)):
            i, j, l = idx[k - 1], idx[k], idx[(k + 1) % len(idx)]; a, b, c = p[i], p[j], p[l]; s = cr(a, b, c)
            if s <= 1e-12: continue
            if any(cr(a, b, p[q]) > -1e-12 and cr(b, c, p[q]) > -1e-12 and cr(c, a, p[q]) > -1e-12 for q in idx if q not in (i, j, l)): continue
            w = s / (np.linalg.norm(a - c) + 1e-9) ** 2
            if best is None or w > best[0]: best = (w, k, (i, j, l))
        if best is None: idx.pop(0); continue
        T.append(best[2]); idx.pop(best[1])
    if len(idx) == 3: T.append(tuple(idx))
    return np.array(T, int)


def hermite(x, xk, yk):
    """smooth curve through the points without overshoot (monotone cubic); two points at one x = a step"""
    xk, yk = np.asarray(xk, 'f8'), np.asarray(yk, 'f8'); x = np.asarray(x, 'f8')
    if len(xk) < 3: return np.interp(x, xk, yk)
    h = np.maximum(np.diff(xk), 1e-9); d = np.diff(yk) / h; m = np.zeros(len(xk)); k = d[:-1] * d[1:] > 0; w1, w2 = 2 * h[1:] + h[:-1], h[1:] + 2 * h[:-1]
    with np.errstate(all='ignore'): q = (w1 + w2) / (w1 / d[:-1] + w2 / d[1:])
    m[1:-1] = np.where(k, q, 0); m[0], m[-1] = d[0], d[-1]; i = np.clip(np.searchsorted(xk, x, 'right') - 1, 0, len(xk) - 2); t = np.clip((x - xk[i]) / h[i], 0, 1)
    return (2 * t ** 3 - 3 * t ** 2 + 1) * yk[i] + (t ** 3 - 2 * t ** 2 + t) * h[i] * m[i] + (3 * t ** 2 - 2 * t ** 3) * yk[i + 1] + (t ** 3 - t ** 2) * h[i] * m[i + 1]


def rot(yaw=0.0, pitch=0.0, roll=0.0):
    """row-vector matrix; yaw + = to starboard (z -> x), pitch + = bow up, roll + = starboard down"""
    c, s = math.cos(yaw), math.sin(yaw); Y = np.array([[c, 0, -s], [0, 1, 0], [s, 0, c]])
    c, s = math.cos(pitch), math.sin(pitch); X = np.array([[1, 0, 0], [0, c, -s], [0, s, c]])
    c, s = math.cos(roll), math.sin(roll); Z = np.array([[c, -s, 0], [s, c, 0], [0, 0, 1]])
    return Z @ X @ Y


def facing(F, T, want):
    """turn the triangles so that they look along `want` (one vector per triangle)"""
    F, T = np.asarray(F, 'f8'), np.asarray(T, int).copy(); X = np.cross(F[T[:, 1]] - F[T[:, 0]], F[T[:, 2]] - F[T[:, 0]]); m = np.einsum('ij,ij->i', X, np.broadcast_to(want, X.shape)) < 0; T[m] = T[m][:, [0, 2, 1]]; return T


def quads(m, n):
    """triangles of an m x n grid"""
    i = np.arange(m * n).reshape(m, n); q = np.stack([i[:-1, :-1], i[1:, :-1], i[1:, 1:], i[:-1, 1:]], -1).reshape(-1, 4); return np.vstack([q[:, [0, 1, 2]], q[:, [0, 2, 3]]])


class Bars:
    """many straight bars in one mesh"""
    def __init__(b): b.F, b.T, b.W = [], [], []

    def add(b, p, q, r, m):
        p, q = np.asarray(p, 'f8'), np.asarray(q, 'f8'); d = unit(q - p); u = unit(np.cross(d, UP if abs(d[1]) < .9 else V(1, 0, 0))); w = np.cross(d, u); o = len(b.F); an = np.arange(m) * 2 * np.pi / m + np.pi / 4; e = [math.cos(x) * u + math.sin(x) * w for x in an]
        b.F += [p + r * x for x in e] + [q + r * x for x in e]
        for i in range(m): j = (i + 1) % m; b.T += [(o + i, o + j, o + m + j), (o + i, o + m + j, o + m + i)]; b.W += [e[i] + e[j]] * 2

    def mesh(b): F = np.array(b.F); return F, facing(F, np.array(b.T), np.array(b.W))


class Wall:
    """one flat wall: a place on it = s metres from its left end seen from outside, h metres above its foot"""
    def __init__(w, a, b, up, n, height): w.a, w.b, w.up, w.n, w.H = a, b, unit(up), unit(n), height; w.r = unit(np.cross(w.n, w.up)); w.W = float(np.linalg.norm(b - a))
    def at(w, s, h, off=0.0): return w.a + w.r * s + w.up * h + w.n * off


class Kit:
    def __init__(k, L=0, stock=None):
        k.L = L; k.E = []; k.major = 0; k.minor = 0; k.g = 'Mid'; k.stocklib = stock; k.S = []; k.rust = []

    def begin(k): k.major += 1; k.minor = 0

    # ---------------------------------------------------------------- one element
    def add(k, P, T, st, mat, smooth=40, lod=2, orient=None, ch=None, g=None, flat=False):
        """st: metres in the strip `mat` (atlas.STRIPS), atlas pixels for mat 'px', anything for a colour field ('c:grey'); ch: metres of the place in the light map (default st), flat = one
        light value for the whole element; orient: a direction the faces look to (the whole element is turned)"""
        k.minor += 1; key = (k.major, k.minor)
        if k.L > lod and not (k.L == 2 and lod == 1 and len(P) and np.linalg.norm(np.ptp(np.asarray(P, 'f8').reshape(-1, 3), axis=0)) > 1.7): return    # far: large parts of the middle LOD stay
        P, T, st = np.asarray(P, 'f8'), np.asarray(T, int).reshape(-1, 3), np.asarray(st, 'f8').reshape(-1, 2); X = np.cross(P[T[:, 1]] - P[T[:, 0]], P[T[:, 2]] - P[T[:, 0]]); ok = np.linalg.norm(X, axis=1) > 1e-8; T, X = T[ok], X[ok]
        if not len(T): return
        if orient is not None and float(X.sum(0) @ np.asarray(orient, 'f8')) < 0: T = T[:, [0, 2, 1]]
        k.E.append(dict(key=key, g=g or k.g, P=P, T=T, st=st, ch=st if ch is None else np.asarray(ch, 'f8').reshape(-1, 2), mat=mat, smooth=smooth, flat=flat))

    def grid(k, P, st, mat, **a): k.add(P.reshape(-1, 3), quads(*P.shape[:2]), st, mat, **a)

    # ---------------------------------------------------------------- bodies
    def flatpoly(k, p, y, mat, up=1, lod=2, g=None, flat=False):
        """p polygon (x, z), y number or one per corner"""
        p = np.array(p, 'f8'); p[np.abs(p[:, 0]) < 1e-6, 0] = 0; Y = np.broadcast_to(np.asarray(y, 'f8'), len(p))
        if area2(p) < 0: p, Y = p[::-1], Y[::-1]
        for sg in (1, -1):    # each half on its own: |x| is straight on every triangle
            q, y2 = [], []
            for i in range(len(p)):
                j = (i + 1) % len(p); u, v = p[i, 0] * sg, p[j, 0] * sg
                if u >= 0: q.append(p[i]); y2.append(Y[i])
                if u * v < -1e-12: t = u / (u - v); q.append(p[i] + (p[j] - p[i]) * t); y2.append(Y[i] + (Y[j] - Y[i]) * t)
            if len(q) < 3 or abs(area2(np.array(q))) < 1e-6: k.minor += 1; continue
            q = np.array(q); k.add(np.c_[q[:, 0], y2, q[:, 1]], ears(q), np.c_[q[:, 1], np.abs(q[:, 0])], mat, orient=(0, up, 0), ch=np.c_[q[:, 1], q[:, 0]], lod=lod, g=g, smooth=1, flat=flat)

    def block(k, poly, y0, y1, top=None, wall='wall', roof='roof', lip=0.05, smooth=30, lod=2, g=None, bottom=False):
        """house: walls from the polygon at y0 to `top` (same corners) at y1 (numbers or one per corner); returns its walls: wall i = edge i -> i+1 of ccw(poly)"""
        k.begin(); p = np.asarray(poly, 'f8'); q = p if top is None else np.asarray(top, 'f8'); n = len(p); Y0, Y1 = np.broadcast_to(np.asarray(y0, 'f8'), n), np.broadcast_to(np.asarray(y1, 'f8'), n)
        if area2(p) < 0: p, q, Y0, Y1 = p[::-1], q[::-1], Y0[::-1], Y1[::-1]
        A, B = np.c_[p[:, 0], Y0, p[:, 1]], np.c_[q[:, 0], Y1, q[:, 1]]; W = []; H = atlas.STRIPS[wall][2] if wall in atlas.STRIPS else 9.0
        s = np.r_[0, np.cumsum(np.linalg.norm(np.roll(p, -1, 0) - p, axis=1))]; h = np.linalg.norm(B - A, axis=1); rows = max(1, int(math.ceil(h.max() / H - 1e-3)))
        for r in range(rows):
            f0, f1 = r * H / h.max(), min((r + 1) * H / h.max(), 1.0); lo, hi = A + (B - A) * f0, A + (B - A) * f1; P, T, st, w = [], [], [], []
            for i in range(n):
                j = (i + 1) % n; o = len(P); P += [lo[i], lo[j], hi[j], hi[i]]; T += [(o, o + 2, o + 1), (o, o + 3, o + 2)]; e = p[j] - p[i]; w += [(e[1], 0, -e[0])] * 2; st += [(-s[i], 0), (-s[i + 1], 0), (-s[i + 1], (f1 - f0) * h[j]), (-s[i], (f1 - f0) * h[i])]
            k.add(P, facing(P, T, np.array(w)), st, wall, smooth=smooth, lod=lod, g=g)
        for i in range(n):
            j = (i + 1) % n; e = A[j] - A[i]; o = V(e[2], 0, -e[0]); a = B[i] - A[i]; nn = np.cross(a, e); nn = nn if np.linalg.norm(nn) > 1e-9 else o; nn = nn if nn @ o > 0 else -nn; up = np.cross(unit(e), unit(nn)); W.append(Wall(A[i], A[j], up if up[1] > 0 else -up, nn, float(min(h[i], h[j]))))
        if roof:
            if lip: k.ring(offset(q, 0.03), offset(q, -0.05), Y1 - 0.10, Y1 + lip, 'c:grey', lod=min(lod, 1), g=g)
            k.flatpoly(q, Y1, roof, lod=lod, g=g)
        if bottom: k.flatpoly(p, Y0, 'c:dgrey', up=-1, lod=lod, g=g, flat=True)
        return W

    def skin(k, sec, mat='wall', cap='wall', foot=None, smooth=38, lod=2, g=None):
        """closed body from sections [(y, polygon)] with the same number of corners, foot to top; walls in the strip `mat`"""
        k.begin(); S = [(y, ccw(p)) for y, p in sec]; n = len(S[0][1]); i = np.r_[np.arange(n), 0]; P = np.stack([np.c_[p[:, 0], np.full(n, y), p[:, 1]][i] for y, p in S]); c = P[:, :-1].mean(1, keepdims=True); s = np.r_[0, np.cumsum(np.linalg.norm(np.diff(P[len(S) // 2], axis=0), axis=1))]; h = np.r_[0, np.cumsum(np.linalg.norm(np.diff(P, axis=0), axis=2).mean(1))]
        F = P.reshape(-1, 3); T = quads(len(S), n + 1); C = np.repeat(c, n + 1, 1).reshape(-1, 3); st = np.stack(np.broadcast_arrays(-s[None], h[:, None]), -1); k.add(F, facing(F, T, F[T].mean(1) - C[T].mean(1)), st, mat, smooth=smooth, lod=lod, g=g)
        if cap: k.flatpoly(S[-1][1], S[-1][0], cap, lod=lod, g=g)
        if foot: k.flatpoly(S[0][1], S[0][0], foot, up=-1, lod=lod, g=g, flat=True)

    def ring(k, o, u, y0, y1, mat, lod=1, g=None):
        """a band round a polygon: outer side, top, inner side"""
        n = len(o); Y0, Y1 = np.broadcast_to(np.asarray(y0, 'f8'), n), np.broadcast_to(np.asarray(y1, 'f8'), n); i = np.r_[np.arange(n), 0]
        P = np.stack([np.c_[o[:, 0], Y0, o[:, 1]][i], np.c_[o[:, 0], Y1, o[:, 1]][i], np.c_[u[:, 0], Y1, u[:, 1]][i], np.c_[u[:, 0], Y0 + 0.03, u[:, 1]][i]]); F = P.reshape(-1, 3); T = quads(4, n + 1); e = (np.roll(o, -1, 0) - o); d = np.c_[e[:, 1], np.zeros(n), -e[:, 0]]; W = np.vstack([d, np.tile((0, 1, 0), (n, 1)), -d])
        k.add(F, facing(F, T, np.vstack([W, W])), np.zeros((len(F), 2)), mat, smooth=30, lod=lod, g=g, flat=True)

    def box(k, c, size, yaw=0.0, mat='c:grey', lod=1, g=None, bevel=0.0, pitch=0.0, roll=0.0, bottom=False):
        """c = middle of the foot, size (x, y, z)"""
        k.begin(); a, b, d = size[0] / 2, size[1], size[2] / 2; e = min(bevel, a * .9, d * .9) if k.L == 0 else 0
        p = np.array([(-a, -d), (a, -d), (a, d), (-a, d)]) if not e else np.array([(-a + e, -d), (a - e, -d), (a, -d + e), (a, d - e), (a - e, d), (-a + e, d), (-a, d - e), (-a, -d + e)]); n = len(p)
        lev = [(0.0, 1.0, 1.0), (b, 1.0, 1.0)] if not e else [(0.0, 1.0, 1.0), (b - e, 1.0, 1.0), (b, (a - e) / a, (d - e) / d)]; P, T = [], []
        for (y0, u0, w0), (y1, u1, w1) in zip(lev, lev[1:]):
            for i in range(n): j = (i + 1) % n; o = len(P); P += [(p[i, 0] * u0, y0, p[i, 1] * w0), (p[j, 0] * u0, y0, p[j, 1] * w0), (p[j, 0] * u1, y1, p[j, 1] * w1), (p[i, 0] * u1, y1, p[i, 1] * w1)]; T += [(o, o + 1, o + 2), (o, o + 2, o + 3)]
        y, u, w = lev[-1]; o = len(P); P += [(q[0] * u, y, q[1] * w) for q in p]; T += [(o, o + i, o + i + 1) for i in range(1, n - 1)]
        if bottom: o = len(P); P += [(q[0], 0, q[1]) for q in p]; T += [(o, o + i, o + i + 1) for i in range(1, n - 1)]
        P, T = np.array(P), np.array(T); T = facing(P, T, P[T].mean(1) - V(0, b / 2, 0)); k.add(P @ rot(yaw, pitch, roll) + np.asarray(c, 'f8'), T, np.zeros((len(P), 2)), mat, smooth=1, lod=lod, g=g, flat=True)

    def tube(k, pts, r, seg=8, mat='c:grey', lod=1, g=None, caps=True, minseg=3):
        """round bar along points; r one number or one per point"""
        k.begin(); pts = np.asarray(pts, 'f8').reshape(-1, 3); n = len(pts); R = np.broadcast_to(np.asarray(r, 'f8'), n); seg = max(minseg, (seg, (seg + 1) // 2, max(3, seg // 3))[k.L]); d = np.diff(pts, axis=0); d /= np.maximum(np.linalg.norm(d, axis=1), 1e-9)[:, None]
        tg = np.array([unit(d[max(i - 1, 0)] + d[min(i, n - 2)]) for i in range(n)]); ref = UP if abs(tg[0][1]) < .9 else V(1, 0, 0); P = []; a = np.arange(seg + 1) * 2 * np.pi / seg
        for i in range(n): u = unit(np.cross(ref, tg[i])); w = np.cross(tg[i], u); ref = w; P.append(pts[i] + R[i] * (np.cos(a)[:, None] * u + np.sin(a)[:, None] * w))
        P = np.array(P); F = P.reshape(-1, 3); T = quads(n, seg + 1); C = np.repeat(pts, seg + 1, 0); k.add(F, facing(F, T, F[T].mean(1) - C[T].mean(1)), np.zeros((len(F), 2)), mat, smooth=65, lod=lod, g=g, flat=True)
        for e, sg in ((0, -1), (n - 1, 1)):
            if caps and R[e] > 0.02: k.add(P[e][:-1], [(0, i, i + 1) for i in range(1, seg - 1)], np.zeros((seg, 2)), mat, smooth=1, lod=min(lod, 1), g=g, flat=True, orient=tg[e] * sg)
            else: k.minor += 1

    def lathe(k, c, prof, seg=16, axis=(0, 1, 0), mat='c:grey', lod=1, g=None, smooth=35, minseg=5, sq=1.0, mats=None):
        """body of rotation: prof [(r, h)] along axis from c, going up on the outside; sq squeezes the second direction; mats = one material per band"""
        k.begin(); seg = max(minseg, (seg, (seg + 1) // 2, max(4, seg // 3))[k.L]); ax = unit(axis); u = unit(np.cross(V(0, 0, 1) if abs(ax[2]) < 0.9 else V(1, 0, 0), ax)); w = np.cross(ax, u); a = np.arange(seg + 1) * 2 * np.pi / seg + np.pi / seg; c = np.asarray(c, 'f8'); prof = np.asarray(prof, 'f8')
        if prof[-1, 0] > .03 and prof[-1, 1] >= prof[:, 1].max() - 1e-6 and mats is None: prof = np.vstack([prof, (.001, prof[-1, 1])])   # no open top
        ra = np.cos(a)[:, None] * u + np.sin(a)[:, None] * w; P = np.array([c + ax * h + r * (np.cos(a)[:, None] * u + sq * np.sin(a)[:, None] * w) for r, h in prof]); T = quads(len(prof), seg + 1); mid = (ra[1:] + ra[:-1]); W = np.vstack([mid * (prof[i + 1, 1] - prof[i, 1]) + 2 * ax * (prof[i, 0] - prof[i + 1, 0]) for i in range(len(prof) - 1)]); W = np.vstack([W, W]); F = P.reshape(-1, 3); T = facing(F, T, W); band = np.tile(np.repeat(np.arange(len(prof) - 1), seg), 2)
        for i in ([None] if mats is None else range(len(prof) - 1)): k.add(F, T if i is None else T[band == i], np.zeros((len(F), 2)), mat if i is None else mats[i], smooth=smooth, lod=lod, g=g, flat=True)

    def plate(k, pts, t, n=None, mat='c:grey', lod=1, g=None):
        """thin plate from a flat polygon of 3D points, thickness t: both sides and the edge"""
        k.begin(); P = np.asarray(pts, 'f8'); X = sum(np.cross(P[i] - P[0], P[i + 1] - P[0]) for i in range(1, len(P) - 1)); nn = unit(X); u = unit(P[1] - P[0]); w = np.cross(nn, u); q = np.c_[(P - P[0]) @ u, (P - P[0]) @ w]
        if area2(q) < 0: P, q = P[::-1], q[::-1]
        T = ears(q); m = len(P); A, B = P + nn * t / 2, P - nn * t / 2; z = np.zeros((m, 2)); k.add(A, T, z, mat, smooth=1, lod=lod, g=g, flat=True, orient=nn); k.add(B, T, z, mat, smooth=1, lod=lod, g=g, flat=True, orient=-nn); F, E, W = [], [], []
        for i in range(m): j = (i + 1) % m; o = len(F); F += [A[i], A[j], B[j], B[i]]; E += [(o, o + 1, o + 2), (o, o + 2, o + 3)]; d = q[j] - q[i]; W += [u * d[1] - w * d[0]] * 2
        k.add(F, facing(F, E, np.array(W)), np.zeros((len(F), 2)), mat, smooth=1, lod=min(lod, 1), g=g, flat=True)

    # ---------------------------------------------------------------- pictures on walls
    def decal(k, name, p, n, up=(0, 1, 0), size=None, depth=0.04, lod=1, g=None, edge='c:grey', flat=True):
        """a picture of the atlas (atlas.SPRITES) on a plate that stands `depth` out of the wall; p = its middle"""
        k.begin(); x, y, w, h, mw, mh = atlas.SPRITES[name]; mw, mh = size or (mw, mh); n, up = unit(n), unit(up); up = unit(up - n * (up @ n)); r = np.cross(n, up); p = np.asarray(p, 'f8'); f = lambda a, b, d: p + r * a * mw / 2 + up * b * mh / 2 + n * d
        k.add([f(-1, 1, depth), f(1, 1, depth), f(1, -1, depth), f(-1, -1, depth)], [(0, 1, 2), (0, 2, 3)], [(x, y), (x + w, y), (x + w, y + h), (x, y + h)], 'px', smooth=1, lod=lod, g=g, flat=flat, orient=n, ch=[(0, mh), (mw, mh), (mw, 0), (0, 0)])
        if depth > 0.015:
            F, T, W = [], [], []; c = [(-1, 1), (1, 1), (1, -1), (-1, -1)]; d = [up, r, -up, -r]
            for i in range(4): j = (i + 1) % 4; o = len(F); F += [f(*c[i], depth), f(*c[j], depth), f(*c[j], 0), f(*c[i], 0)]; T += [(o, o + 1, o + 2), (o, o + 2, o + 3)]; W += [d[i]] * 2
            k.add(F, facing(F, T, np.array(W)), np.zeros((16, 2)), edge, smooth=1, lod=0, g=g, flat=True)

    def on(k, name, wall, s, h, **a): k.decal(name, wall.at(s, h), wall.n, wall.up, **a)

    def windows(k, wall, h, w=0.8, t=0.62, gap=0.16, n=None, margin=0.15, visor=True, g=None):
        """a row of bridge windows: glass, a frame that stands out, a visor above"""
        n = n or max(1, int((wall.W - 2 * margin + gap) / (w + gap))); full = n * w + (n - 1) * gap; s = (wall.W - full) / 2
        for i in range(n):
            c = s + i * (w + gap) + w / 2; k.on('glass', wall, c, h, size=(w, t), depth=0.012, lod=2, g=g); k.begin(); b = .045
            o = [(-w / 2 - b, -t / 2 - b), (w / 2 + b, -t / 2 - b), (w / 2 + b, t / 2 + b), (-w / 2 - b, t / 2 + b)]; u = [(-w / 2, -t / 2), (w / 2, -t / 2), (w / 2, t / 2), (-w / 2, t / 2)]; q = lambda L, d: np.array([wall.at(c + x, h + y, d) for x, y in L + L[:1]])
            F = np.stack([q(o, 0.0), q(o, 0.05), q(u, 0.05), q(u, 0.012)]).reshape(-1, 3); d = np.array([-wall.up, wall.r, wall.up, -wall.r]); W = np.vstack([d, np.tile(wall.n, (4, 1)), -d]); k.add(F, facing(F, quads(4, 5), np.vstack([W, W])), np.zeros((20, 2)), 'c:grey', smooth=1, lod=0, g=g, flat=True)
        if visor: a, b = wall.at(s - .1, h + t / 2 + .12), wall.at(s + full + .1, h + t / 2 + .12); k.plate([a, b, b + wall.n * .22 - UP * .06, a + wall.n * .22 - UP * .06], 0.03, lod=1, g=g)

    def ports(k, wall, h, n=None, every=2.0, r=0.2, margin=0.8, g=None, at=None):
        """portholes: glass and a round rim"""
        m = n or max(1, int((wall.W - 2 * margin) / every) + 1)
        for s in (at if at is not None else [wall.W / 2] if m == 1 else np.linspace(margin, wall.W - margin, m)): k.on('port', wall, s, h, size=(2 * r, 2 * r), depth=0.012, lod=1, g=g); k.lathe(wall.at(s, h), [(r * 1.18, 0), (r * 1.18, .035), (r * .92, .035), (r * .92, .012)], 10, axis=wall.n, lod=0, g=g)

    # ---------------------------------------------------------------- thin work
    def rail(k, pts, h=1.0, wires=3, step=1.6, g=None, close=False, r=0.013, lod=1, mat='c:lgrey'):
        """guard rail along points (3D, on the deck)"""
        k.begin(); q = np.asarray(pts, 'f8').reshape(-1, 3); q = np.vstack([q, q[:1]]) if close else q; s0 = np.r_[0, np.cumsum(np.linalg.norm(np.diff(q, axis=0), axis=1))]; stops = [0.0]; b = Bars()
        for x, y in zip(s0, s0[1:]): n = max(1, int(round((y - x) / (step * (1 if k.L == 0 else 2))))); stops += list(x + (y - x) * (np.arange(n) + 1) / n)
        X = np.array([[np.interp(s, s0, q[:, i]) for i in range(3)] for s in stops]); r2 = r if k.L == 0 else r * 1.7
        for p in (X[:-1] if close else X): b.add(p - UP * .03, p + UP * h, r2 * 1.7, 4 if k.L == 0 else 3)
        for w in (range(1, wires + 1) if k.L == 0 else (1, wires)):
            for x, y in zip(X, X[1:]): b.add(x + UP * h * w / wires, y + UP * h * w / wires, r2, 3)
        F, T = b.mesh(); k.add(F, T, np.zeros((len(F), 2)), mat, smooth=95, lod=lod, g=g, flat=True)

    def bars(k, segs, r, m=4, mat='c:grey', lod=1, g=None):
        """many straight bars in one element (lattice work)"""
        k.begin(); b = Bars(); m = m if k.L == 0 else 3
        for x, y in segs: b.add(x, y, r, m)
        F, T = b.mesh(); k.add(F, T, np.zeros((len(F), 2)), mat, smooth=20 if m == 4 else 95, lod=lod, g=g, flat=True)

    def lattice(k, A, B, bays, r=0.05, r2=0.028, mat='c:grey', lod=1, g=None, cross=True):
        """mast: legs from the points A to the points B (same number), rings and diagonals between"""
        A, B = np.asarray(A, 'f8'), np.asarray(B, 'f8'); n = len(A); bays = bays if k.L == 0 else max(2, (bays + 1) // 2); m = n if n > 2 else 1; k.bars(list(zip(A, B)), r, 4, mat, lod, g); X = [A + (B - A) * t for t in np.linspace(0, 1, bays + 1)]; S = [(q[i], q[(i + 1) % n]) for q in X[1:] for i in range(m)]
        for q, p in zip(X, X[1:]):
            for i in range(m): j = (i + 1) % n; S += [(q[i], p[j])] + ([(q[j], p[i])] if cross and k.L == 0 else [])
        k.bars(S, r2 if k.L == 0 else r2 * 1.3, 4, mat, lod, g)

    def ladder(k, p, n, h, w=0.42, step=0.3, g=None, up=(0, 1, 0)):
        """rungs on a wall: p foot, n away from the wall"""
        n, up = unit(n), unit(up); r = np.cross(n, up) * w / 2; p = np.asarray(p, 'f8') + n * .12; k.bars([(p + r, p + r + up * h), (p - r, p - r + up * h)] + [(p + r + up * y, p - r + up * y) for y in np.arange(step, h, step)], .016, 4, 'c:grey', 0, g)

    def steps(k, a, b, w=0.7, g=None):
        """inclined ladder from a (foot) to b (head)"""
        a, b = np.asarray(a, 'f8'), np.asarray(b, 'f8'); d = b - a; s = unit(np.cross(UP, d)) * w / 2; n = max(2, int(abs(d[1]) / .25)); u = UP * .1; e = unit(V(d[0], 0, d[2])) * .1; h = UP * .9
        for q in (s, -s): k.plate([a + q - u, b + q - u, b + q + u, a + q + u], .03, lod=1, g=g)
        for i in range(1, n): c = a + d * i / n; k.plate([c - s - e, c + s - e, c + s + e, c - s + e], .025, lod=0, g=g)
        k.bars([x for q in (s, -s) for x in ((a + q, a + q + h), (b + q, b + q + h), (a + q + h, b + q + h))], .017, 4, 'c:lgrey', 0, g)

    def stock(k, name, p, yaw=0.0, scale=1.0, lod=1, g=None, pitch=0.0, roll=0.0):
        """a fitting cut out of a stock ship (stocklib.py) with its own texture; p = middle of its foot"""
        k.begin()
        if k.L > lod or k.stocklib is None: return
        R = rot(yaw, pitch, roll)
        for q in k.stocklib[name]: k.S.append(dict(g=g or k.g, P=q['P'] * scale @ R + np.asarray(p, 'f8'), N=q['N'] @ R, U=q['U'], T=q['T'], tex=tuple(q['tex']), shader=q['shader']))

    def whip(k, p, h, r=0.035, lean=(0, 0), g=None, base=True):
        """rod aerial on its insulator"""
        p = np.asarray(p, 'f8')
        if base: k.lathe(p, [(.13, 0), (.13, .08), (.07, .14), (.09, .2), (.09, .3), (.05, .42)], 10, lod=0, g=g)
        k.tube([p + UP * .3, p + V(lean[0] * .5, h * .5, lean[1] * .5), p + V(lean[0], h, lean[1])], [r, r * .7, r * .35], 6, 'c:lgrey', lod=1, g=g)


# -------------------------------------------------------------------- hull
class Hull:
    """lofted hull.  st: rows (f, bw, bd, yk, yd, full, flare): f 0 = transom, 1 = stem; half breadth at the waterline and at the deck edge, keel, deck height, fullness of the section under water (1 = V .. 4 = box), flare (1 straight .. 2 hollow).
    aft, fwd: z of the transom / stem at the height y as tables [(y, z)] with y going up; boot = the black band at the waterline"""
    def __init__(h, st, aft, fwd, boot=(-0.25, 0.35)): h.st = np.array(st, 'f8'); h.aft, h.fwd, h.boot = np.array(aft, 'f8'), np.array(fwd, 'f8'), boot
    def c(h, i, f): return hermite(f, h.st[:, 0], h.st[:, i])
    def ends(h, y): return np.interp(y, h.aft[:, 0], h.aft[:, 1]), np.interp(y, h.fwd[:, 0], h.fwd[:, 1])
    def z(h, f, y): a, b = h.ends(y); return a + (b - a) * f

    def half(h, f, y):
        bw, bd, yk, yd, full, fl = (h.c(i, f) for i in range(1, 7)); y = np.asarray(y, 'f8'); lo = np.clip((y - yk) / np.maximum(-yk, .05), 0, 1); under = bw * (1 - (1 - lo) ** full) ** (1 / np.clip(full * .75, 1, 3)); hi = np.clip(y / np.maximum(yd, .1), 0, 1.3)
        return np.maximum(np.where(y < 0, under, bw + (bd - bw) * hi ** fl), 0.0)

    def f_at(h, z, y=None):
        """station of a z at the height y (default: the deck edge)"""
        z = np.asarray(z, 'f8'); f = np.full(z.shape, .5)
        for _ in range(14): a, b = h.ends(h.c(4, f) if y is None else y); f = np.clip((z - a) / (b - a), 0, 1)
        return f

    def edge(h, z, inset=0.0): f = h.f_at(z); yd = h.c(4, f); return h.half(f, yd) - inset, yd
    def deck(h, z): return float(h.edge(z)[1])

    def side(h, z, y, s=1):
        """place on the ship's side: (point, normal)"""
        P = lambda z, y: V(s * float(h.half(h.f_at(z, y), y)), y, z); p = P(z, y); n = np.cross(P(z, y + .1) - p, P(z + .2, y) - p); return p, unit(n if n[0] * s > 0 else -n)


def loft(k, H, cuts, cols=46, under=5, over=4, deckmat='deck', camber=0.06, split=()):
    """the shell, transom, flat keel and deck; cuts [(group, z from, z to)] from the bow aft (z at the deck edge); split = more columns at these z"""
    L = k.L; n = (cols, int(cols * .6), int(cols * .32))[L]; under, over = (under, max(3, under - 2), 2)[L], (over, max(2, over - 2), 1)[L]; t = np.linspace(0, 1, n + 1); f = t - .10 * np.sin(2 * np.pi * t) / (2 * np.pi)
    fc = np.array([float(H.f_at(z)) for z in [c[1] for c in cuts[:-1]] + list(split)]); f = np.array([x for x in f if x in (f[0], f[-1]) or not len(fc) or np.abs(fc - x).min() > .35 / n]); f = np.unique(np.r_[f, fc]); nc = len(f)
    yk, yd = H.c(3, f), H.c(4, f); b0, b1 = H.boot; ky = np.minimum(yk, b0 - .02); rows = [('red', ky + (b0 - ky) * q) for q in np.linspace(0, 1, under + 1) ** 1.25] + [('boot', np.full(nc, b1))] + [('hull', b1 + (yd - b1) * q) for q in np.linspace(0, 1, over + 1)[1:]]
    names = [r[0] for r in rows]; Y = np.array([r[1] for r in rows]); Z = np.array([H.z(f, y) for y in Y]); X = np.array([H.half(f, y) for y in Y]); X[:, -1] = .04; X[0] = np.minimum(np.maximum(X[0], .12), .25)
    zm = (Z[-1, 1:] + Z[-1, :-1]) / 2; grp = np.array([next((g for g, a, b in cuts if a - 1e-6 <= z <= b + 1e-6), cuts[-1][0]) for z in zm], object); girth = np.vstack([np.zeros(nc), np.cumsum(np.hypot(np.diff(X, axis=0), np.diff(Y, axis=0)), 0)]); base = {'red': -3.3, 'boot': b0, 'hull': b1}; k.begin()
    def band(m): r = [i for i in range(len(rows)) if names[i] == m]; return r if m == 'red' else [r[0] - 1] + r
    cols_of = lambda g: (lambda c: np.r_[c, c[-1] + 1])(np.flatnonzero(grp == g)); G = list(dict.fromkeys(c[0] for c in cuts))
    for s in (1, -1):
        for g in G:
            for m in ('red', 'boot', 'hull'): ix = np.ix_(band(m), cols_of(g)); P = np.stack([X[ix] * s, Y[ix], Z[ix]], -1); k.grid(P, np.stack([Z[ix], Y[ix] - base[m]], -1), m, ch=np.stack([Z[ix], girth[ix]], -1), smooth=60, g=g, orient=(s, 0, 0))
    q = np.stack([np.stack([s * X[:, -1], Y[:, -1], Z[:, -1]], -1) for s in (1, -1)], 1)
    for m in ('red', 'boot', 'hull'): v = q[band(m)]; k.grid(v, np.stack([v[..., 2], v[..., 1] - base[m]], -1), m, flat=True, smooth=30, g=G[0], orient=(0, -.3, 1))
    Q = np.stack([np.stack([s * X[:, 0], Y[:, 0], Z[:, 0]], -1) for s in (-1, 1)], 1)
    for m in ('red', 'boot', 'hull'): q = Q[band(m)]; k.grid(q, np.stack([q[..., 0], q[..., 1] - base[m]], -1), m, smooth=30, g=G[-1], orient=(0, 0, -1))
    P = np.stack([np.stack([s * X[0], Y[0], Z[0]], -1) for s in (-1, 1)]); k.grid(P, np.stack([P[..., 2], np.abs(P[..., 0])], -1), 'red', flat=True, g=G[0], orient=(0, -1, 0), smooth=30); m = np.array([-1, -.55, 0, .55, 1]) if L < 2 else np.array([-1, 0, 1])
    for g in G: c = cols_of(g); x = X[-1, c][None] * m[:, None]; P = np.stack([x, Y[-1, c][None] + camber * (1 - m[:, None] ** 2) * (np.minimum(X[-1, c] / 3, 1) * (f[c] > 0))[None], np.broadcast_to(Z[-1, c], x.shape)], -1); k.grid(P, np.stack([P[..., 2], np.abs(P[..., 0])], -1), deckmat, ch=np.stack([P[..., 2], P[..., 0]], -1), smooth=25, g=g, orient=(0, 1, 0))


def bulwark(k, H, z0, z1, h0, h1=None, sides=(1, -1), n=8, t=0.05, g=None, slope=0.12):
    """raised side above the deck edge from z0 to z1 (heights h0, h1)"""
    h1 = h0 if h1 is None else h1; z = np.linspace(z0, z1, (n, max(2, n // 2), max(1, n // 4))[k.L] + 1); x, y = H.edge(z); h = np.linspace(h0, h1, len(z)); slope = slope * np.clip(x / 1.6, .02, 1); k.begin()
    for s in sides:
        a = lambda dx, yy: np.stack([s * (x + dx), yy, z], -1); P = [a(0.004, y - .03), a(slope * h, y + h), a(slope * h - t, y + h), a(-t, y - .02)]
        for i, o in ((0, (s, 0, 0)), (1, (0, 1, 0)), (2, (-s, 0, 0))): q = np.stack(P[i:i + 2]); k.grid(q, np.stack([q[..., 2], np.abs(q[..., 1] - y)], -1), 'wall' if i != 1 else 'c:grey', smooth=30, g=g, orient=o, flat=i == 1)
    if x[-1] < .15: r = float(x[-1] + slope[-1] * h[-1]) + .012; k.tube([V(0, y[-1] - .06, z[-1] - .01), V(0, y[-1] + h[-1] + .012, z[-1] - .01)], r, 8, 'c:grey', 2, g)    # stem post: closes the two sides where they meet


# -------------------------------------------------------------------- all elements -> vertices with normals and both UV
def corner_normals(P, T, el, ang):
    """normals per corner: faces of one element that meet in a point and differ by less than the element's angle are smooth"""
    X = np.cross(P[T[:, 1]] - P[T[:, 0]], P[T[:, 2]] - P[T[:, 0]]); fn = X / np.maximum(np.linalg.norm(X, axis=1, keepdims=True), 1e-12); pid = np.unique(np.round(P / 1e-3).astype(np.int64), axis=0, return_inverse=True)[1].ravel(); c = T.ravel(); f = np.repeat(np.arange(len(T)), 3)
    gid = np.unique(pid[c].astype(np.int64) * (int(el.max()) + 1) + el[f], return_inverse=True)[1].ravel(); o = np.argsort(gid, kind='stable'); cnt = np.bincount(gid); st = np.r_[0, np.cumsum(cnt)][:-1]; A = P[T]; w = np.zeros((len(T), 3)); nz = lambda a: a / np.maximum(np.linalg.norm(a, axis=1, keepdims=True), 1e-12)
    for i in range(3): w[:, i] = np.arccos(np.clip(np.einsum('ij,ij->i', nz(A[:, (i + 1) % 3] - A[:, i]), nz(A[:, (i + 2) % 3] - A[:, i])), -1, 1))
    w = w.ravel(); out = np.zeros((len(c), 3)); lim = np.cos(np.radians(ang))[f]
    for g in np.unique(cnt): idx = o[st[cnt == g][:, None] + np.arange(g)]; N = fn[f[idx]]; D = np.einsum('aik,ajk->aij', N, N) >= lim[idx][:, :, None] - 1e-9; out[idx] = np.einsum('aij,ajk->aik', D * w[idx][:, None, :], N)
    return out / np.maximum(np.linalg.norm(out, axis=1, keepdims=True), 1e-12)


LM = 2048


def pack(E, dens=24.0, size=LM, pad=3):
    """places in the light map: {key: (x, y, px per metre or 0, s0, t0, turned)}; flat elements get a field of 4 x 4 texels.  The last 12 rows stay free (stock fittings point there)."""
    R = [(e['key'], e['ch'][e['T']].reshape(-1, 2).min(0), np.ptp(e['ch'][e['T']].reshape(-1, 2), axis=0), e['flat']) for e in E]
    for d in np.arange(dens, 2, -.5):
        B = [(k, lo, (4, 4) if fl else tuple(max(2, int(math.ceil(v * d))) + 2 * pad for v in s), fl) for k, lo, s, fl in R]; B.sort(key=lambda r: (-min(r[2]), -max(r[2]))); x = y = h = 0; out = {}; ok = True
        for key, lo, (w, v), fl in B:
            r = v > w
            if r: w, v = v, w
            if w > size: ok = False; break
            if x + w > size: x = 0; y += h; h = 0
            if y + v > size - 12: ok = False; break
            out[key] = (x, y, 0.0 if fl else float(d), float(lo[0]), float(lo[1]), r); x += w; h = max(h, v)
        if ok: return out, float(d)
    raise SystemExit('light map: no room')


def join(E, places):
    """elements of one LOD -> {group: P, N, U0, U1, T, E (element number per triangle)}"""
    if not E: return {}
    off = np.cumsum([0] + [len(e['P']) for e in E]); P = np.vstack([e['P'] for e in E]); T = np.vstack([e['T'] + o for e, o in zip(E, off)]); el = np.concatenate([np.full(len(e['T']), i) for i, e in enumerate(E)]); sm = el.copy()
    for i, e in enumerate(E):    # the bands and sections of the shell are one smooth surface, so is the deck
        if e['mat'] in ('red', 'boot', 'hull') and e['smooth'] == 60: sm[el == i] = len(E) + (0 if e['P'][:, 0].mean() > 0 else 1)
        elif e['smooth'] == 25: sm[el == i] = len(E) + 2
    N = corner_normals(P, T, sm, np.array([e['smooth'] for e in E], 'f8')[el]); U0 = np.vstack([atlas.uv(e['mat'], e['st']) for e in E]); U1 = np.zeros((len(P), 2))
    for e, o in zip(E, off):
        x, y, d, s0, t0, r = places.get(e['key'], (LM - 6, LM - 6, 0.0, 0, 0, False)); n = len(e['P'])
        if d: q = (e['ch'] - (s0, t0)) * d; U1[o:o + n] = ((q[:, ::-1] if r else q) + (x + 3, y + 3)) / LM
        else: U1[o:o + n] = (x + 2.0) / LM, (y + 2.0) / LM
    c = T.ravel(); C = np.c_[P[c], N, U0[c], U1[c]]; g = np.array([e['g'] for e in E], object)[el]; out = {}; q = np.array([1e4] * 3 + [500] * 3 + [3e4] * 4)
    for name in dict.fromkeys(g):
        a = C[np.repeat(g == name, 3)]; u, inv = np.unique(np.round(a * q).astype(np.int64), axis=0, return_index=True, return_inverse=True)[1:]; b = a[u]; out[name] = dict(P=b[:, :3], N=b[:, 3:6], U0=b[:, 6:8], U1=b[:, 8:10], T=inv.reshape(-1, 3), E=el[g == name])
    return out


def join_stock(S):
    """fittings: {(group, textures, shader): mesh}"""
    out = {}
    for s in S: out.setdefault((s['g'], s['tex'], s['shader']), []).append(s)
    def one(L): o = np.cumsum([0] + [len(s['P']) for s in L]); return dict(P=np.vstack([s['P'] for s in L]), N=np.vstack([s['N'] for s in L]), U0=np.vstack([s['U'] for s in L]), U1=np.full((o[-1], 2), (LM - 4.0) / LM), T=np.vstack([s['T'] + a for s, a in zip(L, o)]))
    return {k: one(L) for k, L in out.items()}
