r"""Damaged-section parts ('roncs') of a matrix-indexed ship, rebuilt from its intact parts ('ep').

python -B dmgparts.py <in.mmod> <out.mmod> [--tex DIR[;DIR2]] [--seed N] [--only 03,05] [--report out.json]
blender -b --factory-startup -P dmgparts.py -- <in.mmod> <out.mmod> [same options] [--blend out.blend]

How the game shows a destroyed section (physics port 937C90, phy_port6_d937c90.h): each hull/house section NN has an
intact node '<x>-ep_fizika_NN' and a wreck node '<x>-roncs_fizika_NN'. The wreck node is hidden until the section is
destroyed; then the intact node is hidden and the wreck node shown. Both are bones of the ship's MatrixIndexedMesh.
Stock Eidos wrecks are a few hundred flat polygons with a smeared, sooty texture; on ships whose intact parts were
rebuilt (troop transports, 20/12) they no longer match the ship at all.

What this tool makes for every ep/roncs pair (all procedural, numpy only, no outside art):
  1. blasts: 1-4 noisy ellipsoids per section (thin hull patches: along the patch, a plating ring kept at its outline).
  2. the intact section, refined near the blasts (crack-free edge splits) and clipped by them: torn plating with the
     ship's own paint (same uv0/uv1 as the intact part), edges bent inwards, soot/burn gradient in the vertex colour.
  3. inside, limited to the ship's solid (winding-number voxels of the intact model): a crater wall facing inwards,
     deck plates (torn, sagging) at the outside deck levels and every 2.5 m below, frames on the shell side, deck beams,
     a transverse bulkhead; darker the deeper they are; burnt/rust/plate tiles of the ship atlas.
  4. LOD 0 / 1 / 2: LOD 1 drops frames and beams, LOD 2 is clipped from the intact LOD 2 without refinement plus the
     crater. LOD 3 (the stock box) is not touched.
  5. the stock wreck triangles (and rows only they used) of rebuilt sections are removed; the new ones go to their
     material's own stream while it stays <= 65,535 rows, else to one new stream (the mesh keeps <= 6), one subset per
     material and LOD. Node names, bones, hit volumes, Aux points, ConvexObjects unchanged; node spheres grown if a
     re-encoded stream needs it.
  6. kit parts (trim / rail streams) bound to an always-shown '*_lod1' hull node but standing on a section are bound
     to that section's intact node, so they go with it instead of floating over the wreck.
  7. pieces cut loose by a blast (small, or nothing under them) fall away; inside parts stay in the section's box
     (the 'larger' rule of tools/checks/damage_parts.py).
Run tools/mod/validate/game_validate.py and tools/checks/damage_parts.py on the result.
Inside Blender (bpy present) --blend also writes each section's intact and new wreck parts as objects for a look.
"""
import json
import os
import re
import struct
import sys

import numpy as np

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.dirname(os.path.dirname(os.path.dirname(HERE)))
sys.path.insert(0, os.path.join(REPO, "tools", "mod", "validate"))
import mmodio  # noqa: E402

EP = re.compile(r"^(.*?)-ep_fizika_(\d+)\s*$", re.I)
RONCS = re.compile(r"^(.*?)-roncs_fizika_(\d+)\s*$", re.I)
DAMAGE_WORDS = ("roncs", "kettetores", "letorik", "allocsavar", "romboltcsavar")
DEBRIS = re.compile(r"_\d\d-fizika", re.I)
# ship atlas (ship.tga / dhip.tga, 1024 x 8192): v bands of the tiles used inside (u wraps)
RUST = np.array([0.62, 0.36, 0.20])                       # vertex colour of bare / rusted steel on the paint (x the grey paint)
TILE = dict(burnt=(0.7515, 0.8110), plate=(0.6265, 0.6860), rust=(0.5405, 0.5690), grey=(0.8140, 0.8720))
VOX = 0.25


# =============================================================================================================== noise
class Noise:
    def __init__(self, seed):
        self.p = np.random.default_rng(seed).permutation(1 << 16).astype(np.int64)

    def h(self, a, b, c):
        p = self.p
        return p[(p[(p[a & 0xFFFF] + b) & 0xFFFF] + c) & 0xFFFF] / 65535.0

    def value(self, q):
        """smooth value noise 0..1, lattice 1, q (..., 3)"""
        f = np.floor(q)
        i = f.astype(np.int64)
        t = q - f
        s = t * t * (3 - 2 * t)
        r = 0.0
        for dx in (0, 1):
            for dy in (0, 1):
                for dz in (0, 1):
                    w = (s[..., 0] if dx else 1 - s[..., 0]) * (s[..., 1] if dy else 1 - s[..., 1]) * (s[..., 2] if dz else 1 - s[..., 2])
                    r = r + w * self.h(i[..., 0] + dx, i[..., 1] + dy, i[..., 2] + dz)
        return r

    def fbm(self, q, octaves=3):
        """-0.5..0.5"""
        r, a, t = 0.0, 0.5, 0.0
        for o in range(octaves):
            r = r + a * self.value(q * (2 ** o) + 17.3 * o)
            t += a
            a *= 0.5
        return r / t - 0.5


def smooth(x, a, b):
    t = np.clip((x - a) / (b - a), 0, 1)
    return t * t * (3 - 2 * t)


# =============================================================================================================== model
class Ship:
    """the main MatrixIndexedMesh of a ship, decoded"""

    def __init__(self, path):
        self.path = path
        self.m = mmodio.Model(path)
        R = [i for i, c in enumerate(self.m.resources) if c.name.lower() == "matrixindexedmesh" and c.kids]
        self.RI = max(R, key=lambda r: len(self.m.resources[r].one("Indices").data))
        self.mesh = self.m.resources[self.RI]
        self.st, self.idx, self.subs, self.lods, self.wm = mmodio.mesh_parts(self.mesh)
        self.idx = self.idx.astype(np.int64)
        self.W = [self.m.items[self.m.byname[w]]["w"] if w in self.m.byname else np.eye(4) for w in self.wm]
        self.dec = []
        for vs, cv in self.st:
            fmt, at, raw, tr = mmodio.decode_stream(vs, cv)
            bone = np.round(at["i"][:, 0]).astype(int) if "i" in at else np.zeros(len(raw), int)
            P = at["p"][:, :3].copy()
            N = at["n"][:, :3].copy() if "n" in at else np.zeros_like(P)
            for b in np.unique(bone):
                s = bone == b
                if b < len(self.W):
                    P[s] = mmodio.xf(P[s], self.W[b])[:, :3]
                    N[s] = mmodio.nxf(N[s], self.W[b])
            self.dec.append(dict(fmt=fmt, at=at, raw=raw, tr=tr, bone=bone, P=P, N=N))
        # the bounding sphere of the node holding this mesh. tools/mod/bounds (and the game's culling) wants it to hold
        # 1.1 x the farthest vertex of the mesh; the root sphere holds that ball. New wreck geometry stays inside
        # max(radius / 1.1, farthest stock vertex) - 5 mm, so no node sphere and no byte of the Hierarchy changes.
        self.sph_c, self.sph_R = None, np.inf
        for it in self.m.items:
            refs = [int.from_bytes(x.data[:4], "little") for x in it["chunk"].find("Resource")]
            bs = it["chunk"].one("BoundingSphere")
            if self.RI in refs and bs is not None:
                q = np.frombuffer(bs.data, "<f4").astype(float)
                w = it["w"]
                self.sph_c = q[:3] @ w[:3, :3] + w[3, :3]
                far = max(float(np.linalg.norm(d["P"] - self.sph_c, axis=1).max()) for d in self.dec if len(d["P"]))
                self.sph_R = max(float(q[3]) / 1.1, far) - 0.005
                break
        self.lod_of = {}
        for li, (_, _, f, l) in enumerate(self.lods):
            for k in range(f, l + 1):
                self.lod_of[k] = li
        names = [w.split(":")[-1] for w in self.wm]
        self.short = names
        ep, ro = {}, {}
        for b, n in enumerate(names):
            m1, m2 = EP.match(n), RONCS.match(n)
            if m1:
                ep[(m1[1].lower(), int(m1[2]))] = b
            if m2:
                ro[(m2[1].lower(), int(m2[2]))] = b
        self.sections = sorted((k[1], k[0], ep[k], ro[k]) for k in ep if k in ro)   # (number, prefix, ep bone, roncs bone)
        self.damage_bone = np.array([any(w in n.lower() for w in DAMAGE_WORDS) or bool(DEBRIS.search(n)) for n in names])

    def rebind(self, log=print):
        """kit parts (alpha rails stream, trim stream) bound to an always-shown hull node but standing on a section
        (house, bow...) stay in the air when that section is destroyed: bind them to the section's intact node.
        A part = triangles connected by shared vertices in one stream; it moves when most of its foot rests on the
        section's own volume. Returns {section ep bone: parts moved}."""
        halves = [b for b, n in enumerate(self.short) if n.lower().endswith("_lod1") and not self.damage_bone[b]]
        if not halves:
            return {}
        own = {}
        for num, prefix, epb, rob in self.sections:
            S, _ = self.soup(0, [epb], ("shipvc", "shipwindow"))
            if S is not None and len(S["P"]) > 30:
                lo, hi = S["P"].reshape(-1, 3).min(0), S["P"].reshape(-1, 3).max(0)
                own[epb] = Solid(S["P"], S["N"], lo - 1, hi + 1)
                own[epb].pts = np.unique(np.round(S["P"].reshape(-1, 3), 2), axis=0)
        moved = {}
        for si, d in enumerate(self.dec):
            ks = [k for k, s in enumerate(self.subs) if s["stream"] == si]
            if not ks:
                continue
            sh = " ".join(self.subs[k]["shader"].lower() + " " + " ".join(t[1].lower() for t in self.subs[k]["tex"]) for k in ks)
            if not ("_trim" in sh or "_rail" in sh):                    # kit streams only (never the stock hull)
                continue
            T = np.concatenate([self.tris(k) for k in ks])
            T = T[np.isin(d["bone"][T[:, 0]], halves)]
            if not len(T):
                continue
            par = np.arange(len(d["raw"]))
            def find(x):
                r = x
                while par[r] != r:
                    r = par[r]
                while par[x] != r:
                    par[x], x = r, par[x]
                return r
            for a, b, c in T:
                ra = find(a)
                par[find(b)] = ra
                par[find(c)] = ra
            verts = np.unique(T)
            root = np.array([find(v) for v in verts])
            for r in np.unique(root):
                vs = verts[root == r]
                Q = d["P"][vs]
                if os.environ.get("DMG_DEBUG") and Q[:, 1].max() > 15:
                    print("  part stream %d: %d verts, diag %.1f, y %.1f..%.1f" % (si, len(vs), np.linalg.norm(np.ptp(Q, 0)), Q[:, 1].min(), Q[:, 1].max()))
                if np.linalg.norm(np.ptp(Q, 0)) > 15:
                    continue
                foot = Q[Q[:, 1] < Q[:, 1].min() + 0.3] - [0, 0.3, 0]
                best, frac = None, 0.5
                for epb, sol in own.items():
                    fr = sol.inside(foot).mean()
                    if fr > frac:
                        best, frac = epb, fr
                if best is None:                               # standing on nothing (a mast top over a blasted mast): the first
                    best = self.below(Q, own)                  # section volume straight under it, within 30 m
                if best is None:
                    continue
                d["bone"][vs] = best
                moved.setdefault(self.short[best], 0)
                moved[self.short[best]] += 1
                d.setdefault("rebound", set()).update(vs.tolist())
        for si, d in enumerate(self.dec):
            if d.get("rebound"):
                ms, dt = mmodio.stream_layout(d["fmt"])
                j = next(k for k, m in enumerate(ms) if m[1] == "i")
                e = "e%d" % j
                raw = d["raw"].copy()
                sc = d["tr"][j, 0, 0] if d["tr"][j, 0, 0] != 0 else 1
                raw[e][:, 0] = (d["bone"] - d["tr"][j, 1, 0]) / sc
                d["raw"] = raw
                d["at"]["i"] = d["at"]["i"].copy()
                d["at"]["i"][:, 0] = d["bone"]
                self.rebound_streams = getattr(self, "rebound_streams", set()) | {si}
        if moved:
            log("rebound to the section they stand on: %s" % moved)
        return moved

    def below(self, Q, own):
        """the section (ep bone) whose own volume is first under the part's lowest points, if nothing intact of the
        always-shown nodes comes before it (a mast head over a section's mast); None when the part stands on the hull"""
        if not hasattr(self, "_keep_solid"):
            keep = [b for b in range(len(self.short)) if not self.damage_bone[b] and b not in own]
            S, _ = self.soup(0, keep, ("shipvc", "shipwindow"))
            self._keep_solid = Solid(S["P"], S["N"], S["P"].reshape(-1, 3).min(0) - 1, S["P"].reshape(-1, 3).max(0) + 1) if S is not None else None
            S, _ = self.soup(0, [b for b in range(len(self.short)) if not self.damage_bone[b]], ("shipvc", "shipwindow"))
            self._all_solid = Solid(S["P"], S["N"], S["P"].reshape(-1, 3).min(0) - 1, S["P"].reshape(-1, 3).max(0) + 1)
        foot = Q[Q[:, 1] < Q[:, 1].min() + 0.3]
        foot = foot[np.linspace(0, len(foot) - 1, min(len(foot), 16)).astype(int)]
        top = Q[Q[:, 1] > Q[:, 1].max() - 0.3]
        top = top[np.linspace(0, len(top) - 1, min(len(top), 16)).astype(int)]
        def near(pts, sol, r=0.6):
            P = sol.pts
            for q in pts:
                if (np.abs(P - q) < r).all(1).any():
                    return True
            return False
        # a mast head sitting on a section's mast, or rigging hanging from it (its top on the mast, 3 m or more of rope)
        high = not any(self._keep_solid is not None and self._keep_solid.inside(foot - [0, dy, 0]).any() for dy in np.arange(0.3, 3.01, 0.25))   # no other node under it
        small = np.linalg.norm(np.ptp(Q, 0)) < 6
        rope = len(Q) <= 64 and np.ptp(Q[:, 1]) > 3                     # a few long thin triangles
        for epb, sol in own.items():
            if small and high and foot[:, 1].min() > np.percentile(sol.pts[:, 1], 90) + 2.0 and near(foot, sol, 1.0):   # a mast head on the section's mast
                return epb
            if rope and near(top, sol) and top[:, 1].min() > sol.pts[:, 1].min() + 0.5 * np.ptp(sol.pts[:, 1]):
                return epb                                               # rigging hanging from the upper half of the section
        dys = np.arange(0.3, 30.0, 0.25)
        pts = (foot[None] - dys[:, None, None] * np.array([0, 1.0, 0])).reshape(-1, 3)     # all depths at once
        n = len(foot)
        first = {}
        if self._keep_solid is not None:
            hit = np.nonzero(self._keep_solid.inside(pts).reshape(len(dys), n).mean(1) > 0.5)[0]
            first[None] = hit[0] if len(hit) else 10 ** 9
        for epb, sol in own.items():
            hit = np.nonzero(sol.inside(pts).reshape(len(dys), n).mean(1) > 0.5)[0]
            first[epb] = hit[0] if len(hit) else 10 ** 9
        if not first:
            return None
        best = min(first, key=lambda k: (first[k], k is not None))
        if first[best] >= 10 ** 9:
            return None
        return best

    def tris(self, k):
        s = self.subs[k]
        return self.idx[s["i0"]:s["i0"] + 3 * s["tc"]].reshape(-1, 3)

    def mat_key(self, k):
        s = self.subs[k]
        return (s["shader"].lower(), tuple(t[1].lower() for t in s["tex"]))

    def soup(self, lod, bones, shaders=("shipvc",)):
        """corner soup of the subsets of one LOD on the given bones: dict of (T,3,k) arrays + material id per tri"""
        out = dict(P=[], N=[], U0=[], U1=[], C=[], M=[])
        keys = []
        f, l = self.lods[lod][2], self.lods[lod][3]
        for k in range(f, l + 1):
            s = self.subs[k]
            if not s["shader"].lower().startswith(shaders):
                continue
            d = self.dec[s["stream"]]
            T = self.tris(k)
            sel = np.isin(d["bone"][T[:, 0]], bones)
            if not sel.any():
                continue
            T = T[sel]
            at = d["at"]
            key = self.mat_key(k)
            if key not in keys:
                keys.append(key)
            out["P"].append(d["P"][T])
            out["N"].append(d["N"][T])
            out["U0"].append(at["u0"][:, :2][T] if "u0" in at else np.zeros(T.shape + (2,)))
            out["U1"].append(at["u1"][:, :2][T] if "u1" in at else np.zeros(T.shape + (2,)))
            out["C"].append(at["c"][:, :3][T] if "c" in at else np.ones(T.shape + (3,)))
            out["M"].append(np.full(len(T), keys.index(key)))
        if not out["P"]:
            return None, keys
        return {a: np.concatenate(v) for a, v in out.items()}, keys


# =============================================================================================================== solid
class Solid:
    """inside test of the intact ship: winding number along +x per (y, z) cell of VOX metres"""

    def __init__(self, P, N, lo, hi):
        self.lo = np.floor(lo / VOX) * VOX - VOX
        self.ny, self.nz = int((hi[1] - self.lo[1]) / VOX) + 3, int((hi[2] - self.lo[2]) / VOX) + 3
        self.nx = int((hi[0] - self.lo[0]) / VOX) + 3
        nrm = np.cross(P[:, 1] - P[:, 0], P[:, 2] - P[:, 0])
        sgn = np.sign((nrm * N.mean(1)).sum(1))                      # winding vs stored normals (decides the facing)
        nrm = nrm * np.where(sgn == 0, 1, sgn)[:, None]
        hits_c, hits_x, hits_s = [], [], []
        yz = P[:, :, 1:]
        a, b, c = yz[:, 0], yz[:, 1], yz[:, 2]
        den = (b[:, 0] - a[:, 0]) * (c[:, 1] - a[:, 1]) - (c[:, 0] - a[:, 0]) * (b[:, 1] - a[:, 1])
        ok = np.abs(den) > 1e-9
        for t in np.nonzero(ok)[0]:
            ymin, zmin = yz[t].min(0)
            ymax, zmax = yz[t].max(0)
            j0, j1 = int(np.ceil((ymin - self.lo[1]) / VOX - 0.5)), int(np.floor((ymax - self.lo[1]) / VOX - 0.5))
            k0, k1 = int(np.ceil((zmin - self.lo[2]) / VOX - 0.5)), int(np.floor((zmax - self.lo[2]) / VOX - 0.5))
            if j1 < j0 or k1 < k0:
                continue
            jj, kk = np.meshgrid(np.arange(j0, j1 + 1), np.arange(k0, k1 + 1), indexing="ij")
            py, pz = self.lo[1] + (jj.ravel() + 0.5) * VOX, self.lo[2] + (kk.ravel() + 0.5) * VOX
            u = ((py - a[t, 0]) * (c[t, 1] - a[t, 1]) - (c[t, 0] - a[t, 0]) * (pz - a[t, 1])) / den[t]
            v = ((b[t, 0] - a[t, 0]) * (pz - a[t, 1]) - (py - a[t, 0]) * (b[t, 1] - a[t, 1])) / den[t]
            inn = (u >= 0) & (v >= 0) & (u + v <= 1)
            if not inn.any():
                continue
            x = P[t, 0, 0] + u[inn] * (P[t, 1, 0] - P[t, 0, 0]) + v[inn] * (P[t, 2, 0] - P[t, 0, 0])
            hits_c.append(jj.ravel()[inn] * self.nz + kk.ravel()[inn])
            hits_x.append(x)
            hits_s.append(np.full(inn.sum(), -1 if nrm[t, 0] > 0 else 1))      # entering when the face looks at -x
        hc, hx, hs = np.concatenate(hits_c), np.concatenate(hits_x), np.concatenate(hits_s)
        o = np.lexsort((hx, hc))
        hc, hx, hs = hc[o], hx[o], hs[o]
        self.occ = np.zeros((self.nx, self.ny, self.nz), bool)
        xs = self.lo[0] + (np.arange(self.nx) + 0.5) * VOX
        starts = np.r_[0, np.nonzero(np.diff(hc))[0] + 1, len(hc)]
        for s0, s1 in zip(starts[:-1], starts[1:]):
            cell = hc[s0]
            w = np.cumsum(hs[s0:s1])
            xx = hx[s0:s1]
            pos = np.searchsorted(xx, xs, side="right") - 1
            inside = np.where(pos >= 0, w[np.clip(pos, 0, None)], 0) > 0
            self.occ[:, cell // self.nz, cell % self.nz] = inside

    def inside(self, p, eroded=False):
        occ = self.occ
        if eroded:
            if not hasattr(self, "ero"):
                e = self.occ.copy()
                for ax in range(3):
                    for d in (1, -1):
                        e &= np.roll(self.occ, d, ax)
                self.ero = e
            occ = self.ero
        p = np.nan_to_num(np.asarray(p, float), nan=-1e6)
        i = np.floor((p - self.lo) / VOX).astype(int)
        ok = (i >= 0).all(-1) & (i[..., 0] < self.nx) & (i[..., 1] < self.ny) & (i[..., 2] < self.nz)
        r = np.zeros(p.shape[:-1], bool)
        r[ok] = occ[i[ok][:, 0], i[ok][:, 1], i[ok][:, 2]]
        return r

    def field(self, p, eroded=True):
        """smooth inside value - 0.5 (trilinear over voxel centres): > 0 inside; a clip field along the solid's skin"""
        if eroded:
            self.inside(np.zeros((1, 3)), True)
        occ = (self.ero if eroded else self.occ).astype(np.float32)
        p = np.nan_to_num(np.asarray(p, float), nan=-1e6)
        g = (p - self.lo) / VOX - 0.5
        i0 = np.floor(g).astype(int)
        t = g - i0
        out = np.zeros(len(p))
        dims = np.array([self.nx, self.ny, self.nz])
        for dx in (0, 1):
            for dy in (0, 1):
                for dz in (0, 1):
                    i = i0 + [dx, dy, dz]
                    ok = (i >= 0).all(1) & (i < dims).all(1)
                    w = np.where(dx, t[:, 0], 1 - t[:, 0]) * np.where(dy, t[:, 1], 1 - t[:, 1]) * np.where(dz, t[:, 2], 1 - t[:, 2])
                    v = np.zeros(len(p))
                    v[ok] = occ[i[ok, 0], i[ok, 1], i[ok, 2]]
                    out += w * v
        return out - 0.5

    def side_x(self, y, z, side):
        """x of the outer wall on one side (+1 / -1) at (y, z); nan where the column is empty"""
        j = np.clip(((y - self.lo[1]) / VOX).astype(int), 0, self.ny - 1)
        k = np.clip(((z - self.lo[2]) / VOX).astype(int), 0, self.nz - 1)
        col = self.occ[:, j, k]                                           # (nx, n)
        any_ = col.any(0)
        if side > 0:
            ix = self.nx - 1 - np.argmax(col[::-1], axis=0)
            x = self.lo[0] + (ix + 1) * VOX
        else:
            ix = np.argmax(col, axis=0)
            x = self.lo[0] + ix * VOX
        return np.where(any_, x, np.nan)


# =============================================================================================================== blasts
class Blasts:
    """union of noisy ellipsoids; f < 0 inside (metres, roughly)"""

    def __init__(self, noise, items):
        self.nz, self.items = noise, items              # items: dict(c, A (3x3 axes * radii as columns), out, amp, freq)
        for b in self.items:
            b["Ai"] = np.linalg.inv(b["A"])
            b["rmin"] = float(np.linalg.norm(b["A"], axis=0).min())
            b["r"] = float(np.linalg.norm(b["A"], axis=0).mean())

    def one(self, b, p):
        q = (p - b["c"]) @ b["Ai"].T
        n = self.nz.fbm(p * b["freq"] + b["c"], 3) * 2 * b["amp"] + self.nz.fbm(p * 2.3, 2) * 0.22
        return (np.linalg.norm(q, axis=-1) - 1 - n) * b["rmin"]

    def f(self, p):
        return np.min([self.one(b, p) for b in self.items], axis=0)

    def nearest(self, p):
        return np.argmin([self.one(b, p) for b in self.items], axis=0)


# =============================================================================================================== soup ops
def refine(S, f, lmax, near, it=None):
    """conforming longest-edge (Rivara / LEPP) bisection near the blast surface. A triangle is refined while its longest
    edge is > lmax (fine, along the tear: an end within `near`... see zone()) ; an edge is split only when it is the
    longest edge of every triangle on it, else those triangles are bisected first - triangles stay well shaped and
    the mesh conforming (shared edges found by position, across materials). Attributes are interpolated per corner."""
    lmax_f, lmax_c, near_c = lmax if isinstance(lmax, tuple) else (lmax, lmax, near)
    near_f = near if not isinstance(lmax, tuple) else 0.7
    P = S["P"]
    keys = [k for k in S if k not in ("P", "M")]
    widths = [S[k].shape[2] for k in keys]
    q = np.round(P.reshape(-1, 3) * 1000).astype(np.int64)
    uq, inv = np.unique(q, axis=0, return_inverse=True)
    pos = [None] * len(uq)
    first = np.full(len(uq), -1)
    first[inv[::-1]] = np.arange(len(inv))[::-1]
    for i, j in enumerate(first):
        pos[i] = P.reshape(-1, 3)[j]
    fval = list(f(np.array(pos)))
    pid_of = {tuple(k): i for i, k in enumerate(uq.tolist())}
    tri = inv.reshape(-1, 3).tolist()
    att = list(np.concatenate([S[k] for k in keys], 2)) if keys else [np.zeros((3, 0))] * len(tri)
    mat = list(S["M"])
    alive = [True] * len(tri)
    edges = {}
    def ek(a, b):
        return (a, b) if a < b else (b, a)
    for t, (a, b, c) in enumerate(tri):
        for e in (ek(a, b), ek(b, c), ek(c, a)):
            edges.setdefault(e, []).append(t)
    def elen(e):
        d = pos[e[0]] - pos[e[1]]
        return float(np.sqrt(d @ d))
    def longest(t):
        a, b, c = tri[t]
        es = [ek(a, b), ek(b, c), ek(c, a)]
        ls = [elen(e) for e in es]
        i = int(np.argmax(ls))
        return es[i], ls[i]
    def target(e):
        fa, fb = fval[e[0]], fval[e[1]]
        lo_, hi_ = min(fa, fb), max(fa, fb)
        if hi_ < -0.4:
            return None
        if lo_ < near_f:
            return lmax_f
        if lo_ < near_c:
            return lmax_c
        return None
    def split(e):
        a, b = e
        pm = (pos[a] + pos[b]) * 0.5
        k = tuple(np.round(pm * 1000).astype(np.int64).tolist())
        m = pid_of.get(k)
        if m is None:
            m = len(pos)
            pos.append(pm)
            fval.append(float(f(pm[None])[0]))
            pid_of[k] = m
        new = []
        for t in list(edges.get(e, [])):
            if not alive[t]:
                continue
            alive[t] = False
            v = tri[t]
            i = v.index(a)
            j = v.index(b)
            o = 3 - i - j
            A = att[t]
            am = (A[i] + A[j]) * 0.5
            # children keep the winding: replace b by m, and a by m
            for rep_, rv in ((j, b), (i, a)):
                nv = list(v)
                na = A.copy()
                nv[rep_] = m
                na[rep_] = am
                tri.append(nv)
                att.append(na)
                mat.append(mat[t])
                alive.append(True)
                nt = len(tri) - 1
                new.append(nt)
                x, y, z = nv
                for ee in (ek(x, y), ek(y, z), ek(z, x)):
                    edges.setdefault(ee, []).append(nt)
        edges.pop(e, None)
        return new
    def bisect(e0):
        stack = [e0]
        made = []
        guard = 0
        while stack and guard < 100000:
            guard += 1
            e = stack[-1]
            ts = [t for t in edges.get(e, []) if alive[t]]
            if not ts:
                stack.pop()
                continue
            le = elen(e)
            blk = None
            for t in ts:
                e2, l2 = longest(t)
                if e2 != e and l2 > le + 1e-6:
                    blk = e2
                    break
            if blk is not None and len(stack) < 200:
                stack.append(blk)
                continue
            made += split(e)
            stack.pop()
        return made
    queue = list(range(len(tri)))
    while queue:
        t = queue.pop()
        if not alive[t]:
            continue
        e, l = longest(t)
        tg = target(e)
        if tg is None or l <= tg:
            continue
        a_, b_, c_ = (pos[i] for i in tri[t])
        if np.linalg.norm(np.cross(b_ - a_, c_ - a_)) / l < 0.35:     # a thin strip (plank, trim, rail foot): leave it
            continue
        queue += bisect(e)
        if alive[t]:
            queue.append(t)
    live = [t for t in range(len(tri)) if alive[t]]
    T = np.array([tri[t] for t in live])
    Pn = np.array(pos)[T]
    out = {"P": Pn, "M": np.array([mat[t] for t in live])}
    if keys:
        Aa = np.array([att[t] for t in live])
        o = 0
        for k, w in zip(keys, widths):
            out[k] = Aa[:, :, o:o + w]
            o += w
    return out


_LISTING = {}


def find_tex(dirs, name):
    """a texture by its name in the first of the folders (os.pathsep list, e.g. the stage overlay's then the game's) that has it; case ignored"""
    want = (os.path.splitext(os.path.basename(name))[0] + ".dds").lower()
    for d in str(dirs).split(os.pathsep):
        if d and os.path.isdir(d):
            if d not in _LISTING:
                _LISTING[d] = {f.lower(): f for f in os.listdir(d)}
            if want in _LISTING[d]:
                return os.path.join(d, _LISTING[d][want])
    raise FileNotFoundError("%s not in %s" % (want, dirs))


def keep_in_box(parts, S0, ship_box, marks=False):
    """the rule of tools/checks/damage_parts.py 'larger', a little tighter: inside parts stay in the intact section's
    box grown by max(1 m, 8 % of its diagonal) - 0.1 m (a thin hull patch: 8 m more toward the middle of the ship) and in
    the ship's box. Triangles with a corner outside are dropped. Returns (parts, dropped triangles per part)."""
    e = S0["P"].reshape(-1, 3)
    elo, ehi = e.min(0), e.max(0)
    g = (max(3.5, 0.10 * float(np.linalg.norm(ehi - elo))) if marks else max(1.0, 0.08 * float(np.linalg.norm(ehi - elo)))) - 0.1
    lo, hi = elo - g, ehi + g
    mid = (ship_box[0] + ship_box[1]) / 2
    for ax in range(3):
        if ehi[ax] - elo[ax] < max(2.5, 0.25 * (ehi - elo).max()):
            if mid[ax] > (elo[ax] + ehi[ax]) / 2:
                hi[ax] += 7.9
            else:
                lo[ax] -= 7.9
    lo, hi = np.maximum(lo, ship_box[0] + 0.1), np.minimum(hi, ship_box[1] - 0.1)
    out, cut = [], {}
    for n, p in parts:
        ok = ((p["P"] >= lo) & (p["P"] <= hi)).all(axis=(1, 2))
        if (~ok).any():
            cut[n] = cut.get(n, 0) + int((~ok).sum())
            p = {k: v[ok] for k, v in p.items()}
        if len(p["P"]):
            out.append((n, p))
    return out, cut


def components(P):
    """connected part id per triangle (corners shared by position)"""
    _, vid = np.unique(np.round(P.reshape(-1, 3) * 1000).astype(np.int64), axis=0, return_inverse=True)
    vid = vid.reshape(-1, 3)
    par = np.arange(vid.max() + 1 if len(vid) else 1)
    def find(x):
        r = x
        while par[r] != r:
            r = par[r]
        while par[x] != r:
            par[x], x = r, par[x]
        return r
    for a, b, c in vid:
        ra = find(a)
        par[find(b)] = ra
        par[find(c)] = ra
    roots = np.array([find(x) for x in vid[:, 0]]) if len(vid) else np.zeros(0, int)
    _, lab = np.unique(roots, return_inverse=True)
    return lab


def drop_small(S, size):
    """drop connected parts (by shared positions) whose box diagonal is below size"""
    P = S["P"]
    _, vid = np.unique(np.round(P.reshape(-1, 3) * 1000).astype(np.int64), axis=0, return_inverse=True)
    vid = vid.reshape(-1, 3)
    par = np.arange(vid.max() + 1)
    def find(x):
        while par[x] != x:
            par[x] = par[par[x]]
            x = par[x]
        return x
    for a, b, c in vid:
        ra = find(a)
        par[find(b)] = ra
        par[find(c)] = ra
    lab = np.array([find(x) for x in vid[:, 0]])
    keep = np.zeros(len(P), bool)
    for l in np.unique(lab):
        s = lab == l
        q = P[s].reshape(-1, 3)
        if np.linalg.norm(q.max(0) - q.min(0)) >= size:
            keep |= s
    return {k: v[keep] for k, v in S.items()}


def clip(S, fv):
    """keep the part with f > 0; fv (T,3) corner values"""
    keys = [k for k in S if k != "M"]
    pos = fv > 0
    n = pos.sum(1)
    out = {k: [S[k][n == 3]] for k in S}
    for case in (1, 2):
        ids = np.nonzero(n == case)[0]
        if not len(ids):
            continue
        odd = np.argmax(pos[ids] if case == 1 else ~pos[ids], 1)        # the lone corner
        a, b, c = odd, (odd + 1) % 3, (odd + 2) % 3
        fa, fb, fc = [np.take_along_axis(fv[ids], x[:, None], 1)[:, 0] for x in (a, b, c)]
        tb, tc = fa / (fa - fb), fa / (fa - fc)
        for k in S:
            if k == "M":
                out[k].append(np.repeat(S[k][ids], 1 if case == 1 else 2))
                continue
            A = S[k][ids]
            g = lambda x: np.take_along_axis(A, x[:, None, None] * np.ones((1, 1, A.shape[2]), int), 1)[:, 0]
            pa, pb, pc = g(a), g(b), g(c)
            ab = pa + (pb - pa) * tb[:, None]
            ac = pa + (pc - pa) * tc[:, None]
            if k == "K":                                                # corners made by the cut
                ab, ac = np.ones_like(ab), np.ones_like(ac)
            if case == 1:
                out[k].append(np.stack([pa, ab, ac], 1))
            else:
                out[k].append(np.concatenate([np.stack([ab, pb, pc], 1), np.stack([ab, pc, ac], 1)]))
    return {k: np.concatenate(v) for k, v in out.items()}


class Surf:
    """closest point on a corner soup (P, N, U0, U1, C per corner; key per triangle) with its attributes interpolated:
    decals and petals take the paint, camo and light-map coordinates of the plating they lie on"""
    ATTR = ("N", "U0", "U1", "C")

    def __init__(self, parts, box=None):
        """parts: list of (soup, keys) - soup M indexes keys; box (lo, hi): only triangles that reach into it"""
        Ps, At, Ks = [], {k: [] for k in self.ATTR}, []
        for S, keys in parts:
            if S is None or not len(S["P"]):
                continue
            sel = np.ones(len(S["P"]), bool)
            if box is not None:
                sel = (S["P"].max(1) >= box[0]).all(1) & (S["P"].min(1) <= box[1]).all(1)
            Ps.append(S["P"][sel])
            for k in self.ATTR:
                At[k].append(S[k][sel])
            Ks += [keys[m] for m in S["M"][sel]]
        self.n0 = len(Ps[0]) if Ps and parts and parts[0][0] is not None and len(parts[0][0]["P"]) else 0
        self.P = np.concatenate(Ps) if Ps else np.zeros((0, 3, 3))
        self.A = {k: (np.concatenate(v) if v else None) for k, v in At.items()}
        self.key = Ks
        self.cen = self.P.mean(1) if len(self.P) else np.zeros((0, 3))
        self.rad = np.linalg.norm(self.P - self.cen[:, None], axis=2).max(1) if len(self.P) else np.zeros(0)

    def closest(self, p, kmax=8):
        """per point: (position, triangle index, barycentric (n,3), distance); triangle -1 where the soup is empty"""
        p = np.asarray(p, float)
        n = len(p)
        best_d = np.full(n, np.inf)
        best_t = np.full(n, -1)
        best_q = np.zeros((n, 3))
        best_w = np.zeros((n, 3))
        if not len(self.P):
            return best_q, best_t, best_w, best_d
        for i0 in range(0, n, 256):
            q = p[i0:i0 + 256]
            dc = np.linalg.norm(q[:, None] - self.cen[None], axis=2) - self.rad[None]     # lower bound of the distance
            kk = min(48, dc.shape[1])
            part = np.argpartition(dc, kk - 1, axis=1)[:, :kk]       # the 48 best bounds, sorted; the rest only if needed
            order = np.take_along_axis(part, np.argsort(np.take_along_axis(dc, part, 1), axis=1), 1)
            for j in range(order.shape[1]):                          # in lower-bound order until no bound can beat the best
                t = order[:, j]
                lb = dc[np.arange(len(q)), t]
                if (lb >= best_d[i0:i0 + 256]).all():
                    break
                cq, w = closest_on_tri(q, self.P[t])
                d = np.linalg.norm(cq - q, axis=1)
                sel = d < best_d[i0:i0 + 256]
                ii = np.nonzero(sel)[0] + i0
                best_d[ii], best_t[ii], best_q[ii], best_w[ii] = d[sel], t[sel], cq[sel], w[sel]
            # points whose best is still beaten by a bound past the 48: the full order (rare)
            if kk < dc.shape[1]:
                lb48 = np.take_along_axis(dc, order[:, -1:], 1)[:, 0]
                redo = np.nonzero(lb48 < best_d[i0:i0 + 256])[0]
                for r_ in redo:
                    o_ = np.argsort(dc[r_])[kk:]
                    o_ = o_[dc[r_, o_] < best_d[i0 + r_]]
                    if len(o_):
                        cq, w = closest_on_tri(np.repeat(q[r_:r_ + 1], len(o_), 0), self.P[o_])
                        d = np.linalg.norm(cq - q[r_], axis=1)
                        m_ = d.argmin()
                        if d[m_] < best_d[i0 + r_]:
                            best_d[i0 + r_], best_t[i0 + r_], best_q[i0 + r_], best_w[i0 + r_] = d[m_], o_[m_], cq[m_], w[m_]
        return best_q, best_t, best_w, best_d

    def attrs(self, t, w):
        out = {}
        for k in self.ATTR:
            a = self.A[k][t]                                          # (n, 3, dim)
            out[k] = (a * w[:, :, None]).sum(1)
        n = out["N"]
        out["N"] = n / np.maximum(np.linalg.norm(n, axis=1, keepdims=True), 1e-9)
        return out


def tri_uv_ok(*uvs):
    """corner UVs of one new triangle taken from different plating triangles: undo whole-tile wraps (u 0.3 next to
    1.3), refuse a triangle that still spans a seam of the atlas. Returns the fixed (3, 2) arrays or None"""
    out = []
    for i, uv in enumerate(uvs):
        uv = np.array(uv, float)
        uv = uv - np.round(uv - uv[0])
        span = np.ptp(uv, axis=0)
        # the ship atlas stacks its tiles along v (1024 x 8192): a v step of more than 0.04 is a jump to another tile
        if span[0] > 0.3 or span[1] > (0.04 if i == 0 else 0.2):
            return None
        out.append(uv)
    return out


def closest_on_tri(p, T):
    """closest point of each triangle T (n,3,3) to p (n,3) and its barycentric weights (Ericson, vectorised)"""
    a, b, c = T[:, 0], T[:, 1], T[:, 2]
    ab, ac, ap = b - a, c - a, p - a
    d1, d2 = (ab * ap).sum(1), (ac * ap).sum(1)
    bp = p - b
    d3, d4 = (ab * bp).sum(1), (ac * bp).sum(1)
    cp = p - c
    d5, d6 = (ab * cp).sum(1), (ac * cp).sum(1)
    va = d3 * d6 - d5 * d4
    vb = d5 * d2 - d1 * d6
    vc = d1 * d4 - d3 * d2
    den = np.maximum(va + vb + vc, 1e-18)
    v = vb / den
    w = vc / den
    W = np.stack([1 - v - w, v, w], 1)
    # regions outside the face
    m = (d1 <= 0) & (d2 <= 0)
    W[m] = [1, 0, 0]
    m2 = (d3 >= 0) & (d4 <= d3) & ~m
    W[m2] = [0, 1, 0]
    m3 = (d6 >= 0) & (d5 <= d6) & ~m & ~m2
    W[m3] = [0, 0, 1]
    e = (vc <= 0) & (d1 >= 0) & (d3 <= 0) & ~m & ~m2 & ~m3
    t = d1[e] / np.maximum(d1[e] - d3[e], 1e-18)
    W[e] = np.stack([1 - t, t, np.zeros_like(t)], 1)
    e2 = (vb <= 0) & (d2 >= 0) & (d6 <= 0) & ~m & ~m2 & ~m3 & ~e
    t = d2[e2] / np.maximum(d2[e2] - d6[e2], 1e-18)
    W[e2] = np.stack([1 - t, np.zeros_like(t), t], 1)
    e3 = (va <= 0) & ((d4 - d3) >= 0) & ((d5 - d6) >= 0) & ~m & ~m2 & ~m3 & ~e & ~e2
    t = (d4[e3] - d3[e3]) / np.maximum((d4[e3] - d3[e3]) + (d5[e3] - d6[e3]), 1e-18)
    W[e3] = np.stack([np.zeros_like(t), 1 - t, t], 1)
    q = (W[:, :, None] * T).sum(1)
    return q, W


def face_normals(P):
    n = np.cross(P[:, 1] - P[:, 0], P[:, 2] - P[:, 0])
    return n / np.maximum(np.linalg.norm(n, axis=1, keepdims=True), 1e-12)


# =============================================================================================================== builder
class Builder:
    def __init__(self, ship, seed=7, texdir=None, log=print):
        self.s, self.seed, self.log = ship, seed, log
        self.excl, self.fell = None, None
        self.nz = Noise(seed)
        self.sgn = self.winding()
        self.neutral = self.neutral_uv1(texdir)
        # intact solid for the inside tests (all bones but the damage ones, LOD 0, ship + window shaders)
        good = np.nonzero(~ship.damage_bone)[0]
        S, _ = ship.soup(0, good, ("shipvc", "shipwindow"))
        lo, hi = S["P"].reshape(-1, 3).min(0), S["P"].reshape(-1, 3).max(0)
        self.solid = Solid(S["P"], S["N"], lo, hi)
        self.decks_all = S
        log("solid %d x %d x %d voxels, %.1f %% inside" % (self.solid.nx, self.solid.ny, self.solid.nz, 100 * self.solid.occ.mean()))

    def winding(self):
        """+1 when the file's triangles are counter-clockwise around their stored normal"""
        s = self.s
        k = next(i for i, x in enumerate(s.subs) if x["shader"].lower().startswith("shipvc"))
        d = s.dec[s.subs[k]["stream"]]
        T = s.tris(k)[:2000]
        P, N = d["P"][T], d["N"][T].mean(1)
        return 1 if (face_normals(P) * N).sum(1).mean() > 0 else -1

    def neutral_uv1(self, texdir):
        """a uv1 spot where the camo map is flat neutral (paint not baked there) and the light map plain"""
        s = self.s
        k = next(i for i, x in enumerate(s.subs) if x["shader"].lower().startswith("shipvc") and len(x["tex"]) > 2)
        tex = dict(s.subs[k]["tex"])
        if texdir:
            try:
                from PIL import Image
                c = np.asarray(Image.open(find_tex(texdir, tex[1])).convert("RGB")).astype(int)
                l = np.asarray(Image.open(find_tex(texdir, tex[2])).convert("L")).astype(int)
                S_ = c.shape[0]
                flat = (np.ptp(c, axis=2) <= 4) & (np.abs(c[..., 0] - 117) <= 12) & (l > 150)
                b = S_ // 64
                blk = flat[:S_ // b * b, :S_ // b * b].reshape(S_ // b, b, S_ // b, b).mean((1, 3)) > 0.999
                # a block whose 8 neighbours are flat too (mip levels stay flat)
                ok = blk.copy()
                for dy in (-1, 0, 1):
                    for dx in (-1, 0, 1):
                        ok &= np.roll(np.roll(blk, dy, 0), dx, 1)
                ys, xs = np.nonzero(ok)
                if len(ys):
                    i = len(ys) // 2
                    return np.array([(xs[i] + 0.5) / blk.shape[1], (ys[i] + 0.5) / blk.shape[0]])
            except Exception as e:                      # no PIL / no texture: fall back to the stock wreck's own spot
                self.log("neutral uv1: %s" % e)
        return np.array([0.40, 0.07])

    # ------------------------------------------------------------------------------------------------ blasts
    def plan(self, num, S, L2paint):
        """blasts for one section from its LOD 0 soup"""
        rng = np.random.default_rng(self.seed * 1000 + num)
        P = S["P"]
        A = 0.5 * np.linalg.norm(np.cross(P[:, 1] - P[:, 0], P[:, 2] - P[:, 0]), axis=1)
        C = P.mean(1)
        Nf = S["N"].mean(1)
        Nf /= np.maximum(np.linalg.norm(Nf, axis=1, keepdims=True), 1e-9)
        lo, hi = P.reshape(-1, 3).min(0), P.reshape(-1, 3).max(0)
        ext = hi - lo
        paint = S["M"] == 0
        ap = A[paint].sum()
        coh = np.linalg.norm((Nf[paint] * A[paint, None]).sum(0)) / max(ap, 1e-9) if paint.any() else 0
        items = []
        if paint.any() and coh > 0.8 and L2paint:            # a hull patch: blasts along the patch, plating ring at its outline
            n = (Nf[paint] * A[paint, None]).sum(0)
            n /= np.linalg.norm(n)
            Q = P[paint].reshape(-1, 3)
            c0 = (C[paint] * A[paint, None]).sum(0) / ap
            X = Q - c0
            X = X - np.outer(X @ n, n)
            w, v = np.linalg.eigh(X.T @ X)
            a1 = v[:, 2]
            a2 = np.cross(n, a1)
            s_, t_ = X @ a1, X @ a2
            L = np.ptp(s_)
            k = int(np.clip(round(L / (2.4 * max(np.ptp(t_), 0.5))), 1, 4))
            for i in range(k):
                sc = s_.min() + (i + 0.5 + rng.uniform(-0.12, 0.12)) * L / k
                near = np.abs(s_ - sc) < L / (2.5 * k)
                tl, th = (t_[near].min(), t_[near].max()) if near.sum() > 2 else (t_.min(), t_.max())
                h = th - tl
                ra = 0.32 * L / k * rng.uniform(0.85, 1.05)
                rb = 0.27 * h * rng.uniform(0.8, 1.0)
                rn = float(np.clip(0.9 * h, 2.5, 6.0))
                c = c0 + a1 * sc + a2 * (tl + th) / 2 - n * 0.15
                items.append(dict(c=c, A=np.stack([a1 * ra, a2 * rb, n * rn], 1), out=n, amp=0.22, freq=0.35, patch=True))
            kind = "patch"
        else:
            kind = "block"
            side = 1 if num % 3 else -1
            nblast = 1 + int(ext[2] > 22) + int(ext[2] > 40 and rng.random() < 0.5)
            own = Solid(P, S["N"], lo - 1, hi + 1)                # the section's own volume
            zs = np.linspace(lo[2] + ext[2] * 0.3, hi[2] - ext[2] * 0.3, nblast) if nblast > 1 else [lo[2] + ext[2] * rng.uniform(0.4, 0.6)]
            r0 = float(np.clip(0.22 * min(ext[1], ext[2]), 2.8, 5.5))
            for bi_, zi in enumerate(zs):
                # anchor: a point of the ship's outer wall (on one side) that belongs to this section and has ship behind it
                n_ = 400
                ys = rng.uniform(lo[1] + 0.15 * ext[1], hi[1] - 0.2 * ext[1], n_)
                zz = zi + rng.uniform(-1, 1, n_) * max(ext[2] / (2.5 * nblast), 2.0)
                best = None
                for sd in (side, -side):
                    xw = self.solid.side_x(ys, zz, sd)
                    p = np.stack([xw, ys, zz], 1)
                    ok = ~np.isnan(xw)
                    ok[ok] &= own.inside(p[ok] - [sd * 0.3, 0, 0]) & self.solid.inside(p[ok] - [sd * 2.0, 0, 0]) & self.solid.inside(p[ok] - [sd * 3.5, 0, 0])
                    if ok.sum():
                        best = (sd, p[ok])
                        break
                if best is None:                                      # no wall: the middle of the section's own volume
                    occ = np.argwhere(own.occ)
                    if not len(occ):
                        continue
                    q = own.lo + (occ[rng.integers(len(occ))] + 0.5) * VOX
                    sd, p0 = side, q
                else:
                    sd, pts = best
                    w = np.exp(-((pts[:, 2] - zi) / max(ext[2] * 0.12, 1.5)) ** 2) * (0.15 + np.clip((pts[:, 1] - lo[1]) / ext[1], 0, 1) ** 1.5) + 1e-9
                    p0 = pts[rng.choice(len(pts), p=w / w.sum())]
                o = np.array([float(sd), 0.0, 0.0])
                r = r0 * rng.uniform(0.85, 1.15)
                ry = min(0.9 * r, 0.40 * ext[1] + 0.8)
                c = p0 - o * 0.25 * r
                items.append(dict(c=c, A=np.diag([1.0 * r, ry, 1.2 * r]), out=o, amp=0.30, freq=0.30))
                side = -side if rng.random() < 0.4 else side
            if not items:
                c = (lo + hi) / 2
                items.append(dict(c=c, A=np.diag([r0, r0, r0]), out=np.array([1.0, 0, 0]), amp=0.3, freq=0.3))
        return kind, Blasts(self.nz, items)

    # ------------------------------------------------------------------------------------------------ shell
    def shell(self, S, B, lmax, guard=None, rings=True):
        """intact parts refined, clipped, bent and sooted"""
        if lmax:                                        # coarse over the soot band, fine only along the tear
            S = refine(S, B.f, (lmax, 3.0 * lmax, 0.3 * np.mean([b["r"] for b in B.items])), 0.7)
        fv = B.f(S["P"].reshape(-1, 3)).reshape(len(S["P"]), 3)
        if guard is not None:
            fv = np.maximum(fv, guard(S["P"].reshape(-1, 3)).reshape(len(S["P"]), 3))
        S["K"] = np.zeros(S["P"].shape[:2] + (1,))
        lab = components(S["P"])
        A0 = 0.5 * np.linalg.norm(np.cross(S["P"][:, 1] - S["P"][:, 0], S["P"][:, 2] - S["P"][:, 0]), axis=1)
        S["G"] = np.repeat(lab[:, None, None].astype(float), 3, 1)
        S = clip(S, fv + 1e-6)
        K = S.pop("K")[..., 0] > 0.5
        G = np.round(S.pop("G")[:, 0, 0]).astype(int)
        S, K = self.fallen(S, K, G, lab, A0, B, guard)
        P = S["P"].reshape(-1, 3)
        f = B.f(P)
        if guard is not None:
            f = np.maximum(f, guard(P))
        bi = B.nearest(P)
        cen = np.array([b["c"] for b in B.items])[bi]
        rr = np.array([b["r"] for b in B.items])[bi]
        d = cen - P
        d /= np.maximum(np.linalg.norm(d, axis=1, keepdims=True), 1e-9)
        wb = 0.9
        bend = np.where(f < wb, (1 - np.clip(f / wb, 0, 1)) ** 2, 0) * (0.18 + 0.32 * (self.nz.fbm(P * 1.3, 2) + 0.5))
        if guard is not None and hasattr(guard, "dist"):          # the patch outline meets the hull of another node: stays put
            bend *= smooth(guard.dist(P), 0.05, 0.6)
        P2 = P + d * bend[:, None]
        # soot: black at the torn edge, a gradient over ~0.5 r, stretched upwards (smoke), blotchy
        up = np.clip((P[:, 1] - cen[:, 1]) / rr, 0, 1.5)
        Rs = rr * (0.45 + 0.55 * up) * (0.8 + 0.5 * (self.nz.fbm(P * 0.6, 3) + 0.5))
        s = smooth(f, 0.0, Rs) ** 1.4
        s = np.clip(s + 0.25 * self.nz.fbm(P * 2.2, 2) * (1 - s), 0, 1)
        heat = np.exp(-np.clip(f, 0, None) / 0.35)                       # burnt brown right at the edge
        mul = (0.07 + 0.93 * s)[:, None] * (1 - heat[:, None] * np.array([0.0, 0.12, 0.25]))
        # bare metal / rust along the tear (owner refs 1 + 3): orange-brown on the torn edge, then the soot band
        rust = np.exp(-np.clip(f, 0, None) / 0.22) * (0.55 + 0.45 * (self.nz.fbm(P * 3.7 + 21, 2) + 0.5))
        mul = mul * (1 - rust[:, None]) + rust[:, None] * RUST[None, :] * (0.75 + 0.5 * (self.nz.fbm(P * 1.9 + 3, 2) + 0.5))[:, None]
        if guard is not None and hasattr(guard, "dist"):   # the hull around a patch is another node: no soot at the seam
            fade = smooth(guard.dist(P), 0.15, 1.3)[:, None]
            mul = 1 + (mul - 1) * fade
        S["P"] = P2.reshape(-1, 3, 3)
        S["C"] = np.clip(S["C"] * mul.reshape(-1, 3, 3), 0, 1)
        lp = self.lips(S, K, B)
        self.cut = ({k: v.copy() for k, v in S.items()}, K.copy())       # before the skirts: petals start on these cut edges
        if lmax:
            S = self.skirts(S, K, B)
        return S, lp

    def skirts(self, S, K, B):
        """open edges of the section that are not tear edges meet another node's mesh; where refinement split them
        the neighbour has a T-junction. A narrow strip behind each such edge, in the same paint, hides the pixel
        cracks (the strip faces out like the plate it hangs from)"""
        P = S["P"]
        q = np.round(P * 1000).astype(np.int64)
        keys = {}
        for i in range(3):
            j = (i + 1) % 3
            a, b = q[:, i], q[:, j]
            for t in range(len(P)):
                k = (tuple(a[t]), tuple(b[t])) if tuple(a[t]) < tuple(b[t]) else (tuple(b[t]), tuple(a[t]))
                keys.setdefault(k, []).append((t, i))
        sel = [(t, i) for k, v in keys.items() if len(v) == 1 for t, i in v if not (K[t, i] and K[t, (i + 1) % 3])]
        if not sel:
            return S
        t = np.array([x[0] for x in sel])
        i = np.array([x[1] for x in sel])
        j = (i + 1) % 3
        mid = (P[t, i] + P[t, j]) / 2
        near = B.f(mid) < 0.5 * max(b["r"] for b in B.items) + 1.5
        t, i, j = t[near], i[near], j[near]
        if not len(t):
            return S
        add = {}
        for k in S:
            if k == "M":
                add[k] = np.repeat(S[k][t], 2)
                continue
            A, Bv = S[k][t, i], S[k][t, j]
            if k == "P":
                na, nb = S["N"][t, i], S["N"][t, j]
                A2, B2 = A - na * 0.08, Bv - nb * 0.08
            else:
                A2, B2 = A, Bv
            # the strip keeps the plate's winding: (a, b) as in the plate, then the inner pair
            add[k] = np.concatenate([np.stack([A, A2, Bv], 1), np.stack([Bv, A2, B2], 1)])
        # orient like the plate: compare with the plate's own face normal
        fn_plate = face_normals(P[t])
        fn_new = face_normals(add["P"][:len(t)])
        flip = np.r_[(fn_new * fn_plate).sum(1) < 0, (fn_new * fn_plate).sum(1) < 0]
        for k in add:
            if k != "M":
                add[k][flip] = add[k][flip][:, ::-1]
        return {k: np.concatenate([S[k], add[k]]) for k in S}

    def fallen(self, S, K, G, lab, A0, B, guard):
        """parts the blast took (connected by shared corners): a part under 6 m that lost > 30 % of its area, or a part
        under 12 m near a blast with neither intact ship nor surviving structure under it (no floating funnel tops).
        What fell is kept in self.fell (corner soup) so nothing inside is drawn in its volume."""
        self.fell = None
        if guard is not None:                                         # a thin hull patch: nothing stands on it
            return S, K
        before = np.bincount(lab, weights=A0)
        A1 = 0.5 * np.linalg.norm(np.cross(S["P"][:, 1] - S["P"][:, 0], S["P"][:, 2] - S["P"][:, 0]), axis=1)
        after = np.bincount(G, weights=A1, minlength=len(before))[:len(before)]
        drop = np.zeros(len(before), bool)
        rr = max(b["r"] for b in B.items)
        for g in np.unique(G):
            Q = S["P"][G == g].reshape(-1, 3)
            if float(np.linalg.norm(np.ptp(Q, 0))) < 6 and after[g] < 0.7 * before[g]:
                drop[g] = True
        keep = ~drop[G]
        # pieces left after the cut (a pole cut in two is two pieces): one near a blast with nothing under it falls
        H = components(S["P"])
        for h in np.unique(H[keep]) if keep.any() else []:
            s = (H == h) & keep
            Q = S["P"][s].reshape(-1, 3)
            Tq = S["P"][s]
            area = 0.5 * np.linalg.norm(np.cross(Tq[:, 1] - Tq[:, 0], Tq[:, 2] - Tq[:, 0]), axis=1).sum()
            if float(np.linalg.norm(np.ptp(Q, 0))) >= 12 and area > 20:   # big (house, hull); a mast head with its ropes is not
                continue
            if B.f(Q).min() > 1.0 * rr:                                # away from the blasts: falls only when what held it
                if self.undermined(Q, B):                             # up (a mast under its head) was blown away
                    keep &= ~s
                continue
            ymin = Q[:, 1].min()
            bot = Q[Q[:, 1] < ymin + 0.3]
            if len(bot) > 64:
                bot = bot[np.linspace(0, len(bot) - 1, 64).astype(int)]
            under = bot - [0, 0.45, 0]
            if (self.solid.inside(under) & (B.f(under) > 0.05)).mean() < 0.3:
                keep &= ~s
        if (~keep).any():
            self.fell = dict(P=S["P"][~keep], N=S["N"][~keep])
        return {k: v[keep] for k, v in S.items()}, K[keep]

    def undermined(self, Q, B):
        """straight down from the part's lowest points: does a blast come before anything intact? (most of them)"""
        foot = Q[Q[:, 1] < Q[:, 1].min() + 0.3]
        foot = foot[np.linspace(0, len(foot) - 1, min(len(foot), 16)).astype(int)]
        state = np.zeros(len(foot), int)                               # 0 open, 1 held, 2 blasted
        for dy in np.arange(0.25, 40.0, 0.25):
            p = foot - [0, dy, 0]
            f = B.f(p)
            st = np.where(f < 0, 2, np.where(self.solid.inside(p), 1, 0))
            state = np.where(state == 0, st, state)
            if (state > 0).all():
                break
        return (state == 2).mean() > 0.5

    def lips(self, S, K, B):
        """the torn edge of the plating turned inwards (plate thickness, frame flange): a dark strip along every cut
        edge, both faces; it also closes the gap between the plating and the crater wall"""
        P, N = S["P"], S["N"]
        quads, facing = [], []
        for i in range(3):
            j, o = (i + 1) % 3, (i + 2) % 3
            e = K[:, i] & K[:, j] & (np.linalg.norm(P[:, j] - P[:, i], axis=1) > 0.1)
            if not e.any():
                continue
            a, b, c = P[e, i], P[e, j], P[e, o]
            na, nb = N[e, i], N[e, j]
            la = 0.25 + 0.3 * (self.nz.fbm(a * 3.1 + 7, 2) + 0.5)
            lb = 0.25 + 0.3 * (self.nz.fbm(b * 3.1 + 7, 2) + 0.5)
            a2, b2 = a - na * la[:, None], b - nb * lb[:, None]
            quads.append((a, b, b2, a2))
            ed = b - a                                                   # the strip looks into the hole: away from the kept plate
            away = (a + b) / 2 - c
            away -= ed * ((away * ed).sum(1) / np.maximum((ed * ed).sum(1), 1e-12))[:, None]
            facing.append(away)
        if not quads:
            return None
        a, b, c, d = (np.concatenate(x) for x in zip(*quads))
        fc = np.concatenate(facing)
        T = np.concatenate([np.stack([a, b, c], 1), np.stack([a, c, d], 1)])
        T = self.face_to(T, np.concatenate([fc, fc]))
        return self.finish(T, "lip", B, tile="rust", base=0.42, var=0.10, tint=(1.0, 0.62, 0.38))

    # ------------------------------------------------------------------------------------------------ marks
    def keep_surface(self, own_ep):
        """plating the marks round a hole may lie on: the always-shown nodes and the other sections' intact plating
        (not this section's intact parts: they are hidden when it is destroyed)"""
        s = self.s
        keep = [b for b in range(len(s.short)) if not s.damage_bone[b] and b != own_ep]
        S, keys = s.soup(0, keep, ("shipvc",))
        return S, keys

    def decal_strip(self, surf, start, direction, length, w0, w1, c0, c1, B, step=0.9, lift=0.035, tint=None, start_inside=False, fade=0.8):
        """a strip that hugs the plating from start along direction (re-projected every step): width w0 -> w1, colour
        multiplier c0 -> c1 (x tint); stops where the plating ends or a hole begins. Corner soup with keys, or None"""
        n_ = max(1, int(length / step))
        line = start[None] + direction[None] * (np.arange(1, n_ + 1) * step)[:, None]     # one projection for the whole line
        q, t, w, d = surf.closest(line)
        good = (t >= 0) & (d <= 0.45) & (B.f(q) >= (0.0 if start_inside else 0.05))
        if good.any():
            nn = surf.attrs(np.maximum(t, 0), w)["N"]
            n0 = nn[0]
            good &= np.abs(nn @ n0) > 0.87                               # within 30 degrees of the plating at the start
        stop = np.argmin(good) if not good.all() else len(good)
        if stop < 1:
            return None
        pts = np.concatenate([start[None], q[:stop]])
        q, t, w, d = surf.closest(pts)
        at = surf.attrs(t, w)
        n = at["N"] * self.sgn_out(at["N"], q)
        side = np.cross(n, direction)
        side /= np.maximum(np.linalg.norm(side, axis=1, keepdims=True), 1e-9)
        u = np.linspace(0, 1, len(pts))
        half = (w0 + (w1 - w0) * u)[:, None] / 2
        m_ = len(pts)
        # both edges projected on the plating on their own: the paint / camo / light map under the strip stay in place
        E, Et, Ew, Ed = surf.closest(np.concatenate([q + side * half, q - side * half]))
        Et = np.where(Et < 0, np.concatenate([t, t]), Et)
        ea = surf.attrs(Et, Ew)
        en = ea["N"]                                                 # the plating's own normals: lit exactly like it
        V = E + ea["N"] * self.sgn_out(ea["N"], E) * lift            # 0..m-1 left edge, m..2m-1 right edge
        cm = (c0 + (c1 - c0) * u ** fade)
        mult = cm[:, None] * (np.ones(3) if tint is None else (1 + (np.asarray(tint) - 1) * (1 - u)[:, None]))
        mult = np.concatenate([mult, mult])
        A = {k: [] for k in ("P", "N", "U0", "U1", "C")}
        keys = []
        for i in range(m_ - 1):
            j = i + 1
            for tri in ((i, m_ + i, m_ + j), (i, m_ + j, j)):
                tri = list(tri)
                kc = {surf.key[Et[c_]] for c_ in tri}
                if len(kc) > 1:                                      # corners on two materials: UVs would not match
                    continue
                uv = tri_uv_ok(ea["U0"][tri], ea["U1"][tri])
                if uv is None:
                    continue
                A["P"].append(V[tri])
                A["N"].append(en[tri])
                A["U0"].append(uv[0])
                A["U1"].append(uv[1])
                A["C"].append(np.clip(ea["C"][tri] * mult[tri], 0, 1))
                keys.append(kc.pop())
        if not keys:
            return None
        S = {k: np.array(v) for k, v in A.items()}
        S["P"] = self.orient(S, (S["N"] * self.sgn_out(S["N"].mean(1), S["P"].mean(1))[:, None]).mean(1))
        return S, keys

    def sgn_out(self, n, q):
        """+1 / -1 per point so the normal looks out of the ship (away from its solid)"""
        probe = q + n * 0.4
        return np.where(self.solid.inside(probe), -1.0, 1.0)[:, None]

    def orient(self, S, n):
        """corner order so faces look along n; the other attributes follow"""
        fn = face_normals(S["P"]) * self.sgn
        flip = (fn * n).sum(1) < 0
        for k in S:
            if S[k].ndim == 3:
                S[k][flip] = S[k][flip][:, ::-1]
        return S["P"]

    def disc(self, surf, centre, radius, B, c_mid=0.04, c_rim=0.55, lift=0.04, nseg=6):
        """a pock mark (shrapnel hole): a dark fan on the plating"""
        q, t, w, d = surf.closest(centre[None])
        if t[0] < 0 or d[0] > 0.3:
            return None
        at = surf.attrs(t, w)
        n = (at["N"] * self.sgn_out(at["N"], q))[0]
        a1 = np.cross(n, [0, 1, 0])
        if np.linalg.norm(a1) < 1e-3:
            a1 = np.cross(n, [1, 0, 0])
        a1 /= np.linalg.norm(a1)
        a2 = np.cross(n, a1)
        ang = np.linspace(0, 2 * np.pi, nseg + 1)[:-1]
        rim = q[0] + (np.cos(ang)[:, None] * a1 + np.sin(ang)[:, None] * a2) * radius * (0.75 + 0.5 * np.random.default_rng(int(abs(centre.sum()) * 1000) % 2**31).random(nseg))[:, None] + n * lift
        rq, rt, rw, rd = surf.closest(rim)
        if (rt < 0).any() or (rd > 0.35).any() or (B.f(rq) < 0.05).any():
            return None
        ra = surf.attrs(rt, rw)
        c = q[0] + n * lift
        A = {k: [] for k in ("P", "N", "U0", "U1", "C")}
        keys = []
        for i in range(nseg):
            j = (i + 1) % nseg
            if len({surf.key[t[0]], surf.key[rt[i]], surf.key[rt[j]]}) > 1:
                continue
            uv = tri_uv_ok([at["U0"][0], ra["U0"][i], ra["U0"][j]], [at["U1"][0], ra["U1"][i], ra["U1"][j]])
            if uv is None:
                continue
            A["P"].append(np.array([c, rim[i], rim[j]]))
            A["N"].append(np.array([n, n, n]))
            A["U0"].append(uv[0])
            A["U1"].append(uv[1])
            A["C"].append(np.array([at["C"][0] * c_mid, ra["C"][i] * c_rim, ra["C"][j] * c_rim]) * np.array([1.0, 0.92, 0.85]))
            keys.append(surf.key[t[0]])
        if not keys:
            return None
        S = {k: np.array(v) for k, v in A.items()}
        S["P"] = self.orient(S, S["N"].mean(1))
        return S, keys

    def marks(self, B, shell, shell_keys, seed, own_ep):
        """around each hole, on the plating the wreck node may draw on (this section's torn plating + the always-shown
        hull): soot and rust streaks running down (owner refs 4, 5), a radial soot star, shrapnel pock marks.
        Returns a list of (soup, keys)"""
        rng = np.random.default_rng(seed)
        ks, kk = self.keep_surface(own_ep)
        reach = np.array([b["c"] for b in B.items])
        rmax = max(b["r"] for b in B.items) * 2.6 + 7.0
        surf = Surf([(shell, shell_keys), (ks, kk)], box=(reach.min(0) - rmax, reach.max(0) + rmax))
        if os.environ.get("DMG_DEBUG"):
            tp = np.array([[13.6, 4.5, -9.5], [13.6, 3.0, -14.0]])
            print("  surf", len(surf.P), "shell", len(shell["P"]), "shell box", shell["P"].reshape(-1, 3).min(0).round(1), shell["P"].reshape(-1, 3).max(0).round(1), "test d", surf.closest(tp)[3].round(2))
        out = []
        down = np.array([0.0, -1.0, 0.0])
        for b in B.items:
            r = b["r"]
            o = b["out"] / max(np.linalg.norm(b["out"]), 1e-9)
            # points on the hole's outline in the plating: march outwards from the blast centre along the plating
            a1 = np.cross(o, [0, 1, 0])
            if np.linalg.norm(a1) < 1e-3:
                a1 = np.array([1.0, 0, 0])
            a1 /= np.linalg.norm(a1)
            a2 = np.cross(o, a1)
            nst = int(np.clip(r * 6, 22, 40))
            ang = np.sort(rng.uniform(0, 2 * np.pi, nst))
            rims = []
            base = b["c"] + o * 0.25 * r
            def ok(s_, dvec):
                q, t, w, d = surf.closest((base + dvec * s_)[None])
                return (t[0] >= 0 and d[0] < 0.6 * r and B.f(q)[0] > 0.03), q[0]
            ss = np.linspace(0.04, 2.2, 28) * r
            for th in ang:
                dvec = np.cos(th) * a1 + np.sin(th) * a2
                hit, prev = None, 0.0
                qs, ts, ws, ds = surf.closest(base[None] + dvec[None] * ss[:, None])
                goods = (ts >= 0) & (ds < 0.6 * r) & (B.f(qs) > 0.03)
                if goods.any() and not (0 <= ts[np.argmax(goods)] < surf.n0):
                    continue                                         # the first plating outside the blast is not torn here
                for s_, good, q in zip(ss, goods, qs):
                    if good:
                        lo_, hi_ = prev, s_                              # the hole's edge, to 10 cm
                        while hi_ - lo_ > 0.1:
                            mid = (lo_ + hi_) / 2
                            g2, q2 = ok(mid, dvec)
                            if g2:
                                hi_, q = mid, q2
                            else:
                                lo_ = mid
                        hit = (q, dvec)
                        break
                    prev = s_
                if hit is not None:
                    rims.append(hit)
                elif os.environ.get("DMG_DEBUG"):
                    print("   miss dir", dvec.round(2), [(round(float(s_), 1), round(float(surf.closest((b["c"] + o * 0.25 * r + dvec * s_)[None])[3][0]), 2), round(float(B.f(surf.closest((b["c"] + o * 0.25 * r + dvec * s_)[None])[0])[0]), 2)) for s_ in np.linspace(0.5, 2.2, 6) * r])
            if os.environ.get("DMG_DEBUG"):
                print("  rims", len(rims), "of", nst, "c", b["c"].round(1), "r", round(r, 1), "out", o.round(2), [ (q_.round(1).tolist()) for q_, _ in rims[:4]])
            for q0, dvec in rims:
                # radial soot star: a tapering dark wedge out of the hole
                L = r * rng.uniform(0.2, 0.7) * (0.5 + 0.9 * rng.random() ** 2)
                st = self.decal_strip(surf, q0 - dvec * 0.08, dvec, L, rng.uniform(0.12, 0.38), 0.0, 0.06, 0.72, B, step=max(0.35, L / 4), start_inside=True, fade=0.45)
                if st:
                    out.append(st)
                # streaks down the hull from the lower half of the outline (black soot, some orange rust)
                if dvec[1] < 0.5 and rng.random() < 0.9:
                    rusty = rng.random() < 0.35
                    st = self.decal_strip(surf, q0 + dvec * 0.1, down, rng.uniform(2.0, 6.0), rng.uniform(0.2, 0.5), rng.uniform(0.08, 0.3),
                                          0.15 if not rusty else 0.6, 0.72, B, tint=(1.0, 0.55, 0.32) if rusty else None)
                    if st:
                        out.append(st)
            # shrapnel pock marks in a ring round the hole, some with their own drip
            for _ in range(int(np.clip(r * 5, 8, 26))):
                th = rng.uniform(0, 2 * np.pi)
                dvec = np.cos(th) * a1 + np.sin(th) * a2
                p = b["c"] + o * 0.25 * r + dvec * r * rng.uniform(1.05, 2.0)
                dk = self.disc(surf, p, rng.uniform(0.1, 0.28), B)
                if dk:
                    out.append(dk)
                    if rng.random() < 0.3:
                        q, t, w, d = surf.closest(p[None])
                        st = self.decal_strip(surf, q[0], down, rng.uniform(0.6, 2.0), 0.09, 0.03, 0.35, 0.75, B)
                        if st:
                            out.append(st)
        return out

    def petals(self, B, S0, keys0, shell, K, seed):
        """large crumpled sheets of the plating that was there, peeled out (or in) at the edge of a big hole (owner refs
        1, 2, 3): the paint side from the intact plating, the back bare steel. Returns a list of (soup, keys)"""
        rng = np.random.default_rng(seed + 77)
        surf0 = Surf([(S0, keys0)])
        P = shell["P"]
        out = []
        for bi, b in enumerate(B.items):
            if b["r"] < 3.2:
                continue
            # cut edges of this blast
            E = []
            for i in range(3):
                j = (i + 1) % 3
                e = K[:, i] & K[:, j]
                for a_, c_ in zip(P[e, i], P[e, j]):
                    if np.linalg.norm(a_ - c_) > 0.2 and B.nearest(((a_ + c_) / 2)[None])[0] == bi:
                        E.append((a_, c_))
            if not E:
                continue
            rng.shuffle(E)
            seeds = []
            for a_, c_ in E:
                m = (a_ + c_) / 2
                if all(np.linalg.norm(m - s[0]) > 2.2 for s in seeds):
                    seeds.append((m, c_ - a_))
                if len(seeds) >= int(np.clip(b["r"] - 1, 2, 5)):
                    break
            for m, ed in seeds:
                t = ed / np.linalg.norm(ed)
                q, ti, w, d = surf0.closest(m[None])
                if ti[0] < 0 or d[0] > 0.3:
                    continue
                n = surf0.attrs(ti, w)["N"][0] * self.sgn_out(surf0.attrs(ti, w)["N"], q)[0]
                dv = b["c"] - m
                dv -= n * (dv @ n)
                dv -= t * (dv @ t)
                if np.linalg.norm(dv) < 1e-3:
                    continue
                dv /= np.linalg.norm(dv)
                W = rng.uniform(1.0, 2.0)
                L = min(rng.uniform(1.0, 2.4), 0.8 * np.linalg.norm(b["c"] - m))
                nu, nv = 3, 4
                uu, vv = np.meshgrid(np.linspace(-0.5, 0.5, nu + 1), np.linspace(0, 1, nv + 1), indexing="ij")
                flat = m + t * (uu[..., None] * W) + dv * (vv[..., None] * L)            # where the plate was
                fq, ft, fw, fd = surf0.closest(flat.reshape(-1, 3))
                if (ft < 0).any() or (fd > 0.4).mean() > 0.2:
                    continue
                at = surf0.attrs(ft, fw)
                # fold about the edge line: out of the ship (most) or into it, crumpled
                ax = t if (np.cross(t, dv) @ n) > 0 else -t
                inward = rng.random() >= 0.85                              # a few pushed in (in the hole's shadow), most peeled out
                th = np.radians(-rng.uniform(30, 80) if inward else rng.uniform(35, 110))
                rel = flat.reshape(-1, 3) - m
                along = (rel @ ax)[:, None] * ax
                perp = rel - along
                rot = along + perp * np.cos(th) + np.cross(ax, perp) * np.sin(th)
                vfrac = vv.reshape(-1)
                crum = (0.35 * vfrac + 0.05) * (self.nz.fbm(flat.reshape(-1, 3) * 1.7 + 9, 3) * 2)      # crumpled, more toward the free end
                nrm_r = n * np.cos(th) + np.cross(ax, n) * np.sin(th)
                Pp = m + rot + nrm_r[None] * crum[:, None]
                Pp = Pp.reshape(nu + 1, nv + 1, 3)
                A = {k: [] for k in ("P", "N", "U0", "U1", "C")}
                Ab = {k: [] for k in ("P", "N", "U0", "U1", "C")}
                keys, keysb = [], []
                idx = np.arange((nu + 1) * (nv + 1)).reshape(nu + 1, nv + 1)
                soot = 0.12 + 0.32 * (self.nz.fbm(flat.reshape(-1, 3) * 1.3 + 5, 2) + 0.5) * vfrac   # sooted, darkest at the torn hinge
                if inward:
                    soot = soot * 0.3                                   # inside the hole: in the shadow of the wreck
                lo_, hi_ = TILE["rust"]
                for i in range(nu):
                    for j in range(nv):
                        for tri in ((idx[i, j], idx[i + 1, j], idx[i + 1, j + 1]), (idx[i, j], idx[i + 1, j + 1], idx[i, j + 1])):
                            tri = list(tri)
                            if len({surf0.key[ft[c_]] for c_ in tri}) > 1:
                                continue
                            uv = tri_uv_ok(at["U0"][tri], at["U1"][tri])
                            if uv is None:
                                continue
                            pp = Pp.reshape(-1, 3)[tri]
                            A["P"].append(pp)
                            A["N"].append(np.repeat(nrm_r[None], 3, 0))
                            A["U0"].append(uv[0])
                            A["U1"].append(uv[1])
                            A["C"].append(np.clip(at["C"][tri] * soot[tri][:, None], 0, 1))
                            keys.append(surf0.key[ft[tri[0]]])
                            # back: bare / rusted steel
                            Ab["P"].append(pp - nrm_r[None] * 0.02)
                            Ab["N"].append(np.repeat(-nrm_r[None], 3, 0))
                            Ab["U0"].append(np.array([[0.1 + 0.3 * k_, (lo_ + hi_) / 2] for k_ in range(3)]))
                            Ab["U1"].append(np.repeat(self.neutral[None], 3, 0))
                            Ab["C"].append(np.repeat((RUST * 0.8)[None], 3, 0) * soot[tri][:, None])
                            keysb.append(None)
                if not keys:
                    continue
                Sf = {k: np.array(v) for k, v in A.items()}
                Sf["P"] = self.orient(Sf, Sf["N"].mean(1))
                Sb = {k: np.array(v) for k, v in Ab.items()}
                Sb["P"] = self.orient(Sb, Sb["N"].mean(1))
                if "pfront" not in os.environ.get("DMG_SKIP", ""):
                    out.append((Sf, keys))
                if "pback" not in os.environ.get("DMG_SKIP", ""):
                    out.append((Sb, keysb))
        return out

    # ------------------------------------------------------------------------------------------------ inside
    def inside_parts(self, B, lod, deck_levels):
        """crater wall, decks, frames, beams, bulkhead; soup with M = 0 (paint material) and part tags"""
        parts = []
        sol = self.solid
        for bi, b in enumerate(B.items):
            parts.append(("crater", self.crater(B, bi, (2 if b.get("patch") else 1) if lod >= 2 else (3 if b.get("patch") else 2))))
            if lod > 0:
                continue
            lo = b["c"] - np.abs(b["A"]).sum(1) * 1.2
            hi = b["c"] + np.abs(b["A"]).sum(1) * 1.2
            lv = sorted(deck_levels(lo, hi), key=lambda t: abs(t[0] - b["c"][1]))[:2]
            for y, ext in lv:
                parts.append(("deck", self.deck(B, bi, y, lo, hi, ext)))
            parts.append(("frames", self.frames(B, bi, lo, hi)))
            parts.append(("beams", self.beams(B, bi, lo, hi, [y for y, _ in lv])))
            if (hi[2] - lo[2]) > 7:
                parts.append(("bulkhead", self.bulkhead(B, bi, lo, hi)))
        return [(n, p) for n, p in parts if p is not None and len(p["P"])]

    def finish(self, P, kind, B, normals=None, tile="burnt", base=0.25, var=0.08, tint=(1, 1, 1)):
        """corner soup with uv0 from the atlas tile (planar, folded in v), neutral uv1, dark vertex colour"""
        T = len(P)
        n = face_normals(P) * self.sgn if normals is None else normals.mean(1)
        ax = np.argmax(np.abs(n), 1)
        Q = P.reshape(-1, 3)
        axc = np.repeat(ax, 3)
        s = np.where(axc == 0, Q[:, 2], Q[:, 0])
        t = np.where(axc == 1, Q[:, 2], Q[:, 1])
        lo_, hi_ = TILE[tile]
        ph = (t / 4.0) % 2.0
        tri = np.where(ph < 1, ph, 2 - ph)
        bc = np.array([b["c"] for b in B.items])[B.nearest(Q)]
        sc = np.where(axc == 0, bc[:, 2], bc[:, 0])
        U0 = np.stack([(s - sc) * 0.09, lo_ + (hi_ - lo_) * tri], 1)
        U1 = np.tile(self.neutral, (len(Q), 1))
        bi = B.nearest(Q)
        cen = np.array([b["c"] for b in B.items])[bi]
        out = np.array([b["out"] for b in B.items])[bi]
        rr = np.array([b["r"] for b in B.items])[bi]
        depth = ((Q - cen) * out).sum(1) / rr                        # > 0 toward the opening
        light = 0.45 + 0.55 * np.clip(depth + 0.6, 0, 1)
        c = (base + var * 2 * self.nz.fbm(Q * 1.1 + 5, 3)) * light
        C = np.clip(c[:, None] * np.array(tint)[None, :], 0.02, 1)
        N = np.repeat(n, 3, 0) if normals is None else normals.reshape(-1, 3)
        return dict(P=P, N=N.reshape(T, 3, 3), U0=U0.reshape(T, 3, 2), U1=U1.reshape(T, 3, 2), C=C.reshape(T, 3, 3), M=np.zeros(T, int))

    def crater(self, B, bi, level):
        b = B.items[bi]
        V, F = icosphere(level)
        r = np.ones(len(V))
        for _ in range(3):                                           # put the points on this blast's own f = 0
            p = b["c"] + (V * r[:, None]) @ b["A"].T
            r = r - B.one(b, p) / b["rmin"] * 0.9
        p = b["c"] + (V * r[:, None]) @ b["A"].T
        P = p[F]
        cen = P.mean(1)
        Nv = -(p - b["c"])
        Nv /= np.maximum(np.linalg.norm(Nv, axis=1, keepdims=True), 1e-9)
        Nn = Nv[F]
        if b.get("patch"):                                           # behind a hull patch: the hull interior
            keep = (((cen - b["c"]) @ b["out"]) < -0.05) & self.solid.inside(cen)
        else:                                                        # cut along the skin 0.25 m inside the plating:
            fv = self.solid.field(P.reshape(-1, 3)).reshape(-1, 3)   # no ring of dropped faces at the rim (see-through)
            keep = (fv > 0).any(1)
            P, Nn, fv = P[keep], Nn[keep], fv[keep]
            Sx = clip({"P": P, "N": Nn}, fv)
            P, Nn = Sx["P"], Sx["N"]
            cen = P.mean(1)
            keep = np.ones(len(P), bool)
        if self.excl is not None:
            keep &= ~self.excl.inside(cen)
        for j, o in enumerate(B.items):
            if j != bi:
                keep &= B.one(o, cen) > -0.05
        P, Nn = P[keep], Nn[keep]
        if not len(P):
            return None
        P = self.face_to(P, Nn.mean(1))
        return self.finish(P, "crater", B, normals=Nn, tile="burnt", base=0.22, var=0.07, tint=(1.0, 0.92, 0.84))

    def face_to(self, P, n):
        """order corners so the face (in the file's winding) looks along n"""
        fn = face_normals(P) * self.sgn
        flip = (fn * n).sum(1) < 0
        P = P.copy()
        P[flip] = P[flip][:, ::-1]
        return P

    def grid_quads(self, origin, du, dv, nu, nv, keep, jitter=0.0, zfun=None):
        """quads on a jittered grid; keep(points (nu, nv, 3)) -> bool per cell; returns corner soup P (T,3,3)"""
        i, j = np.meshgrid(np.arange(nu + 1), np.arange(nv + 1), indexing="ij")
        G = origin + i[..., None] * du + j[..., None] * dv
        if jitter:
            G = G + (du / np.linalg.norm(du)) * (self.nz.fbm(G * 0.9, 2)[..., None] * jitter * 2) + (dv / np.linalg.norm(dv)) * (self.nz.fbm(G * 0.9 + 31, 2)[..., None] * jitter * 2)
        if zfun is not None:
            G = zfun(G)
        cc = (G[:-1, :-1] + G[1:, 1:] + G[1:, :-1] + G[:-1, 1:]) / 4
        k = keep(cc)
        a, b_, c, d = G[:-1, :-1][k], G[1:, :-1][k], G[1:, 1:][k], G[:-1, 1:][k]
        return np.concatenate([np.stack([a, b_, c], 1), np.stack([a, c, d], 1)])

    def deck(self, B, bi, y, lo, hi, exterior):
        b = B.items[bi]
        g = 1.2
        nu, nv = int((hi[0] - lo[0]) / g) + 1, int((hi[2] - lo[2]) / g) + 1
        keepw = lambda p: b["r"] * (0.12 + 0.26 * (self.nz.fbm(p * 0.45 + 3, 3) + 0.5))
        def keep(p):
            f = B.f(p)
            holes = self.nz.value(p * 0.8 + 11) > 0.72                   # shrapnel / fire holes in what is left
            q = p.copy()
            q[..., 1] = y - 0.2
            r = (f < 0) & (-f < keepw(p)) & ~holes & self.solid.inside(q, True) & self.solid.inside(q + [0, -0.3, 0], True)
            return r & ~self.excl.inside(q) if self.excl is not None else r
        def sag(G):
            G = G.copy()
            f = B.f(G)
            t = np.clip(-f / keepw(G), 0, 1)
            G[..., 1] -= 0.9 * t ** 1.5 * (0.5 + (self.nz.fbm(G * 0.7, 2) + 0.5))
            return G
        top = y - (0.04 if exterior else 0.0)
        P = self.grid_quads(np.array([lo[0], top, lo[2]]), np.array([g, 0, 0]), np.array([0, 0, g]), nu, nv, keep, jitter=0.22, zfun=sag)
        if not len(P):
            return None
        th = 0.22
        bot = P + [0, -th, 0]
        parts = [self.face_to(bot, np.tile([0, -1.0, 0], (len(P), 1)))]
        if not exterior:
            parts.append(self.face_to(P, np.tile([0, 1.0, 0], (len(P), 1))))
        P = np.concatenate(parts)
        return self.finish(P, "deck", B, tile="burnt", base=0.21, var=0.08, tint=(1.0, 0.92, 0.84))

    def bar(self, pts, w, d, axis_w, axis_d, hide=None):
        """box along a polyline (n,3): width w along axis_w, depth d along axis_d; 4 long faces, less the one facing
        'hide' (the face against the shell plating / under the deck: never seen)"""
        if len(pts) < 2:
            return np.zeros((0, 3, 3))
        aw, ad = np.asarray(axis_w, float) * w / 2, np.asarray(axis_d, float) * d / 2
        corners = [aw + ad, -aw + ad, -aw - ad, aw - ad]
        F = []
        for q in range(4):
            c1, c2 = corners[q], corners[(q + 1) % 4]
            a, b_ = pts[:-1] + c1, pts[:-1] + c2
            c, d_ = pts[1:] + c2, pts[1:] + c1
            outn = (c1 + c2)
            outn = outn / np.linalg.norm(outn)
            if hide is not None and outn @ np.asarray(hide, float) > 0.7:
                continue
            T = np.concatenate([np.stack([a, b_, c], 1), np.stack([a, c, d_], 1)])
            F.append(self.face_to(T, np.tile(outn, (len(T), 1))))
        return np.concatenate(F)

    def frames(self, B, bi, lo, hi):
        b = B.items[bi]
        side = 1 if b["out"][0] >= 0 else -1
        out = []
        z0 = np.ceil(lo[2] / 1.2) * 1.2
        keepw = lambda p: b["r"] * (0.45 + 0.4 * (self.nz.fbm(p * 0.5 + 9, 2) + 0.5))
        for z in np.arange(z0, hi[2], 1.2):
            ys = np.arange(lo[1], hi[1], 1.0)
            xw = self.solid.side_x(ys, np.full(len(ys), z), side)
            pts = np.stack([xw - side * 0.5, ys, np.full(len(ys), z)], 1)
            ok = ~np.isnan(xw)
            ok[ok] &= (B.f(pts[ok]) < 0) & self.solid.inside(pts[ok] + [side * 0.25, 0, 0], True)
            jump = np.r_[False, np.abs(np.diff(np.nan_to_num(xw))) > 0.6]
            ok[ok] &= -B.f(pts[ok]) < keepw(pts[ok])
            # runs of kept samples, broken at random
            brk = self.nz.value(np.nan_to_num(pts) * 1.9 + 77) < 0.18
            run = []
            for i in range(len(ys)):
                if jump[i] and len(run) > 1:
                    out.append(self.bar(np.array(run), 0.14, 0.34, [0, 0, 1], [side, 0, 0], hide=[side, 0, 0]))
                    run = []
                elif jump[i]:
                    run = []
                if ok[i] and not brk[i]:
                    run.append(pts[i])
                else:
                    if len(run) > 1:
                        out.append(self.bar(np.array(run), 0.14, 0.34, [0, 0, 1], [side, 0, 0], hide=[side, 0, 0]))
                    run = []
            if len(run) > 1:
                out.append(self.bar(np.array(run), 0.14, 0.34, [0, 0, 1], [side, 0, 0], hide=[side, 0, 0]))
        if not out:
            return None
        P = np.concatenate(out)
        return self.finish(P, "frames", B, tile="rust", base=0.34, var=0.10, tint=(1.0, 0.86, 0.72))

    def beams(self, B, bi, lo, hi, levels):
        b = B.items[bi]
        out = []
        keepw = lambda p: b["r"] * (0.35 + 0.4 * (self.nz.fbm(p * 0.5 + 19, 2) + 0.5))
        for y in levels:
            yb = y - 0.38
            for z in np.arange(np.ceil(lo[2] / 2.4) * 2.4, hi[2], 2.4):
                xs = np.arange(lo[0], hi[0], 1.0)
                pts = np.stack([xs, np.full(len(xs), yb), np.full(len(xs), z)], 1)
                ok = (B.f(pts) < 0) & self.solid.inside(pts + [0, 0.25, 0], True)
                ok &= -B.f(pts) < keepw(pts)
                brk = self.nz.value(pts * 1.7 + 55) < 0.15
                run = []
                for i in range(len(xs)):
                    if ok[i] and not brk[i]:
                        run.append(pts[i])
                    else:
                        if len(run) > 1:
                            out.append(self.bar(np.array(run), 0.14, 0.30, [0, 0, 1], [0, 1, 0], hide=[0, 1, 0]))
                        run = []
                if len(run) > 1:
                    out.append(self.bar(np.array(run), 0.14, 0.30, [0, 0, 1], [0, 1, 0], hide=[0, 1, 0]))
        if not out:
            return None
        return self.finish(np.concatenate(out), "beams", B, tile="rust", base=0.30, var=0.10, tint=(1.0, 0.86, 0.72))

    def bulkhead(self, B, bi, lo, hi):
        b = B.items[bi]
        rng = np.random.default_rng(self.seed + int(abs(b["c"][2]) * 10))
        z = b["c"][2] + rng.uniform(-0.35, 0.35) * np.abs(b["A"][2]).sum()
        g = 1.0
        nu, nv = int((hi[0] - lo[0]) / g) + 1, int((hi[1] - lo[1]) / g) + 1
        keepw = lambda p: b["r"] * (0.25 + 0.4 * (self.nz.fbm(p * 0.45 + 41, 3) + 0.5))
        keep = lambda p: (B.f(p) < 0) & (-B.f(p) < keepw(p)) & self.solid.inside(p, True)
        P = self.grid_quads(np.array([lo[0], lo[1], z]), np.array([g, 0, 0]), np.array([0, g, 0]), nu, nv, keep, jitter=0.2)
        if not len(P):
            return None
        P = np.concatenate([self.face_to(P, np.tile([0, 0, 1.0], (len(P), 1))), self.face_to(P - [0, 0, 0.1], np.tile([0, 0, -1.0], (len(P), 1)))])
        return self.finish(P, "bulkhead", B, tile="burnt", base=0.20, var=0.07, tint=(1.0, 0.94, 0.88))

    # ------------------------------------------------------------------------------------------------ levels
    def deck_levels_for(self, secS):
        """exterior deck heights (upward faces of the intact ship) and tween decks every 2.5 m below the highest one"""
        D = self.decks_all
        P = D["P"]
        n = face_normals(P) * self.sgn
        up = n[:, 1] > 0.9
        C = P.mean(1)
        def levels(lo, hi):
            sel = up & (C[:, 0] > lo[0]) & (C[:, 0] < hi[0]) & (C[:, 2] > lo[2]) & (C[:, 2] < hi[2]) & (C[:, 1] > lo[1] - 0.5) & (C[:, 1] < hi[1] + 0.5)
            ys = np.unique(np.round(C[sel, 1] / 0.4) * 0.4)
            ext = []
            for y in ys:
                if not ext or y - ext[-1] > 1.6:
                    ext.append(y)
            out = [(y, True) for y in ext]
            top = max(ext) if ext else hi[1]
            y = top - 2.5
            while y > lo[1] + 0.5:
                if all(abs(y - e) > 1.2 for e in ext):
                    out.append((y, False))
                y -= 2.5
            return out
        return levels


def icosphere(level):
    t = (1 + 5 ** 0.5) / 2
    V = np.array([[-1, t, 0], [1, t, 0], [-1, -t, 0], [1, -t, 0], [0, -1, t], [0, 1, t], [0, -1, -t], [0, 1, -t], [t, 0, -1], [t, 0, 1], [-t, 0, -1], [-t, 0, 1]], float)
    F = np.array([[0, 11, 5], [0, 5, 1], [0, 1, 7], [0, 7, 10], [0, 10, 11], [1, 5, 9], [5, 11, 4], [11, 10, 2], [10, 7, 6], [7, 1, 8], [3, 9, 4], [3, 4, 2], [3, 2, 6], [3, 6, 8], [3, 8, 9], [4, 9, 5], [2, 4, 11], [6, 2, 10], [8, 6, 7], [9, 8, 1]])
    V /= np.linalg.norm(V, axis=1, keepdims=True)
    for _ in range(level):
        cache = {}
        Vl = list(V)
        def mid(a, b):
            k = (min(a, b), max(a, b))
            if k not in cache:
                m = (Vl[a] + Vl[b]) / 2
                Vl.append(m / np.linalg.norm(m))
                cache[k] = len(Vl) - 1
            return cache[k]
        NF = []
        for a, b, c in F:
            ab, bc, ca = mid(a, b), mid(b, c), mid(c, a)
            NF += [[a, ab, ca], [b, bc, ab], [c, ca, bc], [ab, bc, ca]]
        V, F = np.array(Vl), np.array(NF)
    return V, F


# =============================================================================================================== writer
def weld(S):
    """corner soup -> unique vertices + triangles (exact attribute match)"""
    keys = ["P", "N", "U0", "U1", "C"]
    A = np.concatenate([S[k].reshape(-1, S[k].shape[2]) for k in keys], 1)
    q = np.round(A * 4096).astype(np.int64)
    _, first, inv = np.unique(q, axis=0, return_index=True, return_inverse=True)
    return A[first], inv.reshape(-1, 3)


def encode(rows_attr, fmt, tr_base):
    """attributes (dict p n u0 u1 c i) -> raw rows in the stream format and a fresh CompressedVertexFormatData"""
    ms, dt = mmodio.stream_layout(fmt)
    tr = tr_base.copy()
    out = np.zeros(len(rows_attr["p"]), dt)
    su = 0
    for j, m in enumerate(ms):
        e = "e%d" % j
        key, kind = m[1], m[2] or "c"
        if key == "u":
            key = "u%d" % su
            su += 1
        nc_ = dt[e].shape[0]
        if m[4]:                                                       # colour, BGRA bytes
            v = np.c_[rows_attr["c"], np.ones(len(rows_attr["c"]))]
            out[e] = np.round(np.clip(v[:, [2, 1, 0, 3]], 0, 1) * 255)
            tr[j] = [[1, 1, 1, 1], [0, 0, 0, 0]]
            continue
        val = rows_attr[key]
        nc = min(val.shape[1], nc_)
        if kind == "ssn":
            lo_, hi_ = val[:, :nc].min(0), val[:, :nc].max(0)
            tr[j, 0, :nc] = np.maximum((hi_ - lo_) / 2, 1e-4) * 1.0005
            tr[j, 1, :nc] = (hi_ + lo_) / 2
            q = np.round(np.clip((val[:, :nc] - tr[j, 1, :nc]) / tr[j, 0, :nc], -1, 1) * 32767)
            out[e][:, :nc] = q
            if nc_ > nc:
                out[e][:, nc:] = 32767 if key == "p" else 0
                if key == "p":
                    tr[j, 0, nc:] = 0
                    tr[j, 1, nc:] = 1
        elif kind == "ubn":
            sc = np.where(tr[j, 0, :nc] == 0, 1, tr[j, 0, :nc])
            out[e][:, :nc] = np.round(np.clip((val[:, :nc] - tr[j, 1, :nc]) / sc, 0, 1) * 255)
            if nc_ > nc:
                out[e][:, nc:] = 255
        else:                                                          # f4 / f2
            sc = np.where(tr[j, 0, :nc] == 0, 1, tr[j, 0, :nc])
            out[e][:, :nc] = (val[:, :nc] - tr[j, 1, :nc]) / sc
    return out, tr


def s32(x):
    return struct.pack("<I", x)


def build(src, dst, texdir=None, seed=7, only=None, log=print, report=None, blend=None):
    ship = Ship(src)
    if not ship.sections:
        log("no ep/roncs pairs in %s" % src)
        return None
    shipvc = [k for k, x in enumerate(ship.subs) if x["shader"].lower().startswith("shipvc")]
    k0 = next((k for k in shipvc if "cc" in ship.dec[ship.subs[k]["stream"]]["fmt"]), shipvc[0])     # a stream with uv1 + colour
    fmt0 = ship.dec[ship.subs[k0]["stream"]]["fmt"]
    tr0 = ship.dec[ship.subs[k0]["stream"]]["tr"]
    moved = ship.rebind(log)
    allp = np.concatenate([d["P"][np.isin(d["bone"], np.nonzero(~ship.damage_bone)[0])] for d in ship.dec if len(d["P"])])
    ship_box = (allp.min(0), allp.max(0))
    bld = Builder(ship, seed, texdir, log)
    levels = bld.deck_levels_for(None)
    nl = min(3, len(ship.lods))
    rep = dict(model=os.path.basename(src), sections=[], rebound=moved)
    # per LOD: list of soups per material key
    mats = []                                                          # material keys in order; index into per-LOD lists
    per_lod = [dict() for _ in range(nl)]
    done_bones = []
    for num, prefix, epb, rob in ship.sections:
        if only and num not in only:
            continue
        S0, k0 = ship.soup(0, [epb])
        if S0 is None:
            log("section %02d: no intact geometry, skipped" % num)
            continue
        paint_key = next((k for k in k0 if not k[1][0].endswith(("_trim.dds",))), k0[0])
        order = [paint_key] + [k for k in k0 if k != paint_key]
        remap = np.array([order.index(k) for k in k0])
        S0["M"] = remap[S0["M"]]
        nstock = int(sum(((ship.dec[ship.subs[k]["stream"]]["bone"][ship.tris(k)[:, 0]] == rob).sum()) for k in range(ship.lods[0][2], ship.lods[0][3] + 1)))
        kind, B = bld.plan(num, S0, True)
        guard = None
        if kind == "patch":
            guard = patch_guard(S0, bld.nz)
        sec = dict(section=num, kind=kind, ep_bone=ship.short[epb], roncs_bone=ship.short[rob], blasts=[dict(c=b["c"].round(2).tolist(), r=round(b["r"], 2)) for b in B.items],
                   ep_tris=int(len(S0["P"])), stock_roncs_tris=nstock, lods=[])
        import time
        t0 = time.time()
        sh0, lip0 = bld.shell({k: v.copy() for k, v in S0.items()}, B, 2.0, guard)
        bld.excl = Solid(bld.fell["P"], bld.fell["N"], bld.fell["P"].reshape(-1, 3).min(0) - 1, bld.fell["P"].reshape(-1, 3).max(0) + 1) if bld.fell is not None else None
        inside0 = bld.inside_parts(B, 0, levels)
        inside2 = bld.inside_parts(B, 2, levels)                 # LOD 2: a coarse crater only
        bld.excl = None
        inside2, _ = keep_in_box(inside2, S0, ship_box)
        # marks round the holes (LOD 0) and peeled sheets (LOD 0 + 1), kept in the box the wreck may fill
        cutS, cutK = bld.cut
        skip_ = os.environ.get("DMG_SKIP", "")
        extra0 = [] if "marks" in skip_ else bld.marks(B, sh0, order, seed * 100 + num, epb)
        extra1 = [] if "petals" in skip_ else bld.petals(B, S0, order, cutS, cutK, seed * 100 + num)
        def boxed(lst):
            res = []
            for Sx_, ky in lst:
                ky = [order[0] if k_ is None else k_ for k_ in ky]
                tagged = dict(Sx_, KI=np.repeat(np.arange(len(Sx_["P"]), dtype=float)[:, None, None], 3, 1))
                kept, _ = keep_in_box([("m", tagged)], S0, ship_box, marks=True)
                if not kept:
                    continue
                kp = kept[0][1]
                ii = np.round(kp.pop("KI")[:, 0, 0]).astype(int)
                res.append((kp, [ky[i] for i in ii]))
            return res
        extra0, extra1 = boxed(extra0), boxed(extra1)
        if os.environ.get("DMG_DEBUG"):
            sv = Surf([(S0, order)])
            for Sx_, ky in extra0[:40:4]:
                c_ = Sx_["P"].mean(1)[:1]
                q_, t_, w_, d_ = sv.closest(c_)
                if t_[0] >= 0:
                    a_ = sv.attrs(t_, w_)
                    print("  vs S0 d", d_.round(2), "N", Sx_["N"][0, 0].round(2), a_["N"][0].round(2), "U0", Sx_["U0"][0, 0].round(3), a_["U0"][0].round(3), "U1", Sx_["U1"][0, 0].round(3), a_["U1"][0].round(3))
            for Sx_, ky in extra0[:6] + extra1[:2]:
                q_ = Sx_["P"].reshape(-1, 3)
                print("  mark", num, len(Sx_["P"]), q_.min(0).round(1), q_.max(0).round(1), "n", Sx_["N"].reshape(-1, 3).mean(0).round(2), "c", Sx_["C"].reshape(-1, 3).mean(0).round(2), ky[0][1][:2])
        sec["marks_tris"] = int(sum(len(s_["P"]) for s_, _ in extra0))
        sec["petal_tris"] = int(sum(len(s_["P"]) for s_, _ in extra1))
        inside0, cut = keep_in_box(inside0, S0, ship_box)
        if cut:
            sec["clamped_tris"] = cut
        t1 = time.time()
        for lod in range(nl):
            if lod <= 1:                                     # LOD 1 draws the LOD 0 shell (same vertices) with less inside
                Sx, kx = S0, order
            else:
                Sx, kk = ship.soup(lod, [epb])
                if Sx is None:
                    Sx, kx = S0, order
                else:
                    kx = order + [k for k in kk if k not in order]
                    Sx["M"] = np.array([kx.index(k) for k in kk])[Sx["M"]]
            if lod <= 1:
                sh, lip = sh0, lip0
            else:                                            # LOD 2: the intact LOD 2 clipped (no refinement), no lips
                sh, lip = bld.shell({k: v.copy() for k, v in Sx.items()}, B, None, guard)
                sh, lip = drop_small(sh, 0.8), None
            ins = inside0 if lod == 0 else [(n, p) for n, p in inside0 if n in ("crater", "bulkhead")] if lod == 1 else inside2
            if lip is not None:
                ins = ins + [("lip", lip)]
            cnt = {"shell": int(len(sh["P"]))}
            for n, p in ins:
                cnt[n] = cnt.get(n, 0) + int(len(p["P"]))
            sec["lods"].append(cnt)
            for mi, key in enumerate(kx):
                if key not in mats:
                    mats.append(key)
                gi = mats.index(key)
                sel = sh["M"] == mi
                lst = per_lod[lod].setdefault(gi, [])
                if sel.any():
                    lst.append(("shell", rob, {k: v[sel] for k, v in sh.items()}))
            if ins:
                gi = mats.index(order[0])
                for n, p in ins:
                    per_lod[lod].setdefault(gi, []).append((n, rob, p))
            for Sx_, ky in (extra0 + extra1 if lod == 0 else extra1 if lod == 1 else []):
                for key in dict.fromkeys(ky):
                    sel = np.array([k_ == key for k_ in ky])
                    if key not in mats:
                        mats.append(key)
                    gi = mats.index(key)
                    per_lod[lod].setdefault(gi, []).append(("marks", rob, {k: v[sel] for k, v in Sx_.items() if k != "M"}))
                    cnt["marks"] = cnt.get("marks", 0) + int(sel.sum())
        rep["sections"].append(sec)
        done_bones.append(rob)
        log("section %02d %-6s %-28s ep %5d stock wreck %5d -> LOD tris %s  %s  (inside %.0f s, shells %.0f s)" % (num, kind, ship.short[rob], len(S0["P"]), nstock, [sum(c.values()) for c in sec["lods"]], sec["lods"][0], t1 - t0, time.time() - t1))
    if not done_bones:
        return None
    write(ship, dst, mats, per_lod, done_bones, fmt0, tr0, bld.sgn, rep, log)
    if report:
        json.dump(rep, open(report, "w"), indent=1)
    if blend:
        to_blend(per_lod, blend)
    return rep


def patch_guard(S0, nz):
    """keep a plating ring along the outline of a thin hull patch (the hull around it belongs to another node)"""
    paint = S0["M"] == 0
    P = S0["P"][paint]
    ek = {}
    for t in P:
        for i in range(3):
            a, b = t[i], t[(i + 1) % 3]
            k = tuple(sorted([tuple(np.round(a, 3)), tuple(np.round(b, 3))]))
            ek[k] = ek.get(k, 0) + 1
    E = np.array([k for k, v in ek.items() if v == 1])
    if not len(E):
        return None
    A, Bq = E[:, 0], E[:, 1]

    def dist(p):
        d = np.full(len(p), np.inf)
        for i in range(0, len(A), 64):
            a, b = A[i:i + 64], Bq[i:i + 64]
            ab = b - a
            t = np.clip(((p[:, None] - a[None]) * ab[None]).sum(-1) / np.maximum((ab * ab).sum(-1), 1e-12)[None], 0, 1)
            q = a[None] + t[..., None] * ab[None]
            d = np.minimum(d, np.linalg.norm(p[:, None] - q, axis=-1).min(1))
        return d

    def g(p):
        return 0.35 + 0.35 * (nz.fbm(p * 1.1 + 13, 3) + 0.5) - dist(p)
    g.dist = dist
    return g


def requant(d, add, fmt, toward=None):
    """stream rows = existing raw rows + new attribute rows; the stream transform is kept (existing rows stay
    byte-identical) unless the new values need a wider range, then every row is encoded again"""
    ms, dt = mmodio.stream_layout(fmt)
    tr = d["tr"].copy()
    grow = False
    su = 0
    for j, m in enumerate(ms):
        key, kind = m[1], m[2] or "c"
        if key == "u":
            key = "u%d" % su
            su += 1
        if kind != "ssn" or key not in add:
            continue
        nc = min(add[key].shape[1], dt["e%d" % j].shape[0])
        lo_, hi_ = tr[j, 1, :nc] - np.abs(tr[j, 0, :nc]), tr[j, 1, :nc] + np.abs(tr[j, 0, :nc])
        if (add[key][:, :nc].min(0) < lo_ - 1e-6).any() or (add[key][:, :nc].max(0) > hi_ + 1e-6).any():
            grow = True
            if os.environ.get("DMG_DEBUG"):
                print("  grow", key, "range", lo_.round(3), hi_.round(3), "new", add[key][:, :nc].min(0).round(3), add[key][:, :nc].max(0).round(3))
    def enc(vals, tr_, tw=None):
        out = np.zeros(len(vals["p"]), dt)
        su_ = 0
        for j, m in enumerate(ms):
            e = "e%d" % j
            key, kind = m[1], m[2] or "c"
            if key == "u":
                key = "u%d" % su_
                su_ += 1
            n_ = dt[e].shape[0]
            if m[4]:
                v = np.c_[vals["c"][:, :3], np.ones(len(vals["c"]))]
                sc = np.where(tr_[j, 0] == 0, 1, tr_[j, 0])
                out[e] = np.round(np.clip(((v - tr_[j, 1]) / sc)[:, [2, 1, 0, 3]], 0, 1) * 255)
                continue
            v = vals[key]
            nc = min(v.shape[1], n_)
            sc = np.where(tr_[j, 0, :nc] == 0, 1, tr_[j, 0, :nc])
            x = (v[:, :nc] - tr_[j, 1, :nc]) / sc
            if kind == "ssn" and key == "p" and tw is not None:
                # round each coordinate toward the mesh sphere's centre: no vertex ends up farther out than its value
                xs = np.clip(x, -1, 1) * 32767
                xt = (tw[:, :nc] - tr_[j, 1, :nc]) / sc * 32767
                out[e][:, :nc] = np.clip(np.where(xt < xs, np.floor(xs + 1e-9), np.ceil(xs - 1e-9)), -32767, 32767)
                if n_ > nc:
                    out[e][:, nc:] = 32767
                continue
            if kind == "ssn":
                out[e][:, :nc] = np.round(np.clip(x, -1, 1) * 32767)
                if n_ > nc:
                    out[e][:, nc:] = 32767 if key == "p" else 0
            elif kind == "ubn":
                out[e][:, :nc] = np.round(np.clip(x, 0, 1) * 255)
                if n_ > nc:
                    out[e][:, nc:] = 255
            else:
                out[e][:, :nc] = x
        return out
    nold = len(d["raw"])
    if not grow:
        return np.concatenate([d["raw"], enc(add, tr, None if toward is None else toward[nold:])]), tr, False
    old = {k: v for k, v in d["at"].items()}
    allv = {}
    for k in add:
        o = old.get(k, np.zeros((len(d["raw"]), add[k].shape[1])))[:, :add[k].shape[1]]
        allv[k] = np.concatenate([o, add[k]])
    su = 0
    for j, m in enumerate(ms):
        key, kind = m[1], m[2] or "c"
        if key == "u":
            key = "u%d" % su
            su += 1
        if kind != "ssn" or key not in allv:
            continue
        nc = min(allv[key].shape[1], dt["e%d" % j].shape[0])
        lo_, hi_ = allv[key][:, :nc].min(0), allv[key][:, :nc].max(0)
        tr[j, 0, :nc] = np.maximum((hi_ - lo_) / 2, 1e-4) * 1.0005
        tr[j, 1, :nc] = (hi_ + lo_) / 2
    return enc(allv, tr, toward), tr, True


def write(ship, dst, mats, per_lod, done_bones, fmt, tr0, sgn, rep, log):
    import copy
    m, mesh = ship.m, ship.mesh
    nl = len(per_lod)
    # template subset (LOD 0) and target stream per material: the stream of that material, while it has room
    tmpl = {}
    for k in range(ship.lods[0][2], ship.lods[0][3] + 1):
        key = ship.mat_key(k)
        if key in mats:
            tmpl.setdefault(mats.index(key), k)
    # one welded vertex block per material, shared by its LODs
    blocks = {}
    for gi in sorted(set(g for lod in range(nl) for g in per_lod[lod])):
        S, lodtag = {k: [] for k in ("P", "N", "U0", "U1", "C", "B")}, []
        for lod in range(nl):
            for _, bone, p in per_lod[lod].get(gi, []):
                inb = np.ones(len(p["P"]), bool)
                if ship.sph_c is not None:
                    inb = (np.linalg.norm(p["P"] - ship.sph_c, axis=2) <= ship.sph_R).all(1)
                    rep["outside_sphere_dropped"] = rep.get("outside_sphere_dropped", 0) + int((~inb).sum())
                if not inb.any():
                    continue
                for k in ("P", "N", "U0", "U1", "C"):
                    S[k].append(p[k][inb])
                S["B"].append(np.full((int(inb.sum()), 3, 1), float(bone)))
                lodtag.append(np.full(int(inb.sum()), lod))
        if not lodtag:
            continue
        if os.environ.get("DMG_DEBUG"):
            for lod in range(nl):
                for nm, bone, p in per_lod[lod].get(gi, []):
                    q = p["P"].reshape(-1, 3)
                    print("  block", gi, mats[gi][1][:1], "lod", lod, nm, ship.short[bone], "y", q[:, 1].min().round(2), "x", np.abs(q[:, 0]).max().round(2), "z", q[:, 2].min().round(1), q[:, 2].max().round(1), "v0", p["U0"][..., 1].min().round(3), p["U0"][..., 1].max().round(3))
        S = {k: np.concatenate(v) for k, v in S.items()}
        lodtag = np.concatenate(lodtag)
        Aall = np.concatenate([S[k].reshape(-1, S[k].shape[2]) for k in ("P", "N", "U0", "U1", "C", "B")], 1)
        q = np.round(Aall * 4096).astype(np.int64)
        _, first, inv = np.unique(q, axis=0, return_index=True, return_inverse=True)
        T = inv.reshape(-1, 3)
        P3 = S["P"]
        area = np.linalg.norm(np.cross(P3[:, 1] - P3[:, 0], P3[:, 2] - P3[:, 0]), axis=1)
        ok = (area > 1e-8) & (T[:, 0] != T[:, 1]) & (T[:, 1] != T[:, 2]) & (T[:, 0] != T[:, 2])
        blocks[gi] = (Aall[first], {lod: T[ok & (lodtag == lod)] for lod in range(nl)})
    # stock wreck rows of the rebuilt sections: drop the rows no remaining triangle uses (streams 2 / 4 get room)
    keep_rows = {}
    for si, d in enumerate(ship.dec):
        used = np.zeros(len(d["raw"]), bool)
        for k, s in enumerate(ship.subs):
            if s["stream"] != si:
                continue
            T = ship.tris(k)
            T = T[~np.isin(d["bone"][T[:, 0]], done_bones)]
            used[T.ravel()] = True
            if not len(T):
                used[s["v0"]] = True
        if not used.all() and any(ship.subs[tmpl[g]]["stream"] == si for g in tmpl if g in blocks):
            keep_rows[si] = used
    remap = {}
    for si, used in keep_rows.items():
        mp = np.full(len(used), -1)
        mp[used] = np.arange(used.sum())
        remap[si] = mp
        d = ship.dec[si]
        ship.dec[si] = dict(d, raw=d["raw"][used], at={k: v[used] for k, v in d["at"].items()}, bone=d["bone"][used], bone_orig=d["bone"])
        log("stream %d: %d stock wreck rows dropped" % (si, (~used).sum()))
    # place blocks: own stream first, a new stream (if the mesh has < 6) for what does not fit
    count = {i: len(d["raw"]) for i, d in enumerate(ship.dec)}
    place, add = {}, {}
    new_stream = None
    for gi, (V, _) in sorted(blocks.items(), key=lambda kv: -len(kv[1][0])):
        si = ship.subs[tmpl[gi]]["stream"]
        if ship.dec[si]["fmt"] != fmt or count[si] + len(V) > 65535:   # another stream of the same format with room, else a new one
            si = next((j for j in range(len(ship.dec)) if ship.dec[j]["fmt"] == fmt and count[j] + len(V) <= 65535), si)
        if ship.dec[si]["fmt"] != fmt or count[si] + len(V) > 65535:
            if new_stream is None:
                if len(ship.st) >= 6:
                    raise SystemExit("material %s: %d vertices do not fit stream %d (%d) and the mesh has 6 streams" % (mats[gi][1][:1], len(V), si, count[si]))
                new_stream = len(ship.st)
                count[new_stream] = 0
            si = new_stream
            if count[si] + len(V) > 65535:
                raise SystemExit("new stream would have %d vertices (> 65535)" % (count[si] + len(V)))
        place[gi] = (si, count[si])
        add.setdefault(si, []).append(V)
        count[si] += len(V)
    for si in set(getattr(ship, "rebound_streams", set())) | set(keep_rows):   # compacted or rebound: rows rewritten
        add.setdefault(si, [])
    # encode the touched streams
    new_chunks = {}
    for si, Vs in add.items():
        if not Vs:                                             # only rebound bones: the rows as they are now
            d = ship.dec[si]
            new_chunks[si] = (mmodio.Chunk("VertexStream", data=s32(len(d["raw"])) + s32(len(d["fmt"])) + d["fmt"].encode() + d["raw"].tobytes()),
                              mmodio.Chunk("CompressedVertexFormatData", data=d["tr"].astype("<f4").tobytes()))
            continue
        V = np.concatenate(Vs)
        P, N, U0, U1, C, Bn = V[:, 0:3].copy(), V[:, 3:6].copy(), V[:, 6:8], V[:, 8:10], V[:, 10:13], V[:, 13].astype(int)
        for b in np.unique(Bn):
            s = Bn == b
            P[s] = mmodio.xf(P[s], np.linalg.inv(ship.W[b]))[:, :3]
            N[s] = N[s] @ ship.W[b][:3, :3].T
        N = N / np.maximum(np.linalg.norm(N, axis=1, keepdims=True), 1e-9)
        vals = dict(p=P, n=N, u0=U0, u1=U1, c=C, i=Bn[:, None].astype(float))
        if si < len(ship.st):
            tw = None
            if ship.sph_c is not None:
                d_ = ship.dec[si]
                rows_b = np.concatenate([d_["bone"], Bn])
                tw = np.zeros((len(rows_b), 3))
                for b in np.unique(rows_b):
                    s = rows_b == b
                    wb = ship.W[b] if b < len(ship.W) else np.eye(4)
                    tw[s] = mmodio.xf(ship.sph_c[None], np.linalg.inv(wb))[:, :3]
            raw, tr, grew = requant(ship.dec[si], vals, ship.dec[si]["fmt"], tw)
            log("stream %d: %d + %d vertices%s" % (si, len(ship.dec[si]["raw"]), len(V), ", range widened (all rows encoded again)" if grew else ""))
        else:
            raw, tr = encode(vals, fmt, tr0)
            log("stream %d (new): %d vertices" % (si, len(V)))
        f_ = ship.dec[si]["fmt"] if si < len(ship.st) else fmt
        new_chunks[si] = (mmodio.Chunk("VertexStream", data=s32(len(raw)) + s32(len(f_)) + f_.encode() + raw.tobytes()),
                          mmodio.Chunk("CompressedVertexFormatData", data=tr.astype("<f4").tobytes()))
        rep.setdefault("streams", {})[str(si)] = [len(ship.dec[si]["raw"]) if si < len(ship.st) else 0, int(len(raw))]
    # ---- subsets: stock ones without the rebuilt wreck triangles + new ones at the end of each LOD
    NS, OUTI, PH = [], [], []
    ni = 0
    newtris = [0] * nl
    for li, (a, b, f, l) in enumerate(ship.lods):
        first = len(NS)
        for k in range(f, l + 1):
            s = ship.subs[k]
            T = ship.tris(k)
            bone = ship.dec[s["stream"]].get("bone_orig", ship.dec[s["stream"]]["bone"])
            T = T[~np.isin(bone[T[:, 0]], done_bones)]
            if s["stream"] in remap:
                T = remap[s["stream"]][T]
            if s["stream"] in remap:
                v0_ = int(remap[s["stream"]][s["v0"]]) if remap[s["stream"]][s["v0"]] >= 0 else 0
                s = dict(s, v0=v0_)
            c = copy.deepcopy(s["chunk"])
            hb = bytearray(c.head)
            prim = struct.unpack_from("<I", hb, 0)[0]
            v0, vc = (int(T.min()), int(T.max() - T.min() + 1)) if len(T) else (s["v0"], 1)
            struct.pack_into("<5I", hb, 0, prim, v0, vc, ni, len(T))
            c.head = bytes(hb)
            NS.append(c)
            OUTI.append(T.ravel())
            ni += T.size
        if li < nl:
            for gi in sorted(blocks):
                T = blocks[gi][1][li]
                if not len(T):
                    continue
                si, base = place[gi]
                T = T + base
                tk = next((k for k in range(f, l + 1) if ship.mat_key(k) == mats[gi]), tmpl.get(gi))
                c = copy.deepcopy(ship.subs[tk]["chunk"])
                hb = bytearray(c.head)
                prim = struct.unpack_from("<I", hb, 0)[0]
                struct.pack_into("<5I", hb, 0, prim, int(T.min()), int(T.max() - T.min() + 1), ni, len(T))
                c.head = bytes(hb)
                for kk in c.kids:
                    if kk.name.lower() == "vertexstreamindex":
                        kk.data = s32(si)
                NS.append(c)
                OUTI.append(T.ravel())
                ni += T.size
                newtris[li] += len(T)
        PH.append((a, b, first, len(NS) - 1))
    allI = np.concatenate(OUTI).astype(np.int64)
    if allI.max() > 65535:
        raise SystemExit("index > 65535")
    out, done, si = [], set(), -1
    kids = mesh.kids
    last_stream = max(i for i, c in enumerate(kids) if c.name.lower() in ("vertexstream", "compressedvertexformatdata"))
    for i, kk in enumerate(kids):
        nme = kk.name.lower()
        if nme == "vertexstream":
            si += 1
            out.append(new_chunks[si][0] if si in new_chunks else kk)
        elif nme == "compressedvertexformatdata":
            out.append(new_chunks[si][1] if si in new_chunks else kk)
        elif nme == "indices":
            out.append(mmodio.Chunk("Indices", data=s32(len(allI)) + s32(101) + allI.astype("<u2").tobytes()))
        elif nme == "subset":
            if "s" not in done:
                out += NS
                done.add("s")
        elif nme == "lodphases":
            out.append(mmodio.Chunk("LODPhases", data=s32(len(PH)) + b"".join(struct.pack("<ffII", *p) for p in PH)))
        else:
            out.append(kk)
        if i == last_stream and new_stream is not None:
            out += list(new_chunks[new_stream])
    mesh.kids = out
    # stock separate meshes on rebuilt wreck nodes (glass panes of the old wreck): emptied to zero-area triangles
    for it in m.items:
        if it["name"].split(":")[-1] in [ship.short[b] for b in done_bones]:
            for r in it["res"]:
                c = m.resources[r]
                if c.name.lower() == "mesh" and c.kids:
                    ic = c.one("Indices")
                    if ic is None:
                        continue
                    cnt, code = struct.unpack_from("<II", ic.data)
                    a = np.frombuffer(ic.data, "<u2" if code == 101 else "<u4", count=cnt, offset=8).copy()
                    for s in mmodio.mesh_parts(c)[2]:
                        a[s["i0"]:s["i0"] + 3 * s["tc"]] = s["v0"]
                    ic.data = ic.data[:8] + a.tobytes()
                    rep.setdefault("emptied_meshes", []).append([it["name"], r])
    mmodio.save(dst, m.root)
    grown = grow_spheres(dst)
    if grown:
        rep["spheres_grown"] = grown
        log("node spheres grown to hold the mesh: %s" % grown)
    rep["lod_tris_new"] = newtris
    log("wrote %s: new wreck tris per LOD %s, streams %s" % (dst, newtris, rep.get("streams")))


def grow_spheres(path):
    """re-encoding a stream (range widened) moves every vertex by up to half a quantum: a node sphere that was exactly
    tight may then miss by millimetres. Grow such spheres the way the bounds writer (tools/mod/bounds) does."""
    sys.path.insert(0, os.path.join(REPO, "tools", "mod", "bounds"))
    try:
        import node_bounds
        from hierarchy import mm
    except Exception as e:                                       # Windows-only helpers (ctypes.windll): skip elsewhere
        print("note: node spheres not checked (%s)" % e)
        return []
    root, raw = mm.load(path)
    rows = node_bounds.measure_nodes(root, "ships/x")[0]
    if not rows:
        return []
    for i, _, _, radius, _ in rows:
        s = root.one("Hierarchy").kids[i].one("BoundingSphere")
        s.data = s.data[:12] + struct.pack("<f", radius)
    out = mm.ser([root])
    assert len(out) == len(raw)
    with open(path, "wb") as f:
        f.write(out)
    return [[n, round(a, 3), round(b, 3)] for _, n, a, b, _ in rows]


def to_blend(per_lod, path):
    try:
        import bpy
    except ImportError:
        print("--blend needs Blender (blender -b -P dmgparts.py -- ...)")
        return
    for gi, parts in per_lod[0].items():
        for n, b, p in parts:
            P = p["P"].reshape(-1, 3)
            F = np.arange(len(P)).reshape(-1, 3)
            me = bpy.data.meshes.new("%s_%d_%d" % (n, b, gi))
            me.from_pydata(np.c_[P[:, 0], P[:, 2], P[:, 1]].tolist(), [], F[:, ::-1].tolist())
            col = me.color_attributes.new("soot", "FLOAT_COLOR", "CORNER")
            col.data.foreach_set("color", np.c_[p["C"].reshape(-1, 3), np.ones(len(P))].ravel())
            ob = bpy.data.objects.new(me.name, me)
            bpy.context.scene.collection.objects.link(ob)
    bpy.ops.wm.save_as_mainfile(filepath=os.path.abspath(path))
    print("wrote", path)


def main(argv):
    a = [x for x in argv]
    if "--" in a:
        a = a[a.index("--") + 1:]
    opt = lambda k, d=None: a[a.index(k) + 1] if k in a else d
    pos = [x for i, x in enumerate(a) if not x.startswith("--") and (i == 0 or not a[i - 1].startswith("--"))]
    if len(pos) < 2:
        print(__doc__)
        return 2
    only = [int(x) for x in opt("--only").split(",")] if opt("--only") else None
    rep = build(pos[0], pos[1], texdir=opt("--tex"), seed=int(opt("--seed", 7)), only=only, report=opt("--report"), blend=opt("--blend"))
    return 0 if rep else 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
