"""TBF/TBM Avenger tail (owner 17/12, SHIPCAM_E 05_113_bomb_below120_0: two tailwheels, rods, a detached dark-blue panel).
Root cause, like the bay/gear (AVENGERBAY_1712):
 - the CC BY skin brings its own tailwheel + strut, skinned to the tail bone (farok_robantott) = fixed, always down, next to the
   stock moving tailwheel (farokfuto, retracts 0.33 m up), plus a fixed blade (hook/strut fairing) joined to the skin that hangs
   0.5 m below the belly. -> these CC pieces are made degenerate (all LODs).
 - the stock tailwheel doors (balfarokfedo / jobbfarokfedo) close at the stock belly line, 3-6 cm below the CC skin (CC tail
   is slimmer): closed they hang under the belly as a dark panel. -> both door items move up DOOR_DY (rest matrix and every
   Position.Y key of their AnimationChannels), so closed they sit just inside the CC skin.
Stock parts, frames and animations otherwise unchanged.
python fix_avenger_tail_1712.py <in.mmod> <out.mmod>
"""
import struct, sys
import numpy as np
sys.path.insert(0, r"E:\BSP_cold\claude1\ships_fix_1612\tools")
import mmodio

DOOR_DY = 0.065
BOX = dict(x=0.07, ymax=-0.27, z0=-5.85, z1=-4.85)


def comps(P, T):
    key = {}; parent = list(range(len(T)))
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


def shift_pos_y(blob, dy):
    """AnimationChannels blob: ChannelAnimation 'Position.Y' -> every AnimationKey value (+4) += dy"""
    b = bytearray(blob); o = 0; n = 0
    while o < len(b):
        nl = struct.unpack_from("<I", b, o)[0]; name = bytes(b[o + 4:o + 4 + nl]).decode(); o += 4 + nl
        size = struct.unpack_from("<I", b, o)[0]; o += 4; p0 = o; o += size
        if name != "ChannelAnimation": continue
        cl = struct.unpack_from("<I", b, p0)[0]; ch = bytes(b[p0 + 4:p0 + 4 + cl]).decode()
        q = p0 + 4 + cl + 8
        while q < p0 + size:
            kl = struct.unpack_from("<I", b, q)[0]; kn = bytes(b[q + 4:q + 4 + kl]).decode(); q += 4 + kl
            ks = struct.unpack_from("<I", b, q)[0]; q += 4
            if kn == "AnimationKey" and ch == "Position.Y":
                v = struct.unpack_from("<f", b, q + 4)[0]; struct.pack_into("<f", b, q + 4, v + dy); n += 1
            q += ks
    return bytes(b), n


def main(src, dst):
    root, raw = mmodio.load(src)
    assert mmodio.ser([root]) == raw
    m = mmodio.Model(src)
    R = root.one("Resource").kids; H = root.one("Hierarchy").kids
    r0 = R[0]; st, idx, subs, lods, wm = mmodio.mesh_parts(r0)
    pre = wm[0].split(":")[0] + ":"
    tail = wm.index(pre + "farok_robantott")
    new = idx.astype(np.int64).copy()
    for k, s in enumerate(subs):
        if not (s["tex"] and s["tex"][0][1].lower() == "avengerultra.dds"): continue
        a = mmodio.decode_stream(*st[s["stream"]])[1]
        B = np.floor(a["i"][:, 0] + 1e-4).astype(int); P = a["p"][:, :3]
        W = mmodio.xf(P, m.items[m.byname[wm[tail]]]["w"])[:, :3]       # only tail-bone vertices are used below
        T = new[s["i0"]:s["i0"] + 3 * s["tc"]].reshape(-1, 3)
        cand = np.where((B[T] == tail).all(1) & (T[:, 0] != T[:, 1]))[0]
        C = W[T[cand]].mean(1)
        cand = cand[(np.abs(C[:, 0]) < 0.3) & (C[:, 1] < 0) & (C[:, 2] > BOX["z0"]) & (C[:, 2] < BOX["z1"])]
        lab = comps(W, T[cand]); kill = []
        for l in np.unique(lab):
            tt = cand[lab == l]; q = W[T[tt]].reshape(-1, 3)
            if np.abs(q[:, 0]).max() < BOX["x"] and q[:, 1].max() < BOX["ymax"]: kill.extend(tt)
        # CC fixed hook/strut blade joined to the skin (x +-0.11, y -0.40 -> -0.90, z -5.03 -> -5.52): hangs 0.5 m below the belly
        Q = W[T[cand]]
        blade = cand[(np.abs(Q[:, :, 0]).max(1) < 0.115) & (Q[:, :, 2].min(1) > -5.6) & (Q[:, :, 2].max(1) < -5.0)
                     & (Q[:, :, 1].max(1) < -0.38) & (Q[:, :, 1].min(1) < -0.6)]
        kill = sorted(set(kill) | set(blade.tolist()))
        T[kill] = T[kill][:, :1]
        print("res0 subset %d: %d CC tailwheel/strut/blade tris made degenerate (blade %d)" % (k, len(kill), len(blade)))
    ind = r0.one("Indices"); cnt, code = struct.unpack_from("<II", ind.data, 0)
    ind.data = struct.pack("<II", cnt, code) + new.astype("<u2" if code == 101 else "<u4").tobytes()
    for nm in ("balfarokfedo", "jobbfarokfedo"):
        i = m.byname[pre + nm]; it = m.items[i]
        assert np.allclose(m.items[it["parent"]]["w"], np.eye(4)), "door parent is not the root"
        mc = [c for c in H[i].kids if c.name.lower() == "matrix"][0]
        M = np.frombuffer(mc.data, "<f4").reshape(4, 4).copy(); M[3, 1] += DOOR_DY; mc.data = M.astype("<f4").tobytes()
        ac = [r for r in it["res"] if R[r].name == "AnimationChannels"]
        assert len(ac) == 1
        R[ac[0]].data, n = shift_pos_y(R[ac[0]].data, DOOR_DY)
        print("%s: rest + %d Position.Y keys moved up %.3f m" % (nm, n, DOOR_DY))
    mmodio.save(dst, root)


if __name__ == "__main__":
    main(sys.argv[1], sys.argv[2])
