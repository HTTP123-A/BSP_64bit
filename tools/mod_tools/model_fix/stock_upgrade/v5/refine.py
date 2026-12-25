"""v2 refine: Tripo raw mesh (a_import.py) -> structurally cleaned body, still Tripo detail + UVs.
python refine.py unit
Blender frame here: x right, y nose, z up (game = (x, z, y)).
Steps: weld -> find Tripo axles -> delete Tripo wheels (+cfg clear boxes) -> piecewise length warp (Tripo axles -> stock axles)
-> bounded uniform width/height fit -> straighten near-axis panels (tilt removed, waviness flattened, relief > 1.5 cm kept)
-> mirror-symmetrize about x=0 (cleaner half, exact clip at the plane) -> _work3/<u>/refined.npz + refine.json"""
import sys as _s4, os as _o4; _s4.path.insert(0, _o4.path.dirname(_o4.path.abspath(__file__))) if '__file__' in dir() else None
from paths5 import R, WORK, OVL, TAG, T4, merged
import sys, os, json, numpy as np
from scipy.sparse.csgraph import connected_components
from scipy.sparse import coo_matrix
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import stock
R = 'D:/BSP_work/vehtex/'

def weld(P, F, q=2e4):
    u, w = np.unique(np.round(P * q).astype(np.int64), axis=0, return_inverse=True); w = w.ravel()
    Pn = np.zeros((len(u), 3)); np.add.at(Pn, w, P); Pn /= np.bincount(w)[:, None]
    F = w[F]; ok = (F[:, 0] != F[:, 1]) & (F[:, 1] != F[:, 2]) & (F[:, 0] != F[:, 2]); return Pn, F, ok

def compact(P, F, UV):
    u, inv = np.unique(F, return_inverse=True); return P[u], inv.reshape(F.shape), UV

def fnormals(P, F):
    c = np.cross(P[F[:, 1]] - P[F[:, 0]], P[F[:, 2]] - P[F[:, 0]]); a = np.linalg.norm(c, axis=1); return c / np.maximum(a, 1e-12)[:, None], a / 2

def face_adj(F):
    e = np.r_[F[:, [0, 1]], F[:, [1, 2]], F[:, [2, 0]]]; fi = np.tile(np.arange(len(F)), 3); e.sort(1)
    key = e[:, 0] * (F.max() + 1) + e[:, 1]; o = np.argsort(key, kind='stable'); k = key[o]; f = fi[o]
    same = k[1:] == k[:-1]; return f[:-1][same], f[1:][same], e[o][:-1][same]

def comps(n, a, b):
    return connected_components(coo_matrix((np.ones(len(a)), (a, b)), (n, n)), directed=False)[1]

def axles(P, zmax=0.04, gap=0.3):
    low = P[P[:, 2] < zmax]; ys = np.sort(low[:, 1]); cuts = np.where(np.diff(ys) > gap)[0]
    out = []
    for g in np.split(ys, cuts + 1):
        if len(g) < 6: continue
        ya = (g.min() + g.max()) / 2; sel = low[np.abs(low[:, 1] - ya) < (g.max() - g.min()) / 2 + 0.02]
        sides = {}
        for s in (-1, 1):
            q = sel[np.sign(sel[:, 0]) == s]
            if len(q): sides[s] = (float(np.abs(q[:, 0]).min()), float(np.abs(q[:, 0]).max()))
        out.append(dict(y=float(ya), sides=sides))
    return out

def tyre_radius(P, ax):
    best = (0, 0.4)
    xin = min(v[0] for v in ax['sides'].values()); xout = max(v[1] for v in ax['sides'].values())
    q = P[(np.abs(P[:, 0]) > xin) & (np.abs(P[:, 0]) < xout) & (np.abs(P[:, 1] - ax['y']) < 0.9) & (P[:, 2] < 1.6)]
    for r in np.arange(0.25, 0.8, 0.005):
        n = (np.abs(np.hypot(q[:, 1] - ax['y'], q[:, 2] - r) - r) < 0.015).sum()
        if n > best[0]: best = (n, r)
    return float(best[1])

def roughness(P, F, side):
    N, A = fnormals(P, F); fa, fb, e = face_adj(F); c = (P[F[fa]].mean(1) + P[F[fb]].mean(1)) / 2
    m = (side * c[:, 0] > 0.05); ang = np.arccos(np.clip((N[fa] * N[fb]).sum(1), -1, 1)); L = np.linalg.norm(P[e[:, 0]] - P[e[:, 1]], axis=1)
    m &= np.isfinite(ang); return float((ang[m] * L[m]).sum() / L[m].sum())

def straighten(P, F, cfg, rep):
    """axis-near face clusters: fit plane, remove its tilt (snap to the axis plane through its weighted mean) and flatten
    waviness < 1.5 cm; relief deeper than that is kept. Largest clusters first; moved vertices are locked."""
    N, A = fnormals(P, F); fa, fb, _ = face_adj(F)
    lim = cfg.get('planar_deg', {'x': 10, 'y': 8, 'z': 5}); tol = cfg.get('planar_res', {'x': 0.03, 'y': 0.03, 'z': 0.02})
    lab = np.full(len(F), -1)
    for k, ax in enumerate('xyz'):
        for s in (-1, 1):
            lab[(s * N[:, k] > np.cos(np.radians(lim[ax]))) & (A > 0)] = 2 * k + (s > 0)
    m = (lab[fa] == lab[fb]) & (lab[fa] >= 0); cl = comps(len(F), fa[m], fb[m]); cl[lab < 0] = -1
    ids, inv = np.unique(cl[cl >= 0], return_inverse=True); area = np.bincount(inv, A[cl >= 0])
    order = np.argsort(-area); locked = np.zeros(len(P), bool); st = dict(clusters=0, verts=0, max_move=0.0, skipped_curved=0)
    vA = np.zeros(len(P)); np.add.at(vA, F.ravel(), np.repeat(A / 3, 3))
    for j in order:
        if area[j] < cfg.get('planar_min_area', 0.01): break
        fs = np.where(cl == ids[j])[0]
        if len(fs) < 6: continue
        k = lab[fs[0]] // 2; uax = [a for a in range(3) if a != k]; vs = np.unique(F[fs])
        w = vA[vs]; U = np.c_[np.ones(len(vs)), P[vs][:, uax]]; c = P[vs, k]
        coef = np.linalg.lstsq(U * w[:, None] ** .5, c * w ** .5, rcond=None)[0]; res = c - U @ coef
        if np.percentile(np.abs(res), 95) > tol['xyz'[k]]: st['skipped_curved'] += 1; continue
        c0 = (c * w).sum() / w.sum(); res = np.where(np.abs(res) < 0.015, res * 0.2, res)
        new = c0 + res; mv = ~locked[vs]
        st['max_move'] = max(st['max_move'], float(np.abs(new - c)[mv].max()) if mv.any() else 0)
        P[vs[mv], k] = new[mv]; locked[vs] = True; st['clusters'] += 1; st['verts'] += int(mv.sum())
    rep['straighten'] = st; return P

def symmetrize(P, F, UV, side, eps=1e-6):
    d = side * P[:, 0]; keep = (d[F] >= -eps).all(1); drop = (d[F] <= eps).all(1) & ~keep; mix = ~keep & ~drop
    NP = [P]; nF, nUV = [F[keep]], [UV[keep]]; cache = {}; n0 = len(P)
    def cut(i, j):
        key = (min(i, j), max(i, j))
        if key not in cache:
            t = d[i] / (d[i] - d[j]); q = P[i] + t * (P[j] - P[i]); q[0] = 0; NP.append(q[None]); cache[key] = n0 + len(cache)
        return cache[key]
    for f, uv in zip(F[mix], UV[mix]):
        poly = []
        for a in range(3):
            i, j = f[a], f[(a + 1) % 3]; ui, uj = uv[a], uv[(a + 1) % 3]
            if d[i] >= -eps: poly.append((i, ui))
            if (d[i] > eps and d[j] < -eps) or (d[i] < -eps and d[j] > eps):
                t = d[i] / (d[i] - d[j]); poly.append((cut(i, j), ui + t * (uj - ui)))
        for b in range(1, len(poly) - 1):
            nF.append(np.array([[poly[0][0], poly[b][0], poly[b + 1][0]]])); nUV.append(np.array([[poly[0][1], poly[b][1], poly[b + 1][1]]]))
    P = np.vstack(NP); F = np.vstack(nF); UV = np.vstack(nUV)
    on = np.abs(P[:, 0]) < 1e-4; P[on, 0] = 0; P[:, 0] = np.where(side * P[:, 0] < 0, 0, P[:, 0])
    M = P * [-1, 1, 1]; F2 = np.vstack([F, F[:, [0, 2, 1]] + len(P)]); UV2 = np.vstack([UV, UV[:, [0, 2, 1]]])
    P2, F2, ok = weld(np.vstack([P, M]), F2, 1e5); return P2, F2[ok], UV2[ok]

def main(u):
    cfg = json.load(open(R + u + '/cfg.json')); v2 = merged(cfg); W = WORK + u; rep = {}
    q = np.load(W + '/raw.npz'); P, F, ok = weld(q['V'].astype(float), q['F']); UV = q['UV'][ok]; F = F[ok]
    # stock structure (game -> blender frame)
    sw = stock.wheels(v2.get('stock_unit', u)) if v2.get('wheels', True) else []
    Sp, St, _, sc = stock.body_parts(u); wc = {w['comp'] for w in sw}
    Sb = np.vstack([Sp[np.unique(St[_ == c['id']])] for c in sc if c['id'] not in wc]) if sw else Sp
    Sb = Sb[:, [0, 2, 1]]
    # 1 Tripo axles + wheel removal
    ta = axles(P) if sw else []
    for a in ta: a['r'] = tyre_radius(P, a)
    rep['tripo_axles'] = ta
    if sw:
        kill = np.zeros(len(F), bool); C = P[F]
        for a in ta:
            xin = min(v[0] for v in a['sides'].values()) - v2.get('wheel_x_in', 0.06)
            inside = (np.hypot(C[..., 1] - a['y'], C[..., 2] - a['r']) < a['r'] * 1.04 + 0.01) & (np.abs(C[..., 0]) > xin)
            kill |= inside.all(1)
        for b in v2.get('clear', []):    # [xlo, ylo, zlo, xhi, yhi, zhi] on |x|
            c = C.mean(1); c = np.c_[np.abs(c[:, 0]), c[:, 1:]]; kill |= ((c >= b[:3]) & (c <= b[3:])).all(1)
        F, UV = F[~kill], UV[~kill]; rep['wheel_faces_deleted'] = int(kill.sum())
        # loose leftovers in the wheel volumes
        lab = comps(len(P), np.r_[F[:, 0], F[:, 1]], np.r_[F[:, 1], F[:, 2]]); fl = lab[F[:, 0]]; dead = np.zeros(len(F), bool)
        for a in ta:
            xin = min(v[0] for v in a['sides'].values()) - 0.15
            near = (np.hypot(P[:, 1] - a['y'], P[:, 2] - a['r']) < a['r'] * 1.25) & (np.abs(P[:, 0]) > xin)
            for k in np.unique(lab[np.unique(F[:, 0])]):
                vv = np.unique(F[fl == k])
                if near[vv].all(): dead |= fl == k
        F, UV = F[~dead], UV[~dead]; rep['loose_faces_deleted'] = int(dead.sum())
    P, F, UV = compact(P, F, UV)
    # 2 length warp: Tripo axles -> stock axles (body ends fixed)
    if sw:
        sz = sorted({round(w['z'], 3) for w in sw}); amap = v2.get('axle_map')    # list: stock target y per Tripo axle (front->rear sorted by y)
        ty = sorted(a['y'] for a in ta)
        if amap is None:
            if len(ty) == len(sz): amap = sz
            elif len(ty) == 2 and len(sz) == 3: amap = [(sz[0] + sz[1]) / 2, sz[2]]
            else: raise SystemExit('axle count Tripo %d stock %d: give v2.axle_map' % (len(ty), len(sz)))
        lo, hi = P[:, 1].min(), P[:, 1].max(); kx = [lo] + ty + [hi]; ky = [lo] + list(amap) + [hi]
        P[:, 1] = np.interp(P[:, 1], kx, ky); rep['warp'] = dict(knots_tripo=kx, knots_new=ky)
    # 3 bounded uniform width/height fit (no per-section stretch: keeps panels parallel)
    bins = np.linspace(Sb[:, 1].min(), Sb[:, 1].max(), 25); fx, fz = [], []
    for y0, y1 in zip(bins[:-1], bins[1:]):
        s = Sb[(Sb[:, 1] >= y0) & (Sb[:, 1] < y1)]; t = P[(P[:, 1] >= y0) & (P[:, 1] < y1)]
        if len(s) < 3 or len(t) < 20: continue
        fx.append(np.abs(s[:, 0]).max() / np.percentile(np.abs(t[:, 0]), 98)); fz.append(s[:, 2].max() / np.percentile(t[:, 2], 99))
    cx = v2.get('fx', float(np.clip(np.median(fx), 0.9, 1.1))); cz = v2.get('fz', float(np.clip(np.median(fz), 0.93, 1.07)))
    P[:, 0] *= cx; P[:, 2] *= cz; rep['fit_x_h'] = [cx, cz]
    if v2.get('h_warp'):    # v3: piecewise height warp [[raw z, new z], ...] (Ka-Chi: hull/deck raised to the stock height, turret less)
        k = np.array(v2['h_warp'], float); P[:, 2] = np.interp(P[:, 2], k[:, 0], k[:, 1]); rep['h_warp'] = k.tolist(); rep['fit_x_h_raw_median'] = [float(np.median(fx)), float(np.median(fz))]
    import importlib; HK = [importlib.import_module(m) for m in v2.get('hooks', [])]   # v4 hook: after_fit(u, P, F, UV, v2, rep) -> P, F, UV
    for h in HK:
        if hasattr(h, 'after_fit'): P, F, UV = h.after_fit(u, P, F, UV, v2, rep)
    # 4 straighten panels
    P = straighten(P, F, v2, rep)
    # 5 symmetrize
    rs = {s: roughness(P, F, s) for s in (-1, 1)}; side = v2.get('side', min(rs, key=rs.get)); rep['roughness'] = rs; rep['side'] = side
    P, F, UV = symmetrize(P, F, UV, side)
    P, F, UV = compact(P, F, UV)
    # v3: cut the Tripo running gear / spare tyre before decimation (budget goes to the kept body); boxes in game frame on |x|
    boxes = ([v2['tracks']['cut']] if v2.get('tracks') else []) + [s_['cut'] for s_ in v2.get('round', {}).get('spares', []) if s_.get('cut')]
    if boxes:
        C = P[F].mean(1); G = np.c_[np.abs(C[:, 0]), C[:, 2], C[:, 1]]; kill = np.zeros(len(F), bool)
        for b in boxes: b = np.asarray(b, float); kill |= ((G >= b[:3]) & (G <= b[3:])).all(1)
        F, UV = F[~kill], UV[~kill]; P, F, UV = compact(P, F, UV); rep['precut_tris'] = int(kill.sum())
    for h in HK:
        if hasattr(h, 'refine_end'): P, F, UV = h.refine_end(u, P, F, UV, v2, rep)
    rep['tris'] = len(F); rep['dims'] = (P.max(0) - P.min(0)).tolist()
    rep['stock_wheels_game'] = sw
    np.savez(W + '/refined.npz', V=P.astype(np.float32), F=F, UV=UV.astype(np.float32))
    json.dump(rep, open(W + '/refine.json', 'w'), indent=1, default=float)
    print('REFINE', u, json.dumps({k: rep[k] for k in ('fit_x_h', 'side', 'tris', 'straighten') if k in rep}), [round(a['y'], 2) for a in ta], [round(a['r'], 3) for a in ta])

if __name__ == '__main__': main(sys.argv[1])
