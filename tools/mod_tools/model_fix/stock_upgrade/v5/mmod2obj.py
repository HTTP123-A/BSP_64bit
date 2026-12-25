"""Export the drawn meshes of an mmod (one LOD phase) to OBJ + MTL + PNG textures (viewer/render use).
python mmod2obj.py model.mmod outdir [lod=0] [texdir ...]"""
import sys, os, struct, numpy as np
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import mmodio
from PIL import Image
TEXDIRS = ["C:/BSP/BSP_Source/out/game/models/textures"]

def find_tex(name, dirs):
    b = os.path.splitext(name)[0]
    for d in dirs:
        for e in (".dds", ".tga", ".png", ".DDS", ".TGA"):
            p = os.path.join(d, b + e)
            if os.path.exists(p): return p
    return None

def export(path, out, lod=0, dirs=TEXDIRS, skip_lod_items=True):
    os.makedirs(out, exist_ok=True)
    m = mmodio.Model(path); tag = os.path.splitext(os.path.basename(path))[0]
    obj = open(os.path.join(out, tag + ".obj"), "w"); mtl = open(os.path.join(out, tag + ".mtl"), "w")
    obj.write("mtllib %s.mtl\n" % tag); vo = 1; mats = {}; ntri = 0
    for it in m.items:
        if skip_lod_items and any(k in it["name"].lower() for k in (":lod 4", ":layer")) and lod == 0: continue   # far-LOD items (us_jeep:lod 4)
        for r in it["res"]:
            c = m.resources[r]
            if c.name.lower() not in ("mesh", "matrixindexedmesh"): continue
            st, idx, subs, lods, wm = mmodio.mesh_parts(c)
            if lods:
                L = lods[min(lod, len(lods) - 1)]; use = range(L[2], L[3] + 1)
            else: use = range(len(subs))
            for si in use:
                s = subs[si]; _, a, _, _ = mmodio.decode_stream(*st[s["stream"]])
                P = mmodio.xf(a["p"][:, :3], it["w"])[:, :3]; U = a["u0"][:, :2]; N = a["n"][:, :3] * 2 - 1 if False else a["n"][:, :3]
                T = idx[s["i0"]:s["i0"] + 3 * s["tc"]].reshape(-1, 3).astype(int)
                u = np.unique(T); rm = np.full(len(P), -1); rm[u] = np.arange(len(u))
                tn = s["tex"][0][1] if s["tex"] else "none"
                if tn not in mats:
                    mats[tn] = "m%d" % len(mats); p = find_tex(tn, dirs); mtl.write("newmtl %s\n" % mats[tn])
                    if p:
                        png = os.path.join(out, os.path.splitext(os.path.basename(p))[0] + ".png")
                        if not os.path.exists(png): Image.open(p).convert("RGB").save(png)
                        mtl.write("map_Kd %s\n" % os.path.basename(png))
                # game: x right, y up, z nose (left-handed) -> OBJ/Blender Y-up: (x, y, -z) keeps handedness-correct mirror
                for q in P[u]: obj.write("v %.5f %.5f %.5f\n" % (q[0], q[1], -q[2]))
                for q in U[u]: obj.write("vt %.6f %.6f\n" % (q[0], 1 - q[1]))
                for q in N[u]: obj.write("vn %.5f %.5f %.5f\n" % (q[0], q[1], -q[2]))   # v4: game shading normals (v3 export had none -> flat-shaded previews)
                obj.write("usemtl %s\n" % mats[tn])
                for t in rm[T] + vo: obj.write("f %d/%d/%d %d/%d/%d %d/%d/%d\n" % (t[0], t[0], t[0], t[2], t[2], t[2], t[1], t[1], t[1]))   # z mirror flips winding: reversed so faces agree with vn
                vo += len(u); ntri += len(T)
    obj.close(); mtl.close(); return ntri

if __name__ == "__main__":
    a = sys.argv; lod = int(a[3]) if len(a) > 3 else 0
    print(export(a[1], a[2], lod, (a[4:] or []) + TEXDIRS))
