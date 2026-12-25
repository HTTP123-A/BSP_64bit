"""scene.py - one ship class as the game draws it (hull at one LOD, every gun of the class on its slot) -> a folder Blender reads (render.py).
  python -B scene.py CLASS OUTDIR --game DIR [--layer DIR ...] [--lod N] [--no-guns] [--mmod FILE] [--wreck]
Writes OUTDIR/mesh.npz (P, N, U0, U1, T per part) + parts.json + the textures as png. Axes of the game: x starboard, y up, z bow, left-handed; Blender gets (x, z, y), which is
right-handed: the winding of a triangle turns, so render.py culls the same side as the game."""
import argparse, json, os, sys
HERE = os.path.dirname(os.path.abspath(__file__)); TOOLS = os.path.dirname(os.path.dirname(HERE))
sys.path[:0] = [os.path.join(TOOLS, 'checks'), os.path.join(os.path.dirname(HERE), 'converter')]
import numpy as np
import mmodio
MESHES = ('mesh', 'matrixindexedmesh')


def slot_no(c):
    import struct
    d = c.one('Identifier').data; k = mmodio._str(d, 0)[0]
    return k, struct.unpack_from('<i', d, 4 + len(k))[0] if len(d) >= 8 + len(k) else 0


def notes(m, it):
    return [m.resources[r].data[4:].split(b'\0')[0].decode('latin1').lower() for r in it['res'] if m.resources[r].name == 'Note'] if hasattr(m, 'resources') else []


def pieces(m, lod=0, world=None, wreck=False, gun=False):
    """[(item name, shader, textures, P, N, U0, U1, T)] of the drawn meshes at one LOD"""
    res = m.root.one('Resource').kids; out = []; W0 = np.eye(4) if world is None else world
    for it in m.items:
        nm = it['name'].lower()
        if 'fizika' in nm:
            if 'roncs' in nm: show = wreck
            elif 'ep_fizika' in nm: show = not wreck
            else: show = False
            if not show: continue
        elif any(k in nm for k in ('roncs', 'damaged', 'dead', 'spin')): continue
        far = 'lod4' in nm or 'lod 4' in nm or ':lod' in nm
        if far: continue
        for r in it['res']:
            c = res[r]
            if c.name.lower() not in MESHES: continue
            st, idx, subs, lods, wm = mmodio.mesh_parts(c)
            use = range(lods[min(lod, len(lods) - 1)][2], lods[min(lod, len(lods) - 1)][3] + 1) if lods else range(len(subs))
            for k in use:
                s = subs[k]; _, a, _, _ = mmodio.decode_stream(*st[s['stream']]); T = idx[s['i0']:s['i0'] + 3 * s['tc']].astype(int).reshape(-1, 3)
                if not len(T) or 'soldier' in s['shader'].lower(): continue
                u, inv = np.unique(T, return_inverse=True); P = a['p'][u, :3]; N = a['n'][u, :3] if 'n' in a else np.zeros((len(u), 3)); M = W0
                if c.name.lower() == 'mesh': M = it['w'] @ W0
                P = mmodio.xf(P, M)[:, :3]; N = N @ M[:3, :3]; N /= np.maximum(np.linalg.norm(N, axis=1, keepdims=True), 1e-9)
                T = inv.reshape(-1, 3); T = T[(T[:, 0] != T[:, 1]) & (T[:, 1] != T[:, 2]) & (T[:, 0] != T[:, 2])]; P, N = np.nan_to_num(P), np.nan_to_num(N)
                z = np.zeros((len(u), 2)); out.append((it['name'], s['shader'], [t for _, t in s['tex']], P, N, a['u0'][u, :2] if 'u0' in a else z, a['u1'][u, :2] if 'u1' in a else z, T))
    return out


def slots(m):
    res = m.root.one('Resource').kids; out = {}
    for it in m.items:
        for r in it['res']:
            if res[r].name != 'Aux': continue
            k, n = slot_no(res[r])
            if k == 'slot': out[n] = mmodio.xf(np.frombuffer(res[r].one('Points').data, '<f4').reshape(-1, 3).astype('f8'), it['w'])[:, :3]
    return out


def turned(a):
    c, s = np.cos(a), np.sin(a); M = np.eye(4); M[0, 0] = c; M[0, 2] = -s; M[2, 0] = s; M[2, 2] = c; return M


def main():
    p = argparse.ArgumentParser(); p.add_argument('cls', type=int); p.add_argument('out'); p.add_argument('--game', required=True); p.add_argument('--layer', action='append', default=[])
    p.add_argument('--lod', type=int, default=0); p.add_argument('--no-guns', action='store_true'); p.add_argument('--mmod'); p.add_argument('--wreck', action='store_true'); p.add_argument('--tex', type=int, default=2048); o = p.parse_args()
    import ship_gun_models as S
    from PIL import Image
    f = S.Files(o.game, o.layer); dev, veh = S.read_data(f); c = veh[float(o.cls)]; mesh = c['Mesh'].replace('\\', '/').lower()
    find = lambda rel: f.get(rel) or f.get('models/' + rel)
    m = mmodio.Model(str(o.mmod or find(mesh))); L = [('hull', x) for x in pieces(m, o.lod, wreck=o.wreck)]; log = []
    if not o.no_guns:
        S3 = slots(m)
        for n, pl in sorted(c.get('Platforms', {}).items()):
            g = (pl.get('Gun') or {}).get(1.0) if isinstance(pl, dict) else None; d = dev.get(g)
            if d is None or int(n) not in S3: continue
            path = find(d['Mesh'].replace('\\', '/').lower()) if isinstance(d.get('Mesh'), str) else None
            log.append((int(n), pl.get('Name'), int(g), d.get('Name'), d.get('Mesh')))
            if not path: continue
            q = S3[int(n)]; W = turned(-float(rest(pl))); W[3, :3] = q[0]
            for x in pieces(mmodio.Model(str(path)), o.lod, W, gun=True): L.append(('gun%d' % n, x))
    os.makedirs(o.out, exist_ok=True); arr = {}; parts = []; tex = {}
    for i, (g, (nm, sh, tx, P, N, U0, U1, T)) in enumerate(L):
        for k, v in (('P', P), ('N', N), ('A', U0), ('B', U1), ('T', T)): arr['%s%d' % (k, i)] = v.astype('f4') if k != 'T' else v.astype('i4')
        for t in tx:
            b = os.path.splitext(t)[0].lower()
            if b in tex: continue
            q = next((f.get('models/textures/' + b + e) for e in ('.dds', '.tga') if f.get('models/textures/' + b + e)), None); tex[b] = None
            if q:
                im = Image.open(q).convert('RGBA')
                if max(im.size) > o.tex: im = im.resize((o.tex, max(1, o.tex * im.size[1] // im.size[0])))
                tex[b] = b.replace(' ', '_') + '.png'; im.save(os.path.join(o.out, tex[b]), compress_level=1)
        parts.append(dict(group=g, item=nm, shader=sh, tex=[tex.get(os.path.splitext(t)[0].lower()) for t in tx], names=tx, tris=len(T)))
    np.savez(os.path.join(o.out, 'mesh.npz'), **arr); json.dump(dict(cls=o.cls, parts=parts, guns=log), open(os.path.join(o.out, 'parts.json'), 'w'), indent=1)
    hull = sum(x['tris'] for x in parts if x['group'] == 'hull'); print('class %d %s: hull %d triangles, guns %d' % (o.cls, mesh, hull, sum(x['tris'] for x in parts) - hull))
    for x in log: print('  slot', *x)
    miss = [k for k, v in tex.items() if v is None]
    if miss: print('  no texture file:', miss)


def rest(pl):
    v = pl.get('RestHeading') if isinstance(pl, dict) else None
    if v is None:
        for k, x in pl.items():
            if isinstance(k, str) and 'rest' in k.lower(): v = x
    return v if isinstance(v, float) else (v.get(1.0, 0.0) if isinstance(v, dict) else 0.0)


if __name__ == '__main__': main()
