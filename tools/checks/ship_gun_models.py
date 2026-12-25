"""ship_gun_models (aawheels, 23.12): no ship gun slot may show a land model; no overlay model/texture may overwrite a resource of another unit kind.
  python -B tools/checks/ship_gun_models.py [--game DIR] [--layer DIR ...] [--tsv OUT] [--plants]
Data = the game folder with the overlay layers on top (later layer wins, paths case-insensitive), the same files on Windows and Linux.

A. every ship class (VehicleClass whose Mesh is under models/ships/) -> every Platforms[].Gun[] device -> the device Mesh as the game builds
   DeviceClass (autoload/deviceclasses.lua and the files it DoFile()s, in order; later autoload zz_*.lua DeviceClass[..] assignments) -> the .mmod.
   A mesh is a LAND model when any of:
   - it lives under models/vehicles, models/structures or terrain;
   - a node / weight-map name says wheel, kerek (Hungarian wheel), tyre/tire, axle, outrigger, lanctalp (track);
   - it is painted with a land atlas: Island* (island emplacement guns: IslandFlakJP.dds = the wheeled field AA gun flak_gun.mmod,
     IslandFlakUS90H = the 90 mm M1) or SU_jap_* / SU_us_* (stock_upgrade vehicle atlases).
   Not used, both gave false hits: 'lovegtalp' (Hungarian gun mount: the naval 5in/25 flak_gun_us.mmod has it) and device names
   (device 20 "US CoastalGun" is that naval 5in/25 on 14 US ships).
   A ship slot that resolves to a land model is a finding.
B. overlay collisions: each texture an overlay layer writes gets the unit kinds that show it in the composed data (ship hull, ship gun,
   land vehicle, plane, structure ...; through the .mmod files that name it, read from their Texture chunks).
   The kinds the layer made it for = the kinds of the layer's own .mmod files that name it (none: all kinds of the layer's .mmod files).
   A finding = a texture of the layer also shown by a kind the layer did not make it for (e.g. a vehicle-overlay texture a ship gun also names).
Plants (--plants, each must be caught): a ship slot pointed at the land flak gun device, a ship slot pointed at a device whose mmod has a
'wheel' node, a vehicle overlay texture name also used by a ship gun mmod."""
import argparse
import os
import re
import struct
import sys
from pathlib import Path

GAME = "C:/BSP/BSP_Source/out/game"
LAND_DIRS = ("models/vehicles/", "models/structures/", "terrain/")
# 'lovegtalp' (Hungarian gun mount) is NOT a land word: the naval 5in/25 flak_gun_us.mmod has it too. Device names are not used either:
# device 20 "US CoastalGun" shows that naval 5in/25 on 14 US ships.
LAND_WORDS = re.compile(r"wheel|kerek|ker\xe9k|tyre|tire\b|axle|outrigger|lanctalp|l\xe1nctalp", re.I)
LAND_TEX = re.compile(r"^(island|su_(jap|us)_)", re.I)


# ------------------------------------------------------------------ files with layers
class Files:
    """the game folder + overlay layers; rel paths lower-case with '/'"""

    def __init__(self, game, layers):
        self.roots = [Path(game)] + [Path(x) for x in layers]
        self.idx = []
        for r in self.roots:
            m = {}
            for dp, dn, fn in os.walk(r):
                for f in fn:
                    p = Path(dp) / f
                    m[p.relative_to(r).as_posix().lower()] = p
            self.idx.append(m)

    def get(self, rel):
        rel = rel.replace("\\", "/").lower()
        for m in reversed(self.idx):
            if rel in m:
                return m[rel]
        return None

    def layer_of(self, rel):
        rel = rel.replace("\\", "/").lower()
        for i in range(len(self.idx) - 1, -1, -1):
            if rel in self.idx[i]:
                return i
        return None

    def text(self, rel):
        p = self.get(rel)
        return p.read_text(encoding="latin1") if p else ""

    def all_rel(self, prefix=""):
        s = set()
        for m in self.idx:
            s.update(k for k in m if k.startswith(prefix))
        return sorted(s)


# ------------------------------------------------------------------ tiny Lua data reader (no execution)
TOK = re.compile(r"""(?P<sp>\s+|--\[(?P<e1>=*)\[.*?\](?P=e1)\]|--[^\n]*)|(?P<str>"(?:\\.|[^"\\\n])*"|'(?:\\.|[^'\\\n])*')|
(?P<num>0[xX][0-9a-fA-F]+|(?:\d+\.?\d*|\.\d+)(?:[eE][+-]?\d+)?)|(?P<id>[A-Za-z_]\w*)|(?P<op>\.\.|==|~=|<=|>=|.)""", re.S | re.X)


def tokens(src):
    out = []
    for m in TOK.finditer(src):
        k = m.lastgroup
        if k == "sp" or k == "e1":
            continue
        v = m.group(k)
        if k == "str":
            v = re.sub(r"\\(.)", r"\1", v[1:-1])
        elif k == "num":
            v = float(int(v, 16)) if v[:2].lower() == "0x" else float(v)
        out.append((k, v, m.start()))
    return out


class Ref:
    def __init__(self, root, idx):
        self.root, self.idx = root, idx


class P:
    def __init__(self, toks):
        self.t, self.i = toks, 0

    def peek(self, o=0):
        j = self.i + o
        return self.t[j] if j < len(self.t) else ("eof", None, -1)

    def eat(self, v=None):
        tk = self.peek()
        if v is not None and tk[1] != v:
            raise ValueError("want %r got %r" % (v, tk[1]))
        self.i += 1
        return tk

    def expr(self):
        v = self.unary()
        while self.peek()[0] == "op" and self.peek()[1] in ("+", "-", "*", "/", "..", "^", "%", "==", "<", ">", "<=", ">=", "~=") \
                or self.peek()[1] in ("and", "or"):
            op = self.eat()[1]
            w = self.unary()
            if isinstance(v, float) and isinstance(w, float):
                try:
                    v = {"+": v + w, "-": v - w, "*": v * w, "/": v / w if w else 0.0}.get(op)
                except Exception:
                    v = None
            elif op == ".." and isinstance(v, str) and isinstance(w, str):
                v = v + w
            else:
                v = None
        return v

    def unary(self):
        if self.peek()[1] == "-":
            self.eat()
            v = self.unary()
            return -v if isinstance(v, float) else None
        if self.peek()[1] == "not":
            self.eat()
            self.unary()
            return None
        return self.primary()

    def primary(self):
        k, v, _ = self.peek()
        if k == "str" or k == "num":
            self.eat()
            return v
        if v == "{":
            return self.table()
        if v == "(":
            self.eat()
            x = self.expr()
            self.eat(")")
            return x
        if k == "id":
            self.eat()
            if v in ("true", "false"):
                return v == "true"
            if v == "nil":
                return None
            name, keys = v, []
            while True:
                n = self.peek()[1]
                if n == ".":
                    self.eat()
                    keys.append(self.eat()[1])
                elif n == "[":
                    self.eat()
                    keys.append(self.expr())
                    self.eat("]")
                elif n == "(":
                    self.eat()
                    args = []
                    while self.peek()[1] != ")":
                        args.append(self.expr())
                        if self.peek()[1] == ",":
                            self.eat()
                    self.eat(")")
                    if name in ("Platform", "PlatformCompatibility") and args:
                        return args[0]
                    if name == "copy" and args and isinstance(args[0], Ref):
                        return args[0]
                    if name in ("DEG", "RAD", "KTS", "RPM_RT", "RPM_DT"):
                        return 0.0
                    return None
                else:
                    break
            if keys and len(keys) == 1:
                return Ref(name, keys[0])
            return None
        raise ValueError("bad token %r" % (v,))

    def table(self):
        self.eat("{")
        t, n = {}, 1
        while self.peek()[1] != "}":
            if self.peek()[1] == "[":
                self.eat()
                k = self.expr()
                self.eat("]")
                self.eat("=")
                t[k] = self.expr()
            elif self.peek()[0] == "id" and self.peek(1)[1] == "=":
                k = self.eat()[1]
                self.eat("=")
                t[k] = self.expr()
            else:
                t[float(n)] = self.expr()
                n += 1
            if self.peek()[1] in (",", ";"):
                self.eat()
        self.eat("}")
        return t


STMT = re.compile(r"^[ \t]*(?P<root>[A-Za-z_]\w*)\[(?P<key>[^\]\n]+)\](?P<path>(?:\[[^\]\n]+\]|\.\w+)*)[ \t]*=(?!=)", re.M)


def lua_key(s):
    s = s.strip()
    if s[:1] in "\"'":
        return s[1:-1]
    try:
        return float(s)
    except ValueError:
        return None


def load_tables(srcs, roots, alias=None, into=None):
    """{root: {key: value}} from the assignment statements of the sources, in order. alias: {'T': 'ArcadeTable'} for local T = ArcadeTable"""
    import bisect
    out = into if into is not None else {}
    for r in roots:
        out.setdefault(r, {})
    for src in srcs:
        al = dict(alias or {})
        for m in re.finditer(r"^\s*local\s+(\w+)\s*=\s*(\w+)\s*$", src, re.M):
            if m.group(2) in roots:
                al[m.group(1)] = m.group(2)
        toks = tokens(src)
        starts = [t[2] for t in toks]
        for m in STMT.finditer(src):
            root = al.get(m.group("root"), m.group("root"))
            if root not in roots:
                continue
            ti = bisect.bisect_left(starts, m.start("root"))
            if ti >= len(starts) or starts[ti] != m.start("root"):
                continue   # inside a comment or string
            key = lua_key(m.group("key"))
            path = [lua_key(x[1:-1]) if x.startswith("[") else x[1:] for x in re.findall(r"\[[^\]]+\]|\.\w+", m.group("path"))]
            p = P(toks)
            p.i = bisect.bisect_left(starts, m.end())
            try:
                v = p.expr()
            except Exception:
                continue
            if isinstance(v, Ref):
                v = deep(out.get(al.get(v.root, v.root), {}).get(v.idx))
            if not path:
                out[root][key] = v
            else:
                d = out[root].get(key)
                for k in path[:-1]:
                    d = d.get(k) if isinstance(d, dict) else None
                if isinstance(d, dict):
                    d[path[-1]] = v
    return out


def deep(v):
    return {k: deep(x) for k, x in v.items()} if isinstance(v, dict) else v


# ------------------------------------------------------------------ mmod names
TEX_TAG = b"\x07\x00\x00\x00Texture"


def mmod_textures(b):
    """texture file names (lower-case base names) of the Texture chunks: u32 7 'Texture' u32 size u32 len name u32 slot"""
    out, i = set(), b.find(TEX_TAG)
    while i >= 0:
        try:
            n = struct.unpack_from("<I", b, i + 15)[0]
            if 0 < n < 260:
                out.add(os.path.basename(b[i + 19:i + 19 + n].decode("cp1252").replace("\\", "/")).lower())
        except struct.error:
            pass
        i = b.find(TEX_TAG, i + 11)
    return out


def mmod_names(path):
    """(textures, node/weight-map names 'Model:node') of an .mmod"""
    b = Path(path).read_bytes()
    names = set(t.decode("cp1252") for t in re.findall(rb"(\w[\w .\-]{0,60}:[\w .\-]{1,80})", b))
    return mmod_textures(b), names


def land_reason(rel, files, devname="", cache={}):
    rel = (rel or "").replace("\\", "/").lower()
    if any(rel.startswith(d) for d in LAND_DIRS):
        return "mesh under " + rel.split("/")[1]
    p = files.get(rel)
    if p is None:
        return None
    if p not in cache:
        cache[p] = mmod_names(p)
    tex, names = cache[p]
    w = sorted(n for n in names if LAND_WORDS.search(n.split(":", 1)[-1]))
    if w:
        return "land nodes " + ", ".join(w[:3])
    t = sorted(x for x in tex if LAND_TEX.match(x))
    if t:
        return "land textures " + ", ".join(t[:3])
    return None


# ------------------------------------------------------------------ data
def read_data(files):
    """DeviceClass (= ArcadeTable) and VehicleClass as the game builds them: autoload/deviceclasses.lua and the files it DoFile()s in order,
    vehicleclasses.lua and the zz_*.lua autoload files (direct assignments only; V(id, k, v) helpers set scalars, not meshes)"""
    loader = files.text("scripts/datatables/autoload/deviceclasses.lua")
    dev_src = [files.text(m.replace("\\", "/")) for m in re.findall(r'^\s*DoFile\("([^"]+)"\)', loader, re.M)]
    dev_src.append(loader)
    dev = load_tables(dev_src, ("ArcadeTable",), alias={"DeviceClass": "ArcadeTable"})["ArcadeTable"]
    # later autoload files: ArcadeTable is the bullet table by then (bulletclasses.lua), only DeviceClass[...] names a device
    zz = [files.text(rel) for rel in files.all_rel("scripts/datatables/autoload/zz_") if rel.endswith(".lua")]
    dev = load_tables(zz, ("DeviceClass",), into={"DeviceClass": dev})["DeviceClass"]
    vsrc = [files.text("scripts/datatables/autoload/vehicleclasses.lua")]
    vsrc += [files.text(rel) for rel in files.all_rel("scripts/datatables/autoload/zz_") if rel.endswith(".lua")]
    veh = load_tables(vsrc, ("VehicleClass",))["VehicleClass"]
    return dev, veh


def kind_of_mesh(rel):
    rel = (rel or "").lower()
    for pre, k in (("models/ships/", "ship hull"), ("models/devices/", "device"), ("models/vehicles/", "land vehicle"),
                   ("models/planes/", "plane"), ("models/structures/", "structure"), ("terrain/", "terrain"), ("models/bullets/", "bullet")):
        if rel.startswith(pre):
            return k
    return "other"


def ship_slots(dev, veh):
    """(vc, comment, platform no, platform name, device id, device mesh, device name)"""
    out = []
    for vc, c in sorted((k, v) for k, v in veh.items() if isinstance(v, dict) and isinstance(k, float)):
        mesh = c.get("Mesh") or ""
        if not isinstance(mesh, str) or not mesh.lower().startswith("models/ships/"):
            continue
        for pn, pl in sorted((k, v) for k, v in (c.get("Platforms") or {}).items() if isinstance(v, dict) and isinstance(k, float)):
            for g in (pl.get("Gun") or {}).values():
                if not isinstance(g, float):
                    continue
                d = dev.get(g) or {}
                out.append((int(vc), c.get("Comment") or c.get("Name") or "", int(pn), pl.get("Name") or "", int(g), d.get("Mesh") or "",
                            "%s / %s" % (d.get("Comment") or "", d.get("Name") or "")))
    return out


def check_slots(files, dev, veh):
    bad = []
    for vc, comment, pn, pname, g, mesh, dname in ship_slots(dev, veh):
        if not mesh:
            continue
        r = land_reason(mesh, files, dname)
        if r:
            bad.append((vc, comment, pn, pname, g, mesh, dname, r))
    return bad


def mesh_users(files, dev, veh):
    """{mesh rel lower: set(kinds of unit that show it)}"""
    users = {}

    def add(m, k):
        if isinstance(m, str) and m:
            users.setdefault(m.replace("\\", "/").lower(), set()).add(k)
    for c in veh.values():
        if not isinstance(c, dict):
            continue
        k = kind_of_mesh(c.get("Mesh"))
        add(c.get("Mesh"), k)
        for pl in (c.get("Platforms") or {}).values():
            if isinstance(pl, dict):
                for g in (pl.get("Gun") or {}).values():
                    d = dev.get(g) or {}
                    add(d.get("Mesh"), ("ship gun" if k == "ship hull" else k + " gun"))
    return users


def check_collisions(files, dev, veh, layer_from=1):
    """overlay layer files (layers >= layer_from) used by a kind the layer did not make them for"""
    users = mesh_users(files, dev, veh)
    tex_users = {}
    from concurrent.futures import ThreadPoolExecutor
    rels = [r for r in files.all_rel("models/") if r.endswith(".mmod")]

    def tex_of(rel):
        try:
            return rel, mmod_textures(files.get(rel).read_bytes())
        except OSError:
            return rel, set()
    with ThreadPoolExecutor(8) as ex:
        texs = list(ex.map(tex_of, rels))
    for rel, tex in texs:
        ks = users.get(rel) or {kind_of_mesh(rel)}
        for t in tex:
            tex_users.setdefault(os.path.splitext(t)[0], {}).setdefault(rel, set()).update(ks)
    bad = []
    for li in range(layer_from, len(files.idx)):
        own = [r for r in files.idx[li] if r.startswith("models/")]
        made = set()
        for r in own:
            if r.endswith(".mmod"):
                made |= users.get(r) or {kind_of_mesh(r)}
        for r in own:
            if r.endswith(".mmod"):
                continue
            if not r.startswith("models/textures/"):
                continue
            stem = os.path.splitext(os.path.basename(r))[0]
            u = tex_users.get(stem, {})
            mine = {m for m in u if m in files.idx[li]}
            others = {m: ks for m, ks in u.items() if m not in files.idx[li]}
            mk = set().union(*[u[m] for m in mine]) if mine else made
            for m, ks in sorted(others.items()):
                extra = ks - mk
                if mk and extra:
                    bad.append((str(files.roots[li]), r, m, ", ".join(sorted(mk)), ", ".join(sorted(extra))))
    return bad


# ------------------------------------------------------------------ plants
def plants(files, dev, veh):
    caught = []
    import copy
    slots = ship_slots(dev, veh)
    vc0, pn0 = next((s[0], s[2]) for s in slots if not land_reason(s[5], files, s[6]))
    land = next(k for k, d in dev.items() if isinstance(d, dict) and str(d.get("Mesh", "")).lower().endswith("japan/flak_gun.mmod"))
    v2 = copy.deepcopy(veh)
    v2[float(vc0)]["Platforms"][float(pn0)]["Gun"] = {1.0: land}
    caught.append(("ship slot -> land flak gun device", any(b[0] == vc0 and b[2] == pn0 for b in check_slots(files, dev, v2))))
    # a device whose mmod has a 'wheel' node: fake mmod_names through the cache
    nav = next(k for k, d in dev.items() if isinstance(d, dict) and str(d.get("Mesh", "")).lower().endswith("japan/25mm_triple_aa.mmod"))
    p = files.get(dev[nav]["Mesh"])
    saved = land_reason.__defaults__[1].get(p)
    land_reason.__defaults__[1][p] = (set(), {"Gun:wheel_left"})
    v3 = copy.deepcopy(veh)
    v3[float(vc0)]["Platforms"][float(pn0)]["Gun"] = {1.0: nav}
    caught.append(("device mmod with a wheel node", any(b[0] == vc0 and b[2] == pn0 for b in check_slots(files, dev, v3))))
    if saved is None:
        del land_reason.__defaults__[1][p]
    else:
        land_reason.__defaults__[1][p] = saved
    # collision: a layer with a land vehicle mmod + a texture that a ship gun mmod also names
    import tempfile, shutil
    tmp = Path(tempfile.mkdtemp(prefix="sgm_"))
    try:
        gun = files.get(dev[nav]["Mesh"])
        tname = sorted(t for t in mmod_names(gun)[0] if t.endswith(".dds"))[0]
        veh_m = files.get("models/vehicles/jap_truck.mmod")
        (tmp / "models/vehicles").mkdir(parents=True)
        (tmp / "models/textures").mkdir(parents=True)
        tn = tname.encode()
        raw = veh_m.read_bytes() + TEX_TAG + struct.pack("<II", len(tn) + 8, len(tn)) + tn + b"\0\0\0\0"   # one more Texture chunk
        (tmp / "models/vehicles/jap_truck.mmod").write_bytes(raw)
        (tmp / "models/textures" / tname).write_bytes(b"DDS ")
        f2 = Files(files.roots[0], [str(r) for r in files.roots[1:]] + [str(tmp)])
        hit = check_collisions(f2, dev, veh, layer_from=len(f2.idx) - 1)
        caught.append(("vehicle overlay texture also named by a ship gun", any(tname.lower() in b[1] for b in hit)))
    finally:
        shutil.rmtree(tmp, ignore_errors=True)
    return caught


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--game", default=GAME)
    ap.add_argument("--layer", action="append", default=[])
    ap.add_argument("--tsv")
    ap.add_argument("--plants", action="store_true")
    ap.add_argument("--list", help="print the slots of these vehicle classes (comma list)")
    a = ap.parse_args()
    files = Files(a.game, a.layer)
    dev, veh = read_data(files)
    slots = ship_slots(dev, veh)
    if a.list:
        want = {int(x) for x in a.list.split(",")}
        for s in slots:
            if s[0] in want:
                print("\t".join(map(str, s)), "\t", land_reason(s[5], files, s[6]) or "")
    bad = check_slots(files, dev, veh)
    col = check_collisions(files, dev, veh)
    print("A. %d ship classes, %d gun slots, %d devices: %d slots show a land model" %
          (len({s[0] for s in slots}), len(slots), len(dev), len(bad)))
    for b in bad:
        print("  VC %d %s | platform %d '%s' | device %d %s | %s | %s" % b)
    print("B. %d overlay layers: %d texture collisions" % (len(a.layer), len(col)))
    for b in col:
        print("  %s: %s also used by %s (layer made it for: %s; extra: %s)" % b)
    if a.tsv:
        with open(a.tsv, "w", encoding="utf8") as f:
            f.write("check\tvc\tship\tplatform\tplatform_name\tdevice\tmesh\tdevice_name\treason\n")
            for b in bad:
                f.write("A\t" + "\t".join(map(str, b)) + "\n")
            for b in col:
                f.write("B\t\t\t\t\t\t" + "\t".join(map(str, b)) + "\n")
    ok = not bad and not col
    if a.plants:
        pl = plants(files, dev, veh)
        for n, c in pl:
            print("  plant %-50s %s" % (n, "caught" if c else "MISSED"))
        ok = ok and all(c for _, c in pl)
    print("PASS" if ok else "FAIL")
    return 0 if ok else 1


if __name__ == "__main__":
    sys.exit(main())
