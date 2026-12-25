r"""Ship/boat GLB (one 'body' node, waterline y=0) -> MMOD on a stock ship template.  python -B conv_ship.py cfg\<unit>.json
cfg items: {template item: "hull" | "far" | "drop" | "move"}; "mim": {"item": MeshHolder item, "bone": weight-map index of the hull}
hull: LOD0/1/2 of the body in the template item's LOD phases (Mesh templates). far: LOD2 in the template far item's phase.
drop: no mesh (item, notes kept). move: stock mesh kept, item moved with the box map (props, rudders, debris).
Points: box map (x by beam, z by length, y by the mean of both, waterline fixed); weapon slots, funnel, flag,
idle/path points keep their height above the local deck top (template deck -> new deck).
Damage / wreck / section parts (ship_parts.py; stock Vampire): section = hull piece between the template's section cut planes (box-mapped z),
det = upper works above the deck line in the template Det z band, ep = intact bridge cut out of the hull (cfg parts.bridge {z: [z0, z1], y: [deck y at z0, at z1]}),
roncs = wreck made from the intact bridge (crushed, leaning, destroyed.dds), fizika = debris piece (cfg parts.fizika_box [[lo], [hi]]) + rebuilt ConvexObject."""
import sys, os, json, struct, copy
import numpy as np
import mmodio, conv, ship_parts
from conv import Chunk

SNAP = ('slot', 'kemeny', 'zaszlo', 'idle', 'path', 'liftexitpoint', 'periscope_sight')     # not the deck line: the ship swims by it (tools/checks/ship_float.py); 'top' may be a roof


def main(cfgp):
    cfg = json.load(open(cfgp)); u = cfg['unit']; E = conv.Edit(conv.GAME + 'models/' + cfg['template']); ver = E.m.version
    L = conv.load_unit(u); tex = cfg.get('tex', 'pw_%s_c.dds' % u)
    muzzle = None
    if cfg.get('fire_at_node'):   # gun muzzle (front-most point of the gun node) for the 'fire' point
        g = L[0][cfg['fire_at_node']]['P']; muzzle = g[g[:, 2].argmax()]
    for Ld in L:   # vehicles: turret/gun drawn as one static mesh with the hull (as the stock tank)
        for n in cfg.get('merge_into_body', []):
            if n in Ld: Ld['body'] = conv.cat([Ld['body'], Ld.pop(n)]) | {'origin': Ld['body']['origin']}
    W_old = [d['w'].copy() for d in E.m.items]
    # template points (LOD0 of every drawn mesh) for box + deck tops
    TP = []
    debris = lambda n: 'fizika' in n.lower() and 'ep_fizika' not in n.lower() and 'roncs' not in n.lower()
    for i, d in enumerate(E.m.items):
        if debris(d['name']) or any(k in d['name'].lower() for k in ('lod4', 'lod 4')): continue
        for r in E.res_of(i, conv.MESHES):
            st, idx, subs, lods, wm = mmodio.mesh_parts(E.res[r])
            for k, s in enumerate(subs):
                if lods and not (lods[0][2] <= k <= lods[0][3]): continue
                if 'alpha' in s['shader'] or 'rope' in s['shader']: continue
                _, a, _, _ = mmodio.decode_stream(*st[s['stream']]); T = idx[s['i0']:s['i0'] + 3 * s['tc']].astype(int)
                if not len(T): continue
                if E.res[r].name.lower() == 'matrixindexedmesh':
                    u_ = np.unique(T); u_ = u_[a['i'][u_, 0] == cfg.get('mim', {}).get('bone', 0)]
                    if not len(u_): continue
                    P = a['p'][u_, :3]
                else: P = mmodio.xf(a['p'][np.unique(T), :3], d['w'])[:, :3]
                TP.append(P)
    TP = np.vstack(TP); NP = L[0]['body']['P']
    tlo, thi = TP.min(0), TP.max(0); nlo, nhi = NP.min(0), NP.max(0)
    sx = (nhi[0] - nlo[0]) / (thi[0] - tlo[0]); sz = (nhi[2] - nlo[2]) / (thi[2] - tlo[2]); sy = (nhi[1] / thi[1]) if cfg.get('y_box') else (sx + sz) / 2
    tc = (tlo + thi) / 2; nc = (nlo + nhi) / 2
    f = lambda P: np.c_[nc[0] + (P[:, 0] - tc[0]) * sx, P[:, 1] * sy, nc[2] + (P[:, 2] - tc[2]) * sz]
    S = np.array([sx, sy, sz]); fn = lambda N: (lambda r: r / np.maximum(np.linalg.norm(r, axis=1, keepdims=True), 1e-9))(N / S)
    from scipy.spatial import cKDTree
    kt, kn = cKDTree(TP[:, [0, 2]]), cKDTree(NP[:, [0, 2]])

    def top(tree, P, xz, r):
        out = np.full(len(xz), np.nan)
        for j, q in enumerate(tree.query_ball_point(xz, r)):
            if q: out[j] = P[q, 1].max()
        return out

    def snap(P):
        Q = f(P); r = max(0.6, 0.012 * (nhi[2] - nlo[2]))
        tt = top(kt, TP, P[:, [0, 2]], r * max(1, 1 / sz)); tn = top(kn, NP, Q[:, [0, 2]], r)
        ok = ~np.isnan(tt) & ~np.isnan(tn)
        Q[ok, 1] = tn[ok] + np.clip(P[ok, 1] - tt[ok], -0.5, 4.0)
        return Q

    info = {}; items = cfg['items']
    hull_sub = None
    for i, d in enumerate(E.m.items):
        for r in E.res_of(i, ('mesh',)):
            st, idx, subs, lods, wm = mmodio.mesh_parts(E.res[r])
            for s in subs:
                if hull_sub is None and s['shader'].startswith('ship') and len(s['tex']) >= 3: hull_sub = s
    # item matrices: moved items follow the map (world translation), others unchanged
    neww = {}
    for i, d in enumerate(E.m.items):
        M = d['m'].copy(); wpos = W_old[i][3, :3]; p = d['parent']
        spec = items.get(d['name'], 'move' if not np.allclose(wpos, 0) else 'keep')
        if not np.allclose(wpos, 0):
            nw = f(wpos[None])[0]; pw = E.m.items[p]['w'][3, :3] if p >= 0 else np.zeros(3)
            M[3, :3] = (nw - pw) @ np.linalg.inv(E.m.items[p]['w'][:3, :3]) if p >= 0 else nw
            E.set_matrix(i, M)
    PARTS = ('section', 'det', 'ep', 'roncs', 'fizika')
    done_res = set()   # ConvexObjects rebuilt for the new debris pieces (not box-mapped below)
    parts = pinfo = None
    if any(v in PARTS for v in items.values()):
        parts, pinfo = make_parts(E, cfg, L, tc, nc, sz)
    for i, d in enumerate(E.m.items):
        name = d['name']; spec = items.get(name, 'keep'); meshes = E.res_of(i, conv.MESHES)
        if spec in PARTS:
            tm = E.res[meshes[0]]; st, idx, subs, lods, wm = mmodio.mesh_parts(tm); fmt = mmodio._str(st[0][0].data, 4)[0]
            if spec == 'roncs': tsub = subs[0]; tx = [t for _, t in tsub['tex']]   # stock wreck material (destroyed.dds), triplanar UVs
            else: tsub = hull_sub or subs[0]; tx = [tex] + [t for _, t in tsub['tex']][1:]
            Wi = np.linalg.inv(d['w']); ms = parts[name]
            if spec == 'fizika':   # one LOD, no LODPhases (as the stock piece); ConvexObject = 26-DOP around the piece
                q = ms[0]; streams = [(fmt, mmodio.xf(q['P'], Wi)[:, :3], q['N'] @ d['w'][:3, :3].T, q['UV'], None)]
                E.res[meshes[0]] = conv.mk_mesh(tm, streams, [(tsub['chunk'], tsub['shader'], tx, 0, q['T'])], None)
                for r in E.res_of(i, ('convexobject',)):
                    E.res[r].data = ship_parts.convex_chunk_data(ship_parts.kdop_vertices(mmodio.xf(q['P'], Wi)[:, :3]), ver); done_res.add(r)
                info[name] = dict(spec=spec, verts=len(q['P']), tris=[len(q['T'])], box=[q['P'].min(0).round(3).tolist(), q['P'].max(0).round(3).tolist()])
            else:
                phases = [(a, b) for a, b, _, _ in lods][:3] if lods else [(0.0, 0.4), (0.4, 0.8), (0.8, 0.92)]
                streams, subl, ph = [], [], []
                for k, q in enumerate(ms):
                    assert len(q['T']), '%s: empty at LOD%d' % (name, k)
                    streams.append((fmt, mmodio.xf(q['P'], Wi)[:, :3], q['N'] @ d['w'][:3, :3].T, q['UV'], None))
                    subl.append((tsub['chunk'], tsub['shader'], tx, k, q['T'])); ph.append((phases[k][0], phases[k][1], k, k))
                E.res[meshes[0]] = conv.mk_mesh(tm, streams, subl, ph)
                info[name] = dict(spec=spec, verts=[len(q['P']) for q in ms], tris=[len(q['T']) for q in ms], phases=ph,
                                  z=[float(ms[0]['P'][:, 2].min()), float(ms[0]['P'][:, 2].max())])
            E.set_res(i, [r for r in d['res'] if r not in meshes[1:]]); continue
        if spec == 'drop':
            E.set_res(i, [r for r in d['res'] if r not in meshes]); info[name] = 'drop'; continue
        if spec in ('hull', 'far'):
            tm = E.res[meshes[0]]; st, idx, subs, lods, wm = mmodio.mesh_parts(tm); fmt = mmodio._str(st[0][0].data, 4)[0]
            tsub = hull_sub or subs[0]; ttex = [t for _, t in tsub['tex']]; tx = [tex] + ttex[1:]
            Wi = np.linalg.inv(d['w']); use = [2] if spec == 'far' else [0, 1, 2]
            phases = [(a, b) for a, b, _, _ in lods][:len(use)] if lods else [(0.0, 0.4), (0.4, 0.8), (0.8, 0.92)][:len(use)]
            streams, subl, o, ph = [], [], 0, []
            for k, l in enumerate(use):   # one vertex stream per LOD (<= 3 streams, each < 65,536 vertices)
                q = L[l]['body']; streams.append((fmt, mmodio.xf(q['P'], Wi)[:, :3], q['N'] @ d['w'][:3, :3].T, q['UV'], None))
                subl.append((tsub['chunk'], tsub['shader'], tx, k, q['T'])); o += len(q['P']); ph.append((phases[k][0], phases[k][1], k, k))
            E.res[meshes[0]] = conv.mk_mesh(tm, streams, subl, ph)
            E.set_res(i, [r for r in d['res'] if r not in meshes[1:]]); info[name] = dict(spec=spec, verts=o, tris=[len(L[l]['body']['T']) for l in use], phases=ph)
    if 'mim' in cfg:   # MatrixIndexedMesh hull: all new vertices on one bone, other stock parts of the holder dropped
        i = E.item(cfg['mim']['item']); r = E.res_of(i, ('matrixindexedmesh',))[0]; tm = E.res[r]
        st, idx, subs, lods, wm = mmodio.mesh_parts(tm)
        k0 = max(range(len(subs)), key=lambda k: subs[k]['tc'] if subs[k]['shader'].startswith('shipvc') else -1); tsub = subs[k0]
        fmt = mmodio._str(st[tsub['stream']][0].data, 4)[0]
        tx = [tex, 'Japo_nocolor.tga', 'Blank.dds'] + [t for _, t in tsub['tex']][3:]
        phases = [(a, b) for a, b, _, _ in lods] or [(0.0, 0.4), (0.4, 0.8), (0.8, 0.95)]
        use = [0, 1, 2] + [2] * (len(phases) - 3)
        streams, subl, ph, done = [], [], [], {}
        for k, l in enumerate(use):   # one vertex stream per LOD
            q = L[l]['body']
            if l not in done: done[l] = len(streams); streams.append((fmt, q['P'], q['N'], q['UV'], np.full(len(q['P']), cfg['mim'].get('bone', 0))))
            subl.append((tsub['chunk'], tsub['shader'], tx, done[l], q['T'])); ph.append((phases[k][0], phases[k][1], k, k))
        E.res[r] = conv.mk_mesh(tm, streams, subl, ph, wm=wm)
        info[E.m.items[i]['name']] = dict(spec='mim', verts=[len(x[1]) for x in streams], bone=wm[cfg['mim'].get('bone', 0)], phases=ph)
    # points / zones / hulls
    log = {}
    for i, d in enumerate(E.m.items):
        Wo, Wn = W_old[i], d['w']; Wn_inv = np.linalg.inv(Wn)
        for r in d['res']:
            c = E.res[r]; nm = c.name.lower()
            if nm == 'aux':
                k = conv.aux_kind(c); mp = snap if k in SNAP else f
                if k == 'fire' and muzzle is not None: mp = lambda P: np.repeat(muzzle[None], len(P), 0)
                conv.map_aux(c, lambda P, mp=mp: mmodio.xf(mp(mmodio.xf(P, Wo)[:, :3]), Wn_inv)[:, :3]); log[k] = log.get(k, 0) + 1
            elif nm == 'geommesh': conv.map_geom(c, lambda P: mmodio.xf(f(mmodio.xf(P, Wo)[:, :3]), Wn_inv)[:, :3], ver)
            elif nm == 'convexobject' and r not in done_res:
                conv.map_convex(c, lambda P: mmodio.xf(f(mmodio.xf(P, Wo)[:, :3]), Wn_inv)[:, :3], lambda N: fn(N @ Wo[:3, :3]) @ Wn[:3, :3].T, ver)
    E.gc()
    out = conv.OUT + 'mmod/%s/%s' % (u, cfg['out']); E.save(out)
    conv.to_dds(conv.ROOT + 'game/%s/textures/%s_albedo.png' % (u, u), conv.OUT + 'mmod/%s/models/textures/%s' % (u, tex), cfg.get('tex_size', 2048))
    rep = dict(unit=u, template=cfg['template'], out=out, box_template=[tlo.tolist(), thi.tolist()], box_new=[nlo.tolist(), nhi.tolist()], scale=[sx, sy, sz], aux=log, items=info)
    if pinfo: rep['parts'] = pinfo
    json.dump(rep, open(conv.OUT + 'mmod/%s/build.json' % u, 'w'), indent=1); print(u, 'OK', out, os.path.getsize(out), 'scale', np.round([sx, sy, sz], 3))


def item_tris(E, i, lod=0):
    """world triangles of item i, LOD lod subsets (all subsets if no LODPhases)"""
    d = E.m.items[i]; out = []
    for r in E.res_of(i, conv.MESHES):
        st, idx, subs, lods, wm = mmodio.mesh_parts(E.res[r])
        use = range(lods[min(lod, len(lods) - 1)][2], lods[min(lod, len(lods) - 1)][3] + 1) if lods else range(len(subs))
        for k in use:
            s = subs[k]; _, a, _, _ = mmodio.decode_stream(*st[s['stream']]); T = idx[s['i0']:s['i0'] + 3 * s['tc']].astype(int).reshape(-1, 3)
            if len(T): out.append(mmodio.xf(a['p'][:, :3], d['w'])[:, :3][T])
    return np.vstack(out) if out else np.zeros((0, 3, 3))


def make_parts(E, cfg, L, tc, nc, sz):
    """section / det / ep / roncs / fizika meshes {item name: [mesh per LOD]} + info. Template cut planes (z) are found on the template LOD0
    (least misplaced area between neighbouring items) and box-mapped to the new ship (z by length)."""
    items = cfg['items']; pc = cfg.get('parts', {}); zmap = lambda z: float(nc[2] + (z - tc[2]) * sz)
    def bands(spec):
        nm = [n for n, v in items.items() if v == spec]; tri = {n: item_tris(E, E.item(n)) for n in nm}
        cz = {n: tri[n].mean(1)[:, 2] for n in nm}; ar = {n: 0.5 * np.linalg.norm(np.cross(tri[n][:, 1] - tri[n][:, 0], tri[n][:, 2] - tri[n][:, 0]), axis=1) for n in nm}
        nm.sort(key=lambda n: -np.median(cz[n]))   # bow first
        cuts = [ship_parts.best_cut(cz[a], ar[a], cz[b], ar[b]) for a, b in zip(nm, nm[1:])]
        edges = [1e9] + [zmap(c) for c in cuts] + [-1e9]
        return [(n, edges[k + 1], edges[k]) for k, n in enumerate(nm)], cuts
    sec, sec_t = bands('section'); det, det_t = bands('det')
    ep_n = [n for n, v in items.items() if v == 'ep']; rx_n = [n for n, v in items.items() if v == 'roncs']; fz_n = [n for n, v in items.items() if v == 'fizika']
    br = pc.get('bridge')
    if br is None:   # default: the template's intact bridge z span (5..95 % of its LOD1 triangles), box-mapped; deck line under it
        cz = item_tris(E, E.item(ep_n[0]), 1).mean(1)[:, 2]; z0, z1 = zmap(np.percentile(cz, 5)), zmap(np.percentile(cz, 95))
        a, b = ship_parts.deck_line(L[0]['body'], z0, z1); br = dict(z=[z0, z1], y=[a + b * z0 + 0.05, a + b * z1 + 0.05])
    fzb = pc.get('fizika_box')
    body = [Ld['body'] for Ld in L]
    out, info = ship_parts.build(body, sec, det, br, fzb, pc.get('det_h', 0.3))
    ep = out.pop('ep'); res = {}
    for n, zl, zh in sec + det: res[n] = out[n]
    for n in ep_n: res[n] = ep
    if fz_n:
        if fzb is None: raise SystemExit('cfg parts.fizika_box missing (debris piece box, ship coordinates)')
        pz = ship_parts.debris(ep[0], fzb); assert len(pz['T']), 'fizika_box holds no geometry'
        for n in fz_n: res[n] = [pz]
    if rx_n:
        a, b = info['bridge_plane']; H = float((ep[0]['P'][:, 1] - (a + b * ep[0]['P'][:, 2])).max())
        rx = [ship_parts.wreck(q, (a, b), H, fzb if fz_n else None) for q in ep]
        for n in rx_n: res[n] = rx
    info.update(bridge=br, fizika_box=fzb, sections=[(n, max(zl, -1e3), min(zh, 1e3)) for n, zl, zh in sec], det_bands=[(n, max(zl, -1e3), min(zh, 1e3)) for n, zl, zh in det],
                template_section_cuts=sec_t, template_det_cuts=det_t,
                area=dict(body=[ship_parts.area(q) for q in body], parts=[sum(ship_parts.area(res[n][l]) for n, _, _ in sec + det) + ship_parts.area(ep[l]) for l in range(3)]))
    return res, info


if __name__ == '__main__':
    main(sys.argv[1])
