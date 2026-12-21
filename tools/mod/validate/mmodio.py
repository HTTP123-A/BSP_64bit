"""Minimal MMOD reader/writer for the Catalina pilot (chunk tree, byte-exact).

Game frame: left-handed, x right, y up, z nose. Row-vector matrices, world = local x parent.
"""
import re
import struct
from pathlib import Path

import numpy as np


class Chunk:
    __slots__ = ("name", "head", "data", "kids")

    def __init__(self, name, data=b"", head=b"", kids=None):
        self.name, self.data, self.head, self.kids = name, data, head, kids

    def find(self, name):
        return [k for k in self.kids if k.name.lower() == name.lower()]

    def one(self, name):
        r = self.find(name)
        return r[0] if r else None


# container name -> head size (bytes); decided by schema like mmodlib
CONTAINERS = {"mmod": 4, "resource": 0, "hierarchy": 0, "item": 0, "mesh": 4,
              "matrixindexedmesh": 4, "skinedmesh": 4, "aux": 0}


def _str(b, o):
    n = struct.unpack_from("<I", b, o)[0]
    return bytes(b[o + 4:o + 4 + n]).decode("cp1252"), o + 4 + n


def parse(buf, parent=None):
    out, o = [], 0
    while o < len(buf):
        name, o = _str(buf, o)
        size = struct.unpack_from("<I", buf, o)[0]
        o += 4
        payload = bytes(buf[o:o + size])
        o += size
        key = name.lower()
        if key == "subset" and parent in ("mesh", "matrixindexedmesh", "skinedmesh"):
            # head: 5 u32 + string
            sl = struct.unpack_from("<I", payload, 20)[0]
            h = 24 + sl
            out.append(Chunk(name, head=payload[:h], kids=parse(payload[h:], key)))
        elif key in CONTAINERS and not (key == "resource" and parent == "item") and not (key == "mesh" and parent not in ("resource",)):
            h = CONTAINERS[key]
            out.append(Chunk(name, head=payload[:h], kids=parse(payload[h:], key)))
        else:
            out.append(Chunk(name, data=payload))
    return out


def ser(chunks):
    parts = []
    for c in chunks:
        nb = c.name.encode("cp1252")
        payload = c.data if c.kids is None else c.head + ser(c.kids)
        parts.append(struct.pack("<I", len(nb)) + nb + struct.pack("<I", len(payload)) + payload)
    return b"".join(parts)


def load(path):
    raw = Path(path).read_bytes()
    root = parse(raw)
    assert len(root) == 1 and root[0].name.lower() == "mmod"
    return root[0], raw


def save(path, root):
    Path(path).write_bytes(ser([root]))


# ---------------------------------------------------------------- vertex streams
ALIASES = dict(simple="pf43nf43uf42", simpleindexed="pf43nf43uf42if41", gunvc="pf43nf43uf42cc", ship="pf43nf43uf42uf42tf43bf43", airplane="pf43nf43uf42tf43bf43")
ELEM = re.compile(r"([pnuciwtb])(?:(ssn|ubn|f4|f2)([1-4])|(c))")


def stream_layout(fmt):
    fmt = fmt.lower().removesuffix(".mvfm")
    fmt = ALIASES.get(fmt, fmt)
    ms = list(ELEM.finditer(fmt))
    assert "".join(m[0] for m in ms) == fmt, fmt
    fields = []
    for i, m in enumerate(ms):
        kind = m[2] or "c"
        dt = {"ssn": "<i2", "ubn": "u1", "f2": "<f2", "f4": "<f4", "c": "u1"}[kind]
        fields.append((f"e{i}", dt, (int(m[3] or 4),)))
    return ms, np.dtype(fields)


def decode_stream(vs_chunk, cvf_chunk):
    b = vs_chunk.data
    count = struct.unpack_from("<I", b, 0)[0]
    fmt, o = _str(b, 4)
    ms, dt = stream_layout(fmt)
    raw = np.frombuffer(b[o:], dtype=dt, count=count)
    tr = np.frombuffer(cvf_chunk.data, "<f4").reshape(-1, 2, 4) if cvf_chunk is not None else None
    attrs = {}
    for i, m in enumerate(ms):
        a = raw[f"e{i}"].astype("f8")
        if m[2] == "ssn":
            a = np.maximum(-1, a / 32767)
        elif m[2] == "ubn" or m[4]:
            a = a / 255
        if m[4]:
            a = a[:, [2, 1, 0, 3]]
        v = np.zeros((count, 4))
        v[:, 3] = 1
        v[:, :a.shape[1]] = a
        if tr is not None and i < len(tr):
            v = v * tr[i, 0] + tr[i, 1]
        k = m[1]
        if k == "u":
            k = "u0" if "u0" not in attrs else "u1"
        attrs.setdefault(k, v)
    return fmt, attrs, raw, tr


def mesh_parts(mesh):
    """streams [(vs, cvf)], indices array, subsets list of dict."""
    kids = mesh.kids
    streams = []
    for i, c in enumerate(kids):
        if c.name.lower() == "vertexstream":
            nxt = kids[i + 1] if i + 1 < len(kids) and kids[i + 1].name.lower() == "compressedvertexformatdata" else None
            streams.append((c, nxt))
    ind = mesh.one("Indices")
    cnt, code = struct.unpack_from("<II", ind.data, 0)
    idx = np.frombuffer(ind.data, {101: "<u2", 102: "<u4"}[code], count=cnt, offset=8)
    subs = []
    for c in mesh.find("Subset"):
        prim, v0, vc, i0, tc = struct.unpack_from("<5I", c.head, 0)
        shader, _ = _str(c.head, 20)
        tex, sid = [], 0
        for k in c.kids:
            if k.name.lower() == "texture":
                n, o = _str(k.data, 0)
                tex.append((struct.unpack_from("<I", k.data, o)[0], n))
            elif k.name.lower() == "vertexstreamindex":
                sid = struct.unpack_from("<I", k.data, 0)[0]
        subs.append(dict(chunk=c, v0=v0, vc=vc, i0=i0, tc=tc, shader=shader, tex=tex, stream=sid))
    lods = []
    lp = mesh.one("LODPhases")
    if lp is not None:
        n = struct.unpack_from("<I", lp.data, 0)[0]
        for k in range(n):
            f, t, a, b = struct.unpack_from("<ffII", lp.data, 4 + 16 * k)
            lods.append((f, t, a, b))
    wm = []
    w = mesh.one("WeightMapNames")
    if w is not None:
        o = 0
        while o < len(w.data):
            s, o = _str(w.data, o)
            wm.append(s)
    return streams, idx, subs, lods, wm


# ---------------------------------------------------------------- model view
class Model:
    def __init__(self, path):
        self.path = Path(path)
        self.root, self.raw = load(path)
        self.version = struct.unpack_from("<I", self.root.head, 0)[0]
        self.resources = self.root.one("Resource").kids
        self.items = []
        for it in self.root.one("Hierarchy").kids:
            d = {"chunk": it, "parent": -1, "res": []}
            for k in it.kids:
                n = k.name.lower()
                if n == "parent":
                    d["parent"] = struct.unpack_from("<i", k.data)[0]
                elif n == "name":
                    d["name"] = _str(k.data, 0)[0]
                elif n == "matrix":
                    d["m"] = np.frombuffer(k.data, "<f4").reshape(4, 4).astype("f8")
                elif n == "resource":
                    d["res"].append(struct.unpack_from("<i", k.data)[0])
            d.setdefault("m", np.eye(4))
            self.items.append(d)
        for i, d in enumerate(self.items):
            p = d["parent"]
            assert p < i, "parent after child"
            d["w"] = d["m"] @ self.items[p]["w"] if p >= 0 else d["m"]
        self.byname = {}
        for i, d in enumerate(self.items):
            self.byname.setdefault(d["name"], i)
            self.byname.setdefault(d["name"].split(":", 1)[-1], i)

    def aux(self):
        out = []
        for item in self.items:
            for r in item["res"]:
                c = self.resources[r]
                if c.name.lower() != "aux":
                    continue
                ident = c.one("Identifier").data
                name, o = _str(ident, 0)
                num = struct.unpack_from("<I", ident, o)[0] if o + 4 <= len(ident) else 0
                pts = np.frombuffer(c.one("Points").data, "<f4").reshape(-1, 3).astype("f8")
                pw = np.c_[pts, np.ones(len(pts))] @ item["w"]
                out.append(dict(res=r, kind=name, num=num, item=item["name"], pts=pw[:, :3]))
        return out


def xf(p, m):
    return np.c_[p, np.ones(len(p))] @ m


def nxf(n, m):
    lin = m[:3, :3]
    r = n @ np.linalg.inv(lin).T
    l = np.linalg.norm(r, axis=1, keepdims=True)
    l[l == 0] = 1
    return r / l
