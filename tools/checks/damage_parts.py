r"""Damage parts of ships: every damage state has its part, the part is not larger than what it replaces, its textures
have full mip chains.  python -B tools/checks/damage_parts.py [--plant] [--all] [--no-mips] [FOLDER|FILE ...]
(--no-mips: a texture with too few mip levels is not a fault - for a data stage that has no texmip_all layer)

A ship section NN has an intact node '<x>-ep_fizika_NN' and a wreck node '<x>-roncs_fizika_NN' (shown when the
section is destroyed, physics port 937C90); a ship that can break in two ('..._eleje_lod1' + '..._hatulja_lod1') has the
inner caps 'kettetores_belso_eleje' / '_hatulja'. Rules, per model with such nodes:
  missing   an ep node with geometry has no roncs node with the same prefix and number (or a two-part ship no cap)
  empty     a damage node (roncs / kettetores) has no triangle in LOD 0 while its intact node has some
  larger    the wreck sticks out of what it replaces: its LOD 0 box must lie in the intact section's box grown by
            max(3.5 m, 10 % of its diagonal: the hole's soot star, streaks and pock marks lie on the hull round it) - on the thin axis of a hull patch (< 2.5 m or < 1/4 of its length) it may go 8 m further in, toward
            the middle of the ship (the space behind the plating) - and inside the whole intact ship's box + 0.25 m
  mips      a texture of a subset that draws damage triangles is missing (not found in the model's tree or the
            texture folders) or has fewer mip levels than its size needs (DDS header; blurry or shimmering wrecks)
Default models: the ship models of assets/models and C:/BSP/BSP_Source/assets/models (env BSP_MODEL_DIRS replaces
the list); textures: <tree>/models/textures, assets/textures/models, env BSP_TEXTURE_DIRS. Known stock faults are in
damage_parts_baseline.tsv (model, rule, node, md5 of the file: a rebuilt model is not excused; '*' = any file, for a node-structure fault a rebuild keeps); a fault not there fails (exit 1). --all lists the baseline ones too.
--plant breaks copies of a passing model (wreck triangles removed, wreck node renamed, wreck grown x1.6, a wreck
texture without mips) and fails unless every plant is caught.
"""
import glob
import os
import re
import shutil
import struct
import sys
import tempfile

import numpy as np

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
sys.path.insert(0, os.path.join(ROOT, "tools", "mod", "validate"))
import mmodio  # noqa: E402

EP = re.compile(r"^(.*?)-ep_fizika_(\d+)\s*$", re.I)
RONCS = re.compile(r"^(.*?)-roncs_fizika_(\d+)\s*$", re.I)
BASELINE = os.path.join(os.path.dirname(os.path.abspath(__file__)), "damage_parts_baseline.tsv")
MESHES = ("mesh", "matrixindexedmesh", "skinedmesh")


def short(n):
    return n.split(":")[-1].strip()


def geometry(m):
    """LOD 0 world points and the subsets drawing them, per node name: {name: (points (n,3), [(textures)])}"""
    out = {}

    def add(name, P, tex):
        p, t = out.setdefault(name, ([], set()))
        p.append(P)
        t.add(tex)

    owner = {}
    for it in m.items:
        for r in it["res"]:
            owner.setdefault(r, it)
    for r, c in enumerate(m.resources):
        if c.name.lower() not in MESHES or not c.kids:
            continue
        try:
            st, idx, subs, lods, wm = mmodio.mesh_parts(c)
        except Exception:
            continue
        it = owner.get(r)
        sel = range(lods[0][2], lods[0][3] + 1) if lods else range(len(subs))
        dec = {}
        for k in sel:
            s = subs[k]
            if s["tc"] == 0 or s["stream"] >= len(st):
                continue
            if s["stream"] not in dec:
                fmt, at, raw, tr = mmodio.decode_stream(*st[s["stream"]])
                dec[s["stream"]] = at
            at = dec[s["stream"]]
            T = idx[s["i0"]:s["i0"] + 3 * s["tc"]].reshape(-1, 3).astype(np.int64)
            P = at["p"][:, :3]
            Q = P[T]
            area = np.linalg.norm(np.cross(Q[:, 1] - Q[:, 0], Q[:, 2] - Q[:, 0]), axis=1)
            T = T[area > 1e-8]
            if not len(T):
                continue
            tex = tuple(t[1] for t in s["tex"])
            if c.name.lower() == "matrixindexedmesh" and wm and "i" in at:
                bone = np.round(at["i"][:, 0]).astype(int)
                for b in np.unique(bone[T[:, 0]]):
                    if b >= len(wm) or wm[b] not in m.byname:
                        continue
                    tb = T[bone[T[:, 0]] == b]
                    add(short(wm[b]), mmodio.xf(P[tb.ravel()], m.items[m.byname[wm[b]]]["w"])[:, :3], tex)
            elif it is not None:
                add(short(it["name"]), mmodio.xf(P[T.ravel()], it["w"])[:, :3], tex)
    return {k: (np.concatenate(v[0]), sorted(v[1])) for k, v in out.items()}


def tex_dirs(model_path):
    p = os.path.abspath(model_path).replace("\\", "/")
    dirs = []
    low = p.lower()
    i = low.rfind("/models/")
    if i >= 0:
        dirs.append(p[:i] + "/models/textures")
        dirs.append(p[:i] + "/textures/models")                     # assets layout: assets/models/.. -> assets/textures/models
    dirs += [d for d in os.environ.get("BSP_TEXTURE_DIRS", "").split(";") if d]
    dirs += [os.path.join(ROOT, "assets/textures/models"), "C:/BSP/BSP_Source/assets/textures/models", "C:/BSP/BSP_Source/out/game/models/textures"]
    return [d for d in dirs if os.path.isdir(d)]


def dds_mips(path):
    """(width, height, mip levels in the file, levels a full chain has)"""
    with open(path, "rb") as f:
        h = f.read(128)
    if h[:4] != b"DDS ":
        return None
    flags, height, width = struct.unpack_from("<3I", h, 8)
    mips = struct.unpack_from("<I", h, 28)[0]
    caps = struct.unpack_from("<I", h, 108)[0]
    if not (flags & 0x20000) and not (caps & 0x400000):
        mips = 1
    mips = max(mips, 1)
    return width, height, mips, int(np.floor(np.log2(max(width, height, 1)))) + 1


def find_tex(name, dirs):
    base = os.path.splitext(os.path.basename(name))[0]
    for d in dirs:
        for ext in (".dds", ".DDS"):
            p = os.path.join(d, base + ext)
            if os.path.exists(p):
                return p
    return None


def check_model(path, mip_cache=None):
    """list of (rule, node, text)"""
    mip_cache = {} if mip_cache is None else mip_cache
    try:
        m = mmodio.Model(path)
    except Exception as e:
        return [("unreadable", "-", str(e)[:120])]
    names = [short(it["name"]) for it in m.items]
    eps, ros = {}, {}
    for n in names:
        a, b = EP.match(n), RONCS.match(n)
        if a:
            eps[(a[1].lower(), int(a[2]))] = n
        if b:
            ros[(b[1].lower(), int(b[2]))] = n
    halves = any(n.lower().endswith("_eleje_lod1") for n in names) and any(n.lower().endswith("_hatulja_lod1") for n in names)
    if not eps and not halves:
        return []
    G = geometry(m)
    out = []
    allp = np.concatenate([v[0] for k, v in G.items() if not any(w in k.lower() for w in ("roncs", "kettetores"))] or [np.zeros((1, 3))])
    ship_lo, ship_hi = allp.min(0) - 0.25, allp.max(0) + 0.25
    mid = (allp.min(0) + allp.max(0)) / 2
    pairs = []
    for key, ep in sorted(eps.items()):
        has = ep in G
        if key not in ros:
            if has:
                out.append(("missing", ep, "no %s-roncs_fizika_%02d node for this intact section" % (key[0], key[1])))
            continue
        pairs.append((ep, ros[key]))
    if halves:
        for cap in ("kettetores_belso_eleje", "kettetores_belso_hatulja"):
            if cap not in names:
                out.append(("missing", cap, "the ship has two halves but no inner cap node"))
            elif cap not in G:
                out.append(("empty", cap, "inner cap node without triangles"))
    for ep, ro in pairs:
        if ep not in G:
            continue
        if ro not in G:
            out.append(("empty", ro, "wreck node without LOD 0 triangles (intact %s has %d points)" % (ep, len(G[ep][0]))))
            continue
        e, r = G[ep][0], G[ro][0]
        elo, ehi = e.min(0), e.max(0)
        g = max(3.5, 0.10 * float(np.linalg.norm(ehi - elo)))      # 3.5 m: soot / pock marks of the hole on the hull round it
        lo, hi = elo - g, ehi + g
        for ax in range(3):
            if ehi[ax] - elo[ax] < max(2.5, 0.25 * (ehi - elo).max()):   # thin hull patch: room behind the plating
                if mid[ax] > (elo[ax] + ehi[ax]) / 2:
                    hi[ax] += 8.0
                else:
                    lo[ax] -= 8.0
        rlo, rhi = r.min(0), r.max(0)
        over = np.maximum(np.maximum(lo - rlo, rhi - hi), 0)
        out_ship = np.maximum(np.maximum(ship_lo - rlo, rhi - ship_hi), 0)
        if over.max() > 0 or out_ship.max() > 0:
            out.append(("larger", ro, "wreck box %s..%s, intact %s box %s..%s (+%.1f m): over by %s, out of the ship by %s" % (
                rlo.round(1).tolist(), rhi.round(1).tolist(), ep, elo.round(1).tolist(), ehi.round(1).tolist(), g, over.round(2).tolist(), out_ship.round(2).tolist())))
    dmg = [ro for _, ro in pairs] + [c for c in ("kettetores_belso_eleje", "kettetores_belso_hatulja") if c in G]
    dirs = tex_dirs(path)
    seen = set()
    for node in dmg:
        if node not in G:
            continue
        for texs in G[node][1]:
            for t in texs:
                if t.lower() in seen:
                    continue
                seen.add(t.lower())
                p = find_tex(t, dirs)
                if p is None:
                    out.append(("mips", node, "texture %s not found (%s)" % (t, "; ".join(dirs[:3]))))
                    continue
                if p not in mip_cache:
                    mip_cache[p] = dds_mips(p)
                mi = mip_cache[p]
                if mi is None:
                    out.append(("mips", node, "texture %s is not a DDS (%s)" % (t, p)))
                elif mi[2] < mi[3]:
                    out.append(("mips", node, "texture %s %dx%d has %d mip levels of %d (%s)" % (t, mi[0], mi[1], mi[2], mi[3], p)))
    return out


def model_files(args):
    files = []
    if args:
        for a in args:
            files += sorted(glob.glob(os.path.join(a, "**", "*.mmod"), recursive=True) + glob.glob(os.path.join(a, "**", "*.MMOD"), recursive=True)) if os.path.isdir(a) else [a]
        return sorted(set(files))
    dirs = os.environ.get("BSP_MODEL_DIRS", "").split(";") if os.environ.get("BSP_MODEL_DIRS") else [os.path.join(ROOT, "assets/models"), "C:/BSP/BSP_Source/assets/models"]
    for d in dirs:
        d = os.path.join(d, "ships") if os.path.isdir(os.path.join(d, "ships")) else d
        if os.path.isdir(d):
            files += glob.glob(os.path.join(d, "**", "*.mmod"), recursive=True) + glob.glob(os.path.join(d, "**", "*.MMOD"), recursive=True)
    seen, out = set(), []
    for f in sorted(files):
        k = os.path.normcase(os.path.abspath(f))
        if k not in seen:
            seen.add(k)
            out.append(f)
    return out


def rel(path):
    p = path.replace("\\", "/")
    i = p.lower().rfind("/models/")
    return p[i + 8:].lower() if i >= 0 else os.path.basename(p).lower()


def load_baseline():
    """{(model, rule, node): md5 of the file the fault was seen in}: a known fault counts only for that exact file, so a
    rebuilt model (other md5, e.g. the dmgparts layer's) must pass on its own"""
    b = {}
    if os.path.exists(BASELINE):
        for line in open(BASELINE, encoding="utf-8"):
            if line.strip() and not line.startswith("#"):
                f = line.rstrip("\n").split("\t")
                if len(f) >= 4:
                    b.setdefault((f[0].lower(), f[1], f[2]), set()).add(f[3].lower())
    return b


def md5f(path, _c={}):
    if path not in _c:
        import hashlib
        _c[path] = hashlib.md5(open(path, "rb").read()).hexdigest()
    return _c[path]


def run(files, show_all=False, write_baseline=None):
    base = load_baseline()
    bad, known, n_models, rows = 0, 0, 0, []
    cache = {}
    for f in files:
        res = check_model(f, cache)
        if res:
            n_models += 1
        for rule, node, text in res:
            if rule == "mips" and NO_MIPS and "has" in text:          # a stage without layer texmip_all: unmipped game textures are its job
                continue
            key = (rel(f), rule, node)
            rows.append(key + (md5f(f),))
            if md5f(f) in base.get(key, ()) or "*" in base.get(key, ()):   # '*': a fault of the node structure no rebuild changes (lst_mark5 has no wreck node 04)
                known += 1
                if show_all:
                    print("  known %-8s %s %s: %s" % (rule, rel(f), node, text))
                continue
            bad += 1
            print("FAIL %-8s %s %s: %s" % (rule, f, node, text))
    if write_baseline:
        with open(write_baseline, "w", encoding="utf-8") as o:
            o.write("# model (path under models/)\trule\tnode\tmd5 of the file  - stock faults of damage parts known when damage_parts.py was added; only that exact file is excused; fix and delete the line\n")
            for r in sorted(set(rows)):
                if "*" in base.get(r[:3], ()):                       # a wildcard line stays a wildcard
                    r = r[:3] + ("*",)
                o.write("\t".join(r) + "\n")
    print("damage_parts: %d model files, %d with faults, %d new fault(s), %d known (baseline)" % (len(files), n_models, bad, known))
    return bad


# =============================================================================================================== plants
def plant(src, tmp):
    """planted copies of a passing model; returns [(what, rule, model path)]"""
    import importlib
    out = []
    m = mmodio.Model(src)
    names = [short(it["name"]) for it in m.items]
    ro = next(n for n in names if RONCS.match(n))
    dirs = tex_dirs(src)

    def save(tag, root):
        d = os.path.join(tmp, tag, "models", "ships")
        os.makedirs(d, exist_ok=True)
        p = os.path.join(d, os.path.basename(src))
        mmodio.save(p, root)
        return p

    def main_mesh(mm_):
        R = [i for i, c in enumerate(mm_.resources) if c.name.lower() == "matrixindexedmesh" and c.kids and c.one("Indices")]
        return max(R, key=lambda r: len(mm_.resources[r].one("Indices").data))

    # 1. wreck triangles removed (made zero-area)
    m1 = mmodio.Model(src)
    c = m1.resources[main_mesh(m1)]
    st, idx, subs, lods, wm = mmodio.mesh_parts(c)
    bi = [i for i, w in enumerate(wm) if short(w) == ro][0]
    ic = c.one("Indices")
    cnt, code = struct.unpack_from("<II", ic.data)
    a = np.frombuffer(ic.data, "<u2" if code == 101 else "<u4", count=cnt, offset=8).copy()
    for s in subs:
        if s["stream"] >= len(st):
            continue
        at = mmodio.decode_stream(*st[s["stream"]])[1]
        if "i" not in at:
            continue
        bone = np.round(at["i"][:, 0]).astype(int)
        T = a[s["i0"]:s["i0"] + 3 * s["tc"]].reshape(-1, 3)
        T[bone[T[:, 0]] == bi] = T[bone[T[:, 0]] == bi][:, :1]
        a[s["i0"]:s["i0"] + 3 * s["tc"]] = T.ravel()
    ic.data = ic.data[:8] + a.tobytes()
    out.append(("wreck triangles removed", "empty", save("p1", m1.root)))
    # 2. wreck node renamed
    m2 = mmodio.Model(src)
    for it in m2.items:
        if short(it["name"]) == ro:
            nc = it["chunk"].one("Name")
            s_, _ = mmodio._str(nc.data, 0)
            nb = s_.replace("roncs_fizika", "ronc_fizka").encode("cp1252")
            nc.data = struct.pack("<I", len(nb)) + nb + nc.data[4 + len(s_.encode("cp1252")):]
    out.append(("wreck node renamed", "missing", save("p2", m2.root)))
    # 3. wreck grown x1.6 about its own centre (positions of its vertices, through the stream transform)
    m3 = mmodio.Model(src)
    c = m3.resources[main_mesh(m3)]
    st, idx, subs, lods, wm = mmodio.mesh_parts(c)
    bi = [i for i, w in enumerate(wm) if short(w) == ro][0]
    for si, (vs, cv) in enumerate(st):
        fmt, at, raw, tr = mmodio.decode_stream(vs, cv)
        if "i" not in at:
            continue
        bone = np.round(at["i"][:, 0]).astype(int)
        sel = bone == bi
        if not sel.any():
            continue
        ms, dt = mmodio.stream_layout(fmt)
        j = next(k for k, mm_ in enumerate(ms) if mm_[1] == "p")
        e = "e%d" % j
        raw = raw.copy()
        q = raw[e][sel, :3].astype(float)
        cen = q.mean(0)
        raw[e][sel, :3] = np.clip(np.round(cen + (q - cen) * 1.6), -32767, 32767)
        cnt = struct.unpack_from("<I", vs.data)[0]
        _, o = mmodio._str(vs.data, 4)
        vs.data = vs.data[:o] + raw.tobytes()
    out.append(("wreck grown x1.6", "larger", save("p3", m3.root)))
    # 4. a wreck texture without mips: copy the model + its textures, cut the first wreck texture to one level
    G = geometry(m)
    tex = next(t for texs in G[ro][1] for t in texs if find_tex(t, dirs))
    p4 = save("p4", mmodio.Model(src).root)
    td = os.path.join(tmp, "p4", "models", "textures")
    os.makedirs(td, exist_ok=True)
    srct = find_tex(tex, dirs)
    h = bytearray(open(srct, "rb").read(128))
    w_, h_ = struct.unpack_from("<2I", h, 12)[::-1]
    struct.pack_into("<I", h, 28, 1)
    struct.pack_into("<I", h, 8, struct.unpack_from("<I", h, 8)[0] & ~0x20000)
    struct.pack_into("<I", h, 108, struct.unpack_from("<I", h, 108)[0] & ~0x400000)
    body = open(srct, "rb").read()[128:]
    open(os.path.join(td, os.path.splitext(os.path.basename(tex))[0] + ".dds"), "wb").write(bytes(h) + body)
    out.append(("wreck texture without mips (%s)" % tex, "mips", p4))
    return out


def plantable(f):
    """a model whose first wreck node is a bone of its main indexed mesh (the plants edit that mesh)"""
    try:
        m = mmodio.Model(f)
        ro = next((short(it["name"]) for it in m.items if RONCS.match(short(it["name"]))), None)
        R = [c for c in m.resources if c.name.lower() == "matrixindexedmesh" and c.kids and c.one("Indices")]
        if ro is None or not R:
            return False
        wm = mmodio.mesh_parts(max(R, key=lambda c: len(c.one("Indices").data)))[4]
        if not any(short(w) == ro for w in wm):
            return False
        G = geometry(m)                                  # a real wreck (not a 2-triangle stub): grown x1.6 must show
        ep = ro.replace("roncs_fizika", "ep_fizika")
        if ro not in G or ep not in G or len(G[ro][0]) < 150:
            return False
        d = lambda P: np.linalg.norm(np.ptp(P, 0))
        return d(G[ro][0]) > 0.5 * d(G[ep][0])
    except Exception:
        return False


def plants(files):
    good = None
    for f in sorted(files, key=lambda f: "troop" not in f.lower()):     # a troop transporter first, if it passes
        if plantable(f) and check_model(f) == []:
            good = f
            break
    if good is None:
        print("damage_parts --plant: no passing model with damage nodes to plant in")
        return 1
    tmp = tempfile.mkdtemp(prefix="dmgplant_")
    missed = 0
    try:
        for what, rule, p in plant(good, tmp):
            got = [r for r in check_model(p) if r[0] == rule]
            print("  plant %-50s %s" % (what + ":", "caught: %s %s" % (got[0][1], got[0][2][:110]) if got else "NOT CAUGHT"))
            missed += not got
    finally:
        shutil.rmtree(tmp, ignore_errors=True)
    print("damage_parts --plant on %s: %s" % (rel(good), "ok, 4 of 4 plants caught" if not missed else "%d plant(s) not caught" % missed))
    return 1 if missed else 0


NO_MIPS = False


def main(argv):
    global NO_MIPS
    NO_MIPS = "--no-mips" in argv
    args = [a for a in argv if not a.startswith("--")]
    files = model_files(args)
    if not files:
        print("damage_parts: no model files (give a folder, or set BSP_MODEL_DIRS) - nothing checked")
        return 0
    if "--plant" in argv:
        return plants(files)
    wb = argv[argv.index("--write-baseline") + 1] if "--write-baseline" in argv else None
    if wb:
        args = [a for a in args if a != wb]
        files = model_files(args)
    return 1 if run(files, "--all" in argv, wb) else 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
