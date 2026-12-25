r"""Far LOD (MMOD LOD2 phase) with a HARD budget: python -B lod2_far.py <unit> [ratio=0.6]
 -> <PW_LOD2_DIR>/<unit>_LOD2.glb (+ <unit>_LOD2.json = every candidate tried + the chosen one)
Source = game/<unit>/<unit>_LOD0.glb (READ ONLY; LOD1 only as a second try). Re-uses Codex's pipeline (glb_collapse.py = models_1222/scripts/
lod2.py): GLB read/write, independent-set endpoint collapse with link condition + fold
rejection + cumulative travel limit, face corners keep their atlas UVs, nodes/materials/extras from the source, compare() = 6 orthographic
640 px views (coverage + IoU vs LOD0) and per-node open-edge length.
Why not Codex's simplify() as is (measured 23.12): it locks every open / non-manifold vertex. The pack's LOD0 is many sheets
(mig15bis body: 146 pieces, 4.8k open-edge vertices; flaps/ailerons/gear share their open edges with the body), so it stalls at
13-17k tris (> LOD1 12k) whatever the travel limit. Changes here:
 - the WHOLE unit is simplified as one mesh: positions welded across nodes/primitives (WELD), every face keeps its node/primitive
   label; open edges AND edges between two labels (node seams, e.g. flap cut-out in the wing) are "feature" edges;
 - a feature vertex (exactly 2 feature edges, not non-manifold, not within SEAM of another piece that is not welded to it) may only
   collapse ALONG its feature edge onto the other end; both sides of a node seam share the vertex, so the seam stays closed; open
   edges only get shorter (triangle inequality), never a new one. Codex's identical-boundary rule becomes "open length <= LOD0's",
   per node AND for the whole unit welded (as lod_check.py measures the MMOD);
 - cost = accumulated area-weighted plane quadrics of the original faces + feature-edge planes (Garland-Heckbert); interior edges may
   also place the kept vertex at the midpoint / QEM optimum; thin pieces (gear legs, fences, aerials) get heavier quadrics (thin_weights);
 - budget: unit total <= ratio x LOD1 tris, each node <= its LOD1 tris (when reachable); at most 4 % of the faces per pass (cheapest
   first over the whole unit; Codex spent the whole budget in pass 1); folded collapses are banned, not fatal;
 - travel-limit ladder (largest first, down while useful; coverage is not monotonic in it): among the candidates that pass (open length per node <= LOD0 +
   0.5 %, unit open length <= LOD0 + 1 %, no new open edges away from LOD0 rims (lod_check.new_open), 6 views coverage >= 98 % and IoU >= 96 %) and meet the budget, the best worst-view coverage
   wins; if none meets the budget, the cheapest passing candidate <= LOD1 tris is kept (json budget_met=false);
 - MODES (24.12, junk_cn stayed at 6-7k faces: its knotted ropes, 10k of the 20k faces, have edges shared by 3 faces at every knot, and Codex's rule
   locks both ends of such an edge). Tried in order until the budget is met, so a unit that met it before gets the same far LOD as before:
     plain     as above
     joints    vertices on edges with 3+ faces may collapse too, when their piece is closed (every edge has 2+ faces). A collapse that takes the c faces of
               its edge away joins edge pairs of a and b faces into one of a + b - 2 >= 2 faces, so a closed piece stays closed: no hole can appear
     small     joints + whole CLOSED pieces with a box diagonal <= PRUNE x extent are left out (a closed piece has no open edge)
   The 6 views and the open-edge tests above judge every candidate the same way."""
import sys, os, json, re, time
sys.dont_write_bytecode = True
import numpy as np
from pathlib import Path
from scipy.spatial import cKDTree
from scipy.sparse import coo_matrix
from scipy.sparse.csgraph import connected_components
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import lod_check, paths
import glb_collapse as cx

SRC = paths.PACK + 'game/'
DST = paths.LOD2
TMP = paths.TMP
LADDER = (0.004, 0.006, 0.008, 0.012, 0.018, 0.027, 0.04, 0.06)   # cumulative travel limit x model extent (Codex: 0.008, halved on failure)
WELD = lod_check.WELD   # x model extent: one position across nodes / near-coincident seams (= the MMOD check's weld; 2e-5 m let
                        # mig17f seams 0.02-0.5 mm apart drift open: unit open 50.9 -> 52.7)
SEAM = float(os.environ.get('PW_SEAM', 0.0005))   # x model extent: open-edge vertex this close to another, unwelded piece stays locked
THIN = float(os.environ.get('PW_THIN', 0.05)); WMAX = 30.0   # thin-piece weight (see thin_weights)
BW = float(os.environ.get('PW_BW', 4.0))                                       # feature plane weight
PLACE = os.environ.get('PW_LOD2_PLACE', '1') == '1'   # midpoint / QEM optimum placement on interior edges
MODES = tuple(os.environ.get('PW_LOD2_MODES', 'plain,joints,small').split(','))   # tried in order until the budget is met
PRUNE = 0.02   # x model extent (mode small)
OPEN_TOL = 0.005                                 # open length may exceed LOD0's by 0.5 % (float noise); a punched hole adds far more


def node_tris(path):
    doc, _, arrays = cx.read(Path(path))
    return {re.sub(r'_LOD\d$', '', nd['name']): sum(len(arrays[p['indices']]) // 3 for p in doc['meshes'][nd['mesh']]['primitives'])
            for nd in doc['nodes'] if 'mesh' in nd}


def components(n, f):
    r = np.r_[f[:, 0], f[:, 1], f[:, 2]]; c = np.r_[f[:, 1], f[:, 2], f[:, 0]]
    return connected_components(coo_matrix((np.ones(len(r)), (r, c)), shape=(n, n)), directed=False)[1]


def edge_info(f, lab, n):
    """unique edges, face count, feature flag (open or between two labels), plus per half-edge: edge id."""
    he = np.sort(f[:, [0, 1, 1, 2, 2, 0]].reshape(-1, 2), 1); key = he[:, 0] * n + he[:, 1]
    u, inv, cnt = np.unique(key, return_inverse=True, return_counts=True)
    hl = np.repeat(lab, 3); lo = np.full(len(u), 1 << 30); hi = np.full(len(u), -1)
    np.minimum.at(lo, inv, hl); np.maximum.at(hi, inv, hl)
    e = np.column_stack(divmod(u, n)); feat = (cnt == 1) | ((cnt == 2) & (lo != hi))
    return e, cnt, feat, inv


def seam_lock(x, f, eps):
    """open-edge vertices within eps of another connected piece (not welded to it) -> locked."""
    e, cnt, _, _ = edge_info(f, np.zeros(len(f), int), len(x)); b = e[cnt == 1]; lock = np.zeros(len(x), bool)
    if not len(b) or eps <= 0: return lock
    comp = components(len(x), f); used = np.unique(f)
    S = np.vstack([x[used], (x[b[:, 0]] + x[b[:, 1]]) / 2]); L = np.r_[comp[used], comp[b[:, 0]]]
    bv = np.unique(b); hits = cKDTree(S).query_ball_point(x[bv], eps)
    lock[bv] = [bool(np.any(L[h] != c)) for h, c in zip(hits, comp[bv])]
    return lock


def thin_weights(x, f, ext):
    """per-face quadric weight: pieces (connected components) that are thin across (gear legs, fences, aerials) lose silhouette
    pixels ~ error x length while QEM charges error^2 x area, so they are charged THIN x extent / (their middle PCA extent), clipped."""
    if THIN <= 0: return np.ones(len(f))
    comp = components(len(x), f); fc = comp[f[:, 0]]; w = np.ones(comp.max() + 1)
    order = np.argsort(comp); bounds = np.searchsorted(comp[order], np.arange(comp.max() + 2))
    for c in np.unique(fc):
        p = x[order[bounds[c]:bounds[c + 1]]]
        if len(p) < 3: continue
        q = p - p.mean(0); _, _, vt = np.linalg.svd(q, full_matrices=False); e = np.ptp(q @ vt.T, axis=0)
        w[c] = np.clip(THIN * ext / max(e[1], 1e-6), 1, WMAX)
    return w[fc]


def quadrics(x, f, lab, bw=None, fw=None):
    bw = BW if bw is None else bw
    fw = np.ones(len(f)) if fw is None else fw
    p = x[f]; n = np.cross(p[:, 1] - p[:, 0], p[:, 2] - p[:, 0]); a2 = np.linalg.norm(n, axis=1); nu = n / np.maximum(a2, 1e-30)[:, None]
    pl = np.c_[nu, -(nu * p[:, 0]).sum(1)]; K = np.zeros((len(x), 4, 4)); Kf = (fw * a2 / 2)[:, None, None] * pl[:, :, None] * pl[:, None, :]
    for col in f.T: np.add.at(K, col, Kf)
    _, _, feat, inv = edge_info(f, lab, len(x)); m = feat[inv]
    he = f[:, [0, 1, 1, 2, 2, 0]].reshape(-1, 2)[m]; fi = np.repeat(np.arange(len(f)), 3)[m]
    t = x[he[:, 1]] - x[he[:, 0]]; mm = np.cross(t, nu[fi]); mm /= np.maximum(np.linalg.norm(mm, axis=1), 1e-30)[:, None]
    pl = np.c_[mm, -(mm * x[he[:, 0]]).sum(1)]; Kb = (bw * fw[fi] * (t * t).sum(1))[:, None, None] * pl[:, :, None] * pl[:, None, :]
    for col in he.T: np.add.at(K, col, Kb)
    return K


def simplify(x, f, lab, total, ceil, floor, limit, lock, cap=0.04, passes=800, place=True, fw=None, joints=False):
    """Codex's independent-set collapse (link condition, tetra test, fold rejection, cumulative travel limit) on the joint labelled mesh.
    Cost = QEM. Interior edges (neither end on a feature / locked): the kept vertex may also move to the midpoint or the QEM optimum
    (cheapest of endpoint / midpoint / optimum); feature vertices only collapse ALONG their feature edge onto the other end.
    Budget: whole unit <= total, every label <= ceil (its LOD1 tris), never below floor; at most cap x faces per pass, so the
    cheapest collapses of the whole unit go first (Codex took the whole budget in one pass). Folded collapses are banned, not fatal.
    Returns (faces, source rows, positions)."""
    x = x.copy(); n = len(x); radius = np.zeros(n); rows = np.arange(len(f)); K = quadrics(x, f, lab, fw=fw)
    ceil, floor = np.asarray(ceil), np.asarray(floor); banned = np.zeros(0, np.int64)
    deg0 = np.linalg.norm(cx.normals(x[f]), axis=1) < 1e-14
    for _ in range(passes):
        fl = lab[rows]; cnt = np.bincount(fl, minlength=len(ceil))
        over = len(f) > total
        if not over and (cnt <= ceil).all(): break
        room = cnt - floor if over else np.maximum(cnt - np.maximum(ceil, floor), 0)
        want = min(max(16, int(cap * len(f))), len(f) - total if over else int(room.sum()))
        e, count, feat, _ = edge_info(f, fl, n)
        bad = lock.copy(); multi = e[count > 2]
        if joints and len(multi):   # only pieces with an open edge keep their 3+ face edges locked
            comp = components(n, f); opened = np.zeros(comp.max() + 1, bool); opened[comp[e[count == 1, 0]]] = True; multi = multi[opened[comp[multi[:, 0]]]]
        bad[multi] = True
        fdeg = np.bincount(e[feat].ravel(), minlength=n); fv = fdeg > 0; bad |= fv & (fdeg != 2)
        ee = np.vstack((e, e[:, ::-1])); cc = np.r_[count, count]; ft = np.r_[feat, feat]; a, b = ee.T
        ok = ~bad[a] & ((cc <= 2) | joints) & (~fv[a] | ft) & ~np.isin(a * n + b, banned)
        a, b, cc = a[ok], b[ok], cc[ok]
        if not len(a): break
        Q = K[a] + K[b]; free = place & ~fv[a] & ~fv[b] & ~bad[b]
        opts = [x[b], (x[a] + x[b]) / 2]
        lam = 1e-6 * np.trace(Q[:, :3, :3], axis1=1, axis2=2)[:, None, None] + 1e-12
        opts.append(np.linalg.solve(Q[:, :3, :3] + lam * np.eye(3), (-Q[:, :3, 3] + lam[:, :, 0] * opts[1])[:, :, None])[:, :, 0])
        costs = []
        for j, p in enumerate(opts):
            ph = np.c_[p, np.ones(len(p))]; c = np.einsum('ij,ijk,ik->i', ph, Q, ph)
            far = (np.linalg.norm(p - x[a], axis=1) + radius[a] > limit) | (np.linalg.norm(p - x[b], axis=1) + radius[b] > limit)
            if j: far |= ~free | (np.linalg.norm(p - opts[1], axis=1) > np.linalg.norm(x[a] - x[b], axis=1))
            costs.append(np.where(far, np.inf, c))
        costs = np.array(costs); pick = costs.argmin(0); cost = costs[pick, np.arange(len(a))]
        v = np.isfinite(cost); a, b, cc, cost, pick = a[v], b[v], cc[v], cost[v], pick[v]
        pos = np.stack(opts)[:, v][pick, np.arange(len(a))]
        if not len(a): break
        around = [[] for _ in range(n)]
        for i, face in enumerate(f.tolist()):
            for vv in face: around[vv].append(i)
        remap = np.arange(n); busy = np.zeros(n, bool); chosen = []; removed = 0; xn = x.copy()
        for k in (cost + 1e-12 * np.arange(len(cost))).argsort():
            u, w = a[k], b[k]
            if busy[u] or busy[w]: continue
            fu = f[around[u]]; on = [around[u][j] for j in np.flatnonzero((fu == w).any(1))]
            if any(room[fl[i]] <= 0 for i in on): continue
            ring = set(fu.ravel()); other = set(f[around[w]].ravel())
            if len(ring & other) != cc[k] + 2: continue
            if len(ring) == 4 and any(set(face) == ring - {u} for face in f[around[w]]): continue
            busy[list(ring | other)] = True; remap[u] = w; xn[w] = pos[k]; chosen.append((u, w)); removed += len(on)
            for i in on: room[fl[i]] -= 1
            if removed >= want: break
        if not chosen: break
        normal = cx.normals(x[f]); normal /= np.maximum(np.linalg.norm(normal, axis=1, keepdims=True), 1e-30)
        g = remap[f]; keep = (g[:, 0] != g[:, 1]) & (g[:, 1] != g[:, 2]) & (g[:, 0] != g[:, 2])
        touched = np.zeros(n, bool); cu, cw = np.array(chosen).T; touched[cu] = True; touched[cw] = True
        new = cx.normals(xn[g]); badf = keep & ~deg0 & touched[f].any(1) & ((normal * new).sum(1) <= .55 * np.linalg.norm(new, axis=1))
        hit = np.zeros(n, bool); hit[f[badf].ravel()] = True; rej = hit[cu] | hit[cw]
        banned = np.r_[banned, cu[rej] * n + cw[rej]]; remap[cu[rej]] = cu[rej]; xn[cw[rej]] = x[cw[rej]]
        if rej.all(): continue
        cu, cw = cu[~rej], cw[~rej]
        g = remap[f]; keep = (g[:, 0] != g[:, 1]) & (g[:, 1] != g[:, 2]) & (g[:, 0] != g[:, 2])
        radius[cw] = np.maximum(radius[cw] + np.linalg.norm(xn[cw] - x[cw], axis=1), radius[cu] + np.linalg.norm(xn[cw] - x[cu], axis=1))
        np.add.at(K, cw, K[cu]); x = xn
        f, rows, deg0 = g[keep], rows[keep], deg0[keep]
    return f, rows, x


def small_closed(x, f, size):
    """faces of the connected pieces that are closed (every edge has two faces) and whose bounding box diagonal is <= size"""
    comp = components(len(x), f); e, cnt, _, _ = edge_info(f, np.zeros(len(f), int), len(x)); n = comp.max() + 1
    opened = np.zeros(n, bool); opened[comp[e[cnt != 2, 0]]] = True; lo = np.full((n, 3), np.inf); hi = -lo; u = np.unique(f)
    np.minimum.at(lo, comp[u], x[u]); np.maximum.at(hi, comp[u], x[u]); diag = np.linalg.norm(np.where(np.isfinite(hi), hi - lo, np.inf), axis=1)
    return (~opened & (diag <= size))[comp[f[:, 0]]]


def candidate(src, ref, total, ceil, fraction, tmp, seam=SEAM, prune=0.0, joints=False):
    """src GLB (LOD0 or LOD1 of the pack) -> simplified GLB tmp; checked against ref (always LOD0)."""
    doc, blocks, arrays = cx.read(src)
    ref = cx.geometry(cx.read(ref))
    ext = np.ptp(cx.triangles(ref).reshape(-1, 3), axis=0).max(); limit = ext * fraction
    users = {}
    for nd in doc['nodes']:
        nd['name'] = re.sub(r'_LOD\d$', '', nd['name'])
        if 'mesh' in nd: users.setdefault(nd['mesh'], []).append(nd)
    assert all(len(v) == 1 for v in users.values()), 'mesh shared by nodes'
    jobs, X, F, LAB, CE, FL, o = [], [], [], [], [], [], 0
    for mi, mesh in enumerate(doc['meshes']):
        nd = users[mi][0]; nt = sum(len(arrays[p['indices']]) // 3 for p in mesh['primitives']); tr = np.array(nd.get('translation', [0, 0, 0]), float)
        for p in mesh['primitives']:
            f = arrays[p['indices']].reshape(-1, 3).astype(np.int64); x = arrays[p['attributes']['POSITION']].astype(float)
            jobs.append((p, f, tr)); X.append(x + tr); F.append(f + o); LAB.append(np.full(len(f), len(CE))); o += len(x)
            c = ceil[nd['name']] * len(f) / nt; CE.append(int(c)); FL.append(min(len(f), max(12, round(0.15 * c))))
    X = np.vstack(X); pr = cKDTree(X).query_pairs(WELD * ext, output_type='ndarray')
    _, cid = connected_components(coo_matrix((np.ones(len(pr)), (pr[:, 0], pr[:, 1])), shape=(len(X), len(X))), directed=False)
    _, first, cid = np.unique(cid, return_index=True, return_inverse=True); P = X[first]
    Fall = np.vstack(F); G0 = cid.ravel()[Fall]; LABall = np.concatenate(LAB)
    good = (G0[:, 0] != G0[:, 1]) & (G0[:, 1] != G0[:, 2]) & (G0[:, 0] != G0[:, 2])
    gi = np.flatnonzero(good); pruned = 0
    if prune > 0: s = small_closed(P, G0[gi], prune * ext); pruned = int(s.sum()); gi = gi[~s]
    lock = seam_lock(P, G0[gi], ext * seam)
    fw = thin_weights(P, G0[gi], ext)
    g, rows, P = simplify(P, G0[gi], LABall[gi], total, CE, FL, limit, lock, place=PLACE, fw=fw, joints=joints); rows = gi[rows]
    starts = np.cumsum([0] + [len(f) for _, f, _ in jobs])
    for j, (p, f, tr) in enumerate(jobs):
        sel = (rows >= starts[j]) & (rows < starts[j + 1]); fr_ = f[rows[sel] - starts[j]]; gg = g[sel]
        i = p['indices']; used, inv = np.unique(fr_, return_inverse=True)
        arrays[i] = inv.astype(arrays[i].dtype).reshape(-1, 1)
        for a in set(p['attributes'].values()): arrays[a] = arrays[a][used]
        pos = arrays[p['attributes']['POSITION']].copy(); pos[inv.reshape(-1, 3)] = P[gg] - tr; arrays[p['attributes']['POSITION']] = pos.astype(np.float32)
    for nd in doc['nodes']: nd['name'] += '_LOD2'
    cx.write(tmp, doc, blocks, arrays)
    test = cx.geometry(cx.read(tmp))
    check, _ = cx.compare(ref, test)
    lo, lt = check['open_length']
    # whole unit welded (as lod_check.py does on the MMOD): node seams that open up (e.g. LOD1's aileron / wing cut-out) count as holes
    uo = [lod_check.open_length(cx.triangles(g_), lod_check.WELD * ext)[0] for g_ in (ref, test)]; check['unit_open_length'] = uo
    nw = lod_check.new_open(*[lod_check.open_edges(cx.triangles(g_), lod_check.WELD * ext) for g_ in (ref, test)], lod_check.NEW_D * ext); check['new_open_length'] = nw
    check['ok'] = bool(lt <= lo * (1 + OPEN_TOL) + 1e-6 and uo[1] <= uo[0] * (1 + lod_check.OPEN_REL) + 1e-3 * ext and nw <= lod_check.NEW_MAX * ext and all(v['coverage'] >= .98 and v['iou'] >= .96 for v in check['views'].values()))
    check.update(fraction=fraction, max_displacement=float(limit), seam_eps=float(ext * seam), seam_locked=int(lock.sum()), prune=prune, pruned_tris=pruned, joints=joints, dropped_degenerate=int((~good).sum()),
                 node_tris={k[0]: int(len(f)) for k, (x, f) in test.items()},
                 worst_coverage=min(v['coverage'] for v in check['views'].values()), worst_iou=min(v['iou'] for v in check['views'].values()))
    return check


def main(u, ratio=0.6, sources=tuple(int(c) for c in os.environ.get('PW_LOD2_SRC', '01'))):
    """sources: pack LODs to start from, in order (default LOD0, then LOD1 only if LOD0 misses the budget). LOD1 is decimated per node, so its
    node seams (aileron / flap / wing cut-out) no longer meet: the whole-unit open-length test rejects it for the planes. Check always vs LOD0."""
    ref = Path(SRC + '%s/%s_LOD0.glb' % (u, u))
    l1 = node_tris(SRC + '%s/%s_LOD1.glb' % (u, u)); l0 = node_tris(ref)
    ceil = {k: l1.get(k, round(l0[k] * 0.4)) for k in l0}; lod1 = sum(l1.values()); budget = round(ratio * lod1)
    os.makedirs(DST, exist_ok=True); os.makedirs(TMP, exist_ok=True)
    tries = []
    cands = []
    for mode, sl in [(m, s) for m in MODES for s in sources]:
        src = Path(SRC + '%s/%s_LOD%d.glb' % (u, u, sl))
        for f in LADDER[::-1]:   # largest travel limit first (fewest tris); coverage is not monotonic in it, so go on down while useful
            tmp = Path(TMP + '%s_cand_%s_%d_%g.glb' % (u, mode, sl, f)); t0 = time.time()
            c = candidate(src, ref, budget, ceil, f, tmp, prune=PRUNE if mode == 'small' else 0.0, joints=mode != 'plain'); n = c['triangles'][1]; c['seconds'] = round(time.time() - t0, 1); c['source'] = str(src); c['mode'] = mode
            tries.append({kk: c[kk] for kk in ('source', 'mode', 'pruned_tris', 'fraction', 'triangles', 'ok', 'open_length', 'unit_open_length', 'worst_coverage', 'worst_iou', 'seconds')})
            print('%s %s (left out %d) src LOD%d f=%.4f tris %d (budget %d, LOD1 %d) ok=%s open %.2f/%.2f unit %.1f/%.1f cov=%.4f iou=%.4f %s seamlock %d %.0fs' % (
                u, mode, c['pruned_tris'], sl, f, n, budget, lod1, c['ok'], *c['open_length'], *c['unit_open_length'], c['worst_coverage'], c['worst_iou'],
                ' '.join('%s:%.3f' % (kk[:2], vv['coverage']) for kk, vv in c['views'].items() if kk in ('top', 'front', 'left')), c['seam_locked'], c['seconds']), flush=True)
            if c['ok'] and n <= lod1: cands.append((c, tmp))
            else: tmp.unlink(missing_ok=True)
            met_here = c['ok'] and n <= budget * 1.02
            if met_here and c['worst_coverage'] >= 0.985: break                      # good enough: stop
            if not met_here and n > budget * 1.02 and any(x['triangles'][1] <= budget * 1.02 for x, _ in cands): break   # smaller limits: heavier
            if c['ok'] and n > budget * 1.02: break                                   # passes but over budget: smaller limits only heavier
        if any(c['triangles'][1] <= budget * 1.02 for c, _ in cands): break   # budget met from this source: don't try the next
    met = [ct for ct in cands if ct[0]['triangles'][1] <= budget * 1.02]
    # budget met: the best silhouette among them; else the cheapest passing candidate (<= LOD1)
    pick = max(met, key=lambda ct: ct[0]['worst_coverage']) if met else min(cands, key=lambda ct: ct[0]['triangles'][1]) if cands else (None, None)
    best, best_path = pick
    for c, t in cands:
        if t != best_path: t.unlink(missing_ok=True)
    if best is None: raise SystemExit('%s: no passing candidate <= LOD1 tris: %s' % (u, tries))
    dst = Path(DST + '%s_LOD2.glb' % u); best_path.replace(dst)
    best.update(unit=u, ratio=ratio, budget=budget, lod0_tris=sum(l0.values()), lod1_tris=lod1, lod1_node_tris=l1, lod0_node_tris=l0,
                budget_met=bool(best['triangles'][1] <= budget * 1.02), reference=str(ref),
                builder='pw_polish tools/lod2_far.py (Codex models_1222/scripts/lod2.py loop + joint weld + QEM placement + feature-edge collapses)', tries=tries)
    json.dump(best, open(DST + '%s_LOD2.json' % u, 'w'), indent=1)
    print('CHOSEN %s far %d tris (LOD0 %d, LOD1 %d, budget %d, met %s) src %s f=%.4f cov %.4f iou %.4f open %.2f/%.2f' % (
        u, best['triangles'][1], best['lod0_tris'], lod1, budget, best['budget_met'], Path(best['source']).name, best['fraction'], best['worst_coverage'], best['worst_iou'], *best['open_length']), flush=True)


def budget_check(plant=False, ratio=0.6):
    """every unit's far LOD file against its budget (ratio x LOD1, 2 % tolerance as in main); --plant: the first unit counted with its LOD1 as far LOD"""
    bad = 0
    for u in paths.units():
        l1 = sum(node_tris(SRC + '%s/%s_LOD1.glb' % (u, u)).values()); far = l1 if plant else sum(node_tris(DST + '%s_LOD2.glb' % u).values()); over = far > round(ratio * l1) * 1.02; bad += over
        print('%s far %d tris, budget %d (%g x LOD1 %d): %s' % (u, far, round(ratio * l1), ratio, l1, 'OVER' if over else 'ok'))
        if plant: break
    return 1 if bad else 0


if __name__ == '__main__':
    if '--budget' in sys.argv: sys.exit(budget_check('--plant' in sys.argv))
    main(sys.argv[1], float(sys.argv[2]) if len(sys.argv) > 2 else 0.6)
