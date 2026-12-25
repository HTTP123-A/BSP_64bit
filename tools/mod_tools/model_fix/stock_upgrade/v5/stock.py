"""Stock vehicle structure: LOD0 body components (welded) and wheel detection. Game coords (x right, y up, z nose).
python stock.py unit -> prints components; stock_info(unit) -> dict(wheels=[(x,y,z,r,w)], box)"""
import sys, os, numpy as np
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import mmodio
from scipy.sparse.csgraph import connected_components; from scipy.sparse import coo_matrix
GAME = 'D:/BSP_work/vehtex/before/models/vehicles/'
CREW = ('gyalogos', 'tengeresz')
def body_parts(u):
    m = mmodio.Model(GAME + u + '.mmod')
    it = next(i for i in m.items if any(m.resources[r].name == 'Mesh' for r in i['res']))
    c = next(m.resources[r] for r in it['res'] if m.resources[r].name == 'Mesh'); st, idx, subs, lods, wm = mmodio.mesh_parts(c)
    L = lods[0] if lods else (0, 1, 0, len(subs) - 1); Ps, Ts, o = [], [], 0
    for i in range(L[2], L[3] + 1):
        if any(k in subs[i]['tex'][0][1].lower() for k in CREW): continue
        _, a, _, _ = mmodio.decode_stream(*st[subs[i]['stream']]); P = a['p'][:, :3]
        T = idx[subs[i]['i0']:subs[i]['i0'] + 3 * subs[i]['tc']].reshape(-1, 3).astype(int); Ps.append(P); Ts.append(T + o); o += len(P)
    P = np.vstack(Ps); T = np.vstack(Ts)
    w = np.unique(np.round(P * 1000).astype(int), axis=0, return_inverse=True)[1].ravel(); TT = w[T]; n = w.max() + 1
    e = np.r_[TT[:, [0, 1]], TT[:, [1, 2]]]; lab = connected_components(coo_matrix((np.ones(len(e)), (e[:, 0], e[:, 1])), (n, n)), directed=False)[1]
    tl = lab[TT[:, 0]]; comps = []
    for k in np.unique(tl):
        q = P[np.unique(T[tl == k])]; comps.append(dict(id=int(k), lo=q.min(0), hi=q.max(0), n=int((tl == k).sum())))
    return P, T, tl, comps
def wheels(u):
    """wheel = component (or merged comps) near the ground whose y-z extent is round (dy ~ dz) and x extent small"""
    P, T, tl, comps = body_parts(u); hi = P.max(0); lo = P.min(0); W = []
    for c in comps:
        d = c['hi'] - c['lo']
        if c['lo'][1] < 0.08 * (hi[1] - lo[1]) and d[1] > 0.15 and abs(d[1] - d[2]) < 0.2 * d[1] and d[0] < 0.8 * d[1]:
            W.append(dict(x=float((c['lo'][0] + c['hi'][0]) / 2), y=float((c['lo'][1] + c['hi'][1]) / 2), z=float((c['lo'][2] + c['hi'][2]) / 2),
                          r=float((d[1] + d[2]) / 4), w=float(d[0]), comp=c['id'], lo=c['lo'].tolist(), hi=c['hi'].tolist()))
    return W
if __name__ == '__main__':
    u = sys.argv[1]; P, T, tl, comps = body_parts(u); print(u, 'box', P.min(0).round(3), P.max(0).round(3), 'comps', len(comps))
    for c in comps:
        if c['n'] >= 8: print(c['id'], c['n'], c['lo'].round(2), c['hi'].round(2))
    for w in wheels(u): print('WHEEL', {k: (round(v, 3) if isinstance(v, float) else v) for k, v in w.items() if k not in ('lo', 'hi')})
