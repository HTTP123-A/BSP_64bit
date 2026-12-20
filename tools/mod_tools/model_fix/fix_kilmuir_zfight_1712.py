"""Kilmuir: brown/grey triangle patches on decks and roofs (owner/coordinator 17/12, SHIPCAM_D 04_T992_stern180_1).
Root cause: the source (SketchUp export -> twosided import) has every deck face 4 times: up and down, each once with the deck
material (KilDeck, brown) and once with the steel material (KilSteel, grey). The up-facing brown and up-facing grey copies are
coplanar and z-fight (and the SHIPHD bake gave both their own atlas area), so the screen shows a random triangle mix.
Fix (all LODs of the hull mesh): a brown triangle and a same-facing parallel non-brown one within 2 cm of its plane that
overlap in that plane (flat or sloped decks) lose one copy: facing up/sideways keeps the brown (painted deck), facing down
keeps the grey (underside). A copy the kept colour covers completely is made degenerate; a partly covered one (different triangulation)
keeps its area but gets 3 own vertices moved SINK behind, so the kept colour wins by depth and no hole opens.
Old vertices, UVs and the atlas stay byte-identical.
python fix_kilmuir_zfight_1712.py <in.mmod> <atlas.png|.dds> <out.mmod> [--check]
"""
import struct, sys
import numpy as np
from PIL import Image
sys.path.insert(0, r"E:\BSP_cold\claude1\ships_fix_1612\tools")
import mmodio


def inside(p, tri):
    a, b, c = tri
    s = lambda p1, p2, p3: (p1[0] - p3[0]) * (p2[1] - p3[1]) - (p2[0] - p3[0]) * (p1[1] - p3[1])
    d1, d2, d3 = s(p, a, b), s(p, b, c), s(p, c, a)
    return not ((d1 < 0 or d2 < 0 or d3 < 0) and (d1 > 0 or d2 > 0 or d3 > 0))


def samples(t):
    c = t.mean(0)
    return [c] + [(2 * c + t[k]) / 3 for k in range(3)] + [(c + t[k] + t[(k + 1) % 3]) / 3 for k in range(3)]


def overlap(ti, tj):
    """plan-view overlap: an inner sample point of one triangle inside the other (fans of long thin triangles miss centroids)"""
    return any(inside(p, ti) for p in samples(tj)) or any(inside(p, tj) for p in samples(ti))


def colour_class(img, U):
    """U: (ntri, 3, 2) atlas uv; colour = mean of the centroid and 3 inner points (bake grime/AO make single texels noisy)."""
    h, w = img.shape[:2]; c = U.mean(1)
    cols = []
    for p in [c] + [(2 * c + U[:, k]) / 3 for k in range(3)]:
        x = np.clip((p[:, 0] % 1.0) * w, 0, w - 1).astype(int); y = np.clip((p[:, 1] % 1.0) * h, 0, h - 1).astype(int)
        cols.append(img[y, x].astype(float))
    c = np.mean(cols, 0); r = (c[:, 0] - c[:, 2]) / (c[:, 0] + 1)
    k = np.zeros(len(c), int)
    k[r > 0.3] = 1          # brown deck (KilDeck bakes to r ~0.54)
    k[r < 0.1] = 2          # grey steel (KilSteel bakes to r ~ -0.04)
    return k


def fix_subset(P, N, UV, T, img):
    """Z-fighting pair = a brown triangle and a non-brown triangle facing the same way, parallel (normal dot > 0.995),
    within 2 cm of each other's plane, overlapping in that plane (decks are flat or sloped). On top/side surfaces the
    non-brown copy is dropped, on undersides the brown one; a copy is dropped only when the kept colour covers it
    completely (all 7 inner sample points), so no hole can open where the two triangulations differ."""
    A = P[T]; n = np.cross(A[:, 1] - A[:, 0], A[:, 2] - A[:, 0]); ln = np.linalg.norm(n, axis=1)
    ok = ln > 1e-9; n = n / np.maximum(ln, 1e-12)[:, None]
    vn = N[T].mean(1); n = n * np.where((n * vn).sum(1) < 0, -1, 1)[:, None]      # orient by the vertex normals
    C = A.mean(1); cls = colour_class(img, UV[T]); brown = ok & (cls == 1)
    near = np.where(ok)[0]
    g = {}
    for j in near: g.setdefault(tuple((C[j] // 3).astype(int)), []).append(j)
    drop = []
    for i in np.where(brown)[0]:
        key = (C[i] // 3).astype(int)
        for j in [j for d0 in (-1, 0, 1) for d1 in (-1, 0, 1) for d2 in (-1, 0, 1) for j in g.get((key[0] + d0, key[1] + d1, key[2] + d2), [])]:
            if brown[j] or n[i] @ n[j] < 0.995 or abs((C[j] - C[i]) @ n[i]) > 0.02: continue
            ax = [k for k in range(3) if k != int(np.argmax(np.abs(n[i])))]
            if overlap(A[i][:, ax], A[j][:, ax]):
                drop.append(j if n[i][1] >= -0.3 else i)
    drop = sorted(set(drop)); out = []; part = []
    for d in drop:      # coverage by the other colour, coplanar, not itself dropped
        ax = [k for k in range(3) if k != int(np.argmax(np.abs(n[d])))]; key = (C[d] // 3).astype(int)
        cov = [j for d0 in (-1, 0, 1) for d1 in (-1, 0, 1) for d2 in (-1, 0, 1) for j in g.get((key[0] + d0, key[1] + d1, key[2] + d2), [])
               if brown[j] != brown[d] and n[d] @ n[j] > 0.995 and abs((C[j] - C[d]) @ n[d]) < 0.02]
        if all(any(inside(p, A[j][:, ax]) for j in cov) for p in samples(A[d][:, ax])): out.append(d)
        else: part.append(d)
    return out, part, n


SINK = 0.03   # m: a partly covered losing copy gets its own 3 vertices moved this far behind the kept colour


def main(src, atlas, dst, check=False):
    root, raw = mmodio.load(src)
    assert mmodio.ser([root]) == raw
    img = np.asarray(Image.open(atlas).convert("RGB"))
    R = root.one("Resource").kids
    hull = max((r for r in R if r.name in ("Mesh", "MatrixIndexedMesh")), key=lambda r: len(r.one("Indices").data))
    st, idx, subs, lods, wm = mmodio.mesh_parts(hull)
    new = idx.astype(np.int64).copy(); total = 0
    for k, s in enumerate(subs):
        vs, cf = st[s["stream"]]
        fmt, a, rows, tr = mmodio.decode_stream(vs, cf)
        ms, dt = mmodio.stream_layout(fmt)
        P = a["p"][:, :3]; N = a["n"][:, :3]; UV = a["u0"][:, :2]
        T = new[s["i0"]:s["i0"] + 3 * s["tc"]].reshape(-1, 3)
        d, part, n = fix_subset(P, N, UV, T, img)
        print("subset %d (%s): %d tris, %d z-fighting copies dropped, %d partly covered copies sunk %.0f cm" % (k, s["tex"][0][1], s["tc"], len(d), len(part), SINK * 100))
        total += len(d) + len(part)
        if d: T[d] = T[d][:, :1]
        if part and not check:
            assert len(rows) == s["vc"] and s["v0"] == 0, "subset must own its stream"
            pe = [e for e, m in enumerate(ms) if m[1] == "p"][0]
            add = rows[T[part].reshape(-1)].copy()
            q = P[T[part].reshape(-1)] - SINK * np.repeat(n[part], 3, 0)
            sc, of = tr[pe, 0, :3], tr[pe, 1, :3]
            enc = np.round((q - of) / sc * 32767)
            over = np.abs(enc).max() / 32767
            assert over < 1.02, "sunk vertex far outside the stream box %.3f" % over
            if over > 1: print("  clamp to the stream box (%.4f of the half-size)" % over)
            enc = np.clip(enc, -32767, 32767)
            add["e%d" % pe][:, :3] = enc.astype("<i2")
            base = len(rows); assert base + len(add) < 65535
            T[part] = (base + np.arange(len(add))).reshape(-1, 3)
            _, o = mmodio._str(vs.data, 4)
            vs.data = struct.pack("<I", base + len(add)) + vs.data[4:o] + rows.tobytes() + add.tobytes()
            h = list(struct.unpack_from("<5I", s["chunk"].head, 0)); h[2] = base + len(add)
            s["chunk"].head = struct.pack("<5I", *h) + s["chunk"].head[20:]
    if check: return total
    ind = hull.one("Indices"); cnt, code = struct.unpack_from("<II", ind.data, 0)
    assert code == 101 or new.max() < 2 ** 32
    ind.data = struct.pack("<II", cnt, code) + new.astype("<u2" if code == 101 else "<u4").tobytes()
    mmodio.save(dst, root)
    return total


if __name__ == "__main__":
    print("changed", main(sys.argv[1], sys.argv[2], sys.argv[3], "--check" in sys.argv))
