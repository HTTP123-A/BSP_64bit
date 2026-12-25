r"""Ship damage / wreck / section parts for a template with fizika groups and hull sections (stock Vampire: Bow, Mid, Mid2, Stern, Det1..5,
bridge-ep_fizika_00, bridge-roncs_fizika_00, bridge-fizika_00). Used by conv_ship.py (cfg item specs section / det / ep / roncs / fizika).

How the game uses the fizika items (exe 00937C90 + DetachPart 00934150, see notes_B.md): nodes whose name holds "fizika_NN" form damage group NN;
"ep_fizika" = intact part (drawn until the group is destroyed, then hidden), "roncs_fizika" = wreck (hidden + moved 1e5 away until then, shown after),
other "fizika_NN" = physics pieces (hidden; cloned and thrown as rigid bodies on destruction, need a ConvexObject).
Hull sections / Det are plain visual splits of the stock hull (no engine role; Vampire has no front/back break nodes).

Clips are exact (triangles split, new vertices interpolated and shared along the cut), so the pieces tile the source mesh:
  1 bridge   = body inside z0 <= z <= z1 and above the deck plane y = a + b z (cfg parts.bridge), plus the boxes parts.bridge.extra (mast
               spars reaching past the window) -> ep item (the intact bridge is cut OUT of the hull)
  2 Det_k    = rest above the band's deck line + det_h inside the template Det_k z band (box-mapped), whole triangles by centroid
               (no visible seam: Det and sections are always drawn together)                                 -> Det items (upper works per band)
  3 sections = rest cut at the template's section cut planes (box-mapped z)                                -> Bow / Mid / Mid2 / Stern
  T-junctions left by the local clips are closed afterwards (fix_tjunctions) so lod_check's welded open-edge length stays the source's.
  wreck  = the ep geometry minus the debris box, crushed (top lowered), leaning to port, dented, destroyed.dds triplanar UVs (like the stock wreck)
  debris = the ep LOD0 geometry inside the debris box (cfg parts.fizika_box), ConvexObject = the 26-DOP polytope around it (vertex-only form,
           as 1560 stock fizika pieces), item matrix identity like every stock piece (mesh in ship coordinates)."""
import struct
import numpy as np

EPS = 1e-6


# ------------------------------------------------------------------ mesh clipping
def compact(P, N, UV, T):
    if len(T) == 0: return dict(P=np.zeros((0, 3)), N=np.zeros((0, 3)), UV=np.zeros((0, 2)), T=np.zeros((0, 3), int))
    u, inv = np.unique(T, return_inverse=True)
    return dict(P=P[u], N=N[u], UV=UV[u], T=inv.reshape(-1, 3))


def _clip(m, s):
    P, N, UV, T = m['P'], m['N'], m['UV'], np.asarray(m['T'], int)
    s = np.where(np.abs(s) < EPS, 0.0, s); S = s[T]
    neg = S.max(1) <= 0; pos = (S.min(1) >= 0) & ~neg; cross = ~neg & ~pos
    Pn, Nn, Un = [P], [N], [UV]; nv = len(P); cache = {}; TN, TP = [T[neg]], [T[pos]]

    def ev(a, b):
        nonlocal nv
        k = (a, b) if a < b else (b, a)
        if k not in cache:
            i, j = k; t = s[i] / (s[i] - s[j])
            Pn.append((P[i] + t * (P[j] - P[i]))[None]); n = N[i] + t * (N[j] - N[i]); Nn.append((n / max(np.linalg.norm(n), 1e-9))[None])
            Un.append((UV[i] + t * (UV[j] - UV[i]))[None]); cache[k] = nv; nv += 1
        return cache[k]
    tn, tp = [], []
    for tri in T[cross]:
        pa, na = [], []
        for e in range(3):
            a, b = tri[e], tri[(e + 1) % 3]; sa, sb = s[a], s[b]
            if sa >= 0: pa.append(a)
            if sa <= 0: na.append(a)
            if (sa > 0 > sb) or (sa < 0 < sb): v = ev(a, b); pa.append(v); na.append(v)
        for poly, out in ((pa, tp), (na, tn)):
            for q in range(1, len(poly) - 1): out.append((poly[0], poly[q], poly[q + 1]))
    if tn: TN.append(np.array(tn, int))
    if tp: TP.append(np.array(tp, int))
    return np.vstack(Pn), np.vstack(Nn), np.vstack(Un), np.vstack(TN), np.vstack(TP)


def split(m, s):
    """m = dict(P, N, UV, T); s = signed distance per vertex. -> (part s <= 0, part s >= 0); crossing triangles are clipped exactly."""
    if len(m['T']) == 0: return m, m
    P2, N2, U2, TN, TP = _clip(m, s)
    return compact(P2, N2, U2, TN), compact(P2, N2, U2, TP)


def cut(m, s):
    """the whole mesh with every triangle clipped at s = 0 (one mesh: the new seam vertices are shared by both sides)"""
    if len(m['T']) == 0: return m
    P2, N2, U2, TN, TP = _clip(m, s)
    return dict(P=P2, N=N2, UV=U2, T=np.vstack([TN, TP]))


def pick(m, mask):
    return compact(m['P'], m['N'], m['UV'], np.asarray(m['T'], int)[mask])


def cat(parts):
    P, N, U, T, o = [], [], [], [], 0
    for d in parts:
        if d is None or len(d['T']) == 0: continue
        P.append(d['P']); N.append(d['N']); U.append(d['UV']); T.append(np.asarray(d['T'], int) + o); o += len(d['P'])
    if not P: return dict(P=np.zeros((0, 3)), N=np.zeros((0, 3)), UV=np.zeros((0, 2)), T=np.zeros((0, 3), int))
    return dict(P=np.vstack(P), N=np.vstack(N), UV=np.vstack(U), T=np.vstack(T))


def area(m):
    if len(m['T']) == 0: return 0.0
    V = m['P'][m['T']]; return float(0.5 * np.linalg.norm(np.cross(V[:, 1] - V[:, 0], V[:, 2] - V[:, 0]), axis=1).sum())


def zcut(m, z):
    """-> (z <= z, z >= z)"""
    return split(m, m['P'][:, 2] - z)


def above(m, a, b):
    """-> (below, above) the plane y = a + b z"""
    return split(m, m['P'][:, 1] - (a + b * m['P'][:, 2]))


def box_parts(m, lo, hi):
    """-> (outside, inside) of the axis-aligned box [lo, hi] (exact clip, 6 planes)"""
    outs, cur = [], m
    for ax in range(3):
        keep, o = split(cur, lo[ax] - cur['P'][:, ax]); outs.append(o); cur = keep          # keep: p >= lo
        keep, o = split(cur, cur['P'][:, ax] - hi[ax]); outs.append(o); cur = keep          # keep: p <= hi
    return cat(outs), cur


# ------------------------------------------------------------------ template analysis
def best_cut(zA, aA, zB, aB):
    """z that separates section A (higher z) from B (lower z) with the least misplaced triangle area (centroids)."""
    cand = np.unique(np.r_[zA, zB]); cand = cand[(cand >= np.percentile(zB, 5)) & (cand <= np.percentile(zA, 95))] if len(cand) > 2 else cand
    if len(cand) == 0: return float((np.median(zA) + np.median(zB)) / 2)
    oa = np.argsort(zA); ca = np.r_[0, np.cumsum(aA[oa])]; ob = np.argsort(zB); cb = np.r_[0, np.cumsum(aB[ob])]
    wrongA = ca[np.searchsorted(zA[oa], cand)]                 # A area below the cut
    wrongB = cb[-1] - cb[np.searchsorted(zB[ob], cand)]        # B area above the cut
    c = wrongA + wrongB; k = np.flatnonzero(c == c.min())
    return float(cand[k].mean())


def deck_line(m, z0, z1, wl=0.5, step=1.5):
    """(a, b) of y = a + b z: least-squares line through the lowest up-facing level (5th area percentile of up-facing triangles above
    waterline + wl) of the slices of [z0, z1] - the weather deck under the upper works."""
    V = m['P'][m['T']]; c = V.mean(1); n = np.cross(V[:, 1] - V[:, 0], V[:, 2] - V[:, 0]); a = 0.5 * np.linalg.norm(n, axis=1)
    up = (n[:, 1] > 0.85 * 2 * np.maximum(a, 1e-12)) & (c[:, 1] > wl)
    zs, ys = [], []
    for z in np.arange(z0, z1 + 1e-6, step):
        k = up & (c[:, 2] >= z - step / 2) & (c[:, 2] < z + step / 2)
        if a[k].sum() < 0.2: continue
        o = np.argsort(c[k, 1]); cw = np.cumsum(a[k][o]); y = c[k, 1][o][np.searchsorted(cw, 0.05 * cw[-1])]
        zs.append(z); ys.append(y)
    if len(zs) == 0: return float(np.percentile(c[:, 1], 50)), 0.0
    if len(zs) == 1: return float(ys[0]), 0.0
    b, a0 = np.polyfit(zs, ys, 1); b = float(np.clip(b, -0.08, 0.08)); a0 = float(np.median(np.array(ys) - b * np.array(zs)))   # sheer <= 8 %
    return a0, b


# ------------------------------------------------------------------ the split
def build(L, cut_sec, det_bands, bridge, fz_box, det_h=0.3):
    """L: [LOD0, LOD1, LOD2] body meshes (game frame). cut_sec: [(name, zlo, zhi)] hull sections; det_bands: [(name, zlo, zhi)];
    bridge: dict(z=[z0, z1], y=[y at z0, y at z1], extra=[[lo], [hi]]...). -> parts {name: [mesh per LOD]}, info.
    Exact clips only where a seam can show: the intact bridge (window z planes, deck plane, extra boxes) and the section z planes;
    Det = whole triangles by centroid (above the band's deck line + det_h; no new triangles). Then the T-junctions the local clips leave
    on the seams are closed (fix_tjunctions), so the welded pieces are as closed as the source."""
    z0, z1 = bridge['z']; y0, y1 = bridge['y']; b = (y1 - y0) / (z1 - z0); a = y0 - b * z0
    deck = {}
    zlo, zhi = L[0]['P'][:, 2].min(), L[0]['P'][:, 2].max()
    for nm, zl, zh in det_bands: deck[nm] = deck_line(L[0], max(zl, zlo), min(zh, zhi))
    info = dict(bridge_plane=[a, b], det_planes={k: [v[0] + det_h, v[1]] for k, v in deck.items()}, tjunctions=[])
    out = {}
    for l, m in enumerate(L):
        lo, mid = zcut(m, z0); midd, hi = zcut(mid, z1); rest_b, ep = above(midd, a, b); rest = cat([lo, rest_b, hi])
        for blo, bhi in bridge.get('extra', []):   # masts / spars / yards of the bridge reaching past the window (else left floating)
            rest, inside = box_parts(rest, np.asarray(blo, float), np.asarray(bhi, float)); ep = cat([ep, inside])
        parts = {'ep': ep}
        c = rest['P'][rest['T']].mean(1); free = np.ones(len(c), bool)
        for nm, zl, zh in det_bands:
            da, db = deck[nm]; k = free & (c[:, 2] > zl) & (c[:, 2] <= zh) & (c[:, 1] > da + det_h + db * c[:, 2])
            parts[nm] = pick(rest, k); free &= ~k
        rest = pick(rest, free)
        for nm, zl, zh in cut_sec:
            _, t = zcut(rest, zl); parts[nm], _ = zcut(t, zh)
        parts, n = fix_tjunctions(parts); info['tjunctions'].append(n)
        for k, v in parts.items(): out.setdefault(k, []).append(v)
    return out, info


def fix_tjunctions(parts, tol=1e-4):
    """close T-junctions between/inside the pieces: a welded vertex lying inside an open (one-face) edge of another triangle splits that
    triangle (fan from the opposite corner, attributes interpolated along the edge). -> (parts, number of splits)"""
    from scipy.spatial import cKDTree
    names = [k for k in parts if len(parts[k]['T'])]
    P = np.vstack([parts[k]['P'] for k in names]); off = np.cumsum([0] + [len(parts[k]['P']) for k in names])
    T = np.vstack([np.asarray(parts[k]['T'], int) + off[i] for i, k in enumerate(names)])
    owner = np.concatenate([[i] * len(parts[k]['T']) for i, k in enumerate(names)]); toff = np.cumsum([0] + [len(parts[k]['T']) for k in names])
    q = np.round(P / tol).astype(np.int64); _, wid = np.unique(q, axis=0, return_inverse=True); wid = wid.ravel()
    W = wid[T]; e = np.sort(np.stack([W[:, [0, 1]], W[:, [1, 2]], W[:, [2, 0]]], 1).reshape(-1, 2), 1)
    n = wid.max() + 1; key = e[:, 0] * n + e[:, 1]; uk, inv, cnt = np.unique(key, return_inverse=True, return_counts=True)
    bd = np.flatnonzero(cnt[inv] == 1)                        # open edge slots (triangle*3 + edge)
    if not len(bd): return parts, 0
    first = np.zeros(n, int); first[wid] = np.arange(len(wid)); WP = P[first]
    bverts = np.unique(e[bd].ravel()); tree = cKDTree(WP[bverts])
    splits = {}
    for slot in bd:
        t, k = divmod(slot, 3); i, j = T[t, k], T[t, (k + 1) % 3]; A, B = P[i], P[j]; d = B - A; L2 = d @ d
        if L2 < 1e-12: continue
        for v in tree.query_ball_point((A + B) / 2, np.sqrt(L2) / 2 + tol):
            w = bverts[v]
            if w in (wid[i], wid[j]): continue
            x = WP[w]; u = (x - A) @ d / L2
            if u <= 1e-4 or u >= 1 - 1e-4 or np.linalg.norm(A + u * d - x) > tol: continue
            splits.setdefault(t, {}).setdefault(k, []).append(u)
    if not splits: return parts, 0
    new = {}
    for pi, nm in enumerate(names):
        m = parts[nm]; Pm, Nm, Um, Tm = [m['P']], [m['N']], [m['UV']], np.asarray(m['T'], int); nv = len(m['P']); keep = np.ones(len(Tm), bool); add = []
        for t in sorted(x for x in splits if owner[x] == pi):
            lt = t - toff[pi]; tri = list(Tm[lt]); keep[lt] = False
            poly = []
            for k in range(3):
                i, j = tri[k], tri[(k + 1) % 3]; poly.append(i)
                for u in sorted(set(splits[t].get(k, []))):
                    Pm.append((m['P'][i] + u * (m['P'][j] - m['P'][i]))[None]); nn = m['N'][i] + u * (m['N'][j] - m['N'][i])
                    Nm.append((nn / max(np.linalg.norm(nn), 1e-9))[None]); Um.append((m['UV'][i] + u * (m['UV'][j] - m['UV'][i]))[None]); poly.append(nv); nv += 1
            # fan from a corner that is not on a split edge's interior: triangulate the convex polygon by ear from each original corner
            k0 = next((k for k in range(3) if not splits[t].get(k) and not splits[t].get((k + 2) % 3)), None)
            if k0 is None:   # every corner touches a split edge: centre fan
                c = len(poly); Pm.append(np.mean([np.vstack(Pm)[p] for p in poly], 0)[None]); Nm.append(np.vstack(Nm)[poly[0]][None])
                Um.append(np.mean([np.vstack(Um)[p] for p in poly], 0)[None]); ci = nv; nv += 1
                add += [(poly[q], poly[(q + 1) % c], ci) for q in range(c)]
            else:
                st = poly.index(tri[k0]); r = poly[st:] + poly[:st]
                # r[0] = corner k0 whose two edges are unsplit: its opposite edge holds the split points -> fan from r[0]
                add += [(r[0], r[q], r[q + 1]) for q in range(1, len(r) - 1)]
        if len(add) or not keep.all():
            new[nm] = dict(P=np.vstack(Pm), N=np.vstack(Nm), UV=np.vstack(Um), T=np.vstack([Tm[keep]] + ([np.array(add, int)] if add else [])))
    out = dict(parts); out.update(new)
    return out, sum(len(v2) for v in splits.values() for v2 in v.values())


def debris(ep0, fz_box):
    """physics piece = ep LOD0 inside the box"""
    return box_parts(ep0, np.asarray(fz_box[0], float), np.asarray(fz_box[1], float))[1]


# ------------------------------------------------------------------ wreck
def _field(P, amp, seed=7):
    r = np.random.RandomState(seed); D = np.zeros_like(P)
    for _ in range(5):
        k = r.normal(size=(3, 3)) * 0.9; ph = r.uniform(0, 6.283, 3)
        D += np.sin(P @ k + ph) * amp / 5 * 2
    return D


def vnormals(P, T):
    V = P[T]; fn = np.cross(V[:, 1] - V[:, 0], V[:, 2] - V[:, 0]); N = np.zeros_like(P)
    for k in range(3): np.add.at(N, T[:, k], fn)
    return N / np.maximum(np.linalg.norm(N, axis=1, keepdims=True), 1e-9)


def wreck(ep, plane, H, fz_box, uv_scale=5.0, lean=0.22):
    """crushed / leaning / dented copy of the intact part (top lowered to 65 %, leans to port by up to `lean` of its height, pitched aft,
    smooth dents up to 0.15 m that fade to 0 at the deck so the base stays on the deck), without the debris box; triplanar UVs for destroyed.dds."""
    m = box_parts(ep, np.asarray(fz_box[0], float), np.asarray(fz_box[1], float))[0] if fz_box is not None else ep
    if len(m['T']) == 0: return m
    a, b = plane; P = m['P'].copy(); h = np.maximum(P[:, 1] - (a + b * P[:, 2]), 0); r = np.clip(h / max(H, 1e-3), 0, 1.5)
    P[:, 1] = (a + b * P[:, 2]) + h * (1 - 0.35 * r)
    P[:, 0] += -lean * H * r ** 2
    P[:, 2] += -0.06 * H * r ** 2
    P += _field(m['P'], 0.15) * np.clip(h / 1.0, 0, 1)[:, None]
    T = np.asarray(m['T'], int); N = vnormals(P, T)
    ax = np.abs(N).argmax(1); UV = np.where(ax[:, None] == 0, P[:, [2, 1]], np.where(ax[:, None] == 1, P[:, [0, 2]], P[:, [0, 1]])) / uv_scale
    return dict(P=P, N=N, UV=UV, T=T)


# ------------------------------------------------------------------ ConvexObject (vertex-only form)
def kdop_vertices(P):
    """vertices of the 26-DOP (axes, edge and corner diagonals) around the points: a convex polytope that encloses them."""
    from scipy.spatial import HalfspaceIntersection
    D = []
    for i in (-1, 0, 1):
        for j in (-1, 0, 1):
            for k in (-1, 0, 1):
                if i or j or k: D.append((i, j, k))
    D = np.array(D, float); D /= np.linalg.norm(D, axis=1, keepdims=True)
    off = (P @ D.T).max(0) + 1e-3
    c = P.mean(0)
    try:
        hs = HalfspaceIntersection(np.c_[D, -off], c).intersections
    except Exception:
        lo, hi = P.min(0) - 1e-3, P.max(0) + 1e-3; hs = np.array([[x, y, z] for x in (lo[0], hi[0]) for y in (lo[1], hi[1]) for z in (lo[2], hi[2])])
    q = np.unique(np.round(hs, 4), axis=0); return q


def convex_chunk_data(P, version):
    """ConvexObject payload, vertex-only form: [u32 0 if version >= 12] nv, nv x (f3, 0, 0, 0), nf 0, ne 0, nd 0"""
    out = struct.pack('<I', 0) if version >= 12 else b''
    out += struct.pack('<I', len(P))
    for p in P: out += struct.pack('<3f', *p) + struct.pack('<3I', 0, 0, 0)
    return out + struct.pack('<3I', 0, 0, 0)


def convex_points(data, version):
    o = 4 if version >= 12 else 0; nv = struct.unpack_from('<I', data, o)[0]; o += 4; out = []
    for _ in range(nv):
        out.append(struct.unpack_from('<3f', data, o)); o += 12
        for _ in range(3): n = struct.unpack_from('<I', data, o)[0]; o += 4 + 4 * n
    return np.array(out)
