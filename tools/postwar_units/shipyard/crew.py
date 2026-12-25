"""crew.py - places of the crew: walks along the open deck and standing places, found on the finished ship (assemble.py writes them as the points "path" and "idle").
The ship module gives CREW = dict(path=[[(x, z), ..], ..] waypoints of closed walks on the main deck, idle=[(x, z, heading in degrees[, height of the deck])]); mount = room round a gun on the centre line; a waypoint moves to the nearest free spot,
the way between two goes round whatever stands on the deck between .25 and 1.8 m above it.  Nothing found = an error, no walk through a deck house."""
import heapq, math
import numpy as np

STEP, LOW, HIGH, ROOM = .2, .25, 1.8, .30


def dense(P, T, d=.12):
    """points on the triangles, d apart"""
    A, B, C = (P[T[:, i]] for i in range(3)); n = np.clip(np.ceil(np.maximum(np.linalg.norm(B - A, axis=1), np.linalg.norm(C - A, axis=1)) / d), 1, 80).astype(int); R = []
    for k in np.unique(n): q = n == k; u, v = np.meshgrid(np.arange(k + 1) / k, np.arange(k + 1) / k); w = u + v <= 1.0001; u, v = u[w][:, None, None], v[w][:, None, None]; R.append((A[q] + u * (B[q] - A[q]) + v * (C[q] - A[q])).reshape(-1, 3))
    return np.concatenate(R)


class Deck:
    def __init__(s, m, meshes):
        s.m, H = m, m.H; P = np.concatenate([dense(np.asarray(p, 'f8'), np.asarray(t)) for p, t in meshes if len(t)]); s.x0, s.z0 = np.floor(P[:, 0].min()) - 1, np.floor(P[:, 2].min()) - 1
        nx, nz = int((P[:, 0].max() + 1 - s.x0) / STEP) + 1, int((P[:, 2].max() + 1 - s.z0) / STEP) + 1; zs = s.z0 + np.arange(nz) * STEP; s.y = np.array([float(H.deck(z)) for z in zs]); iz = np.clip(((P[:, 2] - s.z0) / STEP).round().astype(int), 0, nz - 1); ix = ((P[:, 0] - s.x0) / STEP).round().astype(int)
        h = P[:, 1] - s.y[iz]; B = np.zeros((nx, nz), bool); q = (h > LOW) & (h < HIGH); B[ix[q], iz[q]] = True; xs = s.x0 + np.arange(nx) * STEP
        for x, y, z in m.SLOTS.values(): r = m.CREW.get('mount', 1.5) if abs(x) < 1 else 1.0; B |= ((xs[:, None] - x) ** 2 + (zs[None] - z) ** 2 < r * r) & (abs(y - s.y)[None] < 1.8)
        k = int(round(ROOM / STEP + .5)); D = B.copy()
        for a in range(-k, k + 1):
            for b in range(-k, k + 1):
                if a * a + b * b <= (ROOM / STEP) ** 2 + .1: D |= np.roll(np.roll(B, a, 0), b, 1)
        w = np.array([float(np.ravel(H.edge(np.array([z]), .45)[0])[0]) for z in zs]); D |= np.abs(xs)[:, None] > w[None]; jump = np.abs(np.diff(s.y, prepend=s.y[0])) > .25; D[:, jump | np.roll(jump, -1)] = True; s.no = D; s.xs, s.zs = xs, zs

    def near(s, x, z, reach=2.0):
        d = (s.xs[:, None] - x) ** 2 + (s.zs[None] - z) ** 2 + s.no * 1e6; i = np.unravel_index(d.argmin(), d.shape)
        if d[i] > reach ** 2: raise SystemExit('crew: %s has no free deck within %.1f m of (%.1f, %.1f)' % (s.m.UNIT, reach, x, z))
        return i

    def way(s, a, b):
        """A* on the free cells"""
        D = lambda p: math.hypot(p[0] - b[0], p[1] - b[1]); Q, G, F = [(D(a), a)], {a: 0.0}, {}
        while Q:
            _, p = heapq.heappop(Q)
            if p == b: break
            for dx in (-1, 0, 1):
                for dz in (-1, 0, 1):
                    q = (p[0] + dx, p[1] + dz)
                    if q == p or s.no[q]: continue
                    g = G[p] + math.hypot(dx, dz)
                    if g < G.get(q, 1e9): G[q] = g; F[q] = p; heapq.heappush(Q, (g + D(q), q))
        else: raise SystemExit('crew: %s has no way on deck from (%.1f, %.1f) to (%.1f, %.1f)' % (s.m.UNIT, s.xs[a[0]], s.zs[a[1]], s.xs[b[0]], s.zs[b[1]]))
        W = [b]
        while W[-1] != a: W.append(F[W[-1]])
        return W[::-1]

    def clear(s, a, b): n = int(max(abs(a[0] - b[0]), abs(a[1] - b[1])) * 2) + 1; t = np.linspace(0, 1, n + 1); return not s.no[np.round(a[0] + (b[0] - a[0]) * t).astype(int), np.round(a[1] + (b[1] - a[1]) * t).astype(int)].any()

    def walk(s, pts):
        """closed walk through the waypoints -> points on the deck; straight pieces at most 7 m, so that it follows the sheer"""
        C = [tuple(int(v) for v in s.near(*p)) for p in pts]; R = []
        for a, b in zip(C, C[1:] + C[:1]):
            W, i = s.way(a, b), 0
            while i < len(W) - 1: j = next(j for j in range(min(len(W) - 1, i + 35), i, -1) if j == i + 1 or s.clear(W[i], W[j])); R.append(W[i]); i = j
        R.append(R[0]); return np.array([(s.xs[i], s.y[j], s.zs[j]) for i, j in R])

    def stand(s, x, z, deg, y=None):
        if y is None: i, j = s.near(x, z); x, y, z = s.xs[i], s.y[j], s.zs[j]
        a = math.radians(deg); o = np.array([x, y, z], 'f8'); return np.array([o, o + 1.72 * np.array([math.cos(a), 0, -math.sin(a)]), o + 1.72 * np.array([math.sin(a), 0, math.cos(a)])])


def places(m, lod):
    """[(kind, number, points)] in the axes of the ship module; lod = (own, stock) of LOD 0"""
    if not getattr(m, 'CREW', None): return []
    D = Deck(m, [(e['P'], e['T']) for grp in lod[:2] for e in grp.values()]); return [('path', i + 1, D.walk(p)) for i, p in enumerate(m.CREW['path'])] + [('idle', i + 1, D.stand(*q)) for i, q in enumerate(m.CREW['idle'])]
