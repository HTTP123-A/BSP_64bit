"""Set PYTHONPATH to the directory containing mmodio and game_validate."""
import ctypes
ctypes.windll.kernel32.SetErrorMode(3)

import argparse
import json
import struct
from collections import Counter
from pathlib import Path

import numpy as np
import mmodio as mm
import game_validate as validate

OUT = Path("out/bounds")
OVER = OUT / "overlay"


def positions(v, tr):
    n = validate.u32(v.data)
    fmt, off = mm._str(v.data, 4)
    stride = {"bterrain2.mvfm": 40, "shore.mvfm": 24, "airfield.mvfm": 40}.get(fmt.lower())
    if stride:
        assert len(v.data) - off == n * stride and tr is None
        return np.ndarray((n, 3), "<f4", v.data, off, (stride, 4)).astype(float)
    fields, dtype = mm.stream_layout(fmt)
    assert fields[0][1] == "p" and len(v.data) == off + n * dtype.itemsize
    p = np.frombuffer(v.data, dtype, n, off)["e0"][:, :3].astype(float)
    if fields[0][2] == "ssn":
        p = np.maximum(-1, p / 32767)
    else:
        assert fields[0][2] in ("f4", "f2")
    if tr:
        t = np.frombuffer(tr.data, "<f4")
        p = p * t[:3] + t[4:7]
    assert np.isfinite(p).all()
    return p


def ranges(ids):
    if not len(ids):
        return ""
    return ",".join(str(a[0]) if len(a) == 1 else f"{a[0]}-{a[-1]}"
                    for a in np.split(ids, np.flatnonzero(np.diff(ids) != 1) + 1))


def measure(c):
    sphere, box = c.one("BoundingSphere"), c.one("BoundingBox")
    q = np.frombuffer(sphere.data, "<f4").astype(float)
    b = np.frombuffer(box.data, "<f4").astype(float)
    idx = c.one("Indices").data
    j = np.frombuffer(idx, {101: "<u2", 102: "<u4"}[validate.u32(idx, 4)], validate.u32(idx), 8)
    streams = []
    for k, v in enumerate(c.kids):
        if v.name.lower() == "vertexstream":
            tr = c.kids[k+1]
            streams.append(positions(v, tr if tr.name.lower() == "compressedvertexformatdata" else None))
    r = q[3]
    tol = min(.25, .01*r)
    data = []
    for p in streams:
        d = np.linalg.norm(p-q[:3], axis=1)
        e = np.maximum(b[:3]-p, p-b[3:]).max(axis=1)
        data.append((p, d, e, np.zeros(len(p), bool)))
    radius, bb, hits, stray = r, b.copy(), [], []
    for k, s in enumerate(c.find("Subset")):
        prim, _, _, start, count = struct.unpack_from("<5I", s.head)
        assert prim == 5
        sid = s.one("VertexStreamIndex")
        p, d, e, used = data[validate.u32(sid.data) if sid else 0]
        t = j[start:start+3*count].reshape(count, 3)
        used[t] = True
        if not count:
            continue
        dr, db = d[t].max(), e[t].max()
        if dr <= r + min(.001, tol) and db <= min(.001, tol):
            continue
        radius = max(radius, dr)
        pts = p[t.ravel()]
        bb[:3] = np.minimum(bb[:3], pts.min(0))
        bb[3:] = np.maximum(bb[3:], pts.max(0))
        tex = s.one("Texture")
        label = tex.data[4:4+validate.u32(tex.data)].decode("latin1") if tex else mm._str(s.head, 20)[0]
        hits.append([k, label, ranges(np.where((d[t] > r+.001).any(1))[0]),
                     ranges(np.where((e[t] > .001).any(1))[0]), int((d[t] > r+.001).any(1).sum()),
                     int((e[t] > .001).any(1).sum())])
    for i, (p, d, e, used) in enumerate(data):
        ids = np.where(~used & ((d > r+.001) | (e > .001)))[0]
        if len(ids):
            stray.append([i, ranges(ids), float(d[ids].max()), float(e[ids].max())])
    if not hits and not stray:
        return
    delta = abs(bb-b).max()
    edits = []
    if radius-r > tol:
        q[3] = np.nextafter(np.float32(radius), np.float32(np.inf))
        edits.append((sphere, q.astype("<f4").tobytes()))
    if delta > tol:
        mask = bb != b
        bb[mask] = np.nextafter(bb.astype("f"), np.array([-np.inf]*3+[np.inf]*3, "f"))[mask]
        edits.append((box, bb.astype("<f4").tobytes()))
    return dict(old=r, need=radius, new=q[3], box=b.tolist(), fit=bb.tolist(), gap=delta,
                hits=hits, unused=stray, changed=bool(edits)), edits


def inspect(path, rel, plant=False):
    with path.open("rb") as handle:
        if handle.read(8).lower() != b"\x04\0\0\0mmod":
            raise ValueError("missing MMOD header")
    root, raw = mm.load(path)
    names = {}
    for item in root.one("Hierarchy").kids:
        for ref in item.find("Resource"):
            names.setdefault(validate.u32(ref.data), []).append(item.one("Name").data[4:].decode("cp1252", "replace"))
    edits, rows = [], []
    meshes = 0
    for i, c in enumerate(root.one("Resource").kids):
        # Bone-local positions cannot be compared to a rigid mesh sphere.
        if c.name.lower() != "mesh":
            continue
        meshes += 1
        if plant and i == 0:
            s = c.one("BoundingSphere")
            s.data = s.data[:12] + struct.pack("<f", .001)
        result = measure(c)
        if result:
            row, changes = result
            lp = c.one("LODPhases")
            levels = list(struct.iter_unpack("<ffII", lp.data[4:])) if lp else []
            rows.append(dict(file=rel, resource=i, node=names.get(i, []), levels=levels, **row))
            edits.extend(changes)
    if not edits or plant:
        return rows, meshes, None
    assert mm.ser([root]) == raw
    for chunk, payload in edits:
        assert len(chunk.data) == len(payload)
        chunk.data = payload
    fixed = mm.ser([root])
    assert len(raw) == len(fixed)
    return rows, meshes, fixed


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("mode", choices=["generate", "check"])
    parser.add_argument("models", type=Path)
    args = parser.parse_args()
    base = args.models.resolve()
    files = {p.relative_to(base).as_posix(): p for p in base.rglob("*.mmod")}
    assert files and not OVER.resolve().is_relative_to(base)
    check = args.mode == "check"
    if check:
        from node_bounds import measure_nodes
        sources = files.copy()
        files.update({p.relative_to(OVER).as_posix(): p for p in OVER.rglob("*.mmod")})
    OUT.mkdir(parents=True, exist_ok=True)
    expected = set()
    stats = Counter()
    with (OUT / ("check.jsonl" if check else "audit.jsonl")).open("w", encoding="utf8") as log:
        for rel, path in sorted(files.items()):
            try:
                if check:
                    # Check the submitted hierarchy even if a resource overlay exists.
                    root, _ = mm.load(sources.get(rel, path))
                    problems, _ = measure_nodes(root, rel)
                    if problems:
                        print(rel, "undersized hierarchy", problems, flush=True)
                        stats["errors"] += 1
                rows, count, fixed = inspect(path, rel)
                stats["files"] += 1
                stats["meshes"] += count
                for row in rows:
                    print(json.dumps(row), file=log)
                if fixed:
                    if check:
                        raise ValueError("undersized bounds")
                    dest = OVER / rel
                    expected.add(dest)
                    dest.parent.mkdir(parents=True, exist_ok=True)
                    dest.write_bytes(fixed)
                    errors = validate.check_file(dest)
                    if errors:
                        raise ValueError(errors[:3])
                    assert inspect(dest, rel)[2] is None
                    assert inspect(path, rel)[2] == dest.read_bytes()
                    stats["validated"] += 1
            except Exception as exc:
                print(rel, repr(exc), flush=True)
                stats["errors"] += 1
    if not check:
        stale = set(OVER.rglob("*.mmod")) - expected
        if stale:
            raise ValueError(f"Unexpected overlay files: {sorted(stale)}")
    print(stats)
    if check:
        key = next(k for k in files if k.lower() == "ships/japan/a150.mmod")
        assert any(r["resource"] == 0 and r["changed"] and r["old"] < .002
                   for r in inspect(files[key], key, True)[0])
        print("Detected planted A150 sphere")
        root, _ = mm.load(sources[key])
        index, node = next((i, n) for i, n in enumerate(root.one("Hierarchy").kids)
                           if n.one("BoundingSphere") and any(
                               root.one("Resource").kids[validate.u32(r.data)].name.lower() == "mesh"
                               for r in n.find("Resource")))
        sphere = node.one("BoundingSphere")
        sphere.data = sphere.data[:12] + struct.pack("<f", .001)
        assert any(i == index and old < .002 for i, _, old, _, _ in measure_nodes(root, key)[0])
        print("Detected planted A150 hierarchy sphere")
    raise SystemExit(bool(stats["errors"]))


if __name__ == "__main__":
    main()

