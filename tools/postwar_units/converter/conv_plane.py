r"""Plane GLB -> MMOD on a stock plane template.  python -B conv_plane.py cfg\<unit>.json
Item specs (cfg "items": {template item: [spec, ...]}):
  body:fus / body:tail / body:wing_l / body:wing_r   regions of the GLB 'body' node (fus_w, tail_z split)
  glass        GLB 'glass' node with the template's cockpitwin subset
  crew         template pilot subsets (soldiers shader), moved by the cockpit offset
  keep_shift   template mesh kept, item moved by the cockpit offset (cockpit interior)
  ctrl:<node>[:L|:R]   control surface: hinge frame rebuilt (local Y = hinge, sign of the template), pivot = node origin
  anim:<node>  animated part (gear, flap, hook): template rotation + animation kept, pivot = node origin, Position keys moved
  prop:<node>  propeller still/dead mesh, pivot = node origin;  spin:<node>  template blur disc scaled to the new radius
  drop         no mesh (item, notes and animation kept)
  cfg "still": [item...]   the template's animation is held at its first key: the pack's Flap_* nodes are strips of wing skin modelled flush, not flaps, and
               the template's flap animation (modelled down, 23 deg up at the end) turned them out of the wing in flight (24.12)
  gearproc:main|nose|tail   after anim:<node>: when the GLB has no <node> (or cfg gear_proc.merge put it back into the body), a procedural gear
               (gear_proc.py, cfg "gear_proc"); it keeps the template item + its AnimationChannels, whose keys are rewritten for its own down and
               stowed poses; cfg gear_proc.cut removes gear modelled into the body; groundpoints = its wheel bottoms
"""
import sys, os, json, struct, copy
import numpy as np
import mmodio, conv, gear_proc
from conv import Chunk

PH = [(0.0, 0.5), (0.5, 0.8), (0.8, 1.0)]
FMT = 'pssn4nubn4ussn2.mvfm'


def unit_frame(Y, X0, Z0):
    Y = Y / np.linalg.norm(Y); Z = Z0 - Y * (Z0 @ Y); Z /= np.linalg.norm(Z); X = np.cross(Y, Z)
    if X @ X0 < 0: X = -X
    return X, Y, Z


def main(cfgp):
    cfg = json.load(open(cfgp)); u = cfg['unit']; E = conv.Edit(conv.GAME + 'models/' + cfg['template']); ver = E.m.version
    L = conv.load_unit(u, drop=cfg.get('drop_nodes', []))
    for n, mspan in cfg.get('merge_wide', {}).items(): conv.merge_wide(L, n, 'body', mspan)
    if cfg.get('pitch_deg'):   # source in 3-point ground attitude -> level
        a = np.radians(cfg['pitch_deg']); R = np.array([[1, 0, 0], [0, np.cos(a), np.sin(a)], [0, -np.sin(a), np.cos(a)]])  # pitch_deg > 0: nose down
        for Ld in L:
            for d in Ld.values(): d['P'] = d['P'] @ R; d['N'] = d['N'] @ R; d['origin'] = d['origin'] @ R
    nodes0 = L[0]
    # ---- appended items (e.g. a Hook copied from another template)
    for ap in cfg.get('append', []):
        S = conv.Edit(conv.GAME + 'models/' + ap['from']); si = S.item(ap['item']); it = copy.deepcopy(S.m.items[si]['chunk'])
        newres = []
        for r in S.m.items[si]['res']:
            c = S.res[r]
            if c.name.lower() in conv.MESHES: continue
            newres.append(E.add_res(copy.deepcopy(c)))
        for k in it.kids:
            if k.name.lower() == 'parent': k.data = struct.pack('<i', 0)
        E.hier.append(it); d = dict(chunk=it, parent=0, res=[], name=ap['item'], m=S.m.items[si]['m'].copy()); d['w'] = d['m']
        E.m.items.append(d); E.m.byname[ap['item']] = len(E.m.items) - 1; E.set_res(len(E.m.items) - 1, newres)
        cfg['items'][ap['item']] = ap['spec']
    W_old = [d['w'].copy() for d in E.m.items]
    tlo, thi = conv.template_box(E)

    # ---- template reference points
    def item_world_pts(i, first_lod=True):
        out = []
        for r in E.res_of(i, conv.MESHES):
            st, idx, subs, lods, wm = mmodio.mesh_parts(E.res[r])
            for k, s in enumerate(subs):
                if lods and first_lod and not (lods[0][2] <= k <= lods[0][3]): continue
                _, a, _, _ = mmodio.decode_stream(*st[s['stream']]); T = idx[s['i0']:s['i0'] + 3 * s['tc']].astype(int)
                if len(T): out.append(mmodio.xf(a['p'][np.unique(T), :3], E.m.items[i]['w'])[:, :3])
        return np.vstack(out) if out else np.zeros((0, 3))
    spec_of = {E.item(k): v for k, v in cfg['items'].items()}
    gear_items = {i: s.split(':')[1] for i, v in spec_of.items() for s in v if s.startswith('anim:gear')}
    tm_main = [E.m.items[i]['m'][3, :3] for i, n in gear_items.items() if n in ('gear_l', 'gear_r')]
    nm_main = [nodes0[n]['origin'] for n in ('gear_l', 'gear_r') if n in nodes0]
    if tm_main and nm_main:
        dz = np.mean(tm_main, 0)[2] - np.mean(nm_main, 0)[2]
    else:   # no main gear: match wing centroids
        tw = np.vstack([item_world_pts(i) for i, v in spec_of.items() if any(s.startswith('body:wing') for s in v)])
        B = nodes0['body']; c = B['P'][B['T']].mean(1); m = np.abs(c[:, 0]) > cfg['fus_w']
        dz = tw[:, 2].mean() - c[m, 2].mean()
    dz += cfg.get('dz', 0.0); off = np.array([0, cfg.get('dy', 0.0), dz])
    for Ld in L:
        for d in Ld.values(): d['P'] = d['P'] + off; d['origin'] = d['origin'] + off
    allP = np.vstack([d['P'] for d in nodes0.values()]); nlo, nhi = allP.min(0), allP.max(0)
    f, fn, scale = conv.boxmap(tlo, thi, nlo, nhi)
    # procedural gear (gear_proc.py): cut gear modelled into the body AFTER dz / box map are fixed; ground = template groundpoints box-mapped
    gcfg = cfg.get('gear_proc'); gcut = None; gproc = {}
    if gcfg:
        gear_proc.merge_nodes(L, gcfg.get('merge', []))
        gcut = gear_proc.cut_baked(L, gcfg.get('cut', []), off)
    # cockpit offset
    cw = []
    for i, d in enumerate(E.m.items):
        for r in E.res_of(i, conv.MESHES):
            st, idx, subs, lods, wm = mmodio.mesh_parts(E.res[r])
            for s in subs:
                if s['shader'].startswith('cockpitwin'):
                    _, a, _, _ = mmodio.decode_stream(*st[s['stream']]); T = idx[s['i0']:s['i0'] + 3 * s['tc']].astype(int)
                    cw.append(mmodio.xf(a['p'][np.unique(T), :3], d['w'])[:, :3])
    if 'glass' in nodes0 and cw:
        g = nodes0['glass']['P']; g = g[np.abs(g[:, 0]) < 0.6]; cw = np.vstack(cw)
        delta = np.array([0, np.median(g[:, 1]) - np.median(cw[:, 1]), np.median(g[:, 2]) - np.median(cw[:, 2])])
    else:
        delta = f(np.array([[0, 0, 0.0]]))[0] * [0, 1, 1]
    delta += np.array(cfg.get('cockpit_adjust', [0, 0, 0]))

    # ---- subset templates
    def find_sub(pred, item=None):
        order = ([item] if item is not None else []) + list(range(len(E.m.items)))
        for i in order:
            for r in E.res_of(i, conv.MESHES):
                st, idx, subs, lods, wm = mmodio.mesh_parts(E.res[r])
                for s in subs:
                    if pred(s): return s
        raise KeyError('no template subset')
    tex = cfg.get('tex', 'pw_%s_c.dds' % u)
    body_sub = lambda i: find_sub(lambda s: s['shader'].startswith('airplane') and len(s['tex']) == 3, i)
    glass_sub = find_sub(lambda s: s['shader'].startswith('cockpitwin'))

    def regions(d):
        c = d['P'][d['T']].mean(1); wing = (np.abs(c[:, 0]) > cfg['fus_w']) & (c[:, 2] >= cfg['tail_z'] + dz); tail = c[:, 2] < cfg['tail_z'] + dz
        return dict(fus=~wing & ~tail, tail=tail, wing_l=wing & (c[:, 0] < 0), wing_r=wing & (c[:, 0] > 0))

    def part(l, s):
        k = s.split(':'); Ld = L[l]
        if k[0] == 'body': return conv.sub_tris(Ld['body'], regions(Ld['body'])[k[1]])
        n = k[1]
        if n not in Ld: return None
        d = Ld[n]
        if len(k) > 2:
            c = d['P'][d['T']].mean(1); return conv.sub_tris(d, c[:, 0] < 0 if k[2] == 'L' else c[:, 0] > 0)
        return d

    info = {}
    for i, specs in spec_of.items():
        d = E.m.items[i]; name = d['name']; M = d['m'].copy(); meshes = E.res_of(i, conv.MESHES)
        tmesh = E.res[meshes[0]] if meshes else Chunk('Mesh', head=b'\0\0\0\0', kids=[])
        anims = [E.res[r] for r in E.res_of(i, ('animationchannels',))]
        if specs == ['drop']:
            E.set_res(i, [r for r in d['res'] if r not in meshes]); info[name] = 'drop'; continue
        if specs == ['keep_shift']:
            M[3, :3] += delta; E.set_matrix(i, M); info[name] = 'kept, moved %s' % np.round(delta, 2).tolist(); continue
        gps_ = [s for s in specs if s.startswith('gearproc:')]
        if gps_:
            an = [s.split(':')[1] for s in specs if s.startswith('anim:')]
            if gcfg is None or (an and all(n in L[0] for n in an)): specs = [s for s in specs if not s.startswith('gearproc:')]   # GLB has the gear
            else:
                kind = gps_[0].split(':')[1]; side = 0 if kind != 'main' else (-1 if M[3, 0] < 0 else 1)
                tm = E.res[meshes[0]]; st, idx, subs, lods, wm = mmodio.mesh_parts(tm)
                gsub = max((s for s in subs if s['shader'].startswith('airplane')), key=lambda s: s['tc'])   # template gear subset (shader + gear texture)
                gtex = [t for _, t in gsub['tex']]
                if gtex[0].lower() not in gear_proc.ATLAS: gtex[0] = next(iter(gear_proc.ATLAS))   # templates whose gear texture has no atlas entry (AD-2)
                if d['parent'] > 0: raise ValueError('gear_proc: %s has parent %d' % (name, d['parent']))
                M, gm, low, ch0, ch1, lay = gear_proc.gear_item(kind, side, gcfg, off, gear_proc.ATLAS[gtex[0].lower()])
                if not anims: raise ValueError('gear_proc: %s has no AnimationChannels' % name)
                for a in anims: gear_proc.write_channels(a, ch0, ch1)
                E.set_matrix(i, M)
                if abs(E.m.items[i]['w'] - M).max() > 1e-6: raise ValueError('gear_proc: %s: the parent item is not at the origin' % name)
                S0 = []; subl = []; ph = []; o = 0
                for l, g in enumerate(gm):
                    S0.append((g['P'], g['N'], g['UV']))
                    subl.append((gsub['chunk'], gsub['shader'], gtex, 0, g['T'] + o)); o += len(g['P']); ph.append((PH[l][0], PH[l][1], l, l))
                mesh = conv.mk_mesh(tm, [(FMT, np.vstack([s[0] for s in S0]), np.vstack([s[1] for s in S0]), np.vstack([s[2] for s in S0]), None)], subl, ph)
                E.res[meshes[0]] = mesh; E.set_res(i, [r for r in d['res'] if r not in meshes[1:]]); gproc[name] = low
                info[name] = dict(specs=specs, verts=o, tris=[len(g['T']) for g in gm], pivot=np.round(M[3, :3], 3).tolist(), gearproc=kind,
                                  wheel_bottom=np.round(low, 3).tolist(), wheel=[2 * lay['R'], lay['W']], tex=gtex[0],
                                  stowed_pivot=np.round(lay['pivot_up'], 3).tolist(), keys_down_deg=np.round(np.degrees([ch0['Rotation.' + k] for k in 'HPB']), 2).tolist())
                continue
        newpivot = None
        for s in specs:
            k = s.split(':')
            if k[0] in ('ctrl', 'anim', 'prop', 'spin'):
                p0 = part(0, s)
                if p0 is None: newpivot = None; break
                piv = L[0][k[1]]['origin'].copy()
                if len(k) > 2: piv[0] = np.median(p0['P'][:, 0]) if k[0] != 'ctrl' else np.median(p0['P'][:, 0])
                newpivot = piv
                if k[0] == 'ctrl':
                    P = p0['P'] - p0['P'].mean(0); w, v = np.linalg.eigh(P.T @ P); ax = v[:, -1]
                    if ax @ M[1, :3] < 0: ax = -ax
                    X, Y, Z = unit_frame(ax, M[0, :3], M[2, :3]); M[0, :3], M[1, :3], M[2, :3] = X, Y, Z
                if k[0] == 'spin':
                    rnew = np.linalg.norm((L[0][k[1]]['P'] - piv)[:, :2], axis=1).max()
        if any(s.split(':')[0] in ('ctrl', 'anim', 'prop', 'spin') for s in specs) and newpivot is None:
            E.set_res(i, [r for r in d['res'] if r not in meshes]); info[name] = 'drop (node missing)'; continue
        if newpivot is not None:
            dt = newpivot - M[3, :3]; M[3, :3] = newpivot
            for a in anims: conv.anim_shift(a, dt)
        E.set_matrix(i, M); Wi = np.linalg.inv(E.m.items[i]['w'])
        loc = lambda P: mmodio.xf(P, Wi)[:, :3]
        lnrm = lambda N: N @ E.m.items[i]['w'][:3, :3].T   # row-vector: n_local = n_world @ R^T for orthonormal R
        if any(s.startswith('spin') for s in specs):   # template disc, scaled
            st, idx, subs, lods, wm = mmodio.mesh_parts(tmesh); new = copy.deepcopy(tmesh); streams = []
            rt = 0
            for vs, cv in st:
                _, a, _, _ = mmodio.decode_stream(vs, cv); rt = max(rt, np.linalg.norm(a['p'][:, :2], axis=1).max())
            k = rnew / rt
            for (vs, cv) in st:
                _, a, _, _ = mmodio.decode_stream(vs, cv); P = a['p'][:, :3] * [k, k, 1]
                streams.append((FMT, P, a['n'][:, :3], a['u0'][:, :2], None))
            subl = [(s['chunk'], s['shader'], [t for _, t in s['tex']], s['stream'], idx[s['i0']:s['i0'] + 3 * s['tc']].astype(int)) for s in subs]
            E.res[meshes[0]] = conv.mk_mesh(tmesh, streams, subl, [(f_, t_, a_, b_) for f_, t_, a_, b_ in lods] or None)
            info[name] = 'disc x%.2f' % k; continue
        # ---- glb parts per LOD + glass + crew
        bsub = body_sub(i); btex = [tex] + [t for _, t in bsub['tex'][1:]]
        S0 = []; subl = []; o = 0; ph = []; crew = None
        if 'crew' in specs:
            st, idx, subs, lods, wm = mmodio.mesh_parts(tmesh); cs = [s for s in subs if s['shader'].startswith('soldiers')]
            if lods: cs = [s for s in cs if lods[0][2] <= subs.index(s) <= lods[0][3]]
            if cs:
                _, a, _, _ = mmodio.decode_stream(*st[cs[0]['stream']]); Wt = W_old[i]
                pw = mmodio.xf(a['p'][:, :3], Wt)[:, :3] + delta; crew = (loc(pw), lnrm(a['n'][:, :3] @ Wt[:3, :3]), a['u0'][:, :2], cs, idx)
        tris = []; csid = 1 if any(s not in ('crew', 'keep_shift') for s in specs) else 0
        for l in range(3):
            first = len(subl)
            for s in specs:
                if s in ('crew', 'keep_shift'): continue
                if s == 'glass':
                    p = L[l].get('glass'); sub, sh, tx = glass_sub, glass_sub['shader'], [t for _, t in glass_sub['tex']]
                else:
                    p = part(l, s); sub, sh, tx = bsub, bsub['shader'], btex
                if p is None or len(p['T']) == 0: continue
                S0.append(dict(P=loc(p['P']), N=lnrm(p['N']), UV=p['UV'])); subl.append((sub['chunk'], sh, tx, 0, p['T'] + o)); o += len(p['P']); tris.append(len(p['T']))
            if crew is not None and l < 2:
                for s in crew[3]:
                    subl.append((s['chunk'], s['shader'], [t for _, t in s['tex']], csid, crew[4][s['i0']:s['i0'] + 3 * s['tc']].astype(int)))
            if len(subl) > first: ph.append((PH[l][0], PH[l][1], first, len(subl) - 1))
        if not S0 and crew is None:
            E.set_res(i, [r for r in d['res'] if r not in meshes]); info[name] = 'drop (empty)'; continue
        streams = []
        if S0:
            P = np.vstack([x['P'] for x in S0]); N = np.vstack([x['N'] for x in S0]); UV = np.vstack([x['UV'] for x in S0]); streams.append((FMT, P, N, UV, None))
        if crew is not None: streams.append((FMT, crew[0], crew[1], crew[2], None)); P = streams[0][1]
        mesh = conv.mk_mesh(tmesh, streams, subl, ph)
        if meshes: E.res[meshes[0]] = mesh; keep = [r for r in d['res'] if r not in meshes[1:]]
        else: keep = d['res'] + [E.add_res(mesh)]
        E.set_res(i, keep); info[name] = dict(specs=specs, verts=len(P), tris=tris, pivot=np.round(M[3, :3], 3).tolist())
    # ---- points, hit zones, hulls
    tgear = {}
    S = conv.Edit(conv.GAME + 'models/' + cfg['template'])
    for i, n in gear_items.items():
        if i >= len(S.m.items): continue
        pts = []
        for r in S.res_of(i, conv.MESHES):
            st, idx, subs, lods, wm = mmodio.mesh_parts(S.res[r]); _, a, _, _ = mmodio.decode_stream(*st[0]); pts.append(mmodio.xf(a['p'][:, :3], S.m.items[i]['w'])[:, :3])
        if pts and n in nodes0:
            tp = np.vstack(pts); np_ = nodes0[n]['P']; tgear[n] = (tp[tp[:, 1].argmin()], np_[np_[:, 1].argmin()])
    for n, low in gproc.items():   # procedural gear: template wheel bottom -> new wheel bottom
        si = S.item(n); pts = []
        for r in S.res_of(si, conv.MESHES):
            st, idx, subs, lods, wm = mmodio.mesh_parts(S.res[r]); _, a, _, _ = mmodio.decode_stream(*st[0]); pts.append(mmodio.xf(a['p'][:, :3], S.m.items[si]['w'])[:, :3])
        if pts: tp = np.vstack(pts); tgear[n] = (tp[tp[:, 1].argmin()], low)
    body = nodes0['body']['P']; tipL = body[body[:, 0].argmin()]; tipR = body[body[:, 0].argmax()]
    pts_log = {}

    def map_point(kind, P):
        out = f(P)
        for j, p in enumerate(P):
            if kind == 'groundpoint' and tgear:
                n = min(tgear, key=lambda n: np.linalg.norm(tgear[n][0] - p)); out[j] = tgear[n][1]
            elif kind == 'wingtip':
                out[j] = tipL if p[0] < 0 else tipR
            elif kind in ('cockpitview', 'sight'):
                out[j] = p + delta
        return out
    for i, d in enumerate(E.m.items):
        Wo, Wn = W_old[i], d['w']; Wn_inv = np.linalg.inv(Wn)
        g = lambda P, _k='': mmodio.xf(map_point(_k, mmodio.xf(P, Wo)[:, :3]), Wn_inv)[:, :3]
        for r in d['res']:
            c = E.res[r]; nm = c.name.lower()
            if nm == 'aux':
                k = conv.aux_kind(c); conv.map_aux(c, lambda P, k=k: g(P, k)); pts_log.setdefault(k, 0); pts_log[k] += 1
            elif nm == 'geommesh': conv.map_geom(c, lambda P: g(P), ver)
            elif nm == 'convexobject':
                Rn = Wn[:3, :3]; Ro = Wo[:3, :3]
                conv.map_convex(c, lambda P: g(P), lambda Nn: fn(Nn @ Ro) @ np.linalg.inv(Rn), ver)
    E.gc()
    held = []
    for i, d in enumerate(E.m.items):   # cfg "still": animated template items that hold no moving part of the new model
        if d['name'] in cfg.get('still', []):
            for r in E.res_of(i, ('animationchannels',)): gear_proc.hold(E.res[r])
            held.append(d['name'])
    out = conv.OUT + 'mmod/%s/%s' % (u, cfg['out']); E.save(out)
    conv.to_dds(conv.ROOT + 'game/%s/textures/%s_albedo.png' % (u, u), conv.OUT + 'mmod/%s/models/textures/%s' % (u, tex), cfg.get('tex_size', 2048))
    rep = dict(unit=u, template=cfg['template'], out=out, offset=off.tolist(), box_template=[tlo.tolist(), thi.tolist()], box_new=[nlo.tolist(), nhi.tolist()],
               box_scale=scale.tolist(), cockpit_delta=delta.tolist(), aux=pts_log, items=info)
    if held: rep['still'] = held
    if gcfg: rep['gear_proc'] = dict(cut_tris_per_lod=gcut, groundpoints={n: np.round(v[1], 3).tolist() for n, v in tgear.items()})
    json.dump(rep, open(conv.OUT + 'mmod/%s/build.json' % u, 'w'), indent=1)
    print(u, 'OK', out, os.path.getsize(out), 'scale', np.round(scale, 3))


if __name__ == '__main__':
    main(sys.argv[1])
