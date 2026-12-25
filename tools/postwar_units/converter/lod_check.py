r"""Far-LOD check on the MMOD itself (fault kind 23.12: "far LOD of the MMOD has holes or costs more than LOD1").
python -B lod_check.py <model.mmod> [--json out.json] [--png sheet.png]      exit 0 = PASS, 1 = FAIL
python -B lod_check.py <model.mmod> --plant hole|copy <planted.mmod>          writes a planted copy (then check it: must FAIL = CAUGHT)
Decodes every drawn mesh (mmodio.mesh_parts / decode_stream, item world matrices; items skipped like m2obj: damage/interior/lod4/
rotor/crew subsets). LOD phase index 0 = LOD0, 1 = LOD1, 2 = far; meshes without LODPhases count in every LOD. Per unit:
 - open boundary: all items welded together (positions within WELD x extent: vertex streams are 16-bit quantised per stream), edges
   with one face; far open length <= LOD0's x 1.01 + 0.001 x extent (the far LOD may close/shorten open edges, never add any), and
   far open edges farther than NEW_D x extent from every LOD0 open edge (= a new hole) total <= NEW_MAX x extent;
 - 6 orthographic views (+-X, +-Y, +-Z, 640 px, LOD0 framing, numpy scanline rasteriser like Codex's lod2.py compare()):
   coverage (LOD0 pixels also in far) >= 98 % and IoU >= 96 % in every view;
 - far tris <= LOD1 tris (unit total)."""
import sys, os, json, struct, copy
import numpy as np
from scipy.spatial import cKDTree
from scipy.sparse import coo_matrix
from scipy.sparse.csgraph import connected_components
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import mmodio
from m2obj import notes

SKIP_NAME = (':lod 4', ':layer', 'lod4', 'roncs', 'damaged', 'belso', 'cockpitin', 'interior', 'dead', 'spin', 'dam')
SKIP_NOTE = ('rotor_still_dam', 'rotor', 'belsocockpit', 'damage2')
WELD = 5e-5; COV, IOU, OPEN_REL = 0.98, 0.96, 0.01; SIZE = 640
NEW_D, NEW_MAX = 0.01, 0.02   # x extent: a far open edge > NEW_D from all LOD0 open edges is new; more than NEW_MAX of them = hole


def lod_tris(path):
    """-> {lod: [(item name, world triangles (k,3,3))]} for lod 0, 1, 2 (+ per-item info)."""
    m = mmodio.Model(path); out = {0: [], 1: [], 2: []}
    for it in m.items:
        nm = it['name'].lower(); ns = notes(m, it)
        if any(k in nm for k in SKIP_NAME) or any(n in SKIP_NOTE or n.startswith('roncs') for n in ns): continue
        for r in it['res']:
            c = m.resources[r]
            if c.name.lower() not in ('mesh', 'matrixindexedmesh'): continue
            st, idx, subs, lods, wm = mmodio.mesh_parts(c)
            sets = {l: range(lods[l][2], lods[l][3] + 1) if l < len(lods) else range(0) for l in range(3)} if lods else {l: range(len(subs)) for l in range(3)}
            cache = {}
            for l, rng in sets.items():
                for si in rng:
                    s = subs[si]
                    if s['shader'].lower().startswith('soldiers'): continue
                    if s['stream'] not in cache:
                        _, a, _, _ = mmodio.decode_stream(*st[s['stream']]); P = a['p'][:, :3]
                        cache[s['stream']] = P if c.name.lower() == 'matrixindexedmesh' else mmodio.xf(P, it['w'])[:, :3]
                    T = idx[s['i0']:s['i0'] + 3 * s['tc']].reshape(-1, 3).astype(int)
                    if len(T): out[l].append((it['name'], cache[s['stream']][T]))
    return out


def tri_all(lst):
    return np.concatenate([t for _, t in lst]) if lst else np.zeros((0, 3, 3))


def open_edges(t, tol):
    """welded open edges -> (k, 2, 3) end points"""
    p = t.reshape(-1, 3); pr = cKDTree(p).query_pairs(tol, output_type='ndarray')
    _, cid = connected_components(coo_matrix((np.ones(len(pr)), (pr[:, 0], pr[:, 1])), shape=(len(p), len(p))), directed=False)
    f = cid.reshape(-1, 3); f = f[(f[:, 0] != f[:, 1]) & (f[:, 1] != f[:, 2]) & (f[:, 0] != f[:, 2])]
    e = np.sort(f[:, [0, 1, 1, 2, 2, 0]].reshape(-1, 2), 1); n = cid.max() + 1
    key, cnt = np.unique(e[:, 0] * n + e[:, 1], return_counts=True); b = np.column_stack(divmod(key[cnt == 1], n))
    _, first = np.unique(cid, return_index=True); return p[first][b]


def new_open(e0, e2, d):
    """length of far open edges whose midpoint is farther than d from every LOD0 open edge (sampled every d/4): a hole the far LOD
    added. Far open edges are chords between LOD0 open-edge vertices of the same rim (lod2_far.py), so they stay within d of it."""
    if not len(e2): return 0.0
    if not len(e0): return float(np.linalg.norm(e2[:, 0] - e2[:, 1], axis=1).sum())
    L = np.linalg.norm(e0[:, 1] - e0[:, 0], axis=1); k = np.maximum(1, np.ceil(L / (d / 4)).astype(int)); i = np.repeat(np.arange(len(e0)), k + 1)
    s = np.concatenate([np.linspace(0, 1, kk + 1) for kk in k])[:, None]; S = e0[i, 0] + (e0[i, 1] - e0[i, 0]) * s
    dist, _ = cKDTree(S).query(e2.mean(1)); far = dist > d
    return float(np.linalg.norm(e2[far, 0] - e2[far, 1], axis=1).sum())


def open_length(t, tol):
    p = t.reshape(-1, 3); pr = cKDTree(p).query_pairs(tol, output_type='ndarray')
    _, cid = connected_components(coo_matrix((np.ones(len(pr)), (pr[:, 0], pr[:, 1])), shape=(len(p), len(p))), directed=False)
    f = cid.reshape(-1, 3); f = f[(f[:, 0] != f[:, 1]) & (f[:, 1] != f[:, 2]) & (f[:, 0] != f[:, 2])]
    e = np.sort(f[:, [0, 1, 1, 2, 2, 0]].reshape(-1, 2), 1); n = cid.max() + 1
    key, cnt = np.unique(e[:, 0] * n + e[:, 1], return_counts=True); b = np.column_stack(divmod(key[cnt == 1], n))
    _, first = np.unique(cid, return_index=True); P = p[first]
    return float(np.linalg.norm(P[b[:, 0]] - P[b[:, 1]], axis=1).sum()), len(b)


def mask(t, size):
    """Codex's scanline rasteriser (models_1222/scripts/lod2.py mask): pixel-centre spans between paired edge crossings."""
    a = t.reshape(-1, 2); b = t[:, [1, 2, 0]].reshape(-1, 2)
    lo = np.clip(np.ceil(np.minimum(a[:, 1], b[:, 1])), 0, size).astype(int); hi = np.clip(np.ceil(np.maximum(a[:, 1], b[:, 1])), 0, size).astype(int)
    count = hi - lo; idx = np.repeat(np.arange(len(a)), count)
    y = np.arange(len(idx)) + (lo - count.cumsum() + count)[idx]; delta = b[idx] - a[idx]
    x = a[idx, 0] + (y - a[idx, 1]) * delta[:, 0] / delta[:, 1]
    order = np.lexsort((x, y, idx // 3)); x = np.clip(np.ceil(x[order]), 0, size).astype(int)
    diff = np.zeros((size, size + 1), np.int32)
    np.add.at(diff, (y[order[::2]], x[::2]), 1); np.add.at(diff, (y[order[1::2]], x[1::2]), -1)
    return diff[:, :size].cumsum(1) != 0


VIEWS = (('top', (0, 2), 1), ('bottom', (0, 2), -1), ('front', (0, 1), 1), ('back', (0, 1), -1), ('left', (2, 1), 1), ('right', (2, 1), -1))


def views(a, b, size=SIZE):
    res, pics = {}, {}
    for label, axes, sgn in VIEWS:
        p = a[:, :, axes]; low, high = p.min((0, 1)), p.max((0, 1)); scale = (size - 8) / (high - low).max(); flip = np.array([sgn, -1.0])
        proj = lambda t: mask((t[:, :, axes] - (low + high) / 2) * scale * flip + (size - 1) / 2, size)
        m, n = proj(a), proj(b)
        res[label] = dict(coverage=float((m & n).sum() / m.sum()), iou=float((m & n).sum() / (m | n).sum())); pics[label] = (m, n)
    return res, pics


def check(path):
    L = lod_tris(path); t0, t1, t2 = (tri_all(L[l]) for l in range(3))
    ext = float(np.ptp(t0.reshape(-1, 3), axis=0).max()); tol = WELD * ext
    o0, n0 = open_length(t0, tol); o2, n2 = open_length(t2, tol)
    nw = new_open(open_edges(t0, tol), open_edges(t2, tol), NEW_D * ext) if len(t2) else 0.0
    v, pics = views(t0, t2) if len(t2) else ({k: dict(coverage=0.0, iou=0.0) for k, _, _ in VIEWS}, {})
    r = dict(mmod=str(path), tris=[len(t0), len(t1), len(t2)], open_length=[round(o0, 3), round(o2, 3)], open_edges=[n0, n2], new_open_length=round(nw, 3), extent=round(ext, 3),
             views={k: {kk: round(vv, 5) for kk, vv in x.items()} for k, x in v.items()})
    r['worst_coverage'] = min(x['coverage'] for x in v.values()); r['worst_iou'] = min(x['iou'] for x in v.values())
    fails = []
    if o2 > o0 * (1 + OPEN_REL) + 1e-3 * ext: fails.append('far LOD open edges %.2f > LOD0 %.2f (hole)' % (o2, o0))
    if nw > NEW_MAX * ext: fails.append('far LOD has %.2f of NEW open edges away from LOD0 rims (hole; limit %.2f)' % (nw, NEW_MAX * ext))
    for k, x in v.items():
        if x['coverage'] < COV or x['iou'] < IOU: fails.append('%s coverage %.4f iou %.4f' % (k, x['coverage'], x['iou']))
    if len(t2) > len(t1): fails.append('far tris %d > LOD1 %d' % (len(t2), len(t1)))
    if not len(t2): fails.append('no far LOD')
    r['fails'] = fails; r['RESULT'] = 'PASS' if not fails else 'FAIL'
    per = {}
    for l in range(3):
        for nm, t in L[l]: per.setdefault(nm, [0, 0, 0])[l] += len(t)
    r['items'] = per
    return r, pics


def plant(path, kind, out):
    """hole: degenerate (= removed) a band of far-LOD triangles across the left wing (planes) / the hull middle (ships);
    copy: far phase points at the LOD0 subsets (far LOD = LOD0 copy, over budget)."""
    m = mmodio.Model(path); root = m.root; done = []
    order = sorted(range(len(m.items)), key=lambda i: ('wingl' not in m.items[i]['name'].lower(), -len(m.items[i]['res'])))
    for i in order:
        it = m.items[i]
        for r in it['res']:
            c = m.resources[r]
            if c.name.lower() not in ('mesh', 'matrixindexedmesh'): continue
            st, idx, subs, lods, wm = mmodio.mesh_parts(c)
            if len(lods) < 3: continue
            if kind == 'copy':
                lp = c.one('LODPhases'); d = bytearray(lp.data); f, t, a, b = struct.unpack_from('<ffII', d, 4 + 32)
                struct.pack_into('<ffII', d, 4 + 32, f, t, lods[0][2], lods[0][3]); lp.data = bytes(d); done.append(it['name'])
            elif kind == 'hole' and not done:
                ind = c.one('Indices'); cnt, code = struct.unpack_from('<II', ind.data, 0); arr = idx.copy()
                for si in range(lods[2][2], lods[2][3] + 1):
                    s = subs[si]; _, a, _, _ = mmodio.decode_stream(*st[s['stream']])
                    P = a['p'][:, :3] if c.name.lower() == 'matrixindexedmesh' else mmodio.xf(a['p'][:, :3], it['w'])[:, :3]
                    T = arr[s['i0']:s['i0'] + 3 * s['tc']].reshape(-1, 3).astype(int); cen = P[T].mean(1)
                    ax = 0 if 'wing' in it['name'].lower() else 2; lo, hi = np.quantile(cen[:, ax], [0.45, 0.6])
                    band = (cen[:, ax] > lo) & (cen[:, ax] < hi); T[band] = T[band][:, :1]
                    arr[s['i0']:s['i0'] + 3 * s['tc']] = T.ravel()
                    done.append('%s: %d of %d far tris' % (it['name'], band.sum(), len(T)))
                ind.data = ind.data[:8] + arr.astype(arr.dtype).tobytes()
    mmodio.save(out, root)
    return done


if __name__ == '__main__':
    a = sys.argv
    if '--plant' in a:
        k = a.index('--plant'); print('PLANTED', a[k + 1], plant(a[1], a[k + 1], a[k + 2])); sys.exit(0)
    r, pics = check(a[1])
    if '--json' in a: json.dump(r, open(a[a.index('--json') + 1], 'w'), indent=1)
    print('%s far LOD: tris LOD0/LOD1/far %s  open LOD0/far %s new %.2f  worst coverage %.4f iou %.4f  %s' % (
        r['RESULT'], r['tris'], r['open_length'], r['new_open_length'], r['worst_coverage'], r['worst_iou'], '; '.join(r['fails'])))
    sys.exit(0 if r['RESULT'] == 'PASS' else 1)
