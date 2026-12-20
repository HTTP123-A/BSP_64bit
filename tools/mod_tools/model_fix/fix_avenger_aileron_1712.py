"""TBF/TBM Avenger ailerons (17/12, owner: odd "flaps"). Root cause: the CC BY wing (skin res 0, wing bones) carries its own
aileron as a FIXED part, while the stock moving aileron (res 5, stock texture) is still drawn 10-20 cm lower.
The shader takes at most 24 bone matrices (cBoneMatrices count 24 in the register table) and res 0 already has 24, so the CC aileron
cannot get its own bone in res 0. Instead it moves to res 5, which already has the aileron bones:
 - LOD0 aileron triangles of the CC wing (one clean piece per side, world box |x| 5.40..7.70, z -1.62..-0.62, y 0.05..0.33)
   are copied as a new VertexStream (+ the same CompressedVertexFormatData as res 0) and a new Subset (AvengerUltra textures) of res 5,
   positions/normals re-expressed in the aileron item frame, bone = jobbcsuro / balcsuro. A separate piece, so no hinge-cut is needed:
   the hinge gap opens like on the real aircraft.
 - the aileron items move (same axes) so their rotation axis runs along the CC aileron's front edge at mid thickness.
 - stock aileron triangles in res 5 are made degenerate (hidraulika (4) stays); res 5 LOD range 0..0.85 (= res 0 LOD0+LOD1).
 - in res 0 the CC aileron triangles of LOD0 and LOD1 are made degenerate (LOD2/3 keep the static ones: far away).
python fix_avenger_aileron_1712.py <in.mmod> <out.mmod>
"""
import struct, sys
import numpy as np
sys.path.insert(0, r"E:\BSP_cold\claude1\ships_fix_1612\tools")
import mmodio

BOX = dict(x0=5.40, x1=7.70, z0=-1.62, z1=-0.62, y0=0.05, y1=0.33)
SIDES = {"jobb": +1, "bal": -1}


def kid(c, name):
    return [k for k in c.kids if k.name == name]


def main(src, dst):
    root, raw = mmodio.load(src)
    assert mmodio.ser([root]) == raw
    m = mmodio.Model(src)
    R = root.one("Resource").kids
    H = root.one("Hierarchy").kids
    r0, r5 = R[0], R[5]
    assert r0.name == "MatrixIndexedMesh" and r5.name == "MatrixIndexedMesh"
    st0, idx0, subs0, lods0, wm0 = mmodio.mesh_parts(r0)
    st5, idx5, subs5, lods5, wm5 = mmodio.mesh_parts(r5)
    assert len(st5) == 1 and len(subs5) == 1, "res 5 already changed?"
    pre = wm0[0].split(":")[0] + ":"
    skin = [k for k, s in enumerate(subs0) if s["tex"] and s["tex"][0][1].lower() == "avengerultra.dds"]
    sid = subs0[skin[0]]["stream"]
    vs, cf = st0[sid]
    fmt, at, rawrows, tr = mmodio.decode_stream(vs, cf)
    ms, dt = mmodio.stream_layout(fmt)
    assert fmt.lower().startswith("pssn4nubn4ussn2if41"), fmt
    P = at["p"][:, :3]; B = np.floor(at["i"][:, 0] + 1e-4).astype(int); N = at["n"][:, :3]
    # world positions/normals of the skin vertices
    Pw = P.copy(); Nw = N.copy()
    for b in np.unique(B):
        it = m.items[m.byname[wm0[b]]]; Pw[B == b] = mmodio.xf(P[B == b], it["w"])[:, :3]; Nw[B == b] = mmodio.nxf(N[B == b], it["w"])
    new_idx = idx0.astype(np.int64).copy()
    rows, tris, log = [], [], []
    for side, sgn in SIDES.items():
        wb = wm0.index(pre + "%sszarny_robantott" % side)
        ai = m.byname[pre + "%scsuro" % side]; Wa = m.items[ai]["w"]; Ra = Wa[:3, :3]; ta = Wa[3, :3]
        bone5 = wm5.index(pre + "%scsuro" % side)
        for k in skin[:2]:                                     # LOD0, LOD1
            s = subs0[k]; T = new_idx[s["i0"]:s["i0"] + 3 * s["tc"]].reshape(-1, 3)
            Q = Pw[T]; X = Q[:, :, 0] * sgn
            sel = (B[T] == wb).all(1) & ((X > BOX["x0"]) & (X < BOX["x1"]) & (Q[:, :, 2] > BOX["z0"]) & (Q[:, :, 2] < BOX["z1"])
                                         & (Q[:, :, 1] > BOX["y0"]) & (Q[:, :, 1] < BOX["y1"])).all(1)
            if k == skin[0]:
                Ts = T[sel].copy()
                L = (Pw[np.unique(Ts)] - ta) @ Ra.T            # stock aileron frame: x up, y span, z chord
                front = L[L[:, 2] > L[:, 2].max() - 0.03]
                hx, hz = front[:, 0].mean(), front[:, 2].mean()
                tn = ta + hx * Ra[0] + hz * Ra[2]              # new origin on the CC hinge line, same axes
                Wn = Wa.copy(); Wn[3, :3] = tn
                par = m.items[ai]["parent"]; Wp = m.items[par]["w"]
                Ml = Wn @ np.linalg.inv(Wp)
                mc = [c for c in H[ai].kids if c.name.lower() == "matrix"][0]
                mc.data = Ml.astype("<f4").tobytes()
                log.append("%s aileron: %d LOD0 tris; pivot moved %.3f up, %.3f along chord (local x/z)" % (side, len(Ts), hx, hz))
                vids, inv = np.unique(Ts, return_inverse=True)
                base = sum(len(r) for r in rows)
                Lv = (Pw[vids] - tn) @ Ra.T; Ln = Nw[vids] @ Ra.T
                R_ = rawrows[vids].copy()
                for e, mm in enumerate(ms):
                    kind = mm[1]
                    if kind == "p":
                        sc, of = tr[e, 0, :3], tr[e, 1, :3]
                        R_["e%d" % e][:, :3] = np.clip(np.round((Lv - of) / sc * 32767), -32767, 32767).astype("<i2")
                    elif kind == "n":
                        sc, of = tr[e, 0, :3], tr[e, 1, :3]
                        R_["e%d" % e][:, :3] = np.clip(np.round((Ln - of) / sc * 255), 0, 255).astype("u1")
                    elif kind == "i":
                        R_["e%d" % e][:, 0] = (bone5 - tr[e, 1, 0]) / tr[e, 0, 0]
                rows.append(R_)
                tris.append(inv.reshape(-1, 3) + base)
            T[sel] = T[sel][:, :1]
            log.append("  res0 subset %d: %d %s aileron tris made degenerate" % (k, sel.sum(), side))
    newrows = np.concatenate(rows); newtris = np.concatenate(tris)
    # res 0 indices
    ind = r0.one("Indices"); cnt, code = struct.unpack_from("<II", ind.data, 0)
    ind.data = struct.pack("<II", cnt, code) + new_idx.astype("<u2" if code == 101 else "<u4").tobytes()
    # res 5: stock aileron tris degenerate, new stream/subset
    a5 = mmodio.decode_stream(*st5[0])[1]; B5 = np.floor(a5["i"][:, 0] + 1e-4).astype(int)
    i5 = idx5.astype(np.int64).copy(); s5 = subs5[0]; T5 = i5[s5["i0"]:s5["i0"] + 3 * s5["tc"]].reshape(-1, 3)
    stock = (B5[T5] != wm5.index(pre + "hidraulika (4)")).any(1)
    T5[stock] = T5[stock][:, :1]
    log.append("res5: %d stock aileron tris made degenerate, %d hydraulic tris kept" % (stock.sum(), (~stock).sum()))
    ind5 = r5.one("Indices"); c5, code5 = struct.unpack_from("<II", ind5.data, 0); assert code5 == 101
    i0new = len(i5); all5 = np.concatenate([i5, newtris.reshape(-1)])
    ind5.data = struct.pack("<II", len(all5), code5) + all5.astype("<u2").tobytes()
    _, o = mmodio._str(vs.data, 4)
    nvs = mmodio.Chunk("VertexStream", data=struct.pack("<I", len(newrows)) + vs.data[4:o] + newrows.tobytes())
    ncf = mmodio.Chunk("CompressedVertexFormatData", data=cf.data)
    # new subset = copy of the res0 LOD0 skin subset
    sc0 = subs0[skin[0]]["chunk"]; prim = struct.unpack_from("<I", sc0.head, 0)[0]
    head = struct.pack("<5I", prim, 0, len(newrows), i0new, len(newtris)) + sc0.head[20:]
    Lall = np.zeros((len(newrows), 3))
    pe = [e for e, mm in enumerate(ms) if mm[1] == "p"][0]
    Lall = newrows["e%d" % pe][:, :3].astype(float) / 32767 * tr[pe, 0, :3] + tr[pe, 1, :3]
    c = (Lall.min(0) + Lall.max(0)) / 2; r = float(np.linalg.norm(Lall - c, axis=1).max())
    kids = []
    for kk in sc0.kids:
        n = kk.name.lower()
        if n == "vertexstreamindex": kids.append(mmodio.Chunk(kk.name, data=struct.pack("<I", 1)))
        elif n == "boundingsphere": kids.append(mmodio.Chunk(kk.name, data=np.array([*c, r], "<f4").tobytes()))
        else: kids.append(mmodio.Chunk(kk.name, data=kk.data, head=kk.head, kids=kk.kids))
    nsub = mmodio.Chunk("Subset", head=head, kids=kids)
    K = r5.kids
    icf = max(i for i, kk in enumerate(K) if kk.name == "CompressedVertexFormatData")
    K.insert(icf + 1, nvs); K.insert(icf + 2, ncf)
    isub = max(i for i, kk in enumerate(K) if kk.name == "Subset")
    K.insert(isub + 1, nsub)
    lp = r5.one("LODPhases"); assert struct.unpack_from("<I", lp.data, 0)[0] == 1
    lp.data = struct.pack("<IffII", 1, 0.0, 0.85, 0, 1)
    for kk in K:     # mesh bounds grow to the new aileron
        if kk.name == "BoundingSphere":
            v = np.frombuffer(kk.data, "<f4"); cc = v[:3]; rr = max(float(v[3]), float(np.linalg.norm(Lall - cc, axis=1).max()))
            kk.data = np.array([*cc, rr], "<f4").tobytes()
        elif kk.name == "BoundingBox":
            v = np.frombuffer(kk.data, "<f4").reshape(2, 3); kk.data = np.vstack([np.minimum(v[0], Lall.min(0)), np.maximum(v[1], Lall.max(0))]).astype("<f4").tobytes()
    mmodio.save(dst, root)
    print("\n".join(log))
    print("res5 new stream %d verts, %d tris" % (len(newrows), len(newtris)))


if __name__ == "__main__":
    main(sys.argv[1], sys.argv[2])
