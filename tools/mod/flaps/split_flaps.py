"""Split flaps for the stock carrier planes (owner 22.12: "planes lower their flaps when about to land").

The stock models (Zero, Wildcat, Hellcat, Avenger, Kate, Val) have one mesh per wing and no flap part. All six had split flaps (only the
lower skin of the trailing edge swings down, the upper surface stays), so a flap is ADDED rather than cut out: the lower-skin triangles of
the inner trailing edge (fuselage side to the aileron, the aft 25 % of the local chord) are copied into a new part per side, a thin
two-sided plate with the wing's own texture and UVs, 4 mm under the skin while closed. The wing itself is not changed: with the flap down
one sees the wing's lower skin above it, as one sees the flap well on the real aircraft.

Each plate is a bone of the plane's indexed mesh (a resource with room for two more bones, at most 24) and an item of the hierarchy
named <prefix>:Flap_L / Flap_R, child of the bone that carries most of its triangles (a wing that breaks off takes its flap along). The
item's origin lies on the hinge (the front edge of the plate), its X axis along the hinge line, so the game (own/planes/flaps.h) turns it
about its own X: [realism] plane_flaps, 45 degrees for landing, 15 for take-off.

  python -B tools/mod/flaps/split_flaps.py make SRC DST [--root M]      one model (DST may be SRC's name in another folder)
  python -B tools/mod/flaps/split_flaps.py stage GAME OVERLAY OUT        every model of TARGETS: from OVERLAY when it holds one, else GAME
  python -B tools/mod/flaps/split_flaps.py check FILE...                 a model with flaps: items, bones, plate under the wing, sizes
  python -B tools/mod/flaps/split_flaps.py plants SRC                    the check must catch every planted fault
  python -B tools/mod/flaps/split_flaps.py picture SRC_OR_DST OUT.png [--deg 45] [--view YAW PITCH]   the model from behind and below, flaps closed and open
Models stay out of git (game data); only this tool is in the repository.
"""
import copy
import struct
import sys
from pathlib import Path

import numpy as np

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "validate"))
import mmodio  # noqa: E402

# model (path below models/planes) -> fuselage half width at the wing root, metres: the flap starts there
TARGETS = {
    "japan/zero.MMOD": 0.62,                  # zero_enemy: no lower skin behind the hinge in its centre section, no flaps
    "us/f4f_wildcat.MMOD": 0.66, "us/f4f_wildcat_enemy.MMOD": 0.66,
    "us/f6f_hellcat.MMOD": 0.72, "us/f6f_hellcat_enemy.MMOD": 0.72,
    "us/tbf_avenger.MMOD": 0.82, "us/tbf_avenger_enemy.MMOD": 0.82,
    "japan/b5n_kate.MMOD": 0.70,              # b5n_kate_enemy: its aileron bones hold the inner trailing edge (stock fault), no flaps
    "japan/d3a_val.MMOD": 0.66, "japan/d3a_val_enemy.MMOD": 0.66,
}
FLAP_CHORD = 0.25           # share of the local chord aft of the hinge
# the parts cut out of the lower skin: span from inner to outer (None: the fuselage side / the aileron), the strip between `back` and
# `front` (shares of the local chord ahead of the trailing edge; the hinge is the front edge). The game finds them by name (flap_rules.h):
# Flap_* = landing flap, DiveBrake_* = dive brake under the wing (opens only in a dive)
PARTS = {"Flap": dict(name="Flap", inner=None, outer=None, front=FLAP_CHORD, back=0.0, span=(0.4, 5.5), chord=1.2),
         "DiveBrake": dict(name="DiveBrake", inner=1.95, outer=2.95, front=0.62, back=0.50, span=(0.4, 1.5), chord=0.5)}
EXTRA = {"japan/d3a_val.MMOD": ["DiveBrake"], "japan/d3a_val_enemy.MMOD": ["DiveBrake"]}   # D3A: dive brakes under the wings, outboard of the gear
GAP_TO_AILERON = 0.05       # metres between flap and aileron
DROP = 0.004                # the plate under the skin while closed
THICK = 0.008               # between the plate's two faces
MOST_BONES = 24             # cBoneMatrices of the indexed shader
MOST_STREAMS = 6            # vertex streams of one mesh the game keeps (limits::kMaxVertexStreams); a 7th is dropped and the reader loses its place
SIDES = (("L", -1.0), ("R", 1.0))
VIEW = [25.0, 22.0]          # picture: yaw, pitch in degrees (--view Y P)


def u32(b, o=0):
    return struct.unpack_from("<I", b, o)[0]


def pstr(s):
    b = s.encode("cp1252")
    return struct.pack("<I", len(b)) + b


class Mesh:
    """one MatrixIndexedMesh resource, decoded"""
    def __init__(self, model, ri):
        self.ri, self.res = ri, model.resources[ri]
        self.streams, self.idx, self.subs, self.lods, self.wm = mmodio.mesh_parts(self.res)


def prefix_of(model):
    for it in model.items:
        if ":" in it["name"]:
            return it["name"].split(":", 1)[0]
    raise SystemExit("no prefix")


def skin_subsets(model):
    """(mesh, subset index) of the LOD0 subsets that draw the main skin (airplane shader, the texture of the largest one)"""
    found = []
    for ri, r in enumerate(model.resources):
        if r.name.lower() != "matrixindexedmesh":
            continue
        m = Mesh(model, ri)
        first, last = (m.lods[0][2], m.lods[0][3]) if m.lods else (0, len(m.subs) - 1)
        for k in range(first, last + 1):
            s = m.subs[k]
            if s["shader"].lower().startswith("airplane") and s["tex"]:
                found.append((m, k))
    if not found:
        raise SystemExit("no skin subset")
    main = max(found, key=lambda f: f[0].subs[f[1]]["tc"])
    tex = main[0].subs[main[1]]["tex"][0][1].lower()
    return [f for f in found if f[0].subs[f[1]]["tex"][0][1].lower() == tex]


def world_vertices(model, mesh, k):
    s = mesh.subs[k]
    vs, cf = mesh.streams[s["stream"]]
    fmt, at, raw, tr = mmodio.decode_stream(vs, cf)
    B = np.floor(at["i"][:, 0] + 1e-4).astype(int)
    P, N = at["p"][:, :3], at["n"][:, :3]
    Pw, Nw = np.zeros_like(P), np.zeros_like(N)
    for b in np.unique(B):
        w = model.items[model.byname[mesh.wm[b]]]["w"]
        Pw[B == b] = mmodio.xf(P[B == b], w)[:, :3]
        Nw[B == b] = mmodio.nxf(N[B == b], w)
    Nw /= np.maximum(np.linalg.norm(Nw, axis=1, keepdims=True), 1e-9)
    return fmt, raw, tr, B, Pw, Nw


def aileron_inner(model, side):
    """|x| where the aileron of this side begins (its bone's vertices, any mesh)"""
    best = None
    for ri, r in enumerate(model.resources):
        if r.name.lower() != "matrixindexedmesh":
            continue
        m = Mesh(model, ri)
        for b, name in enumerate(m.wm):
            low = name.lower()
            if "csuro" not in low and "aileron" not in low:
                continue
            for k, s in enumerate(m.subs):
                vs, cf = m.streams[s["stream"]]
                fmt, at, raw, tr = mmodio.decode_stream(vs, cf)
                if "i" not in at:
                    continue
                sel = np.floor(at["i"][:, 0] + 1e-4).astype(int) == b
                if not sel.any():
                    continue
                Pw = mmodio.xf(at["p"][sel, :3], model.items[model.byname[name]]["w"])[:, :3]
                if np.sign(Pw[:, 0].mean()) != side:
                    continue
                x = float(np.percentile(np.abs(Pw[:, 0]), 3))                # a stray vertex of the bone does not move the aileron
                best = x if best is None else min(best, x)
    if best is None:
        raise SystemExit("no aileron on side %+d" % side)
    return best


def ok_bone(name):
    n = name.lower()
    return ("szarny" in n or "torzs" in n or "wing" in n or "fuselage" in n) and "letorik" not in n


BAND = (-0.12, 0.22)        # metres below / above the wing's lower-surface line that still count as the wing (camber, the rise to the edge)


def lower_triangles(model, skins, side, line=None):
    """the skin's lower-surface triangles of one side: world positions, normals, uv, a template row and the bone name of each;
    with line (y = a + b |x|, the wing's lower surface) only those that lie on the wing, not on the belly, a fillet or a bay"""
    out = []
    for mesh, k in skins:
        s = mesh.subs[k]
        vs, cf = mesh.streams[s["stream"]]
        fmt, at, raw, tr = mmodio.decode_stream(vs, cf)
        fmt, raw, tr, B, Pw, Nw = world_vertices(model, mesh, k)
        uv = at["u0"][:, :2]
        T = mesh.idx[s["i0"]:s["i0"] + 3 * s["tc"]].reshape(-1, 3).astype(np.int64)
        good = np.array([ok_bone(n) for n in mesh.wm])
        Q = Pw[T]
        face = np.cross(Q[:, 1] - Q[:, 0], Q[:, 2] - Q[:, 0])
        face /= np.maximum(np.linalg.norm(face, axis=1, keepdims=True), 1e-12)
        face *= np.sign(np.einsum("ij,ij->i", face, Nw[T].sum(1)))[:, None]    # the side the vertex normals point to (smoothed edges lie)
        sel = ((face[:, 1] < -0.6) & good[B[T]].all(1) & (Pw[T][:, :, 0] * side > 0.3).any(1)
               & (T[:, 0] != T[:, 1]) & (T[:, 1] != T[:, 2]) & (T[:, 0] != T[:, 2]))
        if line is not None:
            dy = Pw[T][:, :, 1] - (line[0] + line[1] * np.abs(Pw[T][:, :, 0]))
            sel &= ((dy > BAND[0]) & (dy < BAND[1])).all(1)
        for t in T[sel]:
            out.append(dict(P=Pw[t], N=Nw[t], U=uv[t], row=raw[t[0]], bone=mesh.wm[B[t[0]]], fmt=fmt))
    return out


def wing_line(tris, inner, outer, flap_outer, mode="wing"):
    """the wing's lower surface as y = a + b |x|, fitted to the lower skin of the wing bones from the flap's inner end to the wing tip region
    (a centre section on the fuselage bone gets the line of the outer wing carried inward; gear doors and pylons that lie off it drop out)"""
    pts = np.vstack([t["P"] for t in tris if "szarny" in t["bone"].lower() or "wing" in t["bone"].lower()])
    pts = pts[(np.abs(pts[:, 0]) > inner) & (np.abs(pts[:, 0]) < outer)]
    if mode == "all":                                                       # the centre section's skin counts too (low-poly outer wings)
        pts = np.vstack([t["P"] for t in tris])
        pts = pts[(np.abs(pts[:, 0]) > inner + 0.15) & (np.abs(pts[:, 0]) < flap_outer)]
    if len(pts) < 6:
        raise SystemExit("too little lower wing skin for its line")
    if mode == "flat":                                                      # level through the flap span's own skin (sparse meshes)
        sel = [t["P"] for t in tris]
        q = np.vstack(sel)
        q = q[(np.abs(q[:, 0]) > inner + 0.15) & (np.abs(q[:, 0]) < flap_outer)]
        return float(np.median(q[:, 1])), 0.0
    b, a = np.polyfit(np.abs(pts[:, 0]), pts[:, 1], 1)
    for _ in range(2):
        r = pts[:, 1] - (a + b * np.abs(pts[:, 0]))
        keep = np.abs(r) < max(0.06, 2.5 * np.std(r))
        b, a = np.polyfit(np.abs(pts[keep, 0]), pts[keep, 1], 1)
    return a, b


def section(tris, x):
    """the lower surface cut at span x: segments (y, z) of the triangles that cross it"""
    pts = []
    for t in tris:
        P = t["P"]
        d = P[:, 0] - x
        seg = []
        for i, j in ((0, 1), (1, 2), (2, 0)):
            if (d[i] < 0) != (d[j] < 0):
                f = d[i] / (d[i] - d[j])
                seg.append(P[i] + (P[j] - P[i]) * f)
        if len(seg) == 2:
            pts.append(seg)
    return pts


def hinge_at(tris, x, share=FLAP_CHORD):
    """(x, y, z) of a line on the lower skin at span x, share of the local chord ahead of the trailing edge (flap hinge: FLAP_CHORD)"""
    segs = section(tris, x)
    if not segs:
        raise SystemExit("no lower skin at x = %.2f" % x)
    zs = np.array([p[2] for seg in segs for p in seg])
    ys = np.array([p[1] for seg in segs for p in seg])
    te, le = zs.min(), zs.max()
    zh = te + share * (le - te)
    best = None
    for seg in segs:
        (y0, z0), (y1, z1) = seg[0][1:], seg[1][1:]
        if min(z0, z1) - 1e-6 <= zh <= max(z0, z1) + 1e-6 and abs(z1 - z0) > 1e-6:
            y = y0 + (y1 - y0) * (zh - z0) / (z1 - z0)
            if best is None or y < best:
                best = y
    if best is None:
        best = float(np.median(ys))
    return np.array([x, best, zh]), le - te


def clip(poly, keep):
    """Sutherland-Hodgman: the part of a polygon (list of attribute vectors, position first) where keep(position) >= 0"""
    out = []
    for i in range(len(poly)):
        a, b = poly[i], poly[(i + 1) % len(poly)]
        ka, kb = keep(a[:3]), keep(b[:3])
        if ka >= 0:
            out.append(a)
        if (ka >= 0) != (kb >= 0):
            out.append(a + (b - a) * (ka / (ka - kb)))
    return out


def choose(model, root_x, mode="wing", part=None):
    """per side: the plate (polygons cut out of the lower skin, with attributes) and its hinge (its front edge). part: a strip of
    the lower skin, PARTS (default: the flap, from the fuselage to the aileron, FLAP_CHORD of the chord at the trailing edge)"""
    part = part or PARTS["Flap"]
    skins = skin_subsets(model)
    out = {}
    for tag, side in SIDES:
        ail = aileron_inner(model, side) - GAP_TO_AILERON
        inner = root_x if part["inner"] is None else part["inner"]
        outer = ail if part["outer"] is None else min(part["outer"], ail)
        line = wing_line(lower_triangles(model, skins, side), root_x, ail + 2.0, ail, mode)
        tris = lower_triangles(model, skins, side, line)
        # lines through two stations clear of the fuselage (at the root the wing hides in it), carried to both ends
        x1, x2 = inner + 0.30 * (outer - inner), outer - 0.10 * (outer - inner)

        def line_at(share):
            h1, c1 = hinge_at(tris, side * x1, share)
            h2, c2 = hinge_at(tris, side * x2, share)
            along = (h2 - h1) / (h2[0] - h1[0])
            return h1 + along * (side * inner - h1[0]), h1 + along * (side * outer - h1[0]), (c1, c2)
        a, b, chords = line_at(part["front"])

        def behind(p):                                                       # >= 0 aft of the hinge line (in x, z)
            zl = a[2] + (b[2] - a[2]) * (p[0] - a[0]) / (b[0] - a[0])
            return zl - p[2]
        keeps = [lambda p: side * p[0] - inner, lambda p: outer - side * p[0], behind]
        if part["back"] > 0.0:                                              # a strip: also ahead of its rear line
            ra, rb, _ = line_at(part["back"])
            keeps.append(lambda p: p[2] - (ra[2] + (rb[2] - ra[2]) * (p[0] - ra[0]) / (rb[0] - ra[0])))
        polys, owners = [], {}
        for t in tris:
            poly = [np.concatenate([t["P"][i], t["N"][i], t["U"][i]]) for i in range(3)]
            for keep in keeps:
                poly = clip(poly, keep)
                if len(poly) < 3:
                    break
            if len(poly) < 3:
                continue
            P = np.array([v[:3] for v in poly])
            area = 0.5 * sum(np.linalg.norm(np.cross(P[i] - P[0], P[i + 1] - P[0])) for i in range(1, len(P) - 1))
            if area < 1e-5:
                continue
            polys.append(dict(V=np.array(poly), row=t["row"], fmt=t["fmt"]))
            owners[t["bone"]] = owners.get(t["bone"], 0.0) + area
        if not polys:
            raise SystemExit("side %s: no %s surface" % (tag, part["name"]))
        pts = np.vstack([p["V"][:, :3] for p in polys])
        out[tag] = dict(polys=polys, hinge=(a, b), points=pts, owner=max(owners, key=owners.get),
                        chords=chords, area=sum(owners.values()))
    return out


def frame_of(a, b):
    """rows right (along the hinge, to the right), up, front (= right x up): det +1 as the stock items"""
    r = (b - a) / np.linalg.norm(b - a)
    r = r if r[0] > 0 else -r                                               # X to the right on both sides, so Z is the nose as in the stock items
    up = np.array([0.0, 1.0, 0.0]) - r * r[1]
    up /= np.linalg.norm(up)
    f = np.cross(r, up)
    W = np.eye(4)
    W[0, :3], W[1, :3], W[2, :3], W[3, :3] = r, up, f, a
    return W


def make(src, dst, root_x=None, mode="wing"):
    src, dst = Path(src), Path(dst)
    if root_x is None:
        root_x = next((v for k, v in TARGETS.items() if src.as_posix().lower().endswith(k.lower())), 0.65)
    model = mmodio.Model(src)
    root = model.root
    pre = prefix_of(model)
    if any(it["name"].lower().endswith(":flap_l") for it in model.items):
        raise SystemExit("%s already has flaps" % src)
    parts = ["Flap"] + next((v for k, v in EXTRA.items() if src.as_posix().lower().endswith(k.lower())), [])
    plates = [(PARTS[n], tag, sd) for n in parts for tag, sd in choose(model, root_x, mode, PARTS[n]).items()]
    nb = len(plates)
    H = root.one("Hierarchy").kids
    log = []
    # the mesh that takes the plates: the skin's own if it has room, else another indexed mesh with room and the same vertex format
    skins = skin_subsets(model)
    smesh, sk = max(skins, key=lambda f: f[0].subs[f[1]]["tc"])
    vs0, cf0 = smesh.streams[smesh.subs[sk]["stream"]]
    fmt0 = mmodio._str(vs0.data, 4)[0]
    target = None
    for ri, r in enumerate(model.resources):
        if r.name.lower() != "matrixindexedmesh":
            continue
        m = Mesh(model, ri)
        if len(m.wm) + nb <= MOST_BONES and (ri == smesh.ri or any(mmodio._str(v.data, 4)[0] == fmt0 for v, c in m.streams)):
            if target is None or ri == smesh.ri:
                target = m
    if target is None:
        raise SystemExit("no indexed mesh with room for %d bones" % nb)
    ms, dt = mmodio.stream_layout(fmt0)
    tr0 = np.frombuffer(cf0.data, "<f4").reshape(-1, 2, 4)
    rows, tris = [], []
    new_items = []
    for part, tag, sd in plates:
        a, b = sd["hinge"]
        W = frame_of(a, b)
        Rm, t = W[:3, :3], W[3, :3]
        bone = len(target.wm) + len(new_items)
        owner = sd["owner"]
        oi = model.byname[owner]
        for poly in sd["polys"]:
            assert poly["fmt"].lower() == fmt0.lower(), (poly["fmt"], fmt0)
            V = poly["V"]
            for dy, flip in ((-DROP, False), (THICK - DROP, True)):
                L = (V[:, :3] + np.array([0.0, dy, 0.0]) - t) @ Rm.T
                Ln = (V[:, 3:6] * (-1.0 if flip else 1.0)) @ Rm.T
                R_ = np.repeat(poly["row"][None], len(V), 0)
                for e, mm in enumerate(ms):
                    kind = mm[1]
                    sc, of = tr0[e, 0], tr0[e, 1]
                    if kind == "p":
                        R_["e%d" % e][:, :3] = np.clip(np.round((L - of[:3]) / sc[:3] * 32767), -32767, 32767).astype("<i2")
                    elif kind == "n":
                        R_["e%d" % e][:, :3] = np.clip(np.round((Ln - of[:3]) / sc[:3] * 255), 0, 255).astype("u1")
                    elif kind == "u":
                        R_["e%d" % e][:, :2] = np.clip(np.round((V[:, 6:8] - of[:2]) / sc[:2] * 32767), -32767, 32767).astype("<i2")
                    elif kind == "i":
                        R_["e%d" % e][:, 0] = (bone - of[0]) / sc[0]
                base = sum(len(r) for r in rows)
                tri = np.array([[base, base + i, base + i + 1] for i in range(1, len(V) - 1)])
                tris.append(tri[:, ::-1] if flip else tri)
                rows.append(R_)
        L_all = (sd["points"] - t) @ Rm.T
        c = (L_all.min(0) + L_all.max(0)) / 2
        rad = float(np.linalg.norm(L_all - c, axis=1).max()) + THICK
        # the new item: a copy of the owner's chunk without its resources
        base_item = H[oi]
        name = "%s:%s_%s" % (pre, part["name"], tag)
        local = W @ np.linalg.inv(model.items[oi]["w"])
        kids = []
        for kk in base_item.kids:
            n = kk.name.lower()
            if n == "parent":
                kids.append(mmodio.Chunk(kk.name, data=struct.pack("<i", oi)))
            elif n == "name":
                kids.append(mmodio.Chunk(kk.name, data=pstr(name)))
            elif n == "matrix":
                kids.append(mmodio.Chunk(kk.name, data=local.astype("<f4").tobytes()))
            elif n == "flags":
                kids.append(mmodio.Chunk(kk.name, data=kk.data))
        new_items.append(mmodio.Chunk(base_item.name, head=base_item.head, kids=kids))
        log.append("%s: %d polygons, %.2f m2, hinge %s -> %s (chord %.2f / %.2f m), parent %s" % (
            name, len(sd["polys"]), sd["area"], np.round(a, 2), np.round(b, 2), sd["chords"][0], sd["chords"][1], owner.split(":")[-1]))
    H.extend(new_items)
    # bones
    w = target.res.one("WeightMapNames")
    w.data = w.data + b"".join(pstr("%s:%s_%s" % (pre, part["name"], tag)) for part, tag, sd in plates)
    # the stream, indices, subset
    newrows, newtris = np.concatenate(rows), np.concatenate(tris)
    ind = target.res.one("Indices")
    cnt, code = struct.unpack_from("<II", ind.data, 0)
    old = np.frombuffer(ind.data, {101: "<u2", 102: "<u4"}[code], count=cnt, offset=8).astype(np.int64)
    _, o = mmodio._str(vs0.data, 4)
    K = target.res.kids
    stream_index = sum(1 for kk in K if kk.name == "VertexStream")
    base = 0                                                               # first plate vertex in its stream (indices are absolute)
    if stream_index + 1 > MOST_STREAMS:
        # no room for a stream of its own (USN05 crash, B20.8: d3a_val_enemy got a 7th, the game dropped it and read its 128-byte
        # CompressedVertexFormatData with the 6th stream's 96: the file reader lost its place): the plates go to the end of a stream
        # of this mesh with the same layout and the same packing (the skin's own when it is here), so the stream count stays
        same = [k for k, (v, c) in enumerate(target.streams) if v.data[4:o] == vs0.data[4:o] and c is not None and c.data == cf0.data]
        if not same:
            raise SystemExit("mesh has %d streams (limit %d) and none with the skin's layout and packing to take the plates" % (stream_index, MOST_STREAMS))
        stream_index = next((k for k in same if target.streams[k][0] is vs0), same[0])
        vs = target.streams[stream_index][0]
        base = u32(vs.data)
        vs.data = struct.pack("<I", base + len(newrows)) + vs.data[4:] + newrows.tobytes()
        newtris = newtris + base
    if code == 101 and base + len(newrows) >= 65536:
        raise SystemExit("too many plate vertices for 16-bit indices")
    allidx = np.concatenate([old, newtris.reshape(-1)])
    ind.data = struct.pack("<II", len(allidx), code) + allidx.astype("<u2" if code == 101 else "<u4").tobytes()
    if base == 0:
        nvs = mmodio.Chunk("VertexStream", data=struct.pack("<I", len(newrows)) + vs0.data[4:o] + newrows.tobytes())
        ncf = mmodio.Chunk("CompressedVertexFormatData", data=cf0.data)
        icf = max(i for i, kk in enumerate(K) if kk.name in ("CompressedVertexFormatData", "VertexStream"))
        K.insert(icf + 1, nvs)
        K.insert(icf + 2, ncf)
    sc0 = smesh.subs[sk]["chunk"]
    prim = u32(sc0.head)
    head = struct.pack("<5I", prim, base, len(newrows), len(old), len(newtris)) + sc0.head[20:]
    pe = [e for e, mm in enumerate(ms) if mm[1] == "p"][0]
    Lall = np.maximum(-1, newrows["e%d" % pe][:, :3].astype(float) / 32767) * tr0[pe, 0, :3] + tr0[pe, 1, :3]
    c = (Lall.min(0) + Lall.max(0)) / 2
    r = float(np.linalg.norm(Lall - c, axis=1).max())
    kids = []
    for kk in sc0.kids:
        n = kk.name.lower()
        if n == "vertexstreamindex":
            kids.append(mmodio.Chunk(kk.name, data=struct.pack("<I", stream_index)))
        elif n == "boundingsphere":
            kids.append(mmodio.Chunk(kk.name, data=np.array([*c, r], "<f4").tobytes()))
        else:
            kids.append(copy.deepcopy(kk))
    nsub = mmodio.Chunk("Subset", head=head, kids=kids)
    subs_at = [i for i, kk in enumerate(K) if kk.name == "Subset"]
    lp = target.res.one("LODPhases")
    if lp is not None:
        n = u32(lp.data)
        phases = [list(struct.unpack_from("<ffII", lp.data, 4 + 16 * q)) for q in range(n)]
        at = phases[0][3] + 1                                              # right after the last subset of LOD 0
        for ph in phases[1:]:
            ph[2] += 1 if ph[2] >= at else 0
            ph[3] += 1 if ph[3] >= at else 0
        phases[0][3] = at
        lp.data = struct.pack("<I", n) + b"".join(struct.pack("<ffII", *ph) for ph in phases)
    else:
        at = len(subs_at)
    K.insert(subs_at[at] if at < len(subs_at) else subs_at[-1] + 1, nsub)
    dst.parent.mkdir(parents=True, exist_ok=True)
    mmodio.save(dst, root)
    log.append("res %d: +%d bones (%d), %s (%d vertices, %d triangles), subset %d in LOD 0" % (
        target.ri, nb, len(target.wm) + nb, "+1 stream" if base == 0 else "at the end of stream %d (from vertex %d)" % (stream_index, base),
        len(newrows), len(newtris), at))
    return log


def make_checked(src, dst, root_x=None):
    """make with the wing-bone line, else with the whole lower skin's line; the first one the check passes"""
    tried = []
    for mode in ("wing", "all", "flat"):
        try:
            log = make(src, dst, root_x, mode)
        except SystemExit as e:
            tried.append("%s: %s" % (mode, e))
            continue
        bad = check(dst)
        if not bad:
            return log + ["line of the lower skin: %s" % mode], []
        tried.append("%s: %s" % (mode, "; ".join(bad)))
    return tried, tried


# ---------------------------------------------------------------- check
def check(path, plant=None):
    """problems of a model with flaps (empty = good)"""
    bad = []
    model = mmodio.Model(path)
    if plant == "no_item":
        model.items = [it for it in model.items if not it["name"].lower().endswith(":flap_r")]
    for ri, r in enumerate(model.resources):                               # the game keeps MOST_STREAMS per mesh; past it the reader loses its place
        n = sum(1 for k in (r.kids or []) if k.name.lower() == "vertexstream")
        if n > MOST_STREAMS:
            bad.append("res %d: %d vertex streams > %d" % (ri, n, MOST_STREAMS))
    names = {it["name"].split(":")[-1].lower(): i for i, it in enumerate(model.items)}
    wanted = ["Flap"] + [n for n in PARTS if n != "Flap" and any(k.startswith(n.lower() + "_") for k in names)]
    for (pn, part), (tag, side) in ((x, y) for x in ((n, PARTS[n]) for n in wanted) for y in SIDES):
        label = "%s_%s" % (pn, tag)
        i = names.get(label.lower())
        if i is None:
            bad.append("no item " + label)
            continue
        it = model.items[i]
        if not 0 <= it["parent"] < i:
            bad.append("%s: parent %d not before it" % (label, it["parent"]))
        W = it["w"].copy()
        if plant == "turned":
            W[:3, :3] = np.array([[0, 0, 1], [0, 1, 0], [-1, 0, 0]]) @ W[:3, :3]
        if abs(W[0, 0]) < 0.9:
            bad.append("%s: X axis not along the span (%s)" % (label, np.round(W[0, :3], 2)))
        if np.sign(W[3, 0]) != side:
            bad.append("%s: on the wrong side" % label)
        found = False
        for ri, r in enumerate(model.resources):
            if r.name.lower() != "matrixindexedmesh":
                continue
            m = Mesh(model, ri)
            if len(m.wm) > MOST_BONES:
                bad.append("res %d: %d bones > %d" % (ri, len(m.wm), MOST_BONES))
            if it["name"] not in m.wm:
                continue
            b = m.wm.index(it["name"])
            for k, s in enumerate(m.subs):
                vs, cf = m.streams[s["stream"]]
                fmt, at, raw, tr = mmodio.decode_stream(vs, cf)
                if "i" not in at:
                    continue
                sel = np.floor(at["i"][:, 0] + 1e-4).astype(int) == b
                if not sel.any():
                    continue
                found = True
                P = at["p"][sel, :3]
                if plant == "high":
                    P = P + np.array([0, 0.3, 0])
                if plant == "big":
                    P = P * 3
                Pw = mmodio.xf(P, W)[:, :3]
                size = P.max(0) - P.min(0)
                if not (part["span"][0] < size[0] < part["span"][1] and size[2] < part["chord"] and size[1] < 0.3):
                    bad.append("%s: plate %s m (span %.1f-%.1f, chord < %.1f, depth < 0.3)" % (label, np.round(size, 2), *part["span"], part["chord"]))
                if P[:, 2].max() > 0.03:
                    bad.append("%s: plate reaches %.2f m ahead of the hinge" % (label, P[:, 2].max()))
                if abs(P[:, 1]).max() > 0.25:
                    bad.append("%s: plate %.2f m off the hinge plane" % (label, abs(P[:, 1]).max()))
                if not (np.abs(Pw[:, 0]).min() > 0.3):
                    bad.append("%s: inside the fuselage" % label)
        if not found:
            bad.append("%s: no vertices on its bone" % label)
    return bad


def plants(src):
    import tempfile
    tmp = Path(tempfile.mkdtemp()) / Path(src).name
    log, base = make_checked(src, tmp)
    print("\n".join(log))
    if base:
        print("FAIL check of the good model: " + "; ".join(base))
        return 1
    missed = [p for p in ("no_item", "turned", "high", "big") if not check(tmp, p)]
    # a real file with 7 streams in its first mesh (the USN05 crash of B20.8): the last stream and its packing again, until there are 7
    root, _ = mmodio.load(tmp)
    mesh = next(r for r in root.one("Resource").kids if r.kids and any(k.name.lower() == "vertexstream" for k in r.kids))
    K = mesh.kids
    while sum(1 for k in K if k.name.lower() == "vertexstream") <= MOST_STREAMS:
        last = max(i for i, k in enumerate(K) if k.name.lower() == "vertexstream")
        pair = [copy.deepcopy(k) for k in K[last:last + 2] if k.name.lower() in ("vertexstream", "compressedvertexformatdata")]
        K[last + len(pair):last + len(pair)] = pair
    seven = tmp.with_name("seven_" + tmp.name)
    mmodio.save(seven, root)
    if not check(seven):
        missed.append("seven_streams")
    for p in ("no_item", "turned", "high", "big", "seven_streams"):
        print("plant %-8s -> %s" % (p, "NOT CAUGHT" if p in missed else "caught"))
    return 1 if missed else 0


# ---------------------------------------------------------------- picture (offline, PIL): from behind, below and to the left
def triangles(model, deg):
    """world triangles of the LOD0 skin + plates, plates turned down by deg"""
    tris = []
    flaps = {i for i, it in enumerate(model.items) if it["name"].split(":")[-1].lower().startswith(("flap_", "divebrake_"))}
    for ri, r in enumerate(model.resources):
        if r.name.lower() != "matrixindexedmesh":
            continue
        m = Mesh(model, ri)
        first, last = (m.lods[0][2], m.lods[0][3]) if m.lods else (0, len(m.subs) - 1)
        for k in range(first, last + 1):
            s = m.subs[k]
            if not s["shader"].lower().startswith("airplane"):
                continue
            vs, cf = m.streams[s["stream"]]
            fmt, at, raw, tr = mmodio.decode_stream(vs, cf)
            if "i" not in at:
                continue
            B = np.floor(at["i"][:, 0] + 1e-4).astype(int)
            P = at["p"][:, :3].copy()
            Pw = np.zeros_like(P)
            for b in np.unique(B):
                i = model.byname[m.wm[b]]
                W = model.items[i]["w"]
                Q = P[B == b]
                if i in flaps:
                    a = np.radians(deg)
                    # trailing edge (local -z) down: the sign as flaps.h works it out
                    Rm = W[:3, :3]
                    aft = Rm @ np.array([0.0, 0.0, -1.0])                        # the model's aft in the item's frame
                    move = np.cross([1.0, 0, 0], aft) @ Rm
                    way = -1.0 * (1 if move[1] > 0 else -1)
                    c, sn = np.cos(way * a), np.sin(way * a)
                    rot = np.array([[1, 0, 0], [0, c, sn], [0, -sn, c]])            # rows: Rodrigues about x for row vectors
                    Q = Q @ rot
                Pw[B == b] = mmodio.xf(Q, W)[:, :3]
            T = m.idx[s["i0"]:s["i0"] + 3 * s["tc"]].reshape(-1, 3).astype(int)
            tris.append(Pw[T])
    return np.concatenate(tris)


def picture(path, out, deg=45.0):
    from PIL import Image, ImageDraw
    model = mmodio.Model(path)
    panels = []
    for d in (0.0, deg):
        T = triangles(model, d)
        yaw, pitch = np.radians(VIEW[0]), np.radians(VIEW[1])             # from behind and below
        cy, sy, cp, sp = np.cos(yaw), np.sin(yaw), np.cos(pitch), np.sin(pitch)
        Ry = np.array([[cy, 0, -sy], [0, 1, 0], [sy, 0, cy]])
        Rx = np.array([[1, 0, 0], [0, cp, sp], [0, -sp, cp]])
        V = T.reshape(-1, 3) @ Ry @ Rx
        V = V.reshape(-1, 3, 3)
        n = np.cross(V[:, 1] - V[:, 0], V[:, 2] - V[:, 0])
        n /= np.maximum(np.linalg.norm(n, axis=1, keepdims=True), 1e-9)
        light = np.clip(np.abs(n @ np.array([0.3, 0.6, -0.7]) / np.linalg.norm([0.3, 0.6, -0.7])), 0.15, 1.0)
        order = np.argsort(-V[:, :, 2].mean(1))
        W_, H_ = 900, 520
        img = Image.new("RGB", (W_, H_), (200, 215, 230))
        dr = ImageDraw.Draw(img)
        span = np.abs(V[:, :, :2]).max() * 1.05
        sc = min(W_, H_ * 1.6) / (2 * span)
        for i in order:
            pts = [(W_ / 2 + p[0] * sc, H_ / 2 - p[1] * sc) for p in V[i]]
            g = int(60 + 170 * light[i])
            dr.polygon(pts, fill=(g, g, int(g * 0.95)))
        dr.text((10, 10), "%s  flaps %.0f deg" % (Path(path).name, d), fill=(0, 0, 0))
        panels.append(img)
    both = Image.new("RGB", (panels[0].width * 2, panels[0].height))
    both.paste(panels[0], (0, 0))
    both.paste(panels[1], (panels[0].width, 0))
    both.save(out)


def main(av):
    if not av:
        print(__doc__)
        return 2
    cmd = av[0]
    if cmd == "make":
        root_x = float(av[av.index("--root") + 1]) if "--root" in av else None
        log, bad = make_checked(av[1], av[2], root_x)
        print("\n".join(log))
        print("check: " + ("PASS" if not bad else "FAIL"))
        return 1 if bad else 0
    if cmd == "stage":
        game, overlay, out = Path(av[1]), Path(av[2]), Path(av[3])
        failed = 0
        for rel in TARGETS:
            src, origin = overlay / "models/planes" / rel, "overlay"
            if not src.exists():
                src, origin = game / "models/planes" / rel, "game"
            if not src.exists():
                print("skip %s (not in the game)" % rel)
                continue
            dst = out / "models/planes" / rel
            log, bad = make_checked(src, dst)
            if bad and dst.exists():
                dst.unlink()                                                # no half-made model in the layer
            print("%s %s (from the %s)\n  %s" % ("PASS" if not bad else "FAIL", rel, origin, "\n  ".join(log)))
            failed += bool(bad)
        return 1 if failed else 0
    if cmd == "check":
        bad = [(f, check(f)) for f in av[1:]]
        for f, b in bad:
            print("%s %s %s" % ("PASS" if not b else "FAIL", f, "; ".join(b)))
        return 1 if any(b for f, b in bad) else 0
    if cmd == "plants":
        return plants(av[1])
    if cmd == "picture":
        deg = float(av[av.index("--deg") + 1]) if "--deg" in av else 45.0
        if "--view" in av:
            VIEW[:] = [float(av[av.index("--view") + 1]), float(av[av.index("--view") + 2])]
        picture(av[1], av[2], deg)
        return 0
    print(__doc__)
    return 2


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
