"""MMOD -> OBJ for the damage/wreck parts sheet.  python parts_obj.py model.mmod out.obj lod mode [texdir...]
mode colour  : one flat colour per item, game start state (wreck + debris pieces hidden);  explode: same, pulled apart (hull sections along z, Det* lifted, intact bridge
               (ep_fizika) lifted, wreck (roncs) beside the ship to port, physics piece (fizika) lifted highest);
mode bridge  : textured close-up: intact bridge (ep) in place, wreck (roncs) beside it to port, debris piece (fizika) to starboard;
mode wreck   : textured, the state after the bridge group is destroyed (ep hidden, roncs shown, fizika piece thrown up above its place).
LOD4/far items skipped. Prints one legend line per item (name r,g,b tris z-range)."""
import sys, os, numpy as np, mmodio
from PIL import Image
PAL = [(0.85, 0.25, 0.2), (0.2, 0.6, 0.85), (0.3, 0.75, 0.3), (0.9, 0.75, 0.2), (0.6, 0.35, 0.8), (0.95, 0.5, 0.15), (0.3, 0.85, 0.8),
       (0.85, 0.4, 0.6), (0.55, 0.55, 0.55), (0.5, 0.3, 0.15), (0.75, 0.85, 0.35), (0.2, 0.3, 0.7), (0.95, 0.95, 0.95), (0.1, 0.1, 0.1), (1, 0.2, 0.9)]
SECT = {'bow': 1.5, 'mid': 0.5, 'mid2': -0.5, 'stern': -1.5}
import paths
TEX = [paths.GAME + 'models/textures']


def find_tex(n, dirs):
    b = os.path.splitext(n)[0]
    for d in dirs:
        for e in ('.dds', '.tga', '.png', '.DDS', '.TGA'):
            if os.path.exists(os.path.join(d, b + e)): return os.path.join(d, b + e)


def main(path, out, lod=0, mode='colour', dirs=()):
    m = mmodio.Model(path); res = m.root.one('Resource').kids; parts = []; dirs = list(dirs) + TEX
    for it in m.items:
        nm = it['name'].split(':')[-1]; lo = nm.lower()
        if 'lod4' in lo or 'lod 4' in lo: continue
        if mode == 'wreck' and 'ep_fizika' in lo: continue
        if mode == 'colour' and 'fizika' in lo and 'ep_fizika' not in lo: continue   # game start state: wreck + debris hidden
        if mode == 'bridge' and 'fizika' not in lo: continue
        for r in it['res']:
            c = res[r]
            if c.name.lower() not in ('mesh', 'matrixindexedmesh'): continue
            st, idx, subs, lods, wm = mmodio.mesh_parts(c)
            use = range(lods[min(lod, len(lods) - 1)][2], lods[min(lod, len(lods) - 1)][3] + 1) if lods else range(len(subs))
            for si in use:
                s = subs[si]; _, a, _, _ = mmodio.decode_stream(*st[s['stream']]); T = idx[s['i0']:s['i0'] + 3 * s['tc']].reshape(-1, 3).astype(int)
                if not len(T): continue
                P = mmodio.xf(a['p'][:, :3], it['w'])[:, :3]; u = np.unique(T); rm = np.full(len(P), -1); rm[u] = np.arange(len(u))
                parts.append((nm, P[u], a['u0'][u, :2], rm[T], s['tex'][0][1] if s['tex'] else 'none'))
    A = np.vstack([p[1] for p in parts]); L = A.max(0) - A.min(0)
    B = [p[1] for p in parts if 'ep_fizika' in p[0].lower()]; BW = (np.vstack(B)[:, 0].max() - np.vstack(B)[:, 0].min()) if B else L[0]
    f = open(out, 'w'); mt = open(out[:-4] + '.mtl', 'w'); f.write('mtllib %s\n' % os.path.basename(out[:-4] + '.mtl')); vo = 1; mats = {}; legend = {}
    for nm, P, U, T, tn in parts:
        l = nm.lower(); d = np.zeros(3)
        if mode == 'explode':
            if l in SECT: d[2] = SECT[l] * 0.06 * L[2]
            elif l.startswith('det'): d[1] = 0.25 * L[1]
            elif 'roncs_fizika' in l: d[0] = -1.6 * L[0]
            elif 'ep_fizika' in l: d[1] = 0.5 * L[1]
            elif 'fizika' in l: d[1] = 0.9 * L[1]
        if mode == 'wreck' and 'fizika' in l and 'roncs' not in l: d[1] = 0.25 * L[1]
        if mode == 'bridge' and 'fizika' in l and 'ep_' not in l: d[0] = (-1.3 if 'roncs' in l else 1.3) * BW
        if mode in ('wreck', 'bridge'):
            key = tn
            if key not in mats:
                mats[key] = 'm%d' % len(mats); p = find_tex(tn, dirs); mt.write('newmtl %s\n' % mats[key])
                if p:
                    png = os.path.join(os.path.dirname(out), os.path.splitext(os.path.basename(p))[0] + '.png')
                    if not os.path.exists(png): Image.open(p).convert('RGB').save(png)
                    mt.write('map_Kd %s\n' % os.path.basename(png))
        else:
            key = nm
            if key not in mats:
                k = len(mats); col = PAL[k % len(PAL)]; mats[key] = 'c%d' % k; mt.write('newmtl c%d\nKd %.3f %.3f %.3f\n' % (k, *col)); legend[nm] = col
        Q = P + d
        for q in Q: f.write('v %.4f %.4f %.4f\n' % (q[0], q[1], -q[2]))
        for q in U: f.write('vt %.6f %.6f\n' % (q[0], 1 - q[1]))
        f.write('usemtl %s\n' % mats[key])
        for t in T + vo: f.write('f %d/%d %d/%d %d/%d\n' % (t[0], t[0], t[1], t[1], t[2], t[2]))
        vo += len(P)
    f.close(); mt.close()
    for nm, col in legend.items(): print('%s %d,%d,%d' % (nm, *(int(255 * c) for c in col)))


if __name__ == '__main__':
    a = sys.argv; main(a[1], a[2], int(a[3]), a[4], a[5:])
