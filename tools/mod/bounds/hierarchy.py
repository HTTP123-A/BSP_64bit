"""Audit child spheres and indexed geometry in each ancestor's local coordinates."""
import ctypes
ctypes.windll.kernel32.SetErrorMode(3)

import sys
from collections import Counter
from pathlib import Path
import struct

import numpy as np
from bounds import mm, positions, validate


def vertices(mesh, bones):
    streams = []
    for i, v in enumerate(mesh.kids):
        if v.name.lower() == "vertexstream":
            tr = mesh.kids[i+1]
            points = positions(v, tr if tr.name.lower() == "compressedvertexformatdata" else None)
            if bones:
                fmt, off = mm._str(v.data, 4)
                fields, dtype = mm.stream_layout(fmt)
                slots = [k for k, field in enumerate(fields) if field[1] == "i"]
                if not slots:
                    streams.append(points)
                    continue
                slot, = slots
                ids = np.frombuffer(v.data, dtype, len(points), off)[f"e{slot}"][:, 0]
                for index in np.unique(ids):
                    assert int(index) == index and 0 <= index < len(bones)
                    m = bones[int(index)]
                    mask = ids == index
                    points[mask] = points[mask] @ m[:3, :3] + m[3, :3]
            streams.append(points)
    data = mesh.one("Indices").data
    u = validate.u32
    idx = np.frombuffer(data, {101: "<u2", 102: "<u4"}[u(data, 4)], u(data), 8)
    for k, subset in enumerate(mesh.find("Subset")):
        prim, _, _, start, count = struct.unpack_from("<5I", subset.head)
        assert prim == 5 and start + count*3 <= len(idx)
        sid = subset.one("VertexStreamIndex")
        if count:
            yield k, streams[u(sid.data) if sid else 0][np.unique(idx[start:start+3*count])]


def audit(path, stats):
    with path.open("rb") as handle:
        if handle.read(8).lower() != b"\x04\0\0\0mmod":
            raise ValueError("missing MMOD header")
    root, _ = mm.load(path)
    resources = root.one("Resource").kids
    nodes = root.one("Hierarchy").kids
    def name(i):
        return mm._str(nodes[i].one("Name").data, 0)[0]

    parents = [struct.unpack("<i", n.one("Parent").data)[0] if n.one("Parent") else -1 for n in nodes]
    matrices = [np.frombuffer(n.one("Matrix").data, "<f4").reshape(4, 4).astype(float)
                if n.one("Matrix") else np.eye(4) for n in nodes]

    def world(i):
        m = np.eye(4)
        seen = set()
        while i != -1:
            assert i not in seen and 0 <= i < len(nodes)
            seen.add(i)
            m = m @ matrices[i]
            i = parents[i]
        return m

    refs = [[validate.u32(r.data) for r in n.find("Resource")] for n in nodes]
    stats.update(r.name for r in resources)
    stats["nodes"] += len(nodes)
    hits = {}
    for i, ids in enumerate(refs):
        parent = parents[i]
        child = nodes[i].one("BoundingSphere")
        if parent != -1 and child and nodes[parent].one("BoundingSphere"):
            outer = np.frombuffer(nodes[parent].one("BoundingSphere").data, "<f4")
            inner = np.frombuffer(child.data, "<f4")
            m = matrices[i]
            centre = inner[:3] @ m[:3, :3] + m[3, :3]
            radius = inner[3] * np.linalg.norm(m[:3, :3], axis=1).max()
            gap = np.linalg.norm(centre - outer[:3]) + radius - outer[3]
            stats["child spheres"] += 1
            if gap > min(.05 * outer[3], .5):
                yield gap, f"{parent} {name(parent)}", f"{i} {name(i)}", "-", "all", "-", outer[3], "envelope", "sphere"
        for rid in ids:
            mesh = resources[rid]
            kind = mesh.name.lower()
            if kind not in ("mesh", "matrixindexedmesh", "skinedmesh"):
                continue
            bones = []
            if kind == "matrixindexedmesh":
                names = {name(a).lower(): a for a in range(len(nodes))}
                data = mesh.one("WeightMapNames").data
                off = 0
                inverse = np.linalg.inv(world(i))
                while off < len(data):
                    bone, off = mm._str(data, off)
                    bones.append(world(names[bone.lower()]) @ inverse)
                assert bones
            stats["bindings"] += 1
            lod = mesh.one("LODPhases")
            levels = list(struct.iter_unpack("<ffII", lod.data[4:])) if lod else []
            for k, p in vertices(mesh, bones):
                phases = ",".join(str(h+1) for h, (_, _, first, last) in enumerate(levels)
                                  if first <= k <= last) or ("unused" if levels else "all")
                stats["subsets"] += 1
                j = i
                visited = set()
                while j != -1:
                    assert j not in visited and 0 <= j < len(nodes)
                    visited.add(j)
                    n = nodes[j]
                    s = n.one("BoundingSphere")
                    if s:
                        x, y, z, r = struct.unpack("<4f", s.data)
                        gap = float(np.linalg.norm(p - (x, y, z), axis=1).max()) - r
                        key = (j, i, rid, phases)
                        if gap > min(.05*r, .5) and gap > hits.get(key, (0,))[0]:
                            types = [resources[a].name.lower() for a in refs[j]]
                            route = "group" if "groupparams" in types else "own" if i == j else "child"
                            hits[key] = gap, r, k, route
                    if parents[j] != -1:
                        m = matrices[j]
                        p = p @ m[:3, :3] + m[3, :3]
                    j = parents[j]
    for (j, i, rid, phases), (gap, r, k, route) in hits.items():
        yield gap, f"{j} {name(j)}", f"{i} {name(i)}", rid, phases, k, r, route, resources[rid].name


if __name__ == "__main__":
    base = Path(sys.argv[1])
    stats, rows = Counter(), []
    for path in base.rglob("*.mmod"):
        try:
            rows.extend((gap, path.relative_to(base).as_posix(), *rest) for gap, *rest in audit(path, stats))
            stats["files"] += 1
        except Exception as error:
            print(path.relative_to(base), repr(error), file=sys.stderr, flush=True)
            stats["errors"] += 1
    print(stats, file=sys.stderr)
    for row in sorted(rows, reverse=True):
        print(*row, sep="\t")
    sys.exit(bool(stats["errors"]) or not stats["files"])
