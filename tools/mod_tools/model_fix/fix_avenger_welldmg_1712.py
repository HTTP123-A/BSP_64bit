"""TBF/TBM Avenger: black blotch in the main-gear well under the wing (owner 17/12, seen with the gear up).
Root cause: the bullet-hole layer (subset planedamage.tga, drawn even when the plane is undamaged) was snapped onto the CC skin
(PLANE_DMG, -1 cm under the skin = hidden behind it). Where the CC wing has its gear well (disc |x| 2.66 z 0.475 + strut slot)
the old stock underside had skin, so those hole decals now float in the open well, 1-20 cm in front of the grey well ceiling:
from below a black patch in the well. Fix: the damage-layer triangles that lie in the well opening and outside the CC shell
(even number of CC surfaces below them) are made degenerate, every LOD. Nothing else changes.
python fix_avenger_welldmg_1712.py <in.mmod> <out.mmod>
"""
import struct, sys
import numpy as np
sys.path.insert(0, r"E:\BSP_cold\claude1\ships_fix_1612\tools")
import mmodio

WELL_X, WELL_Z, WELL_R = 2.66, 0.475, 0.58
SLOT = dict(x0=1.05, x1=2.75, z0=-0.1, z1=0.85)


def main(src, dst):
    root, raw = mmodio.load(src); assert mmodio.ser([root]) == raw
    m = mmodio.Model(src); r0 = root.one("Resource").kids[0]
    st, idx, subs, lods, wm = mmodio.mesh_parts(r0)
    def world(s):
        a = mmodio.decode_stream(*st[s["stream"]])[1]
        B = np.floor(a["i"][:, 0] + 1e-4).astype(int); P = a["p"][:, :3]; W = np.zeros_like(P)
        for b in np.unique(B): W[B == b] = mmodio.xf(P[B == b], m.items[m.byname[wm[b]]]["w"])[:, :3]
        return W
    # CC shell (LOD0 AvengerUltra subsets, rest pose) for the inside/outside test
    sh = []
    for si in range(lods[0][2], lods[0][3] + 1):
        s = subs[si]
        if s["tex"] and "avengerultra" in s["tex"][0][1].lower():
            W = world(s); T = idx[s["i0"]:s["i0"] + 3 * s["tc"]].astype(int).reshape(-1, 3)
            sh.append(W[T[(T[:, 0] != T[:, 1]) & (T[:, 1] != T[:, 2])]])
    TR = np.concatenate(sh); A, Bv, C = TR[:, 0], TR[:, 1], TR[:, 2]
    v0 = Bv[:, [0, 2]] - A[:, [0, 2]]; v1 = C[:, [0, 2]] - A[:, [0, 2]]
    dd = v0[:, 0] * v1[:, 1] - v0[:, 1] * v1[:, 0]; ok = np.abs(dd) > 1e-9; dd = np.where(ok, dd, 1)
    def below(x, y, z):
        v2 = np.array([x, z]) - A[:, [0, 2]]
        u = (v2[:, 0] * v1[:, 1] - v2[:, 1] * v1[:, 0]) / dd; v = (v0[:, 0] * v2[:, 1] - v0[:, 1] * v2[:, 0]) / dd
        k = ok & (u >= 0) & (v >= 0) & (u + v <= 1)
        h = A[k, 1] + u[k] * (Bv[k, 1] - A[k, 1]) + v[k] * (C[k, 1] - A[k, 1])
        return int((h < y - 1e-3).sum())
    new = idx.astype(np.int64).copy(); total = 0
    for si, s in enumerate(subs):
        if not (s["tex"] and "planedamage" in s["tex"][0][1].lower()): continue
        W = world(s); T = new[s["i0"]:s["i0"] + 3 * s["tc"]].reshape(-1, 3)
        live = np.where((T[:, 0] != T[:, 1]) & (T[:, 1] != T[:, 2]))[0]
        c = W[T[live]].mean(1); ax = np.abs(c[:, 0])
        foot = ((np.hypot(ax - WELL_X, c[:, 2] - WELL_Z) < WELL_R)
                | ((ax > SLOT["x0"]) & (ax < SLOT["x1"]) & (c[:, 2] > SLOT["z0"]) & (c[:, 2] < SLOT["z1"]))) & (c[:, 1] < 0.15)
        kill = [live[j] for j in np.where(foot)[0] if below(*c[j]) % 2 == 0]
        T[kill] = T[kill][:, :1]; total += len(kill)
        print("subset %d (%s): %d of %d damage-layer tris in the open gear well made degenerate" % (si, s["tex"][0][1], len(kill), len(live)))
    ind = r0.one("Indices"); cnt, code = struct.unpack_from("<II", ind.data, 0)
    ind.data = struct.pack("<II", cnt, code) + new.astype("<u2" if code == 101 else "<u4").tobytes()
    mmodio.save(dst, root)
    return total


if __name__ == "__main__":
    main(sys.argv[1], sys.argv[2])
