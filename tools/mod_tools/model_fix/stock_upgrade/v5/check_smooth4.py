"""v4 item 3 check (imported by check2.py; active only with SU_SMOOTH=1): shading normals of the Tripo body, LOD0 SU_ subsets of the overlay mmod.
Body = the first post.json body_tris triangles of the LOD0 SU_ stream (post.py puts the Tripo body first; procedural parts carry their own normals).
Edges are found on the position-welded mesh (UV-seam duplicates are welded), each edge's two faces compare their corner normals at both ends.
  (a) soft edges (dihedral < 25 deg): normals continuous -> split fraction (length weighted) < 0.5 %
  (b) hard edges (dihedral > 60 deg, panel seams / box corners): normals split (not rounded) -> no unsplit hard edge that is part of a crease chain
      (another hard edge at one of its ends); isolated single-edge folds (a lone crease cannot split a normal fan) < 3 % of the hard edge length
  (c) shading normal vs face normal: area-weighted corner deviation median < 10, p99 < 55 deg (v3: 23 / 86 deg = normals smeared over creases)
  (d) mirror plane: smooth vertices on x = 0 have |nx| < 0.06
plants (in memory): 'flat' = per-face normals on ~6 % of the body (faces around the middle of the gently curved 8-25 deg edges) -> (a) FAIL;
'round' = the longest split hard chain edge gets the average normal of its two faces at both ends -> (b) FAIL."""
import sys as _s4, os as _o4; _s4.path.insert(0, _o4.path.dirname(_o4.path.abspath(__file__))) if '__file__' in dir() else None
from paths5 import R, WORK, OVL, TAG, T4, merged
import os, sys, json, numpy as np
import mmodio
ON = os.environ.get('SU_SMOOTH', '1') == '1'
SOFT, HARD, SPLIT_DEG, DEV99 = 25.0, 60.0, 3.0, 55
def body_n(u):
    """same traversal as check2.body(), plus normals"""
    m = mmodio.Model(OVL + 'models/vehicles/%s.mmod' % u); Ps, Ns, Ts, o = [], [], [], 0
    for it in m.items:
        if any(k in it['name'].lower() for k in (':lod 4', ':layer')): continue
        for r in it['res']:
            c = m.resources[r]
            if c.name != 'Mesh': continue
            st, idx, subs, lods, wm = mmodio.mesh_parts(c); L = lods[0] if lods else (0, 1, 0, len(subs) - 1)
            for si in range(L[2], L[3] + 1):
                s = subs[si]
                if not s['tex'][0][1].startswith('SU_'): continue
                _, a, _, _ = mmodio.decode_stream(*st[s['stream']]); T = idx[s['i0']:s['i0'] + 3 * s['tc']].reshape(-1, 3).astype(int)
                u_ = np.unique(T); rm = np.full(len(a['p']), -1); rm[u_] = np.arange(len(u_))
                Ps.append(a['p'][u_, :3].astype(float)); Ns.append(a['n'][u_, :3].astype(float)); Ts.append(rm[T] + o); o += len(u_)
    N = np.vstack(Ns); return np.vstack(Ps), N / np.maximum(np.linalg.norm(N, axis=1), 1e-9)[:, None], np.vstack(Ts)
def edges(P, T):
    """manifold edges of the welded mesh: (face1, face2, corner a1, corner b1, corner a2, corner b2) with a/b the same welded vertex"""
    W = np.unique(P, axis=0, return_inverse=True)[1].ravel()[T]; nw = W.max() + 1
    E = []
    for i, j in ((0, 1), (1, 2), (2, 0)):
        a, b = W[:, i], W[:, j]; s = a < b
        E.append(np.c_[np.where(s, a, b), np.where(s, b, a), np.arange(len(T)), np.where(s, T[:, i], T[:, j]), np.where(s, T[:, j], T[:, i])])
    E = np.vstack(E); E = E[np.lexsort((E[:, 1], E[:, 0]))]; key = E[:, 0] * nw + E[:, 1]
    st = np.r_[0, np.where(np.diff(key))[0] + 1]; cnt = np.diff(np.r_[st, len(E)]); m = st[cnt == 2]; e1, e2 = E[m], E[m + 1]
    return np.c_[e1[:, 2], e2[:, 2], e1[:, 3], e1[:, 4], e2[:, 3], e2[:, 4]]
def metrics(P, N, T):
    A, B, C = P[T[:, 0]], P[T[:, 1]], P[T[:, 2]]; cr = np.cross(B - A, C - A); ar = np.linalg.norm(cr, axis=1); fn = cr / np.maximum(ar, 1e-15)[:, None]
    lmax = np.max([np.linalg.norm(B - A, axis=1), np.linalg.norm(C - B, axis=1), np.linalg.norm(A - C, axis=1)], 0)
    ok = ar > 5e-4 * np.maximum(lmax, 1e-9); E = edges(P, T); E = E[ok[E[:, 0]] & ok[E[:, 1]]]   # slivers thinner than 0.5 mm (~10x the 16-bit position quantum) have no meaningful face normal
    dih = np.degrees(np.arccos(np.clip((fn[E[:, 0]] * fn[E[:, 1]]).sum(1), -1, 1)))
    ca = np.cos(np.radians(SPLIT_DEG)); sa = (N[E[:, 2]] * N[E[:, 4]]).sum(1) < ca; sb = (N[E[:, 3]] * N[E[:, 5]]).sum(1) < ca
    split = sa | sb; L = np.linalg.norm(P[E[:, 2]] - P[E[:, 3]], axis=1)
    soft = dih < SOFT; hard = dih > HARD
    sf = (L[soft] * split[soft]).sum() / max(L[soft].sum(), 1e-9); hu = hard & ~split; hf = L[hu].sum() / max(L[hard].sum(), 1e-9)
    # an unsplit hard edge is excused only when it is an isolated fold (no other hard edge at either end: a lone crease cannot split a
    # normal fan); an unsplit hard edge in a crease chain (panel seam, box corner) is a rounded seam
    wv = np.unique(P, axis=0, return_inverse=True)[1].ravel(); wa, wb = wv[E[:, 2]], wv[E[:, 3]]
    deg = np.bincount(np.r_[wa[hard], wb[hard]], minlength=len(P)); chain = hard & ((deg[wa] > 1) | (deg[wb] > 1)); hc = hu & chain
    dev = np.degrees(np.arccos(np.clip((N[T] * fn[:, None]).sum(2), -1, 1)))[ok]; w = np.repeat(ar[ok], 3); o = np.argsort(dev.ravel())
    dw = dev.ravel()[o][np.minimum(np.searchsorted(np.cumsum(w[o]) / w.sum(), [0.5, 0.99]), len(o) - 1)]   # area-weighted percentiles
    # mirror plane: vertices on x = 0 whose corner normals all agree (smooth there)
    on = np.where(np.abs(P[:, 0]) < 2e-4)[0]; key = np.unique(P, axis=0, return_inverse=True)[1].ravel()
    nx = []
    if len(on):
        g = {}
        for i in on: g.setdefault(key[i], []).append(i)
        for k, ids in g.items():
            if len(ids) == 1 or (N[ids] @ N[ids[0]]).min() > ca: nx.append(abs(N[ids[0], 0]))
    nx = np.array(nx) if nx else np.zeros(1)
    return dict(dih=dih, split=split, E=E, L=L, fn=fn, chain=chain, soft_split=sf, hard_unsplit=hf, hard_unsplit_n=int(hu.sum()), hard_unsplit_maxlen=float(L[hu].max()) if hu.any() else 0.0,
                n_soft=int(soft.sum()), n_hard=int(hard.sum()), hard_chain_unsplit_n=int(hc.sum()), hard_chain_unsplit_maxlen=float(L[hc].max()) if hc.any() else 0.0,
                dev50=float(dw[0]), dev99=float(dw[1]), devmax=float(dev.max()),
                mirror_nx95=float(np.percentile(nx, 95)), mirror_n=len(nx))
def verdict(m):
    return [('smooth normals: soft edges (dihedral < %d deg) continuous, split fraction < 0.5 %%' % SOFT, m['soft_split'] < 0.005,
             '%.4f of %d soft edges (len-weighted)' % (m['soft_split'], m['n_soft'])),
            ('smooth normals: hard edges (dihedral > %d deg) stay split: none rounded in a crease chain, isolated unsplit folds < 3 %% of hard length' % HARD, m['hard_chain_unsplit_n'] == 0 and m['hard_unsplit'] < 0.03,
             '%d chain edges rounded (longest %.3f m); %.4f of %d hard edges unsplit (%d isolated folds, longest %.3f m)' % (m['hard_chain_unsplit_n'], m['hard_chain_unsplit_maxlen'],
             m['hard_unsplit'], m['n_hard'], m['hard_unsplit_n'] - m['hard_chain_unsplit_n'], m['hard_unsplit_maxlen'])),
            ('smooth normals: corner normal vs face normal (area-weighted) median < 10, p99 < %d deg' % DEV99, m['dev50'] < 10 and m['dev99'] < DEV99,
             'median %.1f p99 %.1f max %.1f deg' % (m['dev50'], m['dev99'], m['devmax'])),
            ('smooth normals: mirror plane x=0 smooth normals |nx| p95 < 0.06', m['mirror_nx95'] < 0.06, '%.4f over %d seam verts' % (m['mirror_nx95'], m['mirror_n']))]
def _body(u, P=None):
    Pn, N, T = body_n(u); bt = json.load(open(WORK + '%s/post.json' % u))['body_tris']
    if P is not None: assert len(P) == len(Pn) and np.allclose(P, Pn), 'check_smooth4: vertex order differs from check2.body()'
    Tb = T[:bt]; q = np.load(WORK + '%s/%s_lod0.npz' % (u, u))   # body = first post.json body_tris triangles; verify against the post.py output
    assert np.abs(np.sort(Pn[Tb], 1) - np.sort(q['P'][q['T'][:bt]], 1)).max() < 1e-3, 'check_smooth4: body triangles not first in the LOD0 stream'
    return Pn, N, Tb
def applicable(u):
    return ON and u != 'us_apc' and os.path.exists(WORK + '%s/post.json' % u) and os.path.exists(WORK + '%s/body_lod0.npz' % u)
def checks(u, P, T):
    if not applicable(u): return []
    Pn, N, Tb = _body(u, P); return verdict(metrics(Pn, N, Tb))
def plants(u, P, T):
    if not applicable(u): return []
    Pn, N, Tb = _body(u, P); m = metrics(Pn, N, Tb); out = []
    # 'flat': per-face normals (each corner its own vertex) on the ~6 % of faces nearest to the centroid of the smoothest-curved area
    E, dih = m['E'], m['dih']; sel = (dih > 8) & (dih < SOFT); c = Pn[E[sel, 2]]
    ctr = c[np.argmin(np.linalg.norm(c - np.median(c, 0), axis=1))] if len(c) else Pn[Tb[0, 0]]
    cen = Pn[Tb].mean(1); k = max(30, len(Tb) * 6 // 100); reg = np.argsort(np.linalg.norm(cen - ctr, axis=1))[:k]
    P2 = Pn.copy(); N2 = N.copy(); T2 = Tb.copy(); nv = len(P2); add_p, add_n = [], []
    for f in reg:
        for j in range(3): add_p.append(Pn[Tb[f, j]]); add_n.append(m['fn'][f]); T2[f, j] = nv; nv += 1
    P2 = np.vstack([P2, add_p]); N2 = np.vstack([N2, add_n]); v = verdict(metrics(P2, N2, T2))
    out.append(('smooth flat-shaded region (%d faces)' % k, not all(ok for _, ok, _ in v), [i for n_, ok, i in v if not ok][:1]))
    # 'round': the longest hard edge gets averaged normals at both ends (both faces' corners)
    hard = np.where((dih > HARD) & m['chain'] & m['split'])[0]   # a split hard edge in a crease chain (panel seam / box corner)
    if len(hard):
        e = E[hard[np.argmax(m['L'][hard])]]; N3 = N.copy(); P3 = Pn.copy(); T3 = Tb.copy()
        for a, b in ((e[2], e[4]), (e[3], e[5])):
            av = N[a] + N[b]; av /= np.linalg.norm(av)
            for x in (a, b):   # give the two corners their own vertex (the rest of the fans keep their normals)
                P3 = np.vstack([P3, Pn[x]]); N3 = np.vstack([N3, av]); nid = len(P3) - 1
                for f in (e[0], e[1]):
                    T3[f][T3[f] == x] = nid
        v = verdict(metrics(P3, N3, T3))
        out.append(('smooth rounded hard edge (%.3f m)' % m['L'][hard].max(), not all(ok for _, ok, _ in v), [i for n_, ok, i in v if not ok][:1]))
    return out
if __name__ == '__main__':   # python check_smooth4.py unit : print the metrics (works with SU_SMOOTH unset too, for v3 comparisons)
    u = sys.argv[1]; Pn, N, T = body_n(u); bt = json.load(open(WORK + '%s/post.json' % u))['body_tris']; m = metrics(Pn, N, T[:bt])
    for n_, ok, i in verdict(m): print('PASS' if ok else 'FAIL', n_, i)
    if ON: print(plants(u, Pn, T))
