"""Replay what the game's mesh reader does with each Mesh / Subset field (anim_cpp MeshHandle_ReadStructuredFields,
scene/mesh.cpp readVertices/readTexture/readLight, auto_render Mesh_ReadSubsetField B941D0) and report what would
break in the game.  python game_validate.py <file-or-dir>... [-q]
Rules taken from the code:
- Mesh::vertices[6]: only 6 VertexStreams are kept; Geometry_GetVertexStream(i >= 6) returns the stream count as a
  pointer -> guest fault 0000000A (Kilmuir crash 16/12).  Any VertexStreamIndex must be < min(streams, 6).
- VertexStream: count, layout name, count*stride bytes; 0 vertices crashes on load (CLAUDE.md).
- CompressedVertexFormatData belongs to the last stream: elements * 32 bytes.
- Indices: count, D3DFORMAT 101 (2 bytes) or 102 (4 bytes); 16-bit values are unsigned (<= 65535).
- Subset: 5 u32 (prim 1..5, v0, vc, i0, tris) + shader; kids Texture (name, slot [, TextureAddress parts]),
  LightingSettings (count, count * (slot + 17 floats)), BoundingSphere (4 floats), VertexStreamIndex (u32).
- LODPhases: count * (from, to, first, last) with first..last inside the subsets.
- Node spheres (hot_scene.cpp drawOwnMesh / fadeBySize): a part is hidden at the screen edge and faded by the sphere of
  the hierarchy node that carries it, so every node sphere must hold its mesh (tools/mod/bounds/node_bounds.py).
- At most 4 LOD phases (project rule)."""
import sys, os, struct, glob
import numpy as np
sys.path.insert(0, os.path.dirname(__file__)); import mmodio

MESHES = ("mesh", "matrixindexedmesh", "skinedmesh")
VERTS_PER = {1: None, 2: 2, 3: 2, 4: 3, 5: 3}       # file prim -> rough index use (list/strip handled loosely)


def u32(b, o=0): return struct.unpack_from("<I", b, o)[0]


def check_mesh(c):
    err, streams, kept, idx, icode, subsets, phases = [], [], 0, None, None, [], None
    last_elems = None
    for k in c.kids:
        n = k.name.lower()
        if n == "vertexstream":
            cnt = u32(k.data); fmt, o = mmodio._str(k.data, 4)
            try:
                ms, dt = mmodio.stream_layout(fmt)
                if cnt * dt.itemsize != len(k.data) - o and fmt.lower() != "rope.mvfm":
                    err.append(f"stream {len(streams)} bytes {len(k.data) - o} != {cnt}*{dt.itemsize}")
                last_elems = len(ms)
            except Exception:
                last_elems = None                                # unknown layout name: game looks it up, not our job
            if cnt == 0: err.append(f"stream {len(streams)} has 0 vertices")
            streams.append(cnt)
            if len(streams) > 6: err.append(f"stream {len(streams) - 1} dropped: a mesh keeps only 6 VertexStreams")
        elif n == "compressedvertexformatdata":
            if not streams: err.append("CVFD before any stream")
            elif last_elems is not None and len(k.data) != last_elems * 32:
                err.append(f"CVFD {len(k.data)} bytes != {last_elems}*32")
        elif n == "indices":
            cnt, code = u32(k.data), u32(k.data, 4)
            if code not in (101, 102): err.append(f"index format {code}"); continue
            size = 2 if code == 101 else 4
            if len(k.data) != 8 + cnt * size: err.append(f"indices bytes {len(k.data)} != 8+{cnt}*{size}")
            idx = np.frombuffer(k.data, "<u2" if code == 101 else "<u4", count=min(cnt, (len(k.data) - 8) // size), offset=8)
            icode = code
        elif n == "subset":
            subsets.append(k)
        elif n == "lodphases":
            cnt = u32(k.data)
            if len(k.data) != 4 + 16 * cnt: err.append(f"LODPhases bytes {len(k.data)}")
            phases = [struct.unpack_from("<ffII", k.data, 4 + 16 * i) for i in range(cnt)]
    usable = min(len(streams), 6)
    for j, s in enumerate(subsets):
        h = s.head
        if len(h) < 24: err.append(f"subset {j} head {len(h)} bytes"); continue
        prim, v0, vc, i0, tc = struct.unpack_from("<5I", h)
        sl = u32(h, 20)
        if len(h) != 24 + sl: err.append(f"subset {j} shader string length")
        if prim not in (1, 2, 3, 4, 5): err.append(f"subset {j} prim {prim}")
        vsi = []
        for kk in s.kids:
            n = kk.name.lower(); d = kk.data
            if kk.kids is not None: err.append(f"subset {j} kid {kk.name} parsed as container"); continue
            if n == "vertexstreamindex":
                if len(d) != 4: err.append(f"subset {j} VertexStreamIndex {len(d)} bytes")
                else: vsi.append(u32(d))
            elif n == "texture":
                try:
                    name, o = mmodio._str(d, 0); slot = u32(d, o)
                    if slot > 7: err.append(f"subset {j} texture slot {slot}")
                    rest = d[o + 4:]
                    if rest:                                     # only TextureAddress parts may follow
                        q = 0
                        while q < len(rest):
                            nm, q2 = mmodio._str(rest, q); sz = u32(rest, q2)
                            if nm != "TextureAddress": err.append(f"subset {j} texture extra part {nm!r}")
                            q = q2 + 4 + sz
                        if q != len(rest): err.append(f"subset {j} texture tail")
                except Exception as e:
                    err.append(f"subset {j} texture unreadable {e}")
            elif n == "lightingsettings":
                cnt = u32(d) if len(d) >= 4 else -1
                if len(d) != 4 + cnt * 72: err.append(f"subset {j} LightingSettings {len(d)} bytes for {cnt}")
            elif n == "boundingsphere":
                if len(d) != 16: err.append(f"subset {j} BoundingSphere {len(d)} bytes")
        sid = vsi[0] if vsi else 0
        for v in vsi:
            if v >= usable: err.append(f"subset {j} VertexStreamIndex {v} >= {usable} usable streams (crash 0000000A)")
        if sid < len(streams) and v0 + vc > streams[sid]: err.append(f"subset {j} vertex range {v0}+{vc} > stream {sid} ({streams[sid]})")
        if prim in (4, 5) and idx is not None:
            if i0 + 3 * tc > len(idx): err.append(f"subset {j} index range past end")
            elif tc:
                part = idx[i0:i0 + 3 * tc]
                if part.min() < v0 or part.max() >= v0 + vc: err.append(f"subset {j} index outside [v0, v0+vc)")
                if sid < len(streams) and part.max() >= streams[sid]: err.append(f"subset {j} index >= stream size")
    if phases is not None:
        if len(phases) > 4: err.append(f"{len(phases)} LOD phases (> 4)")
        for a, b, f, l in phases:
            if f > l or l >= len(subsets): err.append(f"LOD phase {a:.2f}-{b:.2f} subsets {f}..{l} of {len(subsets)}")
    return err, streams, icode


def check_file(path):
    root, _ = mmodio.load(path); r = root.one("Resource"); out = []
    for i, c in enumerate(r.kids if r else []):
        if c.name.lower() in MESHES and c.kids:
            e, st, code = check_mesh(c)
            out += [f"res {i} {c.name}: {x}" for x in e]
    return out


def node_spheres(path):
    "node spheres: the engine hides and fades a part by the sphere of its hierarchy node, so every node must hold its mesh"
    d = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "bounds")
    if d not in sys.path: sys.path.append(d)
    import node_bounds                     # tools/mod/bounds: measure_nodes, the same rule as the sphere writer
    k = path.replace("\\", "/").lower(); k = k.split("/models/")[-1]
    return ["node %d %s: sphere %.2f m, its mesh needs %.2f m" % (i, n, a, b) for i, n, a, b, _ in node_bounds.measure_nodes(mmodio.load(path)[0], k)[0]]


if __name__ == "__main__":
    files = []
    for a in sys.argv[1:]:
        if a.startswith("-"): continue
        files += sorted(glob.glob(os.path.join(a, "**", "*.mmod"), recursive=True) + glob.glob(os.path.join(a, "**", "*.MMOD"), recursive=True)) if os.path.isdir(a) else [a]
    files = sorted(set(os.path.normcase(f) for f in files))
    bad = 0
    for f in files:
        try: e = check_file(f) + node_spheres(f)
        except Exception as x: e = [f"unreadable: {x}"]
        if e:
            bad += 1; print("FAIL", f); [print("   ", x) for x in e[:8]]
        elif "-q" not in sys.argv: print("PASS", f)
    print(f"RESULT {len(files) - bad}/{len(files)} pass")
    sys.exit(1 if bad else 0)
