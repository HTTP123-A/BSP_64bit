"""Offline check: no part of the ship (hull meshes, and the device's own static parts) inside a lid's volume, closed and open.
python -B lid_clearance.py <ship.mmod> [--device <dev.mmod> <slot,slot,...>]... [--angle-open DEG] [-v]
- Lids: nodes vls_lid<n>... of the ship, and of each device put on the given slots (device root at the slot's place, identity rotation:
  the slot frames of the ships checked here have none). Open angle from the name (_a, default 95) unless --angle-open.
- Volume: inside the lid's own mesh (odd count of crossings of a ray, two-sided faces once) and deeper than TOL (3 cm) inside its box in the node frame
  (a lid may sit that deep in the deck it lies on or the hinge it turns on).
  Open pose: the node turned about its X by -angle (vector_math turnAroundX, row vectors), as the game does.
- Ship side: LOD0 of every hull mesh (first LOD phase), without LOD4 / fizika / roncs / nolod and without the vls_* nodes; the part of
  each triangle near a lid is split down to 4 cm edges and looked at in its corners, edge middles and centres (a big deck triangle too).
Prints, per lid and pose, the points inside and the hull nodes they belong to. Exit 1 if any point is inside (FAIL)."""
import sys, os, re, struct, argparse
import numpy as np
sys.path[:0] = [os.path.dirname(os.path.abspath(__file__)), os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "kongo", "tools")]
import mmodio                                                               # tools/mod/validate/mmodio.py in the repo (the staging copy: kongo/tools)

DEEP = 0.06                                                                 # m: deeper than this into a lid = FAIL; up to it = warn (seat / hinge contact)
TOL = 0.03                                                                  # m: a lid may sit this deep in what it rests on / hinges to
LID = re.compile(r"^vls_lid(\d+)((?:_[a-z]\d+)*)$", re.I)


def turn_x(deg):
    a = np.radians(deg); c, s = np.cos(a), np.sin(a)
    return np.array([[1, 0, 0], [0, c, -s], [0, s, c]])


def mesh_tris(m, item, lod0=True):
    out = []
    for r in item["res"]:
        c = m.resources[r]
        if c.name.lower() != "mesh": continue
        st, idx, subs, lods, _ = mmodio.mesh_parts(c)
        js = range(lods[0][2], lods[0][3] + 1) if (lods and lod0) else range(len(subs))
        for j in js:
            s = subs[j]
            if s["tc"] == 0: continue
            _, at, _, _ = mmodio.decode_stream(*st[s["stream"]])
            P = at["p"][:, :3]; T = idx[s["i0"]:s["i0"] + 3 * s["tc"]].reshape(-1, 3).astype(np.int64)
            out.append(P[T])
    return np.concatenate(out) if out else np.zeros((0, 3, 3))


def parts_of(V):
    "connected parts of a triangle soup (shared corners within 1 mm)"
    key = np.round(V.reshape(-1, 3) * 1000).astype(np.int64); _, inv = np.unique(key, axis=0, return_inverse=True); inv = inv.reshape(-1, 3)
    par = np.arange(inv.max() + 1)
    def f(a):
        while par[a] != a: par[a] = par[par[a]]; a = par[a]
        return a
    for a, b, c in inv:
        ra, rb, rc = f(a), f(b), f(c); par[rb] = ra; par[f(rc)] = ra
    return np.array([f(t[0]) for t in inv])


def winding(Q, V, chunk=2048):
    """1 inside the closed surface V (n, 3, 3), 0 outside: crossings of a ray from each point along a slanted direction, counted
    without regard to winding (a two-sided face, both windings, counts once), odd = inside. The name stays: the old test was a winding number."""
    key = np.sort(np.round(V * 1000).astype(np.int64).reshape(len(V), 9).reshape(len(V), 3, 3).view([("", np.int64)] * 3).reshape(len(V), 3), 1)
    _, first = np.unique(key, axis=0, return_index=True); V = V[np.sort(first)]
    d = np.array([0.0123, 1.0, 0.0371]); d /= np.linalg.norm(d)                # slanted: never along a face or an edge of the boxes
    e1, e2 = V[:, 1] - V[:, 0], V[:, 2] - V[:, 0]; pv = np.cross(d, e2); det = (e1 * pv).sum(1); ok = np.abs(det) > 1e-12
    V0, e1, e2, pv, inv = V[ok, 0], e1[ok], e2[ok], pv[ok], 1.0 / det[ok]
    out = np.zeros(len(Q))
    for i in range(0, len(Q), chunk):
        t = Q[i:i + chunk, None, :] - V0[None]
        u = (t * pv[None]).sum(2) * inv; qv = np.cross(t, e1[None]); v = (qv @ d) * inv; w = (qv * e2[None]).sum(2) * inv
        hit = (u >= 0) & (v >= 0) & (u + v <= 1) & (w > 0)
        out[i:i + chunk] = hit.sum(1) % 2
    return out


def dense(V, boxes, step=0.04):
    """points on the triangles V (n, 3, 3) near the boxes [(o, Rinv, lo, hi)] (a box in its frame: local = (p - o) @ Rinv), no two
    neighbours farther apart than step: a triangle is split in 4 until its longest edge is <= step, a piece whose bounding sphere misses
    every box is dropped; corners, edge middles and centres. Returns (points, index of the source triangle)."""
    src = np.arange(len(V)); out_p, out_i = [], []
    while len(V):
        m = V.mean(1); rad = np.linalg.norm(V - m[:, None], axis=2).max(1)
        keep = np.zeros(len(V), bool)
        for o, Ri, lo, hi in boxes:
            q = (m - o) @ Ri; keep |= np.linalg.norm(np.maximum(np.maximum(lo - q, q - hi), 0), axis=1) <= rad
        V, src = V[keep], src[keep]
        edge = np.linalg.norm(V - np.roll(V, 1, 1), axis=2).max(1); fine = edge <= step
        F = V[fine]
        out_p.append(np.concatenate([F, (F + np.roll(F, 1, 1)) / 2, F.mean(1, keepdims=True)], 1).reshape(-1, 3)); out_i.append(np.repeat(src[fine], 7))
        V, src = V[~fine], src[~fine]
        a, b, cc = V[:, 0], V[:, 1], V[:, 2]; ab, bc, ca = (a + b) / 2, (b + cc) / 2, (cc + a) / 2
        V = np.concatenate([np.stack([a, ab, ca], 1), np.stack([ab, b, bc], 1), np.stack([ca, bc, cc], 1), np.stack([ab, bc, ca], 1)])
        src = np.tile(src, 4)
    return np.concatenate(out_p), np.concatenate(out_i)


def placed(V, M):
    return (np.c_[V.reshape(-1, 3), np.ones(V.size // 3)] @ M)[:, :3].reshape(V.shape)


def check(H, names, lids, solids, angle_open=None, verbose=False, out=print):
    """H: hull triangles (n, 3, 3) in the ship frame, names: their node per triangle; lids: (name, node world matrix 4x4 row-vector,
    lid triangles in the node frame); solids: (name, triangles in the ship frame). Returns (FAIL count, warn count)."""
    names = np.asarray(names)
    bad = warn = 0
    for name, W, V in lids:
        R, o = W[:3, :3], W[3, :3]
        # lid volume in its node frame (the mesh is in node coordinates already): inside its box deeper than TOL from every face of the box,
        # and inside the lid's own surface (odd ray crossings; an open shell, e.g. a plate with a skirt, mostly holds nothing)
        L = V.reshape(-1, 3); lo, hi = L.min(0) + TOL, L.max(0) - TOL
        m = LID.match(name.split(":")[-1]); suf = dict((t[0].lower(), int(t[1:])) for t in m.group(2).split("_")[1:]) if m.group(2) else {}
        ang = angle_open if angle_open is not None else suf.get("a", 95)
        poses = (("closed", R), (f"open{ang:g}", turn_x(ang) @ R))
        pts, src = dense(H, [(o, np.linalg.inv(Rp), lo, hi) for _, Rp in poses]); owner = names[src]
        for pose, Rp in poses:
            loc = (pts - o) @ np.linalg.inv(Rp)                    # world = local @ Rp + o
            ins = ((loc > lo) & (loc < hi)).all(1)
            if ins.any():
                w = winding(loc[ins], V); idx = np.where(ins)[0]; ins[idx[w < 0.5]] = False
            if ins.any():
                q = loc[ins]; L0, H0 = L.min(0), L.max(0)
                depth = float(np.minimum(q - L0, H0 - q).min(1).max())       # deepest hull point: its distance to the nearest face of the lid box
                if depth <= DEEP:
                    warn += 1
                    if verbose: out(f"warn {name} {pose}: {int(ins.sum())} hull points at most {depth * 100:.1f} cm in (hinge / seat contact)")
                    continue
                bad += 1
                parts = {}
                for n in owner[ins]: parts[n] = parts.get(n, 0) + 1
                out(f"FAIL {name} {pose}: {int(ins.sum())} hull points inside, {depth * 100:.1f} cm deep, from {dict(sorted(parts.items(), key=lambda x: -x[1])[:5])}")
                if verbose:
                    q = loc[ins]; out(f"     lid box {np.round(lo, 3).tolist()}..{np.round(hi, 3).tolist()}  hits {np.round(q.min(0), 3).tolist()}..{np.round(q.max(0), 3).tolist()}")
            elif verbose:
                out(f"ok   {name} {pose}")
    # a device's static parts (Iowa ABL platform and legs) against the ship: world frame, closed only, same depth / winding rule
    for name, V in solids:
        lo, hi = V.reshape(-1, 3).min(0), V.reshape(-1, 3).max(0)
        pts, src = dense(H, [(np.zeros(3), np.eye(3), lo, hi)]); owner = names[src]
        ins = ((pts > lo + TOL) & (pts < hi - TOL)).all(1)
        if ins.any():
            w = winding(pts[ins], V); idx = np.where(ins)[0]; ins[idx[w < 0.5]] = False
        if ins.any():
            bad += 1; parts = {}
            for n in owner[ins]: parts[n] = parts.get(n, 0) + 1
            out(f"FAIL {name} (static): {int(ins.sum())} hull points inside, from {dict(sorted(parts.items(), key=lambda x: -x[1])[:5])}")
        elif verbose:
            out(f"ok   {name} (static)")
    return bad, warn


def main():
    ap = argparse.ArgumentParser(); ap.add_argument("ship"); ap.add_argument("--device", nargs=2, action="append", default=[])
    ap.add_argument("--angle-open", type=float); ap.add_argument("-v", action="store_true")
    a = ap.parse_args()
    ship = mmodio.Model(a.ship)
    slots = {x["num"]: x["pts"][0] for x in ship.aux() if x["kind"] == "slot"}
    hull, names, lids, solids = [], [], [], []
    skip = re.compile(r"LOD4|fizika|roncs|nolod|^vls_", re.I)                 # nolod: water flow / distortion effect meshes
    for d in ship.items:
        if LID.match(d["name"]):
            lids.append((d["name"], d["w"], mesh_tris(ship, d, False)))
        elif not skip.search(d["name"]):
            V = mesh_tris(ship, d)
            if len(V): hull.append(placed(V, d["w"])); names += [d["name"]] * len(V)
    for path, sl in a.device:
        dev = mmodio.Model(path)
        for sn in [int(x) for x in sl.split(",")]:
            T = np.eye(4); T[3, :3] = slots[sn]
            for d in dev.items:
                W = d["w"] @ T
                if LID.match(d["name"]):
                    lids.append((f"slot{sn}:{d['name']}", W, mesh_tris(dev, d, False)))
                elif not skip.search(d["name"]) and not re.search(r":ded$", d["name"]):
                    V = mesh_tris(dev, d)
                    if len(V):
                        Vw = placed(V, W); lab = parts_of(Vw)
                        for l in np.unique(lab): solids.append((f"slot{sn}:{d['name']}#part{l}", Vw[lab == l]))
    H = np.concatenate(hull)
    bad, warn = check(H, names, lids, solids, a.angle_open, a.v)
    print(f"RESULT {a.ship}: {len(lids)} lids, {len(solids)} device parts, {bad} lid poses / parts with hull inside, {warn} lid poses with contact up to {DEEP * 100:.0f} cm -> {'FAIL' if bad else 'PASS'}")
    sys.exit(1 if bad else 0)


if __name__ == "__main__":
    main()
