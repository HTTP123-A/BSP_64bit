"""MMOD -> OBJ (one LOD) for renders. python m2obj.py model.mmod outdir lod deflect_deg texdir...
deflect: items with Note aileron_*/elevator/rudder/rudder_1 are turned about their local Y (hinge) by deflect degrees;
animated items (gear/flap/hook) are shown in their matrix pose."""
import sys, os, struct, numpy as np, mmodio
from PIL import Image
import paths
TEX = [paths.GAME + 'models/textures']
def find_tex(n, dirs):
    b = os.path.splitext(n)[0]
    for d in dirs:
        for e in ('.dds', '.tga', '.png', '.DDS', '.TGA'):
            if os.path.exists(os.path.join(d, b + e)): return os.path.join(d, b + e)
def notes(m, it):
    out = []
    for r in it['res']:
        c = m.resources[r]
        if c.name == 'Note': out.append(c.data[4:].split(b'\0')[0].decode('latin1'))
    return out
def rot_y(a):
    c, s = np.cos(a), np.sin(a); M = np.eye(4); M[0, 0] = c; M[0, 2] = -s; M[2, 0] = s; M[2, 2] = c; return M
def export(path, out, lod=0, defl=0.0, dirs=TEX):
    os.makedirs(out, exist_ok=True); m = mmodio.Model(path); tag = 'm'
    obj = open(os.path.join(out, tag + '.obj'), 'w'); mtl = open(os.path.join(out, tag + '.mtl'), 'w'); obj.write('mtllib m.mtl\n'); vo = 1; mats = {}; nt = 0
    for it in m.items:
        nm = it['name'].lower()
        if any(k in nm for k in (':lod 4', ':layer', 'lod4', 'roncs', 'damaged', 'belso', 'cockpitin', 'interior', 'dead', 'spin', 'dam')) : continue
        ns = notes(m, it)
        if any(n in ('rotor_still_dam', 'rotor', 'belsocockpit') or n.startswith('roncs') or n == 'damage2' for n in ns): continue
        W = it['w']
        if defl and any(n.startswith(('aileron', 'elevator', 'rudder')) for n in ns): W = rot_y(np.radians(defl)) @ it['m'] @ (m.items[it['parent']]['w'] if it['parent'] >= 0 else np.eye(4))
        for r in it['res']:
            c = m.resources[r]
            if c.name.lower() not in ('mesh', 'matrixindexedmesh'): continue
            st, idx, subs, lods, wm = mmodio.mesh_parts(c)
            use = range(lods[min(lod, len(lods) - 1)][2], lods[min(lod, len(lods) - 1)][3] + 1) if lods else range(len(subs))
            for si in use:
                s = subs[si]; _, a, _, _ = mmodio.decode_stream(*st[s['stream']])
                if c.name.lower() == 'matrixindexedmesh':
                    bones = a['i'][:, 0].astype(int); P = a['p'][:, :3].copy()
                else: P = mmodio.xf(a['p'][:, :3], W)[:, :3]
                U = a['u0'][:, :2]; T = idx[s['i0']:s['i0'] + 3 * s['tc']].reshape(-1, 3).astype(int)
                if not len(T): continue
                u = np.unique(T); rm = np.full(len(P), -1); rm[u] = np.arange(len(u)); tn = s['tex'][0][1] if s['tex'] else ('glass' if 'cockpitwin' in s['shader'] else 'none')
                if tn not in mats:
                    mats[tn] = 'm%d' % len(mats); p = find_tex(tn, dirs); mtl.write('newmtl %s\n' % mats[tn])
                    if tn == 'glass': mtl.write('Kd 0.15 0.2 0.25\n')
                    if p:
                        png = os.path.join(out, os.path.splitext(os.path.basename(p))[0] + '.png')
                        if not os.path.exists(png): Image.open(p).convert('RGB').save(png)
                        mtl.write('map_Kd %s\n' % os.path.basename(png))
                for q in P[u]: obj.write('v %.5f %.5f %.5f\n' % (q[0], q[1], -q[2]))
                for q in U[u]: obj.write('vt %.6f %.6f\n' % (q[0], 1 - q[1]))
                obj.write('usemtl %s\n' % mats[tn])
                for t in rm[T] + vo: obj.write('f %d/%d %d/%d %d/%d\n' % (t[0], t[0], t[1], t[1], t[2], t[2]))
                vo += len(u); nt += len(T)
    if os.environ.get('MARK'):   # aux points as cubes: slots red, other deck points yellow
        sz = float(os.environ['MARK'])
        for kind, col in (('slot', 'mk_r'), ('kemeny', 'mk_y'), ('zaszlo', 'mk_y'), ('fire', 'mk_r'), ('groundpoint', 'mk_y'), ('cockpitview', 'mk_y')):
            mtl.write('newmtl %s\nKd %s\n' % (col, '1 0 0' if col == 'mk_r' else '1 0.9 0'))
            for a in m.aux():
                if a['kind'] != kind: continue
                for q in a['pts']:
                    c = np.array([[x, y, z] for x in (-1, 1) for y in (-1, 1) for z in (-1, 1)]) * sz + q
                    for v in c: obj.write('v %.4f %.4f %.4f\n' % (v[0], v[1], -v[2]))
                    obj.write('usemtl %s\n' % col)
                    for fc in ((0, 1, 3, 2), (4, 6, 7, 5), (0, 4, 5, 1), (2, 3, 7, 6), (0, 2, 6, 4), (1, 5, 7, 3)): obj.write('f %s\n' % ' '.join(str(vo + i) for i in fc))
                    vo += 8
    obj.close(); mtl.close(); return nt
if __name__ == '__main__':
    a = sys.argv; print(export(a[1], a[2], int(a[3]), float(a[4]), a[5:] + TEX))
