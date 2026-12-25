r"""ship_parts_check.py <new mmod> <template mmod> [--glb unit]   fault kind: "ship lacks the template's damage/wreck parts"
Template parts = mesh items named Bow / Mid / Mid2 / Stern (hull sections), Det<n> (upper-works bands), *ep_fizika* (intact damage part),
*roncs_fizika* (wreck), other *fizika_NN* (physics debris pieces). Rules (PASS/FAIL each):
 R1 items     every template part has an item of the same name, same parent name, same Notes, a non-empty LOD0 mesh and the same LOD phase count
 R2 inside    every part's LOD0 vertices lie inside the new hull box (sections + Det + intact part) + 1 m (wreck: + 15 % of the beam for its lean)
 R3 tiling    sections + Det + intact part reproduce the hull: per LOD their area = the GLB body area (+-0.5 %, with --glb or unit from the path;
              LOD2: the build's far item = the same LOD2 body, since the LOD2 sources are being rebuilt by other jobs);
              section z ranges are disjoint and touch (gap / overlap <= 2 cm) (Det = whole triangles by centroid: not tiled in z)
 R4 cut out   the intact part is not also in the hull: < 30 % of its LOD0 vertices coincide (1 mm) with section/Det vertices (only the cut seam may)
 R5 convex    each debris piece has a ConvexObject that encloses its mesh (1 cm)
 R6 wreck     the wreck sits where the intact part is: z overlap >= 50 % of the intact part's z span, base within 0.5 m of its base
RESULT PASS only if every rule passes."""
import sys, os, re, struct, numpy as np
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import mmodio

SECT = ('bow', 'mid', 'mid2', 'stern')


def kind(name):
    n = name.split(':')[-1].lower()
    if n in SECT: return 'section'
    if re.fullmatch(r'det\d+', n): return 'det'
    if 'ep_fizika' in n: return 'ep'
    if 'roncs_fizika' in n: return 'roncs'
    if re.search(r'fizika_\d\d', n): return 'fizika'
    return None


def notes(m, it):
    return [m.resources[r].data for r in it['res'] if m.resources[r].name == 'Note']


def mesh(m, it, lod=0):
    """(world vertices, triangles, number of LOD phases)"""
    P, T, o, nl = [], [], 0, 0
    for r in it['res']:
        c = m.resources[r]
        if c.name.lower() not in ('mesh', 'matrixindexedmesh'): continue
        st, idx, subs, lods, wm = mmodio.mesh_parts(c); nl = len(lods)
        if lods and lod >= len(lods): return np.zeros((0, 3)), np.zeros((0, 3), int), nl
        use = range(lods[lod][2], lods[lod][3] + 1) if lods else range(len(subs))
        for k in use:
            s = subs[k]; _, a, _, _ = mmodio.decode_stream(*st[s['stream']]); t = idx[s['i0']:s['i0'] + 3 * s['tc']].astype(int).reshape(-1, 3)
            if not len(t): continue
            u, inv = np.unique(t, return_inverse=True); P.append(mmodio.xf(a['p'][u, :3], it['w'])[:, :3]); T.append(inv.reshape(-1, 3) + o); o += len(u)
    if not P: return np.zeros((0, 3)), np.zeros((0, 3), int), nl
    return np.vstack(P), np.vstack(T), nl


def area(P, T):
    if len(T) == 0: return 0.0
    V = P[T]; return float(0.5 * np.linalg.norm(np.cross(V[:, 1] - V[:, 0], V[:, 2] - V[:, 0]), axis=1).sum())


def convex_pts(data, version):
    o = 4 if version >= 12 else 0; nv = struct.unpack_from('<I', data, o)[0]; o += 4; out = []
    for _ in range(nv):
        out.append(struct.unpack_from('<3f', data, o)); o += 12
        for _ in range(3): n = struct.unpack_from('<I', data, o)[0]; o += 4 + 4 * n
    return np.array(out, float).reshape(-1, 3)


def check(newp, tplp, unit=None, out=print):
    N, Tm = mmodio.Model(newp), mmodio.Model(tplp); R = {}
    tparts = [(it, kind(it['name'])) for it in Tm.items if kind(it['name']) and mesh(Tm, it)[1].size]
    pname = lambda m, it: m.items[it['parent']]['name'] if it['parent'] >= 0 else ''
    # R1
    bad = []; parts = {}
    for it, k in tparts:
        j = N.byname.get(it['name'])
        if j is None or N.items[j]['name'] != it['name']: bad.append('%s missing' % it['name']); continue
        nt = N.items[j]; P, T, nl = mesh(N, nt); tl = mesh(Tm, it)[2]
        if pname(N, nt) != pname(Tm, it): bad.append('%s parent %s != %s' % (it['name'], pname(N, nt), pname(Tm, it)))
        if notes(N, nt) != notes(Tm, it): bad.append('%s Notes differ' % it['name'])
        if not len(T): bad.append('%s has no LOD0 mesh' % it['name']); continue
        if nl != tl: bad.append('%s LOD phases %d != template %d' % (it['name'], nl, tl))
        parts[it['name']] = (k, nt, P, T)
    R['R1 items'] = ('FAIL: ' + '; '.join(bad)) if bad else 'PASS (%d parts: %s)' % (len(parts), ', '.join(n.split(':')[-1] for n in parts))
    hullk = ('section', 'det', 'ep')
    H = [v for v in parts.values() if v[0] in hullk]
    if not H: R['R2 inside'] = R['R3 tiling'] = R['R4 cut out'] = 'FAIL: no hull parts'
    else:
        A = np.vstack([v[2] for v in H]); lo, hi = A.min(0), A.max(0); beam = hi[0] - lo[0]
        bad = []
        for n, (k, it, P, T) in parts.items():
            tol = 1.0 + (0.15 * beam if k == 'roncs' else 0)
            if (P < lo - tol).any() or (P > hi + tol).any(): bad.append('%s [%s..%s] outside hull box [%s..%s]' % (n, P.min(0).round(2), P.max(0).round(2), lo.round(2), hi.round(2)))
        R['R2 inside'] = ('FAIL: ' + '; '.join(bad)) if bad else 'PASS (hull box %s..%s)' % (lo.round(2), hi.round(2))
        # R3
        bad = []; msg = []
        if unit is None:
            mm = re.search(r'[\\/]mmod[\\/]([^\\/]+)[\\/]models[\\/]', newp); unit = mm.group(1) if mm else None
        if unit:
            import conv
            L = conv.load_unit(unit)
            fi = [it for it in N.items if 'lod4' in it['name'].lower() or 'lod 4' in it['name'].lower()]
            far = mesh(N, fi[0]) if fi and len(mesh(N, fi[0])[1]) else None
            for l in range(3):
                a_ref = area(L[l]['body']['P'], L[l]['body']['T']); a_new = 0.0
                if l == 2 and far is not None: a_ref = area(*far[:2])   # far LOD = the build's own LOD2 body (the far item): LOD2 sources change
                for n, (k, it, P, T) in parts.items():
                    if k in hullk: Pl, Tl, _ = mesh(N, it, l); a_new += area(Pl, Tl)
                d = (a_new - a_ref) / a_ref; msg.append('LOD%d %.1f/%.1f m2 (%+.2f%%)' % (l, a_new, a_ref, 100 * d))
                if abs(d) > 0.005: bad.append('LOD%d parts area %.1f != hull %.1f' % (l, a_new, a_ref))
        else: msg.append('no GLB: area not compared')
        for k in ('section',):
            Z = sorted([(v[2][:, 2].min(), v[2][:, 2].max(), n.split(':')[-1]) for n, v in parts.items() if v[0] == k], reverse=True)
            for (a0, a1, an), (b0, b1, bn) in zip(Z, Z[1:]):   # a above b
                if b1 > a0 + 0.02: bad.append('%s z [%.2f, %.2f] overlaps %s [%.2f, %.2f]' % (bn, b0, b1, an, a0, a1))
                if k == 'section' and a0 - b1 > 0.02: bad.append('gap %.2f m between %s and %s' % (a0 - b1, bn, an))
            if k == 'section': msg.append('sections z ' + ' | '.join('%s %.2f..%.2f' % (n, a, b) for a, b, n in Z))
        R['R3 tiling'] = ('FAIL: ' + '; '.join(bad)) if bad else 'PASS (' + '; '.join(msg) + ')'
        # R4
        from scipy.spatial import cKDTree
        E = [v for v in parts.values() if v[0] == 'ep']; Hs = [v[2] for v in parts.values() if v[0] in ('section', 'det')]
        if E and Hs:
            tr = cKDTree(np.vstack(Hs)); bad = []
            for k, it, P, T in E:
                d, _ = tr.query(P); f = float((d < 1e-3).mean())
                if f >= 0.3: bad.append('%s: %.0f %% of its vertices are also in the hull sections' % (it['name'], 100 * f))
                else: msg4 = '%.1f %% shared (cut seam)' % (100 * f)
            R['R4 cut out'] = ('FAIL: ' + '; '.join(bad)) if bad else 'PASS (' + msg4 + ')'
        else: R['R4 cut out'] = 'FAIL: no intact part or no hull sections'
    # R5
    bad = []; cnt = 0
    for n, (k, it, P, T) in parts.items():
        if k != 'fizika': continue
        cv = [N.resources[r] for r in it['res'] if N.resources[r].name == 'ConvexObject']
        if not cv: bad.append('%s has no ConvexObject' % n); continue
        C = convex_pts(cv[0].data, N.version); Pl = mmodio.xf(P, np.linalg.inv(it['w']))[:, :3]
        if len(C) < 4: bad.append('%s ConvexObject has %d points' % (n, len(C))); continue
        from scipy.spatial import ConvexHull
        eq = ConvexHull(C).equations; out_d = (Pl @ eq[:, :3].T + eq[:, 3]).max()
        if out_d > 0.01: bad.append('%s mesh pokes %.3f m out of its ConvexObject' % (n, out_d))
        cnt += 1
    R['R5 convex'] = ('FAIL: ' + '; '.join(bad)) if bad else 'PASS (%d debris pieces enclosed)' % cnt
    # R6
    E = [v for v in parts.values() if v[0] == 'ep']; W = [v for v in parts.values() if v[0] == 'roncs']; bad = []
    for k, it, P, T in W:
        if not E: bad.append('no intact part'); break
        Q = E[0][2]; ov = min(P[:, 2].max(), Q[:, 2].max()) - max(P[:, 2].min(), Q[:, 2].min()); span = np.ptp(Q[:, 2])
        if ov < 0.5 * span: bad.append('%s z overlap %.2f m < half the intact span %.2f' % (it['name'], ov, span))
        if abs(P[:, 1].min() - Q[:, 1].min()) > 0.5: bad.append('%s base y %.2f vs intact %.2f' % (it['name'], P[:, 1].min(), Q[:, 1].min()))
    if not W and any(k == 'roncs' for _, k in tparts): bad.append('no wreck part')
    R['R6 wreck'] = ('FAIL: ' + '; '.join(bad)) if bad else 'PASS'
    ok = all(v.startswith('PASS') for v in R.values()); R['RESULT'] = 'PASS' if ok else 'FAIL'
    for k, v in R.items(): out('%-11s %s' % (k, v))
    return R


if __name__ == '__main__':
    a = [x for x in sys.argv[1:] if not x.startswith('--')]; unit = None
    if '--glb' in sys.argv: unit = sys.argv[sys.argv.index('--glb') + 1]; a.remove(unit)
    r = check(a[0], a[1], unit); sys.exit(0 if r['RESULT'] == 'PASS' else 1)
