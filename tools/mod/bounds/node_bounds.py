"""Check indexed model geometry and explicit group bounds."""
import ctypes
ctypes.windll.kernel32.SetErrorMode(3)

import hashlib
import json
import re
import struct
import sys
from pathlib import Path

import numpy as np
from hierarchy import mm, validate, vertices

OUT = Path("out/hier")
TURN = re.compile(r"rudder|:prop(?:[a-z0-9_]*$)|propell|screw|turret|barrel|radar|rotor|wheel|ailer|elevator|flap|spinner|:base$", re.I)


def measure_nodes(root, rel):
    if rel.lower().split("/")[0] in ("terrain", "sky", "effects", "clouds", "gui", "mapzones", "textures"):
        return [], []
    nodes = root.one("Hierarchy").kids
    resources = root.one("Resource").kids
    names = [mm._str(n.one("Name").data, 0)[0] if n.one("Name") else "" for n in nodes]
    by_name = {s.lower(): i for i, s in enumerate(names)}
    worlds, parents, matrices, refs = [], [], [], []
    for i, n in enumerate(nodes):
        parent = struct.unpack("<i", n.one("Parent").data)[0] if n.one("Parent") else -1
        assert -1 <= parent < i
        parents.append(parent)
        m = np.frombuffer(n.one("Matrix").data, "<f4").reshape(4, 4).astype(float) if n.one("Matrix") else np.eye(4)
        matrices.append(m)
        worlds.append(m if parent < 0 else m @ worlds[parent])
        refs.append([validate.u32(x.data) for x in n.find("Resource")])
    children = [[] for _ in nodes]
    rows, levels = [], []
    for i in reversed(range(len(nodes))):
        n = nodes[i]
        flags = validate.u32(n.one("Flags").data) if n.one("Flags") else 0
        sphere = n.one("BoundingSphere")
        centre = np.zeros(3)
        old = 0.
        if sphere:
            q = np.frombuffer(sphere.data, "<f4").astype(float)
            centre, old = q[:3], float(q[3])
        group = bool(flags & 1 or any(resources[r].name.lower() == "groupparams" for r in refs[i]))
        need = 0.
        meshes = []
        for rid in refs[i]:
            mesh = resources[rid]
            kind = mesh.name.lower()
            if kind not in ("mesh", "matrixindexedmesh", "skinedmesh"):
                continue
            bones = []
            if kind == "matrixindexedmesh":
                data = mesh.one("WeightMapNames").data
                off = 0
                inv = np.linalg.inv(worlds[i])
                while off < len(data):
                    bone, off = mm._str(data, off)
                    bones.append(worlds[by_name[bone.lower()]] @ inv)
            for _, points in vertices(mesh, bones):
                radius = np.linalg.norm(points-centre, axis=1).max()
                need = max(need, float(radius)*(1.1 if kind != "mesh" else 1.))
            meshes.append(rid)
        if meshes:
            group = False
        if group:
            for c, r in children[i]:
                need = max(need, float(np.linalg.norm(c-centre))+r)
        new = old
        effect = re.search(r"waterflow|waterdistortion|wake effect|foam effect", names[i], re.I)
        explicit = sphere and not effect and (meshes or (group and not flags & 2))
        if explicit and need-old > (0 if group else min(.02*old, .25)):
            new = float(np.nextafter(np.float32(need), np.float32(np.inf)))
            assert np.isfinite(new)
            rows.append((i, names[i], old, new, "group" if group else "mesh"))
        if rel.lower().startswith("ships/"):
            for rid in meshes:
                mesh = resources[rid]
                lod = mesh.one("LODPhases")
                phases = list(struct.iter_unpack("<ffII", lod.data[4:])) if lod else []
                counts = [struct.unpack_from("<I", s.head, 16)[0] for s in mesh.find("Subset")]
                levels.append((i, rid, old, new, phases, counts))
        if parents[i] >= 0:
            balls = [] if group and explicit else children[i]
            if meshes or group and explicit:
                balls.append((centre, max(new, need)))
            m = matrices[i]
            scale = np.linalg.norm(m[:3, :3], ord=2)
            turning = TURN.search(names[i]) and not re.search("damage|wreck|det[0-9]", names[i], re.I)
            for c, r in balls:
                if turning:
                    r += float(np.linalg.norm(c))
                    c = np.zeros(3)
                children[parents[i]].append((c @ m[:3, :3]+m[3, :3], r*scale))
    return rows, levels


def generate(base):
    if not __debug__:
        raise RuntimeError("Bounds checks require assertions")
    OUT.mkdir(parents=True, exist_ok=True)
    errors = 0
    expected = set()
    with (OUT/"scan.jsonl").open("w", encoding="utf8") as log:
        for path in sorted(base.rglob("*.mmod")):
            rel = path.relative_to(base).as_posix()
            try:
                with path.open("rb") as source:
                    if source.read(8).lower() != b"\x04\0\0\0mmod":
                        raise ValueError("missing MMOD header")
                root, raw = mm.load(path)
                rows, levels = measure_nodes(root, rel)
                if rows:
                    assert mm.ser([root]) == raw
                    for i, _, _, radius, _ in rows:
                        s = root.one("Hierarchy").kids[i].one("BoundingSphere")
                        s.data = s.data[:12]+struct.pack("<f", radius)
                    fixed = mm.ser([root])
                    assert len(raw) == len(fixed)
                    dest = OUT/"overlay/models"/rel
                    expected.add(dest)
                    dest.parent.mkdir(parents=True, exist_ok=True)
                    dest.write_bytes(fixed)
                    issues = validate.check_file(dest)
                    if issues:
                        raise ValueError(issues[:3])
                    assert not measure_nodes(mm.load(dest)[0], rel)[0]
                print(json.dumps([rel, hashlib.md5(raw).hexdigest(), rows, levels]), file=log, flush=True)
            except Exception as exc:
                print(rel, repr(exc), flush=True)
                errors += 1
    stale = set((OUT/"overlay/models").rglob("*.mmod")) - expected
    if stale:
        raise ValueError(f"Unexpected overlay files: {sorted(stale)}")
    raise SystemExit(bool(errors) or not expected)


if __name__ == "__main__":
    generate(Path(sys.argv[1]))
