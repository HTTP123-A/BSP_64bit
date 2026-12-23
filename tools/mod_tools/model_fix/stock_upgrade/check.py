"""Structural check of a rebuilt vehicle against the installed stock file.
python check.py unit [--plant]   (--plant: drops a node name in memory first; the check must FAIL)"""
import sys, os, json, struct, numpy as np, mmodio
R = 'D:/BSP_work/models_1222/stock_upgrade/'; GAME = 'C:/BSP/BSP_Source/out/game/models/vehicles/'
def run(u, plant=False):
    new = mmodio.Model(R + 'overlay/models/vehicles/%s.mmod' % u); old = mmodio.Model(GAME + u + '.mmod'); out = []; ok = True
    def chk(name, cond, info=''):
        nonlocal ok; ok &= bool(cond); out.append('%s %s %s' % ('PASS' if cond else 'FAIL', name, info))
    hn, ho = new.root.one('Hierarchy'), old.root.one('Hierarchy')
    if plant:   # rename the first node in the new file -> must be caught
        it = hn.kids[1]; nm = it.one('Name'); s, o = mmodio._str(nm.data, 0); nm.data = struct.pack('<I', len(s) - 1) + s[:-1].encode() + nm.data[o:]
    nn = [mmodio._str(k.one('Name').data, 0)[0] for k in hn.kids]; on = [i['name'] for i in old.items]
    chk('node names/order', nn == on, str(on))
    chk('hierarchy bytes identical', mmodio.ser([hn]) == mmodio.ser([ho]))
    rn, ro = new.root.one('Resource').kids, old.root.one('Resource').kids
    chk('resource count/types', [c.name for c in rn] == [c.name for c in ro], str([c.name for c in ro]))
    chk('non-mesh resources bytes identical', all(mmodio.ser([a]) == mmodio.ser([b]) for a, b in zip(rn, ro) if a.name != 'Mesh'))
    for k in ('BoundingSphere', 'BoundingBox'): chk('top %s identical' % k, new.root.one(k).data == old.root.one(k).data)
    for ri, c in enumerate(rn):
        if c.name != 'Mesh': continue
        st, idx, subs, lods, wm = mmodio.mesh_parts(c)
        chk('res%d streams<=6' % ri, len(st) <= 6, str(len(st))); chk('res%d LOD phases<=4' % ri, len(lods) <= 4, str([(round(a, 3), round(b, 3), x, y) for a, b, x, y in lods]))
        for j, (v, cv) in enumerate(st):
            n = struct.unpack_from('<I', v.data, 0)[0]; chk('res%d stream%d verts 1..65535' % (ri, j), 0 < n <= 65535, str(n))
        L0 = lods[0] if lods else (0, 1, 0, len(subs) - 1); tris = 0
        for si in range(L0[2], L0[3] + 1):
            s = subs[si]; _, a, _, _ = mmodio.decode_stream(*st[s['stream']]); P = a['p'][:, :3]; N = a['n'][:, :3]
            T = idx[s['i0']:s['i0'] + 3 * s['tc']].reshape(-1, 3).astype(int); tris += len(T)
            chk('res%d sub%d indices in range' % (ri, si), T.max() < len(P) and T.min() >= 0)
            cr = np.cross(P[T[:, 1]] - P[T[:, 0]], P[T[:, 2]] - P[T[:, 0]]); ar = np.linalg.norm(cr, axis=1)
            d = (cr * N[T].mean(1)).sum(1); good = (d > 0)[ar > 1e-8].mean()
            chk('res%d sub%d winding agrees with normals (>=97%%)' % (ri, si), good >= 0.97, '%.3f' % good)
            if any(k in s['tex'][0][1].lower() for k in ('gyalogos', 'tengeresz')) or not s['tex'][0][1].startswith('SU_'): continue
            # open edges (holes): welded positions, edges used once, as share of all edges, area-weighted by length
            w = np.unique(np.round(P * 200).astype(int), axis=0, return_inverse=True)[1].ravel(); TT = w[T]
            e = np.sort(np.r_[TT[:, [0, 1]], TT[:, [1, 2]], TT[:, [2, 0]]], 1); ue, cnt = np.unique(e, axis=0, return_counts=True)
            chk('res%d sub%d open edges < 8%%' % (ri, si), (cnt == 1).mean() < 0.08, '%.3f' % (cnt == 1).mean())
        out.append('INFO res%d LOD0 tris %d' % (ri, tris))
    out.append('RESULT %s' % ('PASS' if ok else 'FAIL')); return ok, out
if __name__ == '__main__':
    u = sys.argv[1]; ok, out = run(u)
    okp, outp = run(u, plant=True)
    out.append('PLANT (node renamed in memory) -> %s (must be FAIL): %s' % ('caught' if not okp else 'NOT CAUGHT', [l for l in outp if l.startswith('FAIL')]))
    open(R + u + '/check.txt', 'w').write('\n'.join(out) + '\n'); print('\n'.join(out))
