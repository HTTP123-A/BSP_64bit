r"""fix_models.py - the open items of the converted MMODs (units.MMOD_SRC) that the classes need, written to units.MMOD_FIXED (D:\BSP_work\pw_gear\m\fixed):
  ships: every weapon slot of units.py 'slots' sits on the modelled gun (origin set, the template slot's axis frame kept: conv_ship.py snapped the
         three frame points one by one, which tilted some frames and buried slots in the hull); props / rudder raised so their top is at the hull
         bottom (the waterline-cut hulls end at y ~ 0: the template's props hung up to 4 m under them).
  planes: 'add_slots' {new: (copy of slot, dx)} = a gun slot more (Sea Fury: 4 x 20 mm on the AD-2's 2 wing gun slots).
  + check sheet per ship (sheets\<unit>_slots.png: top + side render, slots numbered, props/rudder magenta).
  python -B fix_models.py [unit ...] [--private]
Reads the mmod tools of the conversion (mmodio, conv; conv.Edit.save also fits the node spheres) from converter/ beside this file (PW_MMOD_TOOLS = another copy). Model files never go into git."""
import os, sys, shutil, struct
import numpy as np
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import units as U
sys.path.insert(0, os.environ.get('PW_MMOD_TOOLS') or os.path.join(os.path.dirname(os.path.abspath(__file__)), 'converter'))   # converter tools (mmodio, conv)
import mmodio, conv
from conv import Chunk

GAME = os.environ.get('BSP_GAME') or r'C:\BSP\BSP_Source\out\game'
TEMPLATE_MMOD = {959: 'models/ships/rn/Vampire.MMOD', 77: 'models/ships/japan/jap_pt.mmod', 92: 'models/ships/civil/Dzsunka-big.mmod',
                 425: 'models/planes/us/F86F2.MMOD', 339: 'models/planes/us/AD2.MMOD', 467: 'models/vehicles/us_tank.mmod'}


def slot_no(c):
    d = c.one('Identifier').data; k = mmodio._str(d, 0)[0]
    return (k, struct.unpack_from('<i', d, 4 + len(k))[0] if len(d) >= 8 + len(k) else 0)


def aux_list(m):
    """[(item index, resource index, kind, number, world points)]"""
    res = m.root.one('Resource').kids; out = []
    for i, it in enumerate(m.items):
        for r in it['res']:
            c = res[r]
            if c.name == 'Aux':
                k, n = slot_no(c)
                P = mmodio.xf(np.frombuffer(c.one('Points').data, '<f4').reshape(-1, 3).astype('f8'), it['w'])[:, :3]
                out.append((i, r, k, n, P))
    return out


def notes(m, it):
    res = m.root.one('Resource').kids
    return [res[r].data[4:].split(b'\0')[0].decode('latin1') for r in it['res'] if res[r].name == 'Note']


def mesh_world(m, i, lod0=True):
    """world triangles (n, 3, 3) of the meshes of item i (LOD0 subsets)"""
    res = m.root.one('Resource').kids; it = m.items[i]; out = []
    for r in it['res']:
        c = res[r]
        if c.name.lower() not in conv.MESHES: continue
        st, idx, subs, lods, wm = mmodio.mesh_parts(c)
        use = range(lods[0][2], lods[0][3] + 1) if (lods and lod0) else range(len(subs))
        for si in use:
            s = subs[si]; _, a, _, _ = mmodio.decode_stream(*st[s['stream']]); T = idx[s['i0']:s['i0'] + 3 * s['tc']].astype(int)
            if not len(T): continue
            P = a['p'][:, :3] if c.name.lower() == 'matrixindexedmesh' else mmodio.xf(a['p'][:, :3], it['w'])[:, :3]
            out.append(P[T.reshape(-1, 3)])
    return np.vstack(out) if out else np.zeros((0, 3, 3))


def is_gear(nm, ns):
    return any(n.startswith(('csavar', 'rudder')) for n in ns) or any(k in nm.lower() for k in ('prop', 'rudder'))


def fix(u, log):
    src = os.path.join(U.MMOD_SRC, u['unit'], u['mmod']); out = os.path.join(U.MMOD_FIXED, u['unit'], u['mmod'])
    E = conv.Edit(src); m = E.m; T = mmodio.Model(os.path.join(GAME, TEMPLATE_MMOD[u['template']]))
    tframe = {n: (P[1] - P[0], P[2] - P[0]) for _, _, k, n, P in aux_list(T) if k == 'slot'}
    rep = {'unit': u['unit'], 'slots': {}, 'props': {}}
    if u.get('slots'):
        have = {n: (i, r) for i, r, k, n, P in aux_list(m) if k == 'slot'}
        miss = sorted(set(u['slots']) - set(have))
        if miss: raise SystemExit('%s: slots %s not in the MMOD (has %s)' % (u['unit'], miss, sorted(have)))
        for n, xyz in u['slots'].items():
            i, r = have[n]; ex, ez = tframe[n]; O = np.array(xyz, 'f8')
            W = np.array([O, O + ex, O + ez]); L = mmodio.xf(W, np.linalg.inv(m.items[i]['w']))[:, :3]
            E.res[r].one('Points').data = L.astype('<f4').tobytes(); rep['slots'][n] = [round(v, 3) for v in xyz]
        # props / rudder: top of the part at the local hull bottom
        hull = [i for i, it in enumerate(m.items) if not is_gear(it['name'], notes(m, it)) and 'lod4' not in it['name'].lower()
                and not ('fizika' in it['name'].lower() and 'ep_fizika' not in it['name'].lower())]   # wreck (hidden, 1e5 away) and debris pieces are not hull
        H = np.vstack([mesh_world(m, i) for i in hull]); C = H.mean(1)
        for i, it in enumerate(m.items):
            if not is_gear(it['name'], notes(m, it)): continue
            G = mesh_world(m, i, lod0=False)
            if not len(G): continue
            g = G.reshape(-1, 3); xc, zc = g[:, 0].mean(), g[:, 2].mean()
            near = (np.abs(C[:, 2] - zc) < 3.0) & (np.abs(C[:, 0] - xc) < 2.5)
            if not near.any(): near = np.abs(C[:, 2] - zc) < 6.0
            bottom = H[near][:, :, 1].min(); top = g[:, 1].max(); dy = bottom - top
            if dy > 0.02:
                M = it['m'].copy(); M[3, 1] += dy / (m.items[it['parent']]['w'][1, 1] if it['parent'] >= 0 else 1.0); E.set_matrix(i, M)
            rep['props'][it['name']] = dict(top_before=round(top, 2), hull_bottom=round(bottom, 2), raised=round(max(dy, 0), 2))
    for n, (base, dx) in (u.get('add_slots') or {}).items():
        have = {k_n: (i, r) for i, r, k, k_n, P in aux_list(m) if k == 'slot'}
        if n in have: continue
        i, r = have[base]; c = E.res[r]
        new = Chunk(c.name, data=c.data, head=c.head, kids=[Chunk(k.name, data=k.data, head=k.head, kids=list(k.kids) if k.kids is not None else None) for k in c.kids])
        k = mmodio._str(new.one('Identifier').data, 0)[0]; new.one('Identifier').data = struct.pack('<I', len(k)) + k.encode() + struct.pack('<i', n)
        P = np.frombuffer(new.one('Points').data, '<f4').reshape(-1, 3).astype('f8').copy(); P[:, 0] += dx; new.one('Points').data = P.astype('<f4').tobytes()
        E.set_res(i, m.items[i]['res'] + [E.add_res(new)]); rep['slots'][n] = 'copy of %d, dx %+.2f' % (base, dx)
    os.makedirs(os.path.dirname(out), exist_ok=True); E.save(out)
    for d in ('textures',):
        sd = os.path.join(U.MMOD_SRC, u['unit'], 'models', d)
        for f in os.listdir(sd):
            os.makedirs(os.path.join(U.MMOD_FIXED, u['unit'], 'models', d), exist_ok=True)
            shutil.copyfile(os.path.join(sd, f), os.path.join(U.MMOD_FIXED, u['unit'], 'models', d, f))
    if u.get('private'): open(os.path.join(U.MMOD_FIXED, u['unit'], 'PRIVATE.txt'), 'w').write('no licence for sharing: never into git, the web or shared packages\n')
    log.append(rep); print(u['unit'], 'slots', len(rep['slots']), 'props', {k: v['raised'] for k, v in rep['props'].items()}, '->', out)
    return out


if __name__ == '__main__':
    import json
    priv = '--private' in sys.argv; names = [a for a in sys.argv[1:] if not a.startswith('--')]
    log = []
    for u in U.units(priv):
        if names and u['unit'] not in names: continue
        p = fix(u, log)
        if u['kind'] == 'ship' and u.get('slots'):
            import slotview
            os.makedirs(os.path.join(U.MMOD_FIXED, 'sheets'), exist_ok=True)
            slotview.sheet(p, os.path.join(U.MMOD_FIXED, 'sheets', u['unit'] + '_slots.png'), u['unit'] + ' (pwunits: slots on the guns, props at the hull bottom)',
                           labels={n: v[1] for n, v in u.get('platforms', {}).items()})
    json.dump(log, open(os.path.join(U.MMOD_FIXED, 'fix_models.json' if not names else 'fix_models_part.json'), 'w'), indent=1)
