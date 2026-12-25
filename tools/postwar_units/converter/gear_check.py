r"""Landing-gear check for plane MMODs (fault kind: "plane class has gear items but no gear mesh / wheels off the ground /
retracted gear sticking out / legs left behind under the wing").
python -B gear_check.py <model.mmod>... [--plant mesh|lower|noretract|shallow|leftover|flapup|all] [--margin 0.10] [--tol 0.10]
Gear items = items with AnimationChannels whose name has 'gear' (not 'door'), e.g. F-86: FrontGear/GearL/GearR, AD-2: LeftGear/RightGear/RearGear.
  RULE1  every gear item has a mesh with triangles in every LOD phase the model uses (phase midpoints of the other meshes).
  RULE2  the lowest gear point (matrix pose = gear down) lies within +-tol of the ground plane through the 3 groundpoint Aux points
         (first point of each group, as the game reads them, h7d3e60).
  RULE3  at the END of the retract animation (AnimationChannels evaluated, Euler order fitted to the item matrices at t=0) every gear vertex
         lies inside the airframe envelope (vertical column hull of the non-animated meshes, 4 cm grid) grown by margin: LOD0 0.10, or
         0.03 for the units with gear_proc gear (check_final.sh passes it: at 0.10 the MiG-17F passed while 0.08 m of its wheels showed; the F9F-5
         keeps the pack's own gear, 1 % of it shows by up to 0.08 m more than 0.03), LOD1 / far LOD 0.10 (coarser skin, seen from far). The line also gives the
         largest distance outside the skin itself ("skin").
  RULE4  nothing static hangs where a wheel is: within 0.6 m (x, z) of the wheel the airframe stays above the middle of the leg (item pivot -
         ground plane). Fault: legs / doors / wheels modelled into the body (Sea Fury, MiG-15bis, MiG-17F packs) stay under the wing in flight.
  RULE5 the flaps (items *flap*) at the end of their animation (= in flight) do not stand more than 0.10 m out of the airframe + the flaps as modelled.
         Fault: the pack's flap panels are modelled flush, the template's animation turned them 23 deg out of the wing in flight (all 5 planes, 24.12).
Plants (in memory): mesh = gear meshes removed, lower = gear moved down 0.5 m, noretract = animation keys frozen at the gear-down pose,
shallow = stowed 0.25 m lower, leftover = a static copy of the gear in the airframe,
flapup = flaps end 23 deg higher; each must print CAUGHT."""
import sys, os, struct, itertools, copy
import numpy as np
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import mmodio

MESHES = ('mesh', 'matrixindexedmesh')


# ------------------------------------------------------------------ AnimationChannels
def _chunks(b, o, e):
    while o + 4 <= e:
        n = struct.unpack_from('<I', b, o)[0]; nm = bytes(b[o + 4:o + 4 + n]).decode('latin1'); sz = struct.unpack_from('<I', b, o + 4 + n)[0]
        yield nm, o + 8 + n, o + 8 + n + sz; o = o + 8 + n + sz


def anim_channels(c):
    """AnimationChannels chunk -> {channel: (times, values)}; AnimationKey = f32[10]: [?, value, time, ...]."""
    b = c.data; out = {}
    for nm, p, e in _chunks(b, 0, len(b)):
        if nm != 'ChannelAnimation': continue
        n = struct.unpack_from('<I', b, p)[0]; ch = bytes(b[p + 4:p + 4 + n]).decode('latin1'); ks = []
        for kn, kp, ke in _chunks(b, p + 4 + n + 8, e):
            if kn == 'AnimationKey': v, t = struct.unpack_from('<ff', b, kp + 4); ks.append((t, v))
        if ks: ks.sort(); out[ch] = (np.array([k[0] for k in ks]), np.array([k[1] for k in ks]))
    return out


def _r(ax, a):
    c, s = np.cos(a), np.sin(a)
    if ax == 0: return np.array([[1, 0, 0], [0, c, s], [0, -s, c]])
    if ax == 1: return np.array([[c, 0, -s], [0, 1, 0], [s, 0, c]])
    return np.array([[c, s, 0], [-s, c, 0], [0, 0, 1]])


AX = {'H': 1, 'P': 0, 'B': 2}


def euler(vals, conv):
    order, sg = conv; R = np.eye(3)
    for k in order: R = R @ _r(AX[k], sg[k] * vals.get(k, 0.0))
    return R


def sample(ch, t):
    ts, vs = ch
    return float(np.interp(t, ts, vs))


def anim_items(m):
    out = {}
    for i, it in enumerate(m.items):
        for r in it['res']:
            if m.resources[r].name == 'AnimationChannels': out[i] = anim_channels(m.resources[r])
    return out


def fit_convention(m, anims):
    """Euler order/signs that reproduce the item matrices from the t=0 keys (all animated items together)."""
    best = None
    for order in itertools.permutations('HPB'):
        for sgn in itertools.product((1, -1), repeat=3):
            cv = (order, dict(zip('HPB', sgn))); err = 0
            for i, ch in anims.items():
                v = {k: sample(ch['Rotation.' + k], ch['Rotation.' + k][0][0]) for k in 'HPB' if 'Rotation.' + k in ch}
                err += np.abs(euler(v, cv) - m.items[i]['m'][:3, :3]).sum()
            if best is None or err < best[0]: best = (err, cv)
    return best[1], best[0]


def pose(m, i, ch, t, cv):
    """local 4x4 of item i at time t (row vectors)."""
    M = m.items[i]['m'].copy()
    v = {k: sample(ch['Rotation.' + k], t) for k in 'HPB' if 'Rotation.' + k in ch}
    if v: M[:3, :3] = euler(v, cv)
    for a, k in enumerate('XYZ'):
        if 'Position.' + k in ch: M[3, a] = sample(ch['Position.' + k], t)
    return M


def end_time(ch):
    return max(ts[-1] for ts, _ in ch.values())


# ------------------------------------------------------------------ mesh access
def mesh_tris(m, i, phase=None, W=None):
    """world triangles (k,3,3) of item i; phase = LOD phase midpoint (None: first phase / all)."""
    it = m.items[i]; W = it['w'] if W is None else W; out = []
    for r in it['res']:
        c = m.resources[r]
        if c.name.lower() not in MESHES: continue
        st, idx, subs, lods, wm = mmodio.mesh_parts(c)
        if lods:
            ph = [l for l in lods if (phase is None and l is lods[0]) or (phase is not None and l[0] <= phase < l[1])]
            use = set(k for l in ph for k in range(l[2], l[3] + 1))
        else: use = set(range(len(subs)))
        for k, s in enumerate(subs):
            if k not in use or s['shader'].startswith(('soldiers', 'rotoralpha')): continue
            _, a, _, _ = mmodio.decode_stream(*st[s['stream']]); T = idx[s['i0']:s['i0'] + 3 * s['tc']].astype(int).reshape(-1, 3)
            if not len(T): continue
            P = a['p'][:, :3] if c.name.lower() == 'matrixindexedmesh' else mmodio.xf(a['p'][:, :3], W)[:, :3]
            out.append(P[T])
    return np.concatenate(out) if out else np.zeros((0, 3, 3))


def phases(m, skip):
    """distinct LOD phase midpoints used by the other (non-animated, non far-impostor) meshes of the model."""
    mids = set()
    for i, it in enumerate(m.items):
        if i in skip or any(k in it['name'].lower() for k in ('lod4', 'lod 4', 'dam', 'dead', 'spin')): continue
        for r in it['res']:
            c = m.resources[r]
            if c.name.lower() not in MESHES: continue
            for f, t, a, b in mmodio.mesh_parts(c)[3]: mids.add(round((f + t) / 2, 3))
    return sorted(mids)


def ground_plane(m):
    g = [a['pts'][0] for a in m.aux() if a['kind'] == 'groundpoint']
    if len(g) < 3: return None
    p0, p1, p2 = g[:3]; n = np.cross(p1 - p0, p2 - p0); n /= np.linalg.norm(n)
    if n[1] < 0: n = -n
    return p0, n


def envelope(tris, cell=0.04):
    """vertical column hull: per x/z cell min/max y of the surface (triangles sampled densely)."""
    A, B, C = tris[:, 0], tris[:, 1], tris[:, 2]
    L = np.maximum(np.linalg.norm(B - A, axis=1), np.maximum(np.linalg.norm(C - A, axis=1), np.linalg.norm(C - B, axis=1)))
    n = np.clip(np.ceil(L / (cell * 0.7)).astype(int), 1, 600)
    V = tris.reshape(-1, 3); lo = V[:, [0, 2]].min(0) - 1.0; sh = np.floor((V[:, [0, 2]].max(0) + 1.0 - lo) / cell).astype(int) + 2
    ymin = np.full(sh, np.inf); ymax = np.full(sh, -np.inf)

    def put(P):
        ij = np.floor((P[:, [0, 2]] - lo) / cell).astype(int)
        np.minimum.at(ymin, (ij[:, 0], ij[:, 1]), P[:, 1]); np.maximum.at(ymax, (ij[:, 0], ij[:, 1]), P[:, 1])
    put(V)
    for k in np.unique(n):   # barycentric lattice, spacing <= 0.7 cell, in chunks of <= ~1M points
        sel = np.where(n == k)[0]; u, v = np.meshgrid(np.arange(k + 1), np.arange(k + 1)); m_ = (u + v) <= k; u = u[m_] / k; v = v[m_] / k
        step = max(1, 1000000 // len(u))
        for s in range(0, len(sel), step):
            q = sel[s:s + step]; a, b, c = A[q], B[q], C[q]
            put((a[:, None] + (b - a)[:, None] * u[None, :, None] + (c - a)[:, None] * v[None, :, None]).reshape(-1, 3))
    return dict(lo=lo, cell=cell, ymin=ymin, ymax=ymax)


def outside(env, P, margin):
    """distance (m, vertical) by which each point lies outside the envelope grown by margin (0 = inside)."""
    from scipy.ndimage import minimum_filter, maximum_filter
    k = 2 * int(np.ceil(margin / env['cell'])) + 1
    ymin = minimum_filter(env['ymin'], size=k, mode='constant', cval=np.inf) - margin
    ymax = maximum_filter(env['ymax'], size=k, mode='constant', cval=-np.inf) + margin
    ij = np.floor((P[:, [0, 2]] - env['lo']) / env['cell']).astype(int)
    ok = (ij >= 0).all(1) & (ij[:, 0] < ymin.shape[0]) & (ij[:, 1] < ymin.shape[1]); d = np.full(len(P), 9.0)
    lo = ymin[ij[ok, 0], ij[ok, 1]]; hi = ymax[ij[ok, 0], ij[ok, 1]]
    d[ok] = np.where(np.isfinite(lo), np.maximum(0, np.maximum(lo - P[ok, 1], P[ok, 1] - hi)), 9.0)
    return d


# ------------------------------------------------------------------ check
def gear_items(m, anims):
    return [i for i in anims if 'gear' in m.items[i]['name'].lower() and 'door' not in m.items[i]['name'].lower()]


def low_static(m, i, T, gp, r=0.6):
    """(height of the lowest airframe point over the ground plane, height of the middle of the leg) near the wheel of gear item i; T = airframe triangles"""
    V = mesh_tris(m, i).reshape(-1, 3); w = V[(V - gp[0]) @ gp[1] < ((V - gp[0]) @ gp[1]).min() + 0.02].mean(0)
    A, B, C = T[:, 0], T[:, 1], T[:, 2]; n = 8; u, v = np.meshgrid(np.arange(n + 1), np.arange(n + 1)); k = (u + v) <= n; u = u[k] / n; v = v[k] / n
    lo, hi = T[:, :, [0, 2]].min(1), T[:, :, [0, 2]].max(1); near = ((lo < w[[0, 2]] + r) & (hi > w[[0, 2]] - r)).all(1)
    P = (A[near][:, None] + (B - A)[near][:, None] * u[None, :, None] + (C - A)[near][:, None] * v[None, :, None]).reshape(-1, 3)
    P = P[np.linalg.norm(P[:, [0, 2]] - w[[0, 2]], axis=1) < r]; h = lambda q: (q - gp[0]) @ gp[1]
    return (float(h(P).min()) if len(P) else np.inf), float(h(m.items[i]['w'][3, :3])) / 2


def plant(m, anims, kind):
    gi = gear_items(m, anims)
    if kind == 'mesh':
        for i in gi: m.items[i]['res'] = [r for r in m.items[i]['res'] if m.resources[r].name.lower() not in MESHES]
    elif kind == 'lower':
        for i in gi:
            m.items[i]['m'][3, 1] -= 0.5
            for k in ('Position.Y',):
                if k in anims[i]: ts, vs = anims[i][k]; anims[i][k] = (ts, vs - 0.5)
        for d in m.items: d['w'] = d['m'] @ m.items[d['parent']]['w'] if d['parent'] >= 0 else d['m']
    elif kind == 'noretract':
        for i in gi:
            for k, (ts, vs) in anims[i].items(): anims[i][k] = (ts, np.full_like(vs, vs[0]))
    elif kind == 'shallow':
        for i in gi:
            ts, vs = anims[i]['Position.Y']; vs = vs.copy(); vs[-1] -= 0.25; anims[i]['Position.Y'] = (ts, vs)
    elif kind == 'flapup':
        for i in anims:
            if 'flap' in m.items[i]['name'].lower() and 'Rotation.P' in anims[i]: ts, vs = anims[i]['Rotation.P']; vs = vs.copy(); vs[-1] += 0.4; anims[i]['Rotation.P'] = (ts, vs)


def check(path, plant_kind=None, margin=0.10, tol=0.10, quiet=False, far_margin=0.10):
    m = mmodio.Model(path); anims = anim_items(m)
    if plant_kind: plant(m, anims, plant_kind)
    gi = gear_items(m, anims); res = {}; say = (lambda *a: None) if quiet else print
    say('gear_check %s%s' % (path, '  [PLANT %s]' % plant_kind if plant_kind else ''))
    if not gi:
        say(' no gear items (no animated item named *gear*) - nothing to check'); return 'PASS'
    cv, err = fit_convention(m, anims)
    say(' gear items: %s   euler %s signs %s (fit err %.4f)' % (', '.join(m.items[i]['name'] for i in gi), ''.join(cv[0]), cv[1], err))
    # RULE1
    mids = [x for x in phases(m, set(anims)) if x < 0.95] or [0.25]; bad = []; det = []   # >0.95: far impostor items of stock models
    for i in gi:
        n = [len(mesh_tris(m, i, ph)) for ph in mids]; det.append('%s %s' % (m.items[i]['name'], n))
        if min(n) == 0: bad.append(m.items[i]['name'])
    res['RULE1'] = not bad
    say(' RULE1 gear mesh in every LOD (phases %s): %s  (%s)' % (mids, 'PASS' if not bad else 'FAIL ' + ','.join(bad), '; '.join(det)))
    # RULE2
    gp = ground_plane(m); det = []; ok = gp is not None
    if gp is None: det.append('no 3 groundpoint Aux')
    for i in gi:
        T = mesh_tris(m, i)
        if not len(T) or gp is None: ok = False; det.append('%s no mesh' % m.items[i]['name']); continue
        h = ((T.reshape(-1, 3) - gp[0]) @ gp[1]).min(); det.append('%s h=%+.3f' % (m.items[i]['name'], h))
        if abs(h) > tol: ok = False
    res['RULE2'] = ok
    say(' RULE2 lowest gear point on the groundpoint plane (|h|<=%.2f): %s  (%s)' % (tol, 'PASS' if ok else 'FAIL', '; '.join(det)))
    # RULE3
    air = [i for i, it in enumerate(m.items) if i not in anims and not any(k in it['name'].lower() for k in ('door', 'dam', 'dead', 'spin', 'lod4', 'lod 4'))]
    ends = {}
    for i in anims: it = m.items[i]; L = pose(m, i, anims[i], end_time(anims[i]), cv); ends[i] = L @ m.items[it['parent']]['w'] if it['parent'] >= 0 else L
    ok = True; det = []
    for n, ph in enumerate(mids):
        mg = margin if n == 0 else max(margin, far_margin); T = [mesh_tris(m, i, ph) for i in air]
        for i in anims:   # gear doors count as airframe in their closed (end) pose, flaps in theirs (up)
            if any(k in m.items[i]['name'].lower() for k in ('door', 'flap')): T.append(mesh_tris(m, i, ph, W=ends[i]))
        env = envelope(np.concatenate(T))
        for i in gi:
            T = mesh_tris(m, i, ph, W=ends[i])
            if not len(T): ok = False; det.append('%s no mesh' % m.items[i]['name']); continue
            V = T.reshape(-1, 3); d = outside(env, V, mg); s = outside(env, V, 0.0)
            det.append('LOD%d %s out %.0f%% max %.2fm%s, skin %.3f' % (n, m.items[i]['name'], 100 * (d > 0).mean(), d.max(), (' at %s' % np.round(V[d.argmax()], 2).tolist()) if d.max() > 0 else '', s.max()))
            if d.max() > 0: ok = False
    res['RULE3'] = ok
    say(' RULE3 retracted gear inside the airframe envelope + %.2f m (LOD0) / %.2f m: %s  (%s)' % (margin, max(margin, far_margin), 'PASS' if ok else 'FAIL', '; '.join(det)))
    # RULE4
    T = [mesh_tris(m, i) for i in air if 'prop' not in m.items[i]['name'].lower()] + ([mesh_tris(m, i) for i in gi] if plant_kind == 'leftover' else []); T = np.concatenate(T); ok = gp is not None; det = []
    for i in gi:
        if gp is None or not len(mesh_tris(m, i)): ok = False; continue
        a, b = low_static(m, i, T, gp); det.append('%s %.2f > %.2f' % (m.items[i]['name'], a, b)); ok = ok and a > b
    res['RULE4'] = ok
    say(' RULE4 airframe near the wheel above the middle of the leg: %s  (%s)' % ('PASS' if ok else 'FAIL', '; '.join(det)))
    # RULE5
    fl = [i for i in anims if 'flap' in m.items[i]['name'].lower() and len(mesh_tris(m, i, mids[0]))]; ok = True; det = []
    if fl:
        env = envelope(np.concatenate([mesh_tris(m, i, mids[0]) for i in air + fl]))
        for i in fl:
            d = outside(env, mesh_tris(m, i, mids[0], W=ends[i]).reshape(-1, 3), 0.10); det.append('%s out %.2f m' % (m.items[i]['name'], d.max())); ok = ok and d.max() <= 0
    res['RULE5'] = ok
    say(' RULE5 flaps at the end of their animation lie in the wing: %s  (%s)' % ('PASS' if ok else 'FAIL', '; '.join(det) or 'no flap mesh'))
    r = 'PASS' if all(res.values()) else 'FAIL'
    say(' RESULT %s' % r); return r


if __name__ == '__main__':
    a = sys.argv[1:]; kw = {}
    for k in ('--margin', '--tol'):
        if k in a: j = a.index(k); kw[k[2:]] = float(a[j + 1]); del a[j:j + 2]
    pk = None; bad = 0
    if '--plant' in a: j = a.index('--plant'); pk = a[j + 1]; del a[j:j + 2]
    for p in a:
        r = check(p, None, **kw); bad += r != 'PASS'
        for k in (['mesh', 'lower', 'noretract', 'shallow', 'leftover', 'flapup'] if pk == 'all' else [pk] if pk else []):
            rr = check(p, k, quiet=False, **kw)
            print(' PLANT %s: %s' % (k, 'CAUGHT' if rr == 'FAIL' else 'MISSED')); bad += rr != 'FAIL'
    sys.exit(1 if bad else 0)
