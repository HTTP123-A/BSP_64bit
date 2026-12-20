"""TBF/TBM Avenger root fix (17/12, owner report: bomb-bay doors do not open right, odd parts at the gear).
Found offline (mmodlib + stock pre_PLANES compare):
 1. make_tbf.ps1 DropBox kept the CC BY skin's own belly panel over the bomb bay (bone 0, |x| <= 0.45, z -2.74..2.28,
    y -1.05..-0.83): it lies 2-7 cm BELOW the stock bay doors, so the doors are hidden in it, and when Shift opens them they
    swing out through a belly that stays shut.
 2. The skin's bay has no well: removing the belly alone would show the inside of the hull. The stock well (54 triangles,
    walls + ceiling at y -0.24) is still in the file: stream 2 is byte-identical to stock stream 2, only its triangles were dropped.
 3. Leftover CC gear struts on the fuselage bone (upper oleo stubs at |x| 1.10..1.29, y -0.94..-0.06, plus the small side braces):
    they stay hanging when the stock gear (which moves) retracts.
Fix (data only, no vertex re-encoding): skin triangles of 1 and 3 are made degenerate in every LOD (same as STOCKHD6 did);
the stock well triangles are appended at the end of the Indices chunk and the shared stock-texture subsets (2/6/10, which end the
buffer) grow by them; their v0/vc widen to the indices used. Hierarchy, Aux, Note, AnimationChannels, GeomMesh, Convex: unchanged.
python fix_avenger_bay_1712.py <current.mmod> <stock.mmod> <out.mmod>
"""
import struct, sys
import numpy as np
sys.path.insert(0, r"E:\BSP_cold\claude1\ships_fix_1612\tools")
import mmodio

BAY = dict(x=0.47, z0=-2.75, z1=2.30, ytop=-0.6)
WELL = dict(x=0.50, z0=-2.80, z1=2.35, y0=-1.0, y1=-0.1)


def comps(P, T):
    key, parent = {}, list(range(len(T)))
    def f(i):
        while parent[i] != i: parent[i] = parent[parent[i]]; i = parent[i]
        return i
    for ti, t in enumerate(T):
        for v in t:
            k = tuple(np.round(P[v], 3))
            if k in key:
                a, b = f(ti), f(key[k])
                if a != b: parent[a] = b
            else: key[k] = ti
    return np.array([f(i) for i in range(len(T))])


def main(cur, stock, out):
    root, raw = mmodio.load(cur)
    assert mmodio.ser([root]) == raw
    mesh = root.one("Resource").kids[0]
    st, idx, subs, lods, wm = mmodio.mesh_parts(mesh)
    sroot, _ = mmodio.load(stock); smesh = sroot.one("Resource").kids[0]
    sst, sidx, ssubs, slods, swm = mmodio.mesh_parts(smesh)
    skin = [k for k, s in enumerate(subs) if s["tex"] and s["tex"][0][1].lower() == "avengerultra.dds"]
    stk = [k for k, s in enumerate(subs) if s["stream"] != subs[skin[0]]["stream"] and s["shader"].startswith("airplanerp")]
    sid = subs[stk[0]]["stream"]
    assert all(subs[k]["i0"] == subs[stk[0]]["i0"] and subs[k]["tc"] == subs[stk[0]]["tc"] for k in stk)
    assert subs[stk[0]]["i0"] + 3 * subs[stk[0]]["tc"] == len(idx), "stock subsets must end the index buffer"
    ssid = [s["stream"] for s in ssubs if s["shader"].startswith("airplanerp")][0]
    assert st[sid][0].data == sst[ssid][0].data, "stream is not the stock stream"
    new = idx.astype(np.int64).copy()
    a = mmodio.decode_stream(*st[subs[skin[0]]["stream"]])[1]
    P = a["p"][:, :3]; B = np.floor(a["i"][:, 0] + 1e-4).astype(int)
    report = []
    for k in skin:
        s = subs[k]; T = new[s["i0"]:s["i0"] + 3 * s["tc"]].reshape(-1, 3)
        b0 = (B[T] == 0).all(1); Q = P[T]
        bay = b0 & ((np.abs(Q[:, :, 0]) <= BAY["x"]) & (Q[:, :, 2] >= BAY["z0"]) & (Q[:, :, 2] <= BAY["z1"]) & (Q[:, :, 1] < BAY["ytop"])).all(1)
        cand = np.where(b0 & (np.abs(Q[:, :, 0]).min(1) > 0.95) & (np.abs(Q[:, :, 0]).max(1) < 1.40) & (Q[:, :, 1].max(1) < 0.0)
                        & (Q[:, :, 2].min(1) > -0.1) & (Q[:, :, 2].max(1) < 0.85))[0]
        gear = np.zeros(len(T), bool)
        if len(cand):
            lab = comps(P, T[cand])
            for l in np.unique(lab):
                q = P[T[cand[lab == l]]].reshape(-1, 3)
                if q[:, 1].min() < -0.85 and q[:, 1].max() < -0.0 and q[:, 2].max() - q[:, 2].min() < 0.7:
                    gear[cand[lab == l]] = True
        kill = bay | gear
        T[kill] = T[kill][:, :1]          # degenerate: all three corners on the first vertex
        report.append("skin subset %d: bay belly %d tris, gear stubs %d tris made degenerate" % (k, bay.sum(), gear.sum()))
    sa = mmodio.decode_stream(*sst[ssid])[1]; SP = sa["p"][:, :3]; SB = np.floor(sa["i"][:, 0] + 1e-4).astype(int)
    s0 = [s for s in ssubs if s["shader"].startswith("airplanerp")][0]
    ST = sidx[s0["i0"]:s0["i0"] + 3 * s0["tc"]].astype(np.int64).reshape(-1, 3); SQ = SP[ST]
    well = ((np.abs(SQ[:, :, 0]) <= WELL["x"]) & (SQ[:, :, 2] >= WELL["z0"]) & (SQ[:, :, 2] <= WELL["z1"])
            & (SQ[:, :, 1] > WELL["y0"]) & (SQ[:, :, 1] < WELL["y1"])).all(1) & (SB[ST] == 0).all(1)
    W = ST[well]
    report.append("stock bay well: %d tris appended to subsets %s" % (len(W), stk))
    new = np.concatenate([new, W.reshape(-1)])
    assert new.max() < 65536
    ind = mesh.one("Indices"); cnt, code = struct.unpack_from("<II", ind.data, 0); assert code == 101
    ind.data = struct.pack("<II", len(new), code) + new.astype("<u2").tobytes()
    lo = int(min(new[subs[stk[0]]["i0"]:].min(), subs[stk[0]]["v0"])); hi = int(max(new[subs[stk[0]]["i0"]:].max() + 1, subs[stk[0]]["v0"] + subs[stk[0]]["vc"]))
    for k in stk:
        c = subs[k]["chunk"]; prim, v0, vc, i0, tc = struct.unpack_from("<5I", c.head, 0)
        c.head = struct.pack("<5I", prim, lo, hi - lo, i0, tc + len(W)) + c.head[20:]
    mmodio.save(out, root)
    print("\n".join(report))


if __name__ == "__main__":
    main(*sys.argv[1:4])
