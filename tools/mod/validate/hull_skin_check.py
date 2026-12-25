r"""Hull skin check for ship MMODs (23.12 B20.11: DDG-173 Kongo showed a long dark wedge on the hull side = a MISSING triangle,
the game culls back faces so the inside of the ship shows through).
python -B hull_skin_check.py <model.mmod>... [--json out.json] [--fix out.mmod] [--plant]        exit 0 = PASS, 1 = FAIL

Per mesh item and per LOD (every LOD is its own stream + subsets) the triangles are welded by position (5 mm) and:
 H holes     (vertical skin only, and the view into the hole ends on a back face or nothing = see-through; recesses with a floor are listed as deck_openings, info; planar loops open to the sky are listed as deck_openings, info) boundary loops of the welded mesh that are a directed cycle of <= 12 vertices (the signature of a missing triangle: every
             boundary edge is used once, all in the same sense around the loop) with area >= 1 m2, an edge >= 3 m and thin (edge^2/area >= 10) or area >= 8 m2 (a missing hull triangle is large and long;
             windows, hatches and 3 cm seam cracks are not holes), and the ray from its centre along the neighbours' outward normal leaves the
             ship (a hole you can see through from outside).  
 F flipped   (WARN) triangles of >= 0.5 m2 whose winding disagrees with their vertex normals AND whose face-normal ray is blocked while the
             opposite ray escapes: front side looks into the ship, back (culled) side looks out. Several ships ship such interior shells, so this
             only warns.
 C coplanar  two triangles of the same facing that overlap within 3 mm of one plane (z-fight / shimmer), total overlap >= 30 m2 FAIL, >= 2 WARN
             (opposite facing = a closed double skin, fine).  Found with sample points on every triangle >= 0.3 m2.
 D dark uv   hull-side triangles >= 2 m2 (normal near horizontal, below 35 % of the ship's height: not windows) whose texel is < 35 % of the item's median side texel and < 70 grey
             while the median is >= 100: the UV island lands on a dark atlas area (boot topping bands below y 3.2 m are skipped). FAIL only for a texel < 20 on a
             triangle >= 10 m2, else WARN.
--fix writes a copy with every thin planar hole (<= 6 vertices, edge^2/area >= 10: slivers and wedges, never openings) filled; --close-at x,y,z,r additionally closes real openings into a void (flat closing face, winding from the hole's boundary) (new indices only, same vertices, appended to the subset of the
neighbouring triangle; later subsets' first index moves).  --plant runs the four self tests on the first mesh item with a big hull skin.
Skipped like the other model tools: damage/wreck/physics debris (roncs, fizika, dead), LOD4 dummy, matrix indexed meshes."""
import sys, os, json, struct, argparse
import numpy as np
from scipy.spatial import cKDTree
from scipy.sparse import coo_matrix
from scipy.sparse.csgraph import connected_components

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import mmodio

WELD = 0.005
SKIP = ("roncs", "fizika", "dead", "lod4", "interior", "cockpitin")
TEXDIR = os.environ.get("BSP_TEXDIR", r"C:\BSP\BSP_Source\out\game\models\textures")


def lod_ranges(subs, lods):
    if not lods:
        return [(0, list(range(len(subs))))]
    return [(k, list(range(l[2], l[3] + 1))) for k, l in enumerate(lods)]


class Skin:
    """one LOD of one mesh item: triangles in world space + stream vertex attributes"""

    def __init__(self, P, N, U, T, sub_of_tri, tex):
        self.P, self.N, self.U, self.T, self.sub, self.tex = P, N, U, T, sub_of_tri, tex
        q = cKDTree(P)
        pairs = q.query_pairs(WELD, output_type="ndarray")
        g = coo_matrix((np.ones(len(pairs)), (pairs[:, 0], pairs[:, 1])), shape=(len(P), len(P)))
        _, self.w = connected_components(g, directed=False)
        self.nw = self.w.max() + 1 if len(P) else 0
        self.Tw = self.w[T]
        p = P[T]
        c = np.cross(p[:, 1] - p[:, 0], p[:, 2] - p[:, 0])
        ln = np.linalg.norm(c, axis=1)
        self.area = ln / 2
        self.fn = c / np.maximum(ln, 1e-12)[:, None]
        self.Pw = np.zeros((self.nw, 3))
        self.Pw[self.w] = P


def item_skins(m, it, resname_ok=True):
    out = []
    for r in it["res"]:
        c = m.resources[r]
        if c.name.lower() != "mesh":
            continue
        st, idx, subs, lods, _ = mmodio.mesh_parts(c)
        cache = {}
        for lk, sl in lod_ranges(subs, lods):
            by = {}
            for si in sl:
                by.setdefault(subs[si]["stream"], []).append(si)
            for sid, sis in by.items():
                if sid not in cache:
                    _, a, rw, tr = mmodio.decode_stream(*st[sid])
                    cache[sid] = (a, tr, rw)
                a, tr, _ = cache[sid]
                P = mmodio.xf(a["p"][:, :3], it["w"])[:, :3]
                Nn = (a["n"][:, :3] if tr is not None else a["n"][:, :3] * 2 - 1) if "n" in a else np.zeros_like(P)
                Nn = Nn @ it["w"][:3, :3]
                U = a["u0"][:, :2]
                Ts, ss = [], []
                for si in sis:
                    s = subs[si]
                    t = idx[s["i0"]:s["i0"] + 3 * s["tc"]].reshape(-1, 3).astype(np.int64)
                    Ts.append(t)
                    ss.append(np.full(len(t), si))
                if not Ts:
                    continue
                T = np.concatenate(Ts)
                if not len(T):
                    continue
                tex = subs[sis[0]]["tex"][0][1] if subs[sis[0]]["tex"] else None
                out.append(dict(item=it["name"], res=r, lod=lk, stream=sid, subsets=sis, raw=cache[sid][2], tr=tr, w=it["w"], skin=Skin(P, Nn, U, T, np.concatenate(ss), tex), mesh=c))
    return out


# ------------------------------------------------------------------ H holes
def find_holes(S, maxv=12):
    """directed boundary cycles. returns list of dict(verts=welded ids, area, maxedge, planar, resid)"""
    Tw = S.Tw
    keep = (Tw[:, 0] != Tw[:, 1]) & (Tw[:, 1] != Tw[:, 2]) & (Tw[:, 0] != Tw[:, 2])
    Tw = Tw[keep]
    de = np.concatenate([Tw[:, [0, 1]], Tw[:, [1, 2]], Tw[:, [2, 0]]])
    und = np.sort(de, axis=1)
    key = und[:, 0] * S.nw + und[:, 1]
    u, inv, cnt = np.unique(key, return_inverse=True, return_counts=True)
    op = cnt[inv] == 1
    be = de[op]                                    # open edges as used by a triangle: a->b ; the hole goes b->a
    nxt = {}
    for a, b in be:
        nxt.setdefault(int(b), []).append(int(a))
    longv = set()
    for a, b in be:
        if np.linalg.norm(S.Pw[a] - S.Pw[b]) >= 0.75:
            longv.add(int(a)); longv.add(int(b))
    seen, res = set(), []
    for s0 in sorted(longv):
        stack = [(s0, [s0])]
        while stack:
            v, path = stack.pop()
            for w in nxt.get(v, ()):
                if w == s0 and len(path) >= 3:
                    k = tuple(sorted(path))
                    if k not in seen:
                        seen.add(k); res.append(path)
                elif w > s0 and w not in path and len(path) < maxv:
                    stack.append((w, path + [w]))
    out = []
    for path in res:
        pts = S.Pw[path]
        nrm = np.zeros(3)
        for i in range(len(pts)):
            a, b = pts[i], pts[(i + 1) % len(pts)]
            nrm += np.cross(a, b)
        area = np.linalg.norm(nrm) / 2
        edges = np.linalg.norm(pts - np.roll(pts, -1, axis=0), axis=1)
        if area < 1.0 or edges.max() < 3.0 or (edges.max() ** 2 / area < 10.0 and area < 8.0):
            continue
        n1 = nrm / max(np.linalg.norm(nrm), 1e-12)
        resid = float(np.abs((pts - pts.mean(0)) @ n1).max())
        diam = float(np.linalg.norm(pts.max(0) - pts.min(0)))
        adj = np.where(np.isin(S.Tw, path).any(1) & (S.area > 1e-6))[0]
        ref = S.fn[adj].mean(0) if len(adj) else n1
        ref = ref / max(np.linalg.norm(ref), 1e-12)
        out.append(dict(verts=path, area=float(area), maxedge=float(edges.max()), resid=resid, diam=diam, planar=bool(resid <= 0.03 * diam), normal=n1, ref=ref, centre=pts.mean(0)))
    return out


def ray_escapes(origin, d, V0, E1, E2, skip=None):
    """True when the ray hits no triangle (Moller-Trumbore, both faces) - the hole can be seen from outside"""
    o = origin + d * 0.02
    h = np.cross(d, E2)
    a = (E1 * h).sum(1)
    ok = np.abs(a) > 1e-12
    f = np.where(ok, 1.0 / np.where(ok, a, 1), 0)
    sv = o - V0
    u = f * (sv * h).sum(1)
    q = np.cross(sv, E1)
    v = f * (q * d).sum(1)
    t = f * (q * E2).sum(1)
    hit = ok & (u >= 0) & (v >= 0) & (u + v <= 1) & (t > 0)
    return not hit.any()


def ray_first_back(origin, d, V0, E1, E2):
    """what a camera looking along d from origin sees first: 'none' (nothing), 'back' (the back, culled side of a face = we look
    into the void behind a hole) or 'front' (a real interior face)"""
    o = origin + d * 0.02
    h = np.cross(d, E2)
    a = (E1 * h).sum(1)
    ok = np.abs(a) > 1e-12
    f = np.where(ok, 1.0 / np.where(ok, a, 1), 0)
    sv = o - V0
    u = f * (sv * h).sum(1)
    q = np.cross(sv, E1)
    v = f * (q * d).sum(1)
    t = f * (q * E2).sum(1)
    hit = ok & (u >= 0) & (v >= 0) & (u + v <= 1) & (t > 0)
    if not hit.any():
        return "none"
    i = np.where(hit)[0][np.argmin(t[hit])]
    n = np.cross(E1[i], E2[i])
    return "back" if np.dot(n, d) > 0 else "front"


# ------------------------------------------------------------------ F flipped
def find_flipped(S, soup=None, maxcand=1500):
    """winding says inward: the vertex normals disagree AND the ray along the face normal is blocked (we look into the ship's own
    walls) while the ray against it escapes (outside). Vertex normals alone are not enough: several ships ship normals that do not
    follow their winding. Without a soup (plant test on a single skin) the skin itself is the occluder."""
    n = S.N[S.T]
    d = (n * S.fn[:, None, :]).sum(2)
    cand = np.where((S.area >= 0.5) & (d.max(1) < -0.2))[0]
    if len(cand) > maxcand:
        cand = cand[np.argsort(-S.area[cand])[:maxcand]]
    if soup is None:
        p = S.P[S.T]
        soup = (p[:, 0], p[:, 1] - p[:, 0], p[:, 2] - p[:, 0])
    out = []
    for t in cand:
        c = S.P[S.T[t]].mean(0)
        if (not ray_escapes(c, S.fn[t], *soup)) and ray_escapes(c, -S.fn[t], *soup):
            out.append(t)
    return np.array(out, dtype=int)


# ------------------------------------------------------------------ C coplanar
def find_coplanar(S):
    big = np.where(S.area >= 0.3)[0]
    if not len(big):
        return 0.0, []
    p = S.P[S.T[big]]
    bar = np.array([(1/3, 1/3, 1/3), (.6, .2, .2), (.2, .6, .2), (.2, .2, .6), (.45, .45, .1), (.1, .45, .45), (.45, .1, .45)])
    pts = np.einsum("sk,tkc->tsc", bar, p)         # (t,7,3)
    flat = pts.reshape(-1, 3)
    owner = np.repeat(big, len(bar))
    tree = cKDTree(flat)
    pr = tree.query_pairs(0.003, output_type="ndarray")
    if not len(pr):
        return 0.0, []
    ta, tb = owner[pr[:, 0]], owner[pr[:, 1]]
    m = ta != tb
    ta, tb = ta[m], tb[m]
    same = (S.fn[ta] * S.fn[tb]).sum(1) > 0.99
    dist = np.abs(((S.P[S.T[tb][:, 0]] - flat[pr[m][:, 0]]) * S.fn[tb]).sum(1))
    sel = same & (dist < 0.003)
    ta, tb = ta[sel], tb[sel]
    if not len(ta):
        return 0.0, []
    k = np.unique(np.minimum(ta, tb) * len(S.T) + np.maximum(ta, tb))
    ia, ib = k // len(S.T), k % len(S.T)
    # weight: each sample point pair stands for area/7 of the smaller triangle
    pairs, cnt = np.unique(np.minimum(ta, tb) * len(S.T) + np.maximum(ta, tb), return_counts=True)
    a_ = pairs // len(S.T); b_ = pairs % len(S.T)
    ov = cnt / len(bar) * np.minimum(S.area[a_], S.area[b_])
    tot = float(ov.sum())
    top = np.argsort(-ov)[:5]
    return tot, [(int(a_[i]), int(b_[i]), float(ov[i])) for i in top]


# ------------------------------------------------------------------ D dark uv
_texcache = {}


def texture(name):
    if name in _texcache:
        return _texcache[name]
    arr = None
    from PIL import Image
    Image.MAX_IMAGE_PIXELS = None
    for d in (TEXDIR,):
        f = os.path.join(d, name)
        if os.path.exists(f):
            try:
                im = Image.open(f).convert("RGB")
                arr = np.asarray(im).astype(np.float32).mean(2)
            except Exception:
                arr = None
            break
    _texcache[name] = arr
    return arr


def find_dark(S, ymin=3.2):
    if not S.tex:
        return []
    L = texture(S.tex)
    if L is None:
        return []
    H, W = L.shape
    side = (S.area >= 2.0) & (np.abs(S.fn[:, 1]) < 0.4)
    ids = np.where(side)[0]
    if len(ids) < 5:
        return []
    uv = S.U[S.T[ids]].mean(1)
    lum = L[np.clip((uv[:, 1] * H).astype(int), 0, H - 1), np.clip((uv[:, 0] * W).astype(int), 0, W - 1)]
    med = float(np.median(lum))
    if med < 100:
        return []
    cy = S.P[S.T[ids]][:, :, 1].mean(1)
    ytop = S.P[:, 1].min() + 0.35 * (S.P[:, 1].max() - S.P[:, 1].min())
    bad = (lum < 0.35 * med) & (lum < 70) & (cy > ymin) & (cy < ytop)
    return [(int(t), float(l)) for t, l in zip(ids[bad], lum[bad])]


# ------------------------------------------------------------------ run
def check_model(path, only_visible=True, allow=()):
    m = mmodio.Model(path)
    rep = []
    jobs = []
    allj = []
    for i, it in enumerate(m.items):
        nm = it["name"].lower().split(":")[-1]
        if any(k in nm for k in SKIP):
            continue
        allj += item_skins(m, it)
    soup = {}
    for lk in sorted({j["lod"] for j in allj}):
        tri = np.concatenate([j["skin"].P[j["skin"].T] for j in allj if j["lod"] == lk])
        soup[lk] = (tri[:, 0], tri[:, 1] - tri[:, 0], tri[:, 2] - tri[:, 0])
    for j in allj:
        if True:
            S = j["skin"]
            if len(S.T) < 8:
                continue
            holes = find_holes(S)
            for h in holes:
                h["outside"] = bool(h["planar"] and ray_escapes(h["centre"], h["ref"], *soup[j["lod"]]))
                h["vertical"] = bool(abs(h["ref"][1]) < 0.5 and abs(h["normal"][1]) < 0.5)
                # see-through only when the view INTO the hole ends on the back side of a face (or nothing); a front face behind it is a real
                # recess / well with its own floor (Slava, Stereg decks)
                h["behind"] = ray_first_back(h["centre"], -h["ref"], *soup[j["lod"]]) if h["outside"] else "-"
                h["void"] = bool(h["outside"] and h["behind"] != "front")
            for h in holes:                                  # judged from renders (hull_skin_check_allow.tsv): a solid wall / recess seen from outside
                h["allowed"] = any(np.linalg.norm(h["centre"] - np.array(c[:3])) <= c[3] for c in allow)
            deck = [h for h in holes if h["outside"] and (not h["vertical"] or not h["void"] or h["allowed"])]
            holes = [h for h in holes if h["outside"] and h["vertical"] and h["void"] and not h["allowed"]] if only_visible else holes
            fl = find_flipped(S, soup[j["lod"]])
            cop, copl = find_coplanar(S)
            dk = find_dark(S)
            r = dict(item=j["item"], lod=j["lod"], tris=int(len(S.T)),
                     holes=[dict(n=len(h["verts"]), area=round(h["area"], 2), maxedge=round(h["maxedge"], 2), planar=h["planar"], at=S.Pw[h["verts"]].mean(0).round(1).tolist(), ref=h["ref"].round(2).tolist()) for h in holes],
                     flipped=int(len(fl)), flipped_area=round(float(S.area[fl].sum()), 2) if len(fl) else 0.0,
                     coplanar_m2=round(cop, 2), coplanar_top=copl[:3],
                     dark=[dict(tri=t, lum=round(l), at=S.P[S.T[t]].mean(0).round(1).tolist(), area=round(float(S.area[t]), 1)) for t, l in dk[:5]], dark_n=len(dk))
            r["deck_openings"] = [dict(n=len(h["verts"]), area=round(h["area"], 1), behind=h["behind"], at=S.Pw[h["verts"]].mean(0).round(1).tolist()) for h in sorted(deck, key=lambda h: -h["area"])[:4]]
            sev_dark = [t for t in dk if t[1] < 20 and S.area[t[0]] >= 10]
            r["fail"] = bool(holes or cop >= 30.0)
            r["warn"] = bool(len(fl) or (2.0 <= cop < 30.0) or dk or deck)
            rep.append(r)
            jobs.append((j, holes + deck))
    return m, rep, jobs


def plane_basis(ref):
    a = np.array([1.0, 0, 0]) if abs(ref[0]) < 0.9 else np.array([0, 1.0, 0])
    e1 = np.cross(ref, a); e1 /= np.linalg.norm(e1)
    return e1, np.cross(ref, e1)


def fit_uv(S, loop, ref, seed=1):
    """affine map (position in the hole plane) -> uv: RANSAC over the vertices of the same-facing triangles around the hole, so the
    chart that holds most of the boundary's 1-ring wins and the uv seams / other charts are outliers. returns f(pos) or None"""
    ring = np.isin(S.Tw, loop).any(1) & ((S.fn @ ref) > 0.95) & (S.area > 0.02)       # the 1-ring of the hole's boundary
    r2 = ring.copy()
    for _ in range(3):                                                                # coarse LODs: grow the ring until it holds a chart
        v = np.unique(S.T[r2])
        if len(v) >= 12:
            break
        r2 = np.isin(S.T, v).any(1) & ((S.fn @ ref) > 0.95) & (S.area > 0.02)
    v = np.unique(S.T[r2])
    if len(v) < 6:
        return None
    e1, e2 = plane_basis(ref)
    X = np.c_[S.P[v] @ e1, S.P[v] @ e2, np.ones(len(v))]
    Y = S.U[v]
    rng = np.random.default_rng(seed)
    best, bi = 0, None
    for _ in range(400):
        k = rng.choice(len(v), 3, replace=False)
        A = X[k]
        if abs(np.linalg.det(A)) < 1e-6:
            continue
        M = np.linalg.solve(A, Y[k])
        if np.linalg.norm(M[:2]) < 0.002:                # flat map = many vertices sharing one uv
            continue
        inl = np.abs(X @ M - Y).max(1) < 0.003
        ext = X[inl][:, :2].max(0) - X[inl][:, :2].min(0) if inl.sum() >= 3 else np.zeros(2)
        if inl.sum() > best and ext.min() >= 0.5:
            best, bi = int(inl.sum()), inl
    if bi is None or best < 6:
        return None
    M = np.linalg.pinv(X[bi]) @ Y[bi]
    return lambda p: np.r_[p @ e1, p @ e2, 1.0] @ M


def fill_holes(m, jobs, out, close=()):
    """append triangles for planar holes that are open to the outside. Each corner becomes a NEW stream vertex (copy of the best
    neighbouring vertex, uv from an affine fit of the hull side around the hole, so no uv chart is crossed); the Indices chunk is
    shared by all subsets of a mesh and is rebuilt; later subsets' first index and the vertex counts move."""
    by_mesh = {}
    for j, holes in jobs:
        hs = []
        for h in holes:
            if not h["planar"] or not h.get("outside", True):
                continue
            near = any(np.linalg.norm(h["centre"] - np.array(c[:3])) <= c[3] for c in close)
            if near and len(h["verts"]) <= 12:
                h["close"] = True                                # a real opening into a void: closing face, flat deck colour
                hs.append(h)
            elif len(h["verts"]) <= 6 and h["maxedge"] ** 2 / h["area"] >= 10.0 and abs(h["ref"][1]) < 0.5 and abs(h["normal"][1]) < 0.5:   # slivers / wedges only
                hs.append(h)
        if hs:
            by_mesh.setdefault(id(j["mesh"]), (j["mesh"], []))[1].append((j, hs))
    added = 0
    for _, (mesh, lst) in by_mesh.items():
        st, idx, subs, lods, _ = mmodio.mesh_parts(mesh)
        new = {}                                         # subset index -> list of triangles (stream vertex ids)
        rows = {}                                        # stream id -> list of new raw rows
        base = {}
        fits = []                                        # (hole centre, uv map) of the finer LODs, for a coarse LOD without a chart
        for j, hs in sorted(lst, key=lambda q: q[0]["lod"]):
            S = j["skin"]
            sid = j["stream"]
            raw, tr = j["raw"], j["tr"]
            base.setdefault(sid, len(raw))
            rows.setdefault(sid, [])
            names = raw.dtype.names
            ms, _ = mmodio.stream_layout(mmodio._str(st[sid][0].data, 4)[0])
            uvfield = [f"e{i}" for i, e in enumerate(ms) if e[1] == "u"][0]
            ui = int(uvfield[1:])
            cand = {}
            for v, w in enumerate(S.w):
                cand.setdefault(int(w), []).append(v)
            for h in hs:
                loop = h["verts"]
                tris = triangulate(S.Pw[loop], h["normal"])
                adj = np.where(np.isin(S.Tw, loop).any(1) & (S.area > 1e-6))[0]
                sub = int(S.sub[adj[0]])
                ref = h["ref"]
                M = None if h.get("close") else fit_uv(S, loop, ref)
                cuv = None
                if h.get("close"):                               # one deck texel for the whole face: the biggest neighbour facing the same way
                    cand_t = adj[np.argsort(-S.area[adj])]
                    pick = [t for t in cand_t if abs(np.dot(S.fn[t], h["normal"])) > 0.9] or list(cand_t)
                    cuv = S.U[S.T[pick[0]]].mean(0)
                if M is not None:
                    fits.append((h["centre"], M))
                elif fits:
                    d = [np.linalg.norm(c - h["centre"]) for c, _ in fits]
                    if min(d) < 6.0:
                        M = fits[int(np.argmin(d))][1]
                vid = {}
                for w in loop:
                    c = cand[w]
                    good = [v for v in c if np.dot(S.N[v], ref) > 0.3] or c
                    src = good[0]
                    row = raw[src].copy()
                    if cuv is not None:                           # flat face: its own normal, not the wall's
                        ni = [i for i, e in enumerate(ms) if e[1] == "n"]
                        if ni:
                            a0, b0, c0 = tris[0]
                            fnv = np.cross(S.Pw[loop[b0]] - S.Pw[loop[a0]], S.Pw[loop[c0]] - S.Pw[loop[a0]])
                            fnv = fnv / max(np.linalg.norm(fnv), 1e-12)
                            t0n, t1n = (tr[ni[0], 0], tr[ni[0], 1]) if tr is not None else (np.full(4, 2.0), np.full(4, -1.0))
                            enc = np.clip(np.round((fnv - t1n[:3]) / t0n[:3] * 255), 0, 255).astype(np.uint8)
                            cur = row[f"e{ni[0]}"].copy()
                            cur[:3] = enc
                            row[f"e{ni[0]}"] = cur
                    uv = cuv if cuv is not None else (M(S.Pw[w]) if M is not None else S.U[src])
                    uv = np.clip(uv, 0.0, 1.0)
                    t0, t1 = (tr[ui, 0], tr[ui, 1]) if tr is not None else (np.ones(4), np.zeros(4))
                    a = (uv - t1[:2]) / t0[:2]
                    row[uvfield] = np.round(np.clip(a, -1, 1) * 32767).astype(np.int16).tolist() if row[uvfield].dtype == np.int16 else a
                    vid[w] = base[sid] + len(rows[sid])
                    rows[sid].append(row)
                for (a, b, c) in tris:
                    ids = [loop[a], loop[b], loop[c]]
                    nrm = np.cross(S.Pw[ids[1]] - S.Pw[ids[0]], S.Pw[ids[2]] - S.Pw[ids[0]])
                    if not h.get("close") and np.dot(nrm, ref) < 0:
                        ids = [ids[0], ids[2], ids[1]]
                    new.setdefault(sub, []).append(tuple(vid[w] for w in ids))
                    added += 1
        if not new:
            continue
        ind = mesh.one("Indices")
        cnt, code = struct.unpack_from("<II", ind.data, 0)
        dt = {101: "<u2", 102: "<u4"}[code]
        for sid, rl in rows.items():
            vs = st[sid][0]
            o = mmodio._str(vs.data, 4)[1]
            old = struct.unpack_from("<I", vs.data, 0)[0]
            arr = np.array(rl, dtype=j["raw"].dtype)
            vs.data = struct.pack("<I", old + len(arr)) + vs.data[4:] + arr.tobytes()
            for k, s in enumerate(subs):
                # the subset's vertex window must hold the new vertices: whole-stream windows grow, and so does any subset that got triangles
                if s["stream"] == sid and (s["v0"] + s["vc"] == old or k in new):
                    h = bytearray(s["chunk"].head)
                    nvc = old + len(arr) - s["v0"]
                    struct.pack_into("<I", h, 8, nvc)
                    s["chunk"].head = bytes(h)
                    s["vc"] = nvc
        order = sorted(range(len(subs)), key=lambda k: subs[k]["i0"])
        parts, shift, newi0 = [], 0, {}
        for k in order:
            s = subs[k]
            parts.append(idx[s["i0"]:s["i0"] + 3 * s["tc"]])
            newi0[k] = s["i0"] + shift
            extra = new.get(k)
            if extra:
                parts.append(np.array(extra, dtype=np.int64).ravel())
                shift += 3 * len(extra)
        full = np.concatenate(parts)
        assert full.max() < (65536 if code == 101 else 2**32), "16-bit index overflow"
        ind.data = struct.pack("<II", len(full), code) + full.astype(dt).tobytes()
        for k, s in enumerate(subs):
            h = bytearray(s["chunk"].head)
            struct.pack_into("<II", h, 12, newi0[k], s["tc"] + len(new.get(k, [])))
            s["chunk"].head = bytes(h)
    mmodio.save(out, m.root)
    return added


def triangulate(pts, nrm):
    n = len(pts)
    if n == 3:
        return [(0, 1, 2)]
    ax = np.argmax(np.abs(nrm))
    k = [i for i in range(3) if i != ax]
    q = pts[:, k]
    # signed area sign
    sa = sum(q[i][0] * q[(i + 1) % n][1] - q[(i + 1) % n][0] * q[i][1] for i in range(n))
    idx = list(range(n))
    out = []
    guard = 0
    while len(idx) > 3 and guard < 100:
        guard += 1
        best = None
        for i in range(len(idx)):
            a, b, c = idx[i - 1], idx[i], idx[(i + 1) % len(idx)]
            cr = (q[b][0] - q[a][0]) * (q[c][1] - q[a][1]) - (q[b][1] - q[a][1]) * (q[c][0] - q[a][0])
            if cr * sa <= 0:
                continue
            inside = False
            for o in idx:
                if o in (a, b, c):
                    continue
                if pt_in(q[o], q[a], q[b], q[c]):
                    inside = True; break
            if inside:
                continue
            # prefer the ear with the best minimum angle proxy (largest area / perimeter^2)
            per = np.linalg.norm(q[a] - q[b]) + np.linalg.norm(q[b] - q[c]) + np.linalg.norm(q[c] - q[a])
            sc = abs(cr) / max(per * per, 1e-9)
            if best is None or sc > best[0]:
                best = (sc, i)
        if best is None:
            best = (0, 0)
        i = best[1]
        out.append((idx[i - 1], idx[i], idx[(i + 1) % len(idx)]))
        del idx[i]
    out.append(tuple(idx))
    return out


def pt_in(p, a, b, c):
    def s(p1, p2, p3):
        return (p1[0] - p3[0]) * (p2[1] - p3[1]) - (p2[0] - p3[0]) * (p1[1] - p3[1])
    d1, d2, d3 = s(p, a, b), s(p, b, c), s(p, c, a)
    return not ((d1 < -1e-12 or d2 < -1e-12 or d3 < -1e-12) and (d1 > 1e-12 or d2 > 1e-12 or d3 > 1e-12))


def side_median(S):
    """median texel luminance of the big side-facing triangles (the hull paint), None without texture"""
    if hasattr(S, "_med"):
        return S._med
    S._med = None
    L = texture(S.tex) if S.tex else None
    if L is not None:
        ids = np.where((S.area >= 2.0) & (np.abs(S.fn[:, 1]) < 0.4))[0]
        if len(ids):
            uv = S.U[S.T[ids]].mean(1)
            H, W = L.shape
            S._med = float(np.median(L[np.clip((uv[:, 1] * H).astype(int), 0, H - 1), np.clip((uv[:, 0] * W).astype(int), 0, W - 1)]))
    return S._med


def corner_lum(S, v):
    L = texture(S.tex) if S.tex else None
    if L is None:
        return 255.0
    H, W = L.shape
    return float(L[min(int(S.U[v][1] * H), H - 1), min(int(S.U[v][0] * W), W - 1)])


def pick_vertices(S, cand, ids, ref):
    """stream vertex per corner: normal on the outward side, texel not much darker than the hull paint, smallest uv spread"""
    med = side_median(S)
    opts = []
    for w in ids:
        c = cand[w]
        good = [v for v in c if np.dot(S.N[v], ref) > 0.3] or c
        if med:
            bright = [v for v in good if corner_lum(S, v) >= 0.7 * med]
            good = bright or good
        opts.append(good[:12])
    best, bv = 1e9, None
    for a in opts[0]:
        for b in opts[1]:
            for c in opts[2]:
                u = S.U[[a, b, c]]
                sp = float((u.max(0) - u.min(0)).max())
                if sp < best:
                    best, bv = sp, (a, b, c)
    return bv


# ------------------------------------------------------------------ plant
def plant(path):
    """self test on in-memory copies of the first big hull skin: each defect class must be caught"""
    m = mmodio.Model(path)
    S = None
    for it in m.items:
        nm = it["name"].lower().split(":")[-1]
        if any(k in nm for k in SKIP):
            continue
        for j in item_skins(m, it):
            if j["lod"] == 0 and j["skin"].area.sum() > 800:
                S = j["skin"]; break
        if S is not None:
            break
    if S is None:
        return {"error": "no hull skin"}
    res = {}
    base = find_holes(S)
    # hole: drop one big side triangle (a missing triangle in a closed skin)
    side = np.where((S.area > 3) & (np.abs(S.fn[:, 1]) < 0.3))[0]
    t = int(side[np.argmax(S.area[side])])
    keep = np.ones(len(S.T), bool); keep[t] = False
    S2 = Skin(S.P, S.N, S.U, S.T[keep], S.sub[keep], S.tex)
    h2 = find_holes(S2)
    res["hole"] = dict(base=len(base), planted=len(h2), caught=len(h2) > len(base))
    # flipped
    T3 = S.T.copy(); T3[t] = T3[t][[0, 2, 1]]
    S3 = Skin(S.P, S.N, S.U, T3, S.sub, S.tex)
    res["flipped"] = dict(base=int(len(find_flipped(S))), planted=int(len(find_flipped(S3))), caught=len(find_flipped(S3)) > len(find_flipped(S)))
    # coplanar: duplicate it
    T4 = np.concatenate([S.T, S.T[[t]]])
    S4 = Skin(S.P, S.N, S.U, T4, np.concatenate([S.sub, S.sub[[t]]]), S.tex)
    c0, _ = find_coplanar(S); c4, _ = find_coplanar(S4)
    res["coplanar"] = dict(base=round(c0, 2), planted=round(c4, 2), caught=bool(c4 >= 2.0 and c4 - c0 >= 2.0), tri_area=round(float(S.area[t]), 2))
    # dark uv: sample point of that triangle moved to the darkest texel
    L = texture(S.tex) if S.tex else None
    if L is not None:
        yy, xx = np.unravel_index(np.argmin(L), L.shape)
        U5 = S.U.copy(); U5[S.T[t]] = [xx / L.shape[1], yy / L.shape[0]]
        S5 = Skin(S.P, S.N, U5, S.T, S.sub, S.tex)
        d0, d5 = find_dark(S), find_dark(S5)
        res["dark"] = dict(base=len(d0), planted=len(d5), caught=len(d5) > len(d0))
    else:
        res["dark"] = dict(skipped="texture not found")
    return res


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("models", nargs="+")
    ap.add_argument("--json")
    ap.add_argument("--fix")
    ap.add_argument("--close-at", action="append", default=[], help="x,y,z,r: also close the planar hole(s) centred within r m of this point (all LODs)")
    ap.add_argument("--plant", action="store_true")
    ap.add_argument("-q", action="store_true")
    a = ap.parse_args()
    allr, fail = {}, False
    for p in a.models:
        if a.plant:
            r = plant(p)
            allr[os.path.basename(p)] = r
            print(os.path.basename(p), json.dumps(r))
            if not all(v.get("caught", True) for v in r.values() if isinstance(v, dict)):
                fail = True
            continue
        m, rep, jobs = check_model(p)
        bad = [r for r in rep if r["fail"]]
        warn = [r for r in rep if r["warn"] and not r["fail"]]
        allr[os.path.basename(p)] = rep
        print(f"{os.path.basename(p)}: {len(rep)} skins, {len(bad)} fail" + ("" if not bad else ""))
        for r in bad:
            line = f"  {r['item']} LOD{r['lod']} tris {r['tris']}: "
            if r["holes"]:
                line += f"holes {len(r['holes'])} ({', '.join('%dv %.1fm2 e%.1f %s' % (h['n'], h['area'], h['maxedge'], 'planar' if h['planar'] else 'open') for h in r['holes'][:4])}) "
            if r["flipped"]:
                line += f"flipped {r['flipped']} ({r['flipped_area']} m2) "
            if r["coplanar_m2"] >= 2.0:
                line += f"coplanar {r['coplanar_m2']} m2 "
            if r["dark_n"]:
                line += f"dark-uv {r['dark_n']} " + str(r["dark"][:2])
            print(line)
        for r in warn:
            print(f"  WARN {r['item']} LOD{r['lod']}: " + (f"flipped? {r['flipped']} ({r['flipped_area']} m2) " if r["flipped"] else "") + (f"coplanar {r['coplanar_m2']} m2 " if r["coplanar_m2"] >= 2 else "") + (f"dark-uv {r['dark_n']} " if r["dark_n"] else "") + (f"deck openings {r['deck_openings']}" if r["deck_openings"] else ""))
        fail |= bool(bad)
        if a.fix:
            n = fill_holes(m, jobs, a.fix, [tuple(float(v) for v in c.split(',')) for c in a.close_at])
            print(f"  --fix: {n} triangles added -> {a.fix}")
    if a.json:
        json.dump(allr, open(a.json, "w"), indent=1, default=str)
    sys.exit(1 if fail else 0)


if __name__ == "__main__":
    main()
