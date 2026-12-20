"""A26 root fix (17/12): ConvexObject hit/physics hulls left at the template size (Adams for kongo/kilmuir, U-2501 for the subs)
while the GeomMesh damage zones were scaled to the new ship. SubNew.cs and the kongo/kilmuir build scaled GeomMesh only.
Each ConvexObject is scaled about the origin per axis so that the main hull convex spans the GeomMesh box, the same
affine scale ShipNew.cs/Burke.cs use (tools_mmod/Convex.cs Scale: positions *s, face normals by the inverse transpose,
edge directions *s, topology unchanged so the hull stays convex).

python fix_convex_1712.py check <mmod>...        report convex vs GeomMesh
python fix_convex_1712.py fix <out_dir> <mmod>... write fixed copies to out_dir (never in place)
"""
import os, struct, sys
import numpy as np
sys.path.insert(0, r"E:\BSP_cold\claude1\ships_fix_1612\tools")
import mmodio

I = lambda b, o: struct.unpack_from("<i", b, o)[0]


def convex_walk(v):
    """offsets of vertex positions, face normals, directions; asserts the full length is consumed"""
    o, nv = 8, I(v, 4); vp = []
    for _ in range(nv):
        vp.append(o); o += 12
        for _ in range(3): o += 4 + 4 * I(v, o)
    nf = I(v, o); o += 4; fn = []
    for _ in range(nf):
        fn.append(o); o += 12
        for _ in range(2): o += 4 + 4 * I(v, o)
    ne = I(v, o); o += 4 + 20 * ne
    nd = I(v, o); o += 4; dd = []
    for _ in range(nd): dd.append(o); o += 12
    assert o == len(v), "ConvexObject length mismatch"
    return vp, fn, dd


def convex_box(v):
    vp, _, _ = convex_walk(v)
    P = np.array([struct.unpack_from("<3f", v, o) for o in vp])
    return P.min(0), P.max(0), P


def scale(v, s):
    b = bytearray(v); vp, fn, dd = convex_walk(v)
    for o in vp:
        struct.pack_into("<3f", b, o, *(np.array(struct.unpack_from("<3f", v, o)) * s))
    for offs, f in ((fn, 1 / s), (dd, s)):
        for o in offs:
            x = np.array(struct.unpack_from("<3f", v, o), dtype=np.float32) * f
            l = np.linalg.norm(x)
            if l > 1e-12: struct.pack_into("<3f", b, o, *(x / l))
    return bytes(b)


def convexity(v):
    vp, fn, _ = convex_walk(v)
    P = np.array([struct.unpack_from("<3f", v, o) for o in vp])
    worst = 0.0
    for o in fn:
        n = np.array(struct.unpack_from("<3f", v, o)); q = o + 12; c = I(v, q); v0 = I(v, q + 4)
        worst = max(worst, float((P @ n - P[v0] @ n).max()))
    return worst


def geom_box(chunk):
    """GeomMesh vertex extents (Convex.cs GeomBox layout: n strings, then vertex count + float3s)"""
    b = chunk.data; o, n = 4, I(b, 0)
    for _ in range(n): o += 8 + I(b, o)
    vc = I(b, o); o += 4
    P = np.frombuffer(b, "<f4", count=3 * vc, offset=o).reshape(-1, 3)
    return P.min(0), P.max(0)


def analyse(path):
    root, raw = mmodio.load(path)
    R = root.one("Resource").kids
    g = [geom_box(c) for c in R if c.name == "GeomMesh"]
    gmin = np.min([x[0] for x in g], 0); gmax = np.max([x[1] for x in g], 0)
    cv = [(i, c) for i, c in enumerate(R) if c.name == "ConvexObject"]
    main = max(cv, key=lambda t: np.prod(convex_box(t[1].data)[1] - convex_box(t[1].data)[0]))
    cmin, cmax, _ = convex_box(main[1].data)
    s = (gmax - gmin) / (cmax - cmin)
    return root, raw, R, cv, main, (gmin, gmax), (cmin, cmax), s


def main(argv):
    mode = argv[0]
    out = argv[1] if mode == "fix" else None
    files = argv[2:] if mode == "fix" else argv[1:]
    for f in files:
        root, raw, R, cv, main_cv, gb, cb, s = analyse(f)
        assert mmodio.ser([root]) == raw, "roundtrip not byte-exact: " + f
        print("%s: geom %s..%s convex %s..%s scale %s" % (os.path.basename(f), np.round(gb[0], 1), np.round(gb[1], 1), np.round(cb[0], 1), np.round(cb[1], 1), np.round(s, 3)))
        if mode != "fix": continue
        for i, c in cv:
            c.data = scale(c.data, s)
            mn, mx, _ = convex_box(c.data)
            print("   convex %d -> %s..%s convexity %.4f" % (i, np.round(mn, 2), np.round(mx, 2), convexity(c.data)))
        os.makedirs(out, exist_ok=True)
        mmodio.save(os.path.join(out, os.path.basename(f)), root)


if __name__ == "__main__":
    main(sys.argv[1:])
