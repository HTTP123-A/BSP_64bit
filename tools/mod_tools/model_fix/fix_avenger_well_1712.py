"""TBF/TBM Avenger main-gear wells (owner 17/12, SHIPCAM_H 04_113_bomb_below120_0: "solid black keyhole" under each wing).
The CC BY wing has a keyhole well (wheel disc r 0.5 m at |x| 2.66, z 0.475 + strut slot |x| 1.2..2.7) whose walls are mapped
onto near-black texels of the atlas (rgb ~24..40), so from below it reads as a flat black hole. Fix: the well triangles (in that
footprint, below y 0.2, not facing up, dark in the atlas) get their own copies of their vertices with the uv moved into a uniform mid-grey patch of our own atlas
(AvengerUltra.dds, 32x32 block at 304,1904: rgb ~104,106,102), so the walls read as an unpainted interior. The rim vertices
shared with the wing skin are duplicated, the skin keeps its uvs. Stock gear, doors, animations unchanged.
python fix_avenger_well_1712.py <in.mmod> <atlas.dds> <out.mmod>
"""
import struct, sys
import numpy as np
from PIL import Image
sys.path.insert(0, r"E:\BSP_cold\claude1\ships_fix_1612\tools")
import mmodio

GREY_UV = ((304 + 16) / 2048.0, (1904 + 16) / 2048.0)


def main(src, atlas, dst):
    root, raw = mmodio.load(src)
    assert mmodio.ser([root]) == raw
    m = mmodio.Model(src)
    img = np.asarray(Image.open(atlas).convert("RGB")).astype(int); h, w = img.shape[:2]
    assert np.abs(img[1904:1936, 304:336].reshape(-1, 3).mean(0) - (104, 106, 102)).max() < 12, "grey patch moved in the atlas"
    r0 = root.one("Resource").kids[0]
    st, idx, subs, lods, wm = mmodio.mesh_parts(r0)
    new = idx.astype(np.int64).copy()
    skin = [k for k, s in enumerate(subs) if s["tex"] and s["tex"][0][1].lower() == "avengerultra.dds"]
    sid = subs[skin[0]]["stream"]; assert all(subs[k]["stream"] == sid for k in skin)
    vs, cf = st[sid]
    fmt, a, rows, tr = mmodio.decode_stream(vs, cf)
    ms, dt = mmodio.stream_layout(fmt)
    B = np.floor(a["i"][:, 0] + 1e-4).astype(int); P = a["p"][:, :3]; W = np.zeros_like(P); N = np.zeros_like(P)
    for b in np.unique(B):
        M = m.items[m.byname[wm[b]]]["w"]; W[B == b] = mmodio.xf(P[B == b], M)[:, :3]; N[B == b] = mmodio.nxf(a["n"][:, :3][B == b], M)
    U = a["u0"][:, :2]
    ue = [e for e, mm in enumerate(ms) if mm[1] == "u"][0]
    remap = {}; extra = []
    for k in skin:
        s = subs[k]; T = new[s["i0"]:s["i0"] + 3 * s["tc"]].reshape(-1, 3)
        ok = (T[:, 0] != T[:, 1]) & (T[:, 1] != T[:, 2])
        C = W[T].mean(1); uv = U[T].mean(1)
        col = img[np.clip((uv[:, 1] % 1 * h).astype(int), 0, h - 1), np.clip((uv[:, 0] % 1 * w).astype(int), 0, w - 1)]
        x = np.abs(C[:, 0]); z = C[:, 2]
        foot = (np.hypot(x - 2.66, z - 0.475) < 0.5) | ((x > 1.2) & (x < 2.7) & (z > 0.2) & (z < 0.75))   # wheel disc + strut slot
        well = ok & foot & (col.sum(1) < 150) & (C[:, 1] < 0.2) & (N[T].mean(1)[:, 1] < 0.5)
        for t in np.where(well)[0]:
            for c in range(3):
                v = int(T[t, c])
                if v not in remap: remap[v] = len(rows) + len(extra); extra.append(v)
                T[t, c] = remap[v]
        print("res0 subset %d: %d well triangles retextured" % (k, well.sum()))
    add = rows[extra].copy()
    sc, of = tr[ue, 0, :2], tr[ue, 1, :2]
    enc = (np.array(GREY_UV) - of) / sc * 32767
    assert np.abs(enc).max() <= 32767, "grey uv outside the stream's uv box"
    add["e%d" % ue][:, :2] = np.round(enc).astype("<i2")
    total = len(rows) + len(add); assert total < 65535
    _, o = mmodio._str(vs.data, 4)
    vs.data = struct.pack("<I", total) + vs.data[4:o] + rows.tobytes() + add.tobytes()
    for k in skin:      # every LOD subset of this stream may now index the appended vertices
        c = subs[k]["chunk"]; hd = list(struct.unpack_from("<5I", c.head, 0)); hd[2] = total - hd[1]
        c.head = struct.pack("<5I", *hd) + c.head[20:]
    ind = r0.one("Indices"); cnt, code = struct.unpack_from("<II", ind.data, 0)
    ind.data = struct.pack("<II", cnt, code) + new.astype("<u2" if code == 101 else "<u4").tobytes()
    mmodio.save(dst, root)
    print("stream %d: %d -> %d vertices" % (sid, len(rows), total))


if __name__ == "__main__":
    main(sys.argv[1], sys.argv[2], sys.argv[3])
