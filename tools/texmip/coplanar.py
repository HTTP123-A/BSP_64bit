r"""coplanar.py - overlapping coplanar faces in an MMOD (z-fighting: two surfaces in one plane flicker as the camera moves).
  python -B coplanar.py model.mmod [...] [--eps 0.004] [--json]
What is compared: the triangles drawn together at LOD 0 (first LOD phase of each mesh, items without LOD phases), world space (item matrices).
Left out: damage-state items (':...roncs...' = wreck, texture destroyed.dds), far-LOD items (':LOD4', ':layer'), water effects (waterflow*.mshd).
A hit: two triangles facing the same way (normals within 2 degrees), the second one's corners within eps of the first one's plane, not the
same triangle (vertices not identical), and their overlap (in that plane) >= 0.0025 m2 and >= 10 % of the smaller one.
Identical triangles (same three corners) are counted apart ('dup'): both get the same depth, the later draw wins every frame (no flicker)."""
import argparse, json, os, sys
import numpy as np
HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.dirname(os.path.dirname(HERE))
sys.path.insert(0, os.path.join(REPO, 'tools', 'mod', 'validate'))
import mmodio

SKIP_ITEM = ('roncs', 'mast-fizika', '-fizika_', ':fizika', ':lod4', ':lod 4', ':layer', 'waterflow', 'waterdistortion')


def triangles(path):
    """(tris n x 3 x 3, owner list (item, subset, texture)) of what is drawn at LOD 0"""
    m = mmodio.Model(path); tris, own = [], []
    for ii, it in enumerate(m.items):
        nm = it.get('name', '').lower()
        if any(k in nm for k in SKIP_ITEM): continue
        for r in it['res']:
            c = m.resources[r]
            if c.name.lower() not in ('mesh', 'matrixindexedmesh'): continue
            st, idx, subs, lods, wm = mmodio.mesh_parts(c)
            use = range(lods[0][2], lods[0][3] + 1) if lods else range(len(subs))
            for si in use:
                if si >= len(subs): continue
                s = subs[si]
                if 'waterflow' in s['shader'].lower(): continue
                tex = s['tex'][0][1] if s['tex'] else ''
                if tex.lower() == 'destroyed.dds': continue
                if s['tc'] == 0 or s['stream'] >= len(st): continue
                _, a, _, _ = mmodio.decode_stream(*st[s['stream']])
                P = mmodio.xf(a['p'][:, :3], it['w'])[:, :3]
                T = idx[s['i0']:s['i0'] + 3 * s['tc']].astype(np.int64).reshape(-1, 3) + (0 if s['v0'] == 0 else 0)
                T = T[(T < len(P)).all(1)]
                tris.append(P[T]); own += [(it.get('name', '?'), si, tex)] * len(T)
    return (np.concatenate(tris) if tris else np.zeros((0, 3, 3))), own


def _clip(poly, a, b):
    """Sutherland-Hodgman: keep the part of poly left of edge a->b (2D, counter-clockwise clip polygon)"""
    out = []
    def side(p): return (b[0] - a[0]) * (p[1] - a[1]) - (b[1] - a[1]) * (p[0] - a[0])
    for i in range(len(poly)):
        p, q = poly[i], poly[(i + 1) % len(poly)]; sp, sq = side(p), side(q)
        if sp >= 0: out.append(p)
        if (sp >= 0) != (sq >= 0):
            t = sp / (sp - sq); out.append((p[0] + t * (q[0] - p[0]), p[1] + t * (q[1] - p[1])))
    return out


def _area(poly):
    return 0.5 * abs(sum(poly[i][0] * poly[(i + 1) % len(poly)][1] - poly[(i + 1) % len(poly)][0] * poly[i][1] for i in range(len(poly)))) if len(poly) >= 3 else 0.0


def overlap(t1, t2, n):
    """area of the overlap of two (near-)coplanar triangles, projected on the plane with normal n"""
    u = np.cross(n, [1, 0, 0] if abs(n[0]) < 0.9 else [0, 1, 0]); u /= np.linalg.norm(u); v = np.cross(n, u)
    a = [(float(p @ u), float(p @ v)) for p in t1]; b = [(float(p @ u), float(p @ v)) for p in t2]
    if _area(a) == 0 or _area(b) == 0: return 0.0
    def ccw(p): return p if (p[1][0] - p[0][0]) * (p[2][1] - p[0][1]) - (p[1][1] - p[0][1]) * (p[2][0] - p[0][0]) > 0 else p[::-1]
    a, b = ccw(a), ccw(b); poly = a
    for i in range(3):
        poly = _clip(poly, b[i], b[(i + 1) % 3])
        if not poly: return 0.0
    return _area(poly)


def find(tris, own, eps=0.004, cos=0.99939, min_area=0.0025, min_frac=0.10, cell=1.0, limit=200000):
    """pairs of overlapping coplanar triangles -> list of dicts; dup = number of identical triangle pairs (not flicker)"""
    if not len(tris): return [], 0
    e1, e2 = tris[:, 1] - tris[:, 0], tris[:, 2] - tris[:, 0]; cr = np.cross(e1, e2); ar = np.linalg.norm(cr, axis=1) / 2
    ok = ar > 1e-6; nrm = np.zeros_like(cr); nrm[ok] = cr[ok] / (2 * ar[ok, None]); d = (nrm * tris[:, 0]).sum(1)
    lo, hi = tris.min(1), tris.max(1); grid = {}
    for i in np.nonzero(ok)[0]:
        a, b = np.floor(lo[i] / cell).astype(int), np.floor(hi[i] / cell).astype(int)
        if np.prod(b - a + 1) > 4096: continue                             # a huge triangle (water plane): left out
        for x in range(a[0], b[0] + 1):
            for y in range(a[1], b[1] + 1):
                for z in range(a[2], b[2] + 1): grid.setdefault((x, y, z), []).append(i)
    pairs = []
    for ids in grid.values():
        if len(ids) < 2: continue
        ids = np.array(ids); N = nrm[ids]
        a, b = np.nonzero(np.triu(N @ N.T > cos, 1))
        if len(a): pairs.append(np.stack([ids[a], ids[b]], 1))
    if not pairs: return [], 0
    P = np.unique(np.sort(np.concatenate(pairs), 1), axis=0); i, j = P[:, 0], P[:, 1]
    dist = np.abs(np.einsum('nkc,nc->nk', tris[j], nrm[i]) - d[i, None]).max(1)          # corners of j off the plane of i
    box = ((hi[i] >= lo[j] - eps) & (hi[j] >= lo[i] - eps)).all(1)
    P = P[(dist <= eps) & box]; hits, dup = [], 0
    for i, j in P:
        if np.allclose(np.sort(tris[i].round(5), 0), np.sort(tris[j].round(5), 0)): dup += 1; continue
        ov = overlap(tris[i], tris[j], nrm[i])
        if ov >= min_area and ov >= min_frac * min(ar[i], ar[j]):
            sep = float(np.abs(tris[j] @ nrm[i] - d[i]).max())
            hits.append(dict(a=own[i], b=own[j], area=round(ov, 4), sep=round(sep, 5), at=[round(float(x), 2) for x in tris[i].mean(0)]))
            if len(hits) >= limit: break
    return hits, dup


def summary(hits):
    """per pair of (item, texture) owners: count and area"""
    agg = {}
    for h in hits:
        k = tuple(sorted([(h['a'][0], h['a'][2]), (h['b'][0], h['b'][2])]))
        c = agg.setdefault(k, [0, 0.0, 9.0]); c[0] += 1; c[1] += h['area']; c[2] = min(c[2], h['sep'])
    return sorted(([k, v[0], round(v[1], 3), v[2]] for k, v in agg.items()), key=lambda r: -r[2])


def main():
    ap = argparse.ArgumentParser(); ap.add_argument('mmod', nargs='+'); ap.add_argument('--eps', type=float, default=0.004); ap.add_argument('--json', action='store_true')
    a = ap.parse_args(); rc = 0; out = {}
    for p in a.mmod:
        t, o = triangles(p); hits, dup = find(t, o, a.eps); s = summary(hits); out[p] = dict(tris=len(t), hits=len(hits), dup=dup, area=round(sum(h['area'] for h in hits), 3), groups=s[:20])
        if not a.json:
            print('%s: %d triangles, %d overlapping coplanar pairs (%.3f m2), %d identical pairs' % (p, len(t), len(hits), out[p]['area'], dup))
            for k, n, ar, sep in s[:12]: print('   %5d pairs %8.3f m2 sep>=%.4f  %s  <->  %s' % (n, ar, sep, '%s [%s]' % k[0], '%s [%s]' % k[1]))
        rc |= bool(hits)
    if a.json: print(json.dumps(out, indent=1))
    return rc


if __name__ == '__main__':
    sys.exit(main())
