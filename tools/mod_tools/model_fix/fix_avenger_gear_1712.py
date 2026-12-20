"""TBF/TBM Avenger main gear retract re-key (coordinator 17/12: "fix it - re-key the stock retract so the wheel ends in the CC well").
Root cause: the stock main gear (strut 2.09 m pivot->axle) folds outward and leaves the wheel at |x| 3.17, z 0.37, 0.5 m
outboard of the CC BY well (disc centre |x| 2.66, z 0.475, flat ceiling y 0.12, slot |x| 1.1..2.0). With the stock pivot
(|x| 1.24) a 2.09 m strut can never reach a point 1.43 m away, so the hinge slides inboard while the gear folds.
Changed: only the UP keys (and so the in-between motion) of the Position/Rotation channels of
  strut  balfutoszar / jobbfutoszar : solved so the child wheel centre = (-+2.66, TY, 0.475), axle tilted SLOPE
                                      (strut rises inboard; same tilt as the stock up pose), z of the hinge unchanged
  door   balfedo / jobbfedo         : Y + B at up so the fairing lies under the strut, flush at the hinge end
  brace  hidraulika (1)/(2), (3)/(4): base Position moves over the attach point at up (brace folds flat inside the wing);
                                      B keys re-solved (2-link IK) so the brace tip stays on the strut at every key time
Down keys (t=0, rest Matrix) are untouched, key times and counts unchanged.
python fix_avenger_gear_1712.py <in.mmod> <out.mmod>
"""
import struct, sys
import numpy as np
sys.path.insert(0, r"E:\BSP_cold\claude1\ships_fix_1612\tools")
import mmodio

TY, SLOPE = 0.04, -0.10            # wheel centre height in the well, axle tilt (strut rises inboard)
WELL_X, WELL_Z = 2.66, 0.475
DOOR_HINGE_LOW, DOOR_MID_LOW = -0.245, -0.27
BRACE_TOP_Y = 0.10                 # brace base height at up (just under the upper skin)
CH = ("Position.X", "Position.Y", "Position.Z", "Rotation.H", "Rotation.P", "Rotation.B")


def Rx(a): c, s = np.cos(a), np.sin(a); return np.array([[1, 0, 0], [0, c, s], [0, -s, c]])
def Ry(a): c, s = np.cos(a), np.sin(a); return np.array([[c, 0, -s], [0, 1, 0], [s, 0, c]])
def Rz(a): c, s = np.cos(a), np.sin(a); return np.array([[c, s, 0], [-s, c, 0], [0, 0, 1]])
def mat(x, y, z, H, P, B):
    M = np.eye(4); M[:3, :3] = Rz(B) @ Rx(P) @ Ry(H); M[3, :3] = [x, y, z]; return M


def lsq(f, x0, it=400):
    x = np.array(x0, float); lam = 1e-3
    for _ in range(it):
        r = np.asarray(f(x)); J = np.zeros((len(r), len(x)))
        for j in range(len(x)):
            dx = np.zeros_like(x); dx[j] = 1e-6; J[:, j] = (np.asarray(f(x + dx)) - r) / 1e-6
        while True:
            A = J.T @ J; s = np.linalg.solve(A + lam * np.diag(np.diag(A) + 1e-9), -J.T @ r)
            if (np.asarray(f(x + s)) ** 2).sum() < (r ** 2).sum(): x = x + s; lam *= 0.3; break
            lam *= 10
            if lam > 1e9: return x
        if np.abs(s).max() < 1e-10: break
    return x


def walk(blob):
    """yield (channel, key_value_offset, value, time) for every AnimationKey of an AnimationChannels blob"""
    b = blob; o = 0
    while o < len(b):
        nl = struct.unpack_from("<I", b, o)[0]; name = bytes(b[o + 4:o + 4 + nl]).decode(); o += 4 + nl
        size = struct.unpack_from("<I", b, o)[0]; o += 4; p0 = o; o += size
        if name != "ChannelAnimation": continue
        cl = struct.unpack_from("<I", b, p0)[0]; ch = bytes(b[p0 + 4:p0 + 4 + cl]).decode(); q = p0 + 4 + cl + 8
        while q < p0 + size:
            kl = struct.unpack_from("<I", b, q)[0]; kn = bytes(b[q + 4:q + 4 + kl]).decode(); q += 4 + kl
            ks = struct.unpack_from("<I", b, q)[0]; q += 4
            if kn == "AnimationKey":
                v, t = struct.unpack_from("<ff", b, q + 4); yield ch, q + 4, v, t
            q += ks


def keys(blob):
    out = {}
    for ch, _, v, t in walk(blob): out.setdefault(ch, []).append((t, v))
    return out


def set_keys(blob, new):
    """new: {channel: {time: value}} -> blob with those key values replaced (times must exist)"""
    b = bytearray(blob); done = 0
    for ch, off, v, t in walk(blob):
        for tt, nv in new.get(ch, {}).items():
            if abs(tt - t) < 1e-4: struct.pack_into("<f", b, off, nv); done += 1
    want = sum(len(v) for v in new.values()); assert done == want, (done, want)
    return bytes(b)


def at(k, ch, t):
    ts, vs = zip(*k[ch]); return float(np.interp(t, ts, vs))


def pose(k, t): return mat(*[at(k, c, t) for c in CH])


def main(src, dst):
    root, raw = mmodio.load(src); assert mmodio.ser([root]) == raw
    m = mmodio.Model(src); R = root.one("Resource").kids
    st, idx, subs, lods, wm = mmodio.mesh_parts(m.resources[0]); pre = wm[0].split(":")[0] + ":"
    # bone-local vertices of the stock moving parts (LOD0)
    V = {}
    for si in range(lods[0][2], lods[0][3] + 1):
        s = subs[si]; a = mmodio.decode_stream(*st[s["stream"]])[1]
        if "i" not in a: continue
        B = np.floor(a["i"][:, 0] + 1e-4).astype(int); T = idx[s["i0"]:s["i0"] + 3 * s["tc"]].astype(int)
        u = np.unique(T)
        for b in np.unique(B[u]): V.setdefault(wm[b][len(pre):], []).append(a["p"][u][B[u] == b, :3])
    V = {k: np.concatenate(v) for k, v in V.items()}

    def anim(nm):
        i = m.byname[pre + nm]; ac = [r for r in m.items[i]["res"] if R[r].name == "AnimationChannels"]
        assert len(ac) == 1
        return i, ac[0], keys(R[ac[0]].data)

    for sgn, strut, wheel, door, br1, br2 in ((-1, "balfutoszar", "kerek_lod1 (2)", "balfedo", "hidraulika (1)", "hidraulika (2)"),
                                              (+1, "jobbfutoszar", "kerek_lod1 (1)", "jobbfedo", "hidraulika (3)", "hidraulika (4)")):
        si, sr, sk = anim(strut)
        assert m.items[m.byname[pre + wheel]]["parent"] == si
        Mw = m.items[m.byname[pre + wheel]]["m"]
        t_up = [t for t, v in sk["Rotation.B"] if abs(v) > 1.0]          # up keys (|B| ~ 1.4..1.5)
        old_up = [at(sk, c, t_up[0]) for c in CH]
        n = np.array([-sgn * SLOPE, 1.0, 0.0]); n /= np.linalg.norm(n)

        def res(v):
            Ww = Mw @ mat(*v); c = Ww[3, :3]; ax = sgn * Ww[0, :3]
            return [10 * (c[0] - sgn * WELL_X), 10 * (c[1] - TY), 10 * (c[2] - WELL_Z), 5 * (ax - n)[0], 5 * (ax - n)[1],
                    5 * (ax - n)[2], v[2] - old_up[2]]
        v0 = np.array(old_up); v0[0] -= sgn * 0.5
        up = lsq(res, v0); r = np.abs(res(up)).max(); assert r < 1e-3, r
        new_sk = {c: {t: up[j] for t in t_up} for j, c in enumerate(CH)}
        R[sr].data = set_keys(R[sr].data, new_sk); sk = keys(R[sr].data)
        print("%s: up keys t=%s  pos %.3f %.3f %.3f HPB %.4f %.4f %.4f (was %.3f %.3f %.3f / %.4f %.4f %.4f)"
              % (strut, t_up, *up, *old_up))

        # door: H,P,X,Z of the up keys kept; Y and B so the fairing lies flush at its hinge end, under the strut further out
        di, dr, dk = anim(door); DV = V[door]
        td_up = [t for t, v in dk["Rotation.B"] if abs(v) > 1.0]
        d_old = [at(dk, c, td_up[0]) for c in CH]
        hinge = DV[:, 1] > -0.15; mid = (DV[:, 1] < -0.85) & (DV[:, 1] > -1.0)

        def dres(v):
            p = list(d_old); p[1], p[5] = v; W = mmodio.xf(DV, mat(*p))[:, 1]
            return [W[hinge].min() - DOOR_HINGE_LOW, W[mid].min() - DOOR_MID_LOW]
        yb = lsq(dres, [d_old[1], d_old[5]])
        R[dr].data = set_keys(R[dr].data, {"Position.Y": {t: yb[0] for t in td_up}, "Rotation.B": {t: yb[1] for t in td_up}})
        print("%s: up keys t=%s  Y %.4f B %.4f (was %.4f %.4f)" % (door, td_up, yb[0], yb[1], d_old[1], d_old[5]))

        # brace: the stock folding brace only bends in its own vertical plane, so folded flat it needs its base straight above
        # the attach point: at up the base sits BRACE_TOP_Y over the attach point (inside the wing), in between it moves with
        # the fold fraction of the strut; B of both links by 2-link IK onto the stock attach point, elbow kept inboard
        i1, r1, k1 = anim(br1); i2, r2, k2 = anim(br2)
        assert m.items[i2]["parent"] == i1
        sk0 = keys(m.resources[sr].data)                                   # stock strut keys
        tip = np.array([0, -0.779, 0, 1.0]); org = np.array([0, 0, 0, 1.0])
        A = tip @ (m.items[i2]["m"] @ m.items[i1]["m"]) @ np.linalg.inv(pose(sk0, 0))   # attach point, strut-local, at t=0
        times = [t for t, _ in k1["Rotation.B"]]
        base0 = np.array([at(k1, c, 0) for c in CH[:3]])
        Aup = (A @ pose(sk, t_up[0]))[:3]; baseup = np.array([Aup[0], BRACE_TOP_Y, Aup[2]])
        Bs0, Bsu = at(sk, "Rotation.B", 0), at(sk, "Rotation.B", t_up[0])
        nb = {c: {} for c in CH[:3] + ("Rotation.B",)}; n2 = {"Rotation.B": {}}
        prev = (at(k1, "Rotation.B", 0), at(k2, "Rotation.B", 0))
        for t in times[1:-1]:
            f = (at(sk, "Rotation.B", t) - Bs0) / (Bsu - Bs0)
            if f < 1e-6: continue                                          # still down (hold key): stock values
            base = base0 + f * (baseup - base0)
            Aw = (A @ pose(sk, t))[:3]
            def fk(v):
                p = [*base] + [at(k1, c, t) for c in CH[3:5]] + [v[0]]; q = [at(k2, c, t) for c in CH]; q[5] = v[1]
                return (tip @ mat(*q) @ mat(*p))[:3], (org @ mat(*q) @ mat(*p))[:3]
            best = None
            for g1 in np.linspace(-np.pi, np.pi, 9):
                for g2 in (-2.5, -1.2, 1.2, 2.5):
                    v = lsq(lambda v: list(fk(v)[0] - Aw), [g1, g2]); tp, el = fk(v)
                    err = np.linalg.norm(tp - Aw); inb = abs(el[0]) < abs(Aw[0]) + 0.05
                    score = err + (0 if inb else 1) + 0.5 * max(0, el[1] - 0.12) + 0.5 * max(0, -0.24 - el[1]) * (t >= t_up[0] - 1e-3)
                    if best is None or score < best[0]: best = (score, v, err, el)
            _, (b1, b2), err, el = best
            b1 += 2 * np.pi * np.round((prev[0] - b1) / (2 * np.pi)); b2 += 2 * np.pi * np.round((prev[1] - b2) / (2 * np.pi))
            prev = (b1, b2)                                                # unwrapped: no spin between keys
            for j, c in enumerate(CH[:3]): nb[c][t] = base[j]
            nb["Rotation.B"][t] = b1; n2["Rotation.B"][t] = b2
            print("  %s t=%.2f base %.3f %.3f %.3f  B %.4f / %.4f  (stock %.4f / %.4f)  tip err %.3f elbow %.2f %.2f"
                  % (br1, t, *base, b1, b2, at(k1, "Rotation.B", t), at(k2, "Rotation.B", t), err, el[0], el[1]))
        R[r1].data = set_keys(R[r1].data, nb); R[r2].data = set_keys(R[r2].data, n2)
    mmodio.save(dst, root)


if __name__ == "__main__":
    main(sys.argv[1], sys.argv[2])
