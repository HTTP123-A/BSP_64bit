"""v5 mesh check of a rebuilt vehicle, EVERY drawn LOD and the far items (v1-v4 checks and sheets looked at LOD0 only, so the shipped v3 LOD1
with 26-62 % of its body area sampling foreign atlas islands - the "torn shards" the owner saw at 11 m - passed them all).
  python -B check_lod5.py --mmod X.mmod --tex DIR [--plants]     one file: exit 0 PASS / 1 FAIL
  python -B check_lod5.py --selftest [--dir OVERLAY]             every vehicle of an overlay (models/vehicles + models/textures) + all plants
  imported by check2.py: checks(u, P, T), plants(u, P, T)
Only SU_ subsets are measured (crew and kept stock guns are the game's own). Atlas rows < 0.875 = Tripo body, the swatch strip below = procedural
parts, swatch u 0.625-0.75 = decals / stars.
  (a) torn UV      body triangles with UV density > 4 x LOD0's median and a UV edge > 0.03: area share < TORN
  (b) colour       texture colour on the LOD's body surface against the nearest LOD0 surface: share of samples off by > 25/255 < COLOUR
  (c) spikes       blade = body triangle with an edge > 12 cm, aspect > 12, both long edges folded > 50 deg away (or open), ending in a free point > 5 cm off all other faces: length sum per LOD < BLADE m;
                   stand-off = share of the LOD's body surface further than 6 cm (far LOD2: 15 cm) from the LOD0 surface < OFF
  (e) far item     a ':lod 4' / ':Layer4' child item is drawn by the game at every distance on top of the main item: its surface must be < 1 cm2 (the shards of the
                   owner's picture were v3's LOD2 in this item; seen in game 24.12 on the A40)
  (f) see-through  five orthographic views with back faces culled as in the game: area LOD0 covers and the LOD does not (nothing within 4 cm), % of LOD0's < HOLE
                   (v1-v4 left the hull plate behind the tracks out of LOD2)
  (d) decals       share of the decal surface that is outermost (no body surface up to 30 cm above it) > DECAL, and every side that has a decal on LOD0 has it
"""
import os, sys, argparse, numpy as np
os.environ.setdefault('OPENBLAS_NUM_THREADS', '1')
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import mmodio
from PIL import Image, ImageDraw, ImageFilter
from scipy.spatial import cKDTree
STRIP = 0.875
LIMITS = dict(TORN=1.0, COLOUR=(0.0, 6.0, 12.0), BLADE=0.2, OFF=(0.0, 1.0, 1.0), DECAL=97.0, HOLE=(0.0, 1.0, 3.0))   # set from the measured table, see README v5
OFFD = (0.06, 0.06, 0.15)

def load(path, tex):
    """[(label, kind, P, N, UV, T)], kind = LOD index 0..2 of the main item, 'far' for the far items (all subsets); + texture"""
    m = mmodio.Model(path); out = []; tn = None
    for it in m.items:
        for r in it['res']:
            c = m.resources[r]
            if c.name.lower() not in ('mesh', 'matrixindexedmesh'): continue
            st, idx, subs, lods, wm = mmodio.mesh_parts(c); far = any(k in it['name'].lower() for k in (':lod 4', ':layer'))
            for li, L in enumerate(lods or [(0, 1, 0, len(subs) - 1)]):
                Ps, Ns, Us, Ts, o = [], [], [], [], 0
                for si in range(L[2], L[3] + 1):
                    s = subs[si]
                    if not far and (not s['tex'] or not s['tex'][0][1].lower().startswith('su_')): continue
                    tn = tn if far else s['tex'][0][1]; _, a, _, _ = mmodio.decode_stream(*st[s['stream']])
                    T = idx[s['i0']:s['i0'] + 3 * s['tc']].reshape(-1, 3).astype(int); k = np.unique(T); rm = np.full(len(a['p']), -1); rm[k] = np.arange(len(k))
                    Ps.append(mmodio.xf(a['p'][k, :3], it['w'])[:, :3]); Ns.append(a['n'][k, :3]); Us.append(a['u0'][k, :2]); Ts.append(rm[T] + o); o += len(k)
                if Ps: out.append((('far ' + it['name']) if far else 'LOD%d' % li, 'far' if far else min(li, 2), np.vstack(Ps), np.vstack(Ns), np.vstack(Us), np.vstack(Ts)))
    if tn is None: return out, None
    f = next((os.path.join(tex, x) for x in os.listdir(tex) if x.lower() == tn.lower()), None)
    if f is None: raise SystemExit('FAIL no texture %s in %s' % (tn, tex))
    im = Image.open(f).convert('RGB'); return out, np.asarray(im.resize((im.width // 4, im.height // 4), Image.BOX)).astype('f4')

GAMETEX = 'C:/BSP/BSP_Source/out/game/models/textures'
def names(path, dirs):
    """texture names of all subsets that the game cannot resolve: no extension, or no such file (any extension) in dirs"""
    m = mmodio.Model(path); have = {os.path.splitext(f.lower())[0] for d in dirs if os.path.isdir(d) for f in os.listdir(d)}; bad = set()
    for c in m.resources:
        if c.name.lower() in ('mesh', 'matrixindexedmesh'):
            for s in mmodio.mesh_parts(c)[2]:
                for _, n in s['tex']:
                    if '.' not in n or (os.path.isdir(GAMETEX) and os.path.splitext(n.lower())[0] not in have): bad.add(n)
    return sorted(bad)
def names_check(path, tex): b = names(path, [tex, GAMETEX]); return ('texture names have an extension and a file (else the part is white in game)', not b, ' '.join(b) or 'all')

def split(L):
    _, _, P, N, U, T = L; v = U[T]; dec = ((v[..., 1] > STRIP) & (v[..., 0] > 0.6255) & (v[..., 0] < 0.7495)).all(1)
    return T[(v[..., 1] < STRIP).any(1)], T[dec]

def area(P, T): return np.linalg.norm(np.cross(P[T[:, 1]] - P[T[:, 0]], P[T[:, 2]] - P[T[:, 0]]), axis=1) / 2

def sample(P, U, T, tex, n, seed=0):
    rng = np.random.default_rng(seed); A = area(P, T); k = rng.choice(len(T), n, p=A / A.sum()); b = rng.dirichlet((1, 1, 1), n)
    p = (P[T[k]] * b[..., None]).sum(1); uv = (U[T[k]] * b[..., None]).sum(1); h, w = tex.shape[:2]
    return p, tex[np.clip((uv[:, 1] * h).astype(int), 0, h - 1), np.clip((uv[:, 0] * w).astype(int), 0, w - 1)]

def torn(P, U, T, med=None):
    """area %, density median (LOD0's median is the reference for every LOD: in v3's LOD1 most triangles are torn, its own median hides them)"""
    A = area(P, T); w = np.stack([np.linalg.norm(P[T[:, i]] - P[T[:, (i + 1) % 3]], axis=1) for i in range(3)], 1)
    e = np.stack([np.linalg.norm(U[T[:, i]] - U[T[:, (i + 1) % 3]], axis=1) for i in range(3)], 1)
    d = (e / np.maximum(w, 1e-6)).max(1); med = med or float(np.median(d)); return 100 * A[(d > 4 * med) & (e.max(1) > 0.03)].sum() / A.sum(), med

def blades(P, T):
    """count, length sum (m) of free-standing spikes"""
    i, l = spikes(P, T); return len(i), float(l.sum())

def spikes(P, T):
    """rows of T that are free-standing spikes, their lengths (post.py removes them after the decimation)"""
    NO = (np.zeros(0, int), np.zeros(0))
    W = np.unique(np.round(P * 2000).astype(np.int64), axis=0, return_inverse=True)[1].ravel()[T]
    ok = (W[:, 0] != W[:, 1]) & (W[:, 1] != W[:, 2]) & (W[:, 0] != W[:, 2]); row = np.where(ok)[0]; T, W = T[ok], W[ok]
    cr = np.cross(P[T[:, 1]] - P[T[:, 0]], P[T[:, 2]] - P[T[:, 0]]); a2 = np.linalg.norm(cr, axis=1); fn = cr / np.maximum(a2, 1e-12)[:, None]
    L = np.stack([np.linalg.norm(P[T[:, i]] - P[T[:, (i + 1) % 3]], axis=1) for i in range(3)], 1); lm = L.max(1); nf = len(T)
    e = np.vstack([W[:, [i, (i + 1) % 3]] for i in range(3)]); e.sort(1); key = e[:, 0] * (W.max() + 1) + e[:, 1]
    fi = np.tile(np.arange(nf), 3); ei = np.repeat(np.arange(3), nf); o = np.argsort(key, kind='stable'); k = key[o]
    best = np.full((nf, 3), -1.0)            # best |cos| to any face sharing the edge (open edge = -1: nothing continues the surface)
    for sh in (1, 2, 3):
        s = np.where(k[sh:] == k[:-sh])[0]; i, j = o[s], o[s + sh]; c = np.abs((fn[fi[i]] * fn[fi[j]]).sum(1))
        np.maximum.at(best, (fi[i], ei[i]), c); np.maximum.at(best, (fi[j], ei[j]), c)
    longe = L > 0.5 * lm[:, None]; fold = np.where(longe, best < np.cos(np.radians(50)), True).all(1)
    m = (lm > 0.12) & (lm ** 2 / np.maximum(a2, 1e-12) > 12) & (a2 > 1e-6) & fold
    if not m.any(): return NO
    # rails, bars and gutters are thin folded triangles too, but they end in a cap or go on; a spike ends in a point: its tip (corner opposite the
    # shortest edge) belongs to blades only and is > 5 cm away from every other face
    nb = np.bincount(W[~m].ravel(), minlength=W.max() + 1); mi = np.where(m)[0]; tip = (L[mi].argmin(1) + 2) % 3; tv = W[mi, tip]; c = nb[tv] == 0; mi, tip = mi[c], tip[c]
    if not len(mi): return NO
    rng = np.random.default_rng(3); O = np.where(~m)[0]; k = rng.choice(O, 120000, p=a2[O] / a2[O].sum()); q = rng.dirichlet((1, 1, 1), 120000)
    d = cKDTree(np.vstack([(P[T[k]] * q[..., None]).sum(1), P[T[O]].reshape(-1, 3)])).query(P[T[mi, tip]])[0]; f = d > 0.05
    return row[mi[f]], lm[mi[f]]

VIEWS = ((0, 1), (0, -1), (1, 1), (2, 1), (2, -1))
def cover(P, N, T, box=None):
    """per view a 1 cm silhouette image of the front faces only"""
    cr = np.cross(P[T[:, 1]] - P[T[:, 0]], P[T[:, 2]] - P[T[:, 0]]); cr *= np.sign(np.median((cr * N[T].mean(1)).sum(1))) or 1; lo, hi = box or (P.min(0) - 0.1, P.max(0) + 0.1); out = []
    for a, s in VIEWS:
        o = [x for x in range(3) if x != a]; im = Image.new('L', tuple(int(np.ceil((hi[x] - lo[x]) * 100)) for x in o)); d = ImageDraw.Draw(im)
        for q in ((P[T[cr[:, a] * s > 1e-9]][..., o] - lo[o]) * 100).reshape(-1, 6): d.polygon(q.tolist(), fill=255)
        out.append(im)
    return out, (lo, hi)
def holes(c0, c): return {v: 100 * float(((np.asarray(a) > 0) & (np.asarray(b.filter(ImageFilter.MaxFilter(9))) == 0)).sum() / max(1, (np.asarray(a) > 0).sum())) for v, a, b in zip(VIEWS, c0, c)}

def decals(P, N, T, B):
    """(axis, sign) -> share of the decal area that is outermost. B = body triangles"""
    if not len(T): return {}
    n = N[T].mean(1); ax = np.abs(n).argmax(1); sg = np.sign(n[np.arange(len(T)), ax]).astype(int); out = {}; A = area(P, T); rng = np.random.default_rng(2)
    for a in range(3):
        for s in (-1, 1):
            k = np.where((ax == a) & (sg == s))[0]
            if not len(k) or A[k].sum() < 1e-3: continue
            q = rng.choice(k, 500, p=A[k] / A[k].sum()); b = rng.dirichlet((1, 1, 1), 500); p = (P[T[q]] * b[..., None]).sum(1); o = [x for x in range(3) if x != a]
            lo, hi = p[:, o].min(0), p[:, o].max(0); V = P[B]; near = ((V[..., o].max(1) >= lo) & (V[..., o].min(1) <= hi)).all(1); V = V[near]; vis = np.ones(500, bool)
            if len(V):
                v0, v1 = V[:, 1] - V[:, 0], V[:, 2] - V[:, 0]; den = v0[:, o[0]] * v1[:, o[1]] - v1[:, o[0]] * v0[:, o[1]]; g = np.abs(den) > 1e-9; V, v0, v1, den = V[g], v0[g], v1[g], den[g]
                for i, x in enumerate(p):
                    d0, d1 = x[o[0]] - V[:, 0, o[0]], x[o[1]] - V[:, 0, o[1]]; b1 = (d0 * v1[:, o[1]] - v1[:, o[0]] * d1) / den; b2 = (v0[:, o[0]] * d1 - d0 * v0[:, o[1]]) / den
                    h = (b1 >= 0) & (b2 >= 0) & (b1 + b2 <= 1); z = s * (V[h, 0, a] + b1[h] * v0[h, a] + b2[h] * v1[h, a] - x[a]); vis[i] = not ((z > 0.0005) & (z < 0.3)).any()
            out[(a, s)] = 100 * vis.mean()
    return out

def measure(lods, tex, base=None):
    """base = {} is filled with LOD0's row + samples; the plants (LOD0 untouched) reuse it"""
    rows = []; ref = med = None; cov = base.get('cov') if base else None
    for li, L in enumerate(lods):
        if li == 0 and base: rows.append(base['row']); ref, med = base['ref'], base['med']; continue
        lab, kind, P, N, U, T = L
        if kind == 'far': rows.append(dict(lab=lab, kind=kind, tris=len(T), body=0, decals={}, far=1e4 * float(area(P, T).sum()))); continue
        B, D = split(L); r = dict(lab=lab, kind=kind, tris=len(T), body=len(B))
        if cov is None: cov = cover(P, N, T)
        else: h = holes(cov[0], cover(P, N, T, cov[1])[0]); r['hole'] = max(h.values()); r['holev'] = '%s%s' % ((lambda v: ('+' if v[1] > 0 else '-', 'xyz'[v[0]]))(max(h, key=h.get)))
        if len(B):
            r['torn'], med = torn(P, U, B, med); r['blades'], r['blade_m'] = blades(P, B)
            if ref is None: p0, c0 = sample(P, U, B, tex, 250000, 1); ref = (cKDTree(p0), c0)
            else:
                p, c = sample(P, U, B, tex, 20000); d, i = ref[0].query(p, k=8); e = np.abs(c[:, None] - ref[1][i]).mean(2).min(1)
                r['colour'] = 100 * (e > 25).mean(); r['cmean'] = float(e.mean()); r['off'] = 100 * (d[:, 0] > OFFD[kind]).mean(); r['offmax'] = float(d[:, 0].max())
        r['decals'] = decals(P, N, D, B); rows.append(r)
        if li == 0 and base is not None: base.update(row=r, ref=ref, med=med, cov=cov)
    return rows

def judge(rows):
    """[(name, ok, info)]"""
    out = []; X = LIMITS; b = [r for r in rows if r['body']]
    f = lambda k, u='%.2f': ', '.join(('%s ' + u) % (r['lab'], r[k]) for r in b if k in r)
    if b:
        out.append(('every LOD: torn UV area < %.1f %%' % X['TORN'], all(r['torn'] < X['TORN'] for r in b), f('torn')))
        out.append(('every LOD: colour as LOD0 (share off by > 25/255 < %g / %g %%)' % X['COLOUR'][1:], all(r['colour'] < X['COLOUR'][r['kind']] for r in b if 'colour' in r), f('colour')))
        out.append(('every LOD: spike blades < %.1f m (length sum)' % X['BLADE'], all(r['blade_m'] < X['BLADE'] for r in b), ', '.join('%s %d = %.2f m' % (r['lab'], r['blades'], r['blade_m']) for r in b)))
        out.append(('every LOD: surface off LOD0 < %g / %g %%' % X['OFF'][1:], all(r['off'] < X['OFF'][r['kind']] for r in b if 'off' in r), f('off')))
    far = [r for r in rows if r['kind'] == 'far']; rows = [r for r in rows if r['kind'] != 'far']
    if far: out.append(('far item adds nothing (it is drawn on top of every LOD): surface < 1 cm2', all(r['far'] < 1.0 for r in far), ', '.join('%s %d tris %.1f cm2' % (r['lab'], r['tris'], r['far']) for r in far)))
    hr = [r for r in rows if 'hole' in r]
    if hr: out.append(('every LOD: see-through area against LOD0 < %g / %g %%' % X['HOLE'][1:], all(r['hole'] < X['HOLE'][r['kind']] for r in hr), ', '.join('%s %.2f (%s)' % (r['lab'], r['hole'], r['holev']) for r in hr)))
    want = set(rows[0]['decals']) if rows else set()
    if want:
        out.append(('every LOD: decals of LOD0 present and outermost > %g %%' % X['DECAL'], all(set(r['decals']) >= want and min(r['decals'].values()) > X['DECAL'] for r in rows),
                    '; '.join('%s %s' % (r['lab'], ' '.join('%s%s %.0f' % ('+' if s > 0 else '-', 'xyz'[a], v) for (a, s), v in r['decals'].items()) or 'NONE') for r in rows)))
    return out

def planted(lods, name):
    """a copy of the LODs with one fault"""
    if name == 'far': return [lods[0]] + [[x[0], x[1]] + list(lods[2][2:]) for x in lods if x[1] == 'far'][:1]     # the v1-v4 fault: LOD2 in the far item
    L = [list(x) for x in lods]; rng = np.random.default_rng(5); hit = 1 if len(L) > 1 else 0
    lab, kind, P, N, U, T = L[hit]; B, D = split(L[hit]); isb = (U[T][..., 1] < STRIP).any(1); isd = np.zeros(len(T), bool); isd[np.isin(T, np.unique(D)).all(1)] = len(D) > 0
    P, N, U, T = P[T].reshape(-1, 3), N[T].reshape(-1, 3), U[T].reshape(-1, 2).copy(), np.arange(3 * len(T)).reshape(-1, 3)   # unshared corners
    bi = np.where(isb)[0]
    if name == 'torn': k = rng.choice(bi, len(bi) // 12, False); U[T[k, 0]] = U[T[rng.permutation(bi)[:len(k)], 0]]
    if name == 'colour': k = bi[P[T[bi]].mean(1)[:, 2] > np.median(P[T[bi]].mean(1)[:, 2])]; v = T[k].ravel(); U[v, 0] = (U[v, 0] + 0.37) % 1.0; U[v, 1] = STRIP * 0.98 - U[v, 1]
    if name == 'blade':
        A = area(P, T); k = rng.choice(bi, 25, False); c = P[T[k]].mean(1); n = np.cross(P[T[k, 1]] - P[T[k, 0]], P[T[k, 2]] - P[T[k, 0]]); n /= np.maximum(np.linalg.norm(n, axis=1), 1e-9)[:, None]
        t = np.cross(n, [0.3, 0.8, 0.5]); t /= np.linalg.norm(t, axis=1)[:, None]; V = np.stack([c, c + 0.02 * t, c + 0.3 * n], 1).reshape(-1, 3); o = len(P)
        P = np.vstack([P, V]); N = np.vstack([N, np.repeat(t, 3, 0)]); U = np.vstack([U, np.repeat(U[T[k, 0]], 3, 0)]); T = np.vstack([T, np.arange(o, o + 75).reshape(-1, 3)])
    if name == 'off': k = rng.choice(bi, max(3, len(bi) // 25), False); c = P[T[k]].mean(1); P[T[k].ravel()] += np.repeat(c / np.linalg.norm(c, axis=1)[:, None] * 0.3, 3, 0)
    if name == 'buried' and len(D): v = T[isd].ravel(); P[v] -= N[v] * 0.04
    if name == 'hole': z = P[T].mean(1)[:, 2]; m = (P[:, 2].min() + P[:, 2].max()) / 2; T = T[(P[T][..., 2].max(1) < m - 0.15) | (P[T][..., 2].min(1) > m + 0.15)]
    if name == 'missing' and len(D): T = T[~isd]
    L[hit] = [lab, kind, P, N, U, T]; return L
PLANTS = dict(torn='torn UV', colour='colour', blade='blades', off='off LOD0', buried='decals', missing='decals', far='far item', hole='see-through')

def run_plants(lods, tex, base=None):
    if not base: base = {}; measure(lods[:1], tex, base)
    out = []; hasb = any(len(split(x)[0]) for x in lods); hasd = len(split(lods[0])[1]) > 0
    for n, key in PLANTS.items():
        if n == 'far':
            if not any(x[1] == 'far' for x in lods): continue
        elif (key == 'decals' and not hasd) or (key not in ('decals', 'see-through') and not hasb): continue
        # measure only LOD0 + the planted LOD; caught = the check named for this fault fails
        j = judge(measure(planted(lods, n)[:2], tex, base)); f = [x for x in j if not x[1]]; out.append(('lod5 ' + n, any(key in x[0] for x in f), '; '.join('%s: %s' % (x[0], x[2]) for x in f)[:200]))
    return out

def _unit(u):
    from paths5 import OVL
    return load(OVL + 'models/vehicles/%s.mmod' % u, OVL + 'models/textures')
_BASE = {}
def checks(u, P, T): l, t = _unit(u); _BASE[u] = {}; from paths5 import OVL; return judge(measure(l, t, _BASE[u])) + [names_check(OVL + 'models/vehicles/%s.mmod' % u, OVL + 'models/textures')]
V3 = 'D:/BSP_work/models_1222/stock_upgrade/overlay_v3/models/'
def plants(u, P, T):
    l, t = _unit(u); out = run_plants(l, t, _BASE.get(u))
    if os.path.exists(V3 + 'vehicles/%s.mmod' % u) and len(split(l[0])[0]):
        v, x_ = load(V3 + 'vehicles/%s.mmod' % u, V3 + 'textures'); f = [x for x in judge(measure(v[:2] + [q for q in v if q[1] == 'far'], x_)) if not x[1]]
        if u == 'jap_aatruck': b = names_check(V3 + 'vehicles/%s.mmod' % u, V3 + 'textures'); out.append(('lod5 texture name without extension (v3 file)', not b[1], b[2]))
        out.append(('lod5 the shipped v3 mesh', bool(f), '; '.join(x[2] for x in f)[:200]))
    return out

if __name__ == '__main__':
    ap = argparse.ArgumentParser(); ap.add_argument('--mmod'); ap.add_argument('--tex'); ap.add_argument('--plants', action='store_true'); ap.add_argument('--raw', action='store_true')
    ap.add_argument('--selftest', action='store_true'); ap.add_argument('--dir', default='D:/BSP_work/vehtex/overlay_v5'); a = ap.parse_args(); bad = 0
    files = [(a.mmod, a.tex)] if a.mmod else [(os.path.join(a.dir, 'models/vehicles', f), a.dir + '/models/textures') for f in sorted(os.listdir(a.dir + '/models/vehicles')) if f.endswith('.mmod')]
    if not files: raise SystemExit('CHECK_LOD5 FAIL no meshes')
    for f, t in files:
        l, tx = load(f, t); u = os.path.splitext(os.path.basename(f))[0]
        if not l: print('CHECK_LOD5 SKIP %s: no SU_ subset' % u); continue
        base = {}; rows = measure(l, tx, base)
        if a.raw:
            for r in rows: print(u, ' '.join('%s=%s' % (k, ('%.2f' % v) if isinstance(v, float) else v) for k, v in r.items() if k != 'decals'), 'dec', {('+' if s > 0 else '-') + 'xyz'[x]: round(v) for (x, s), v in r['decals'].items()})
            continue
        j = judge(rows) + [names_check(f, t)]; ok = all(x[1] for x in j); bad += not ok
        for x in j: print('%s %s | %s' % ('PASS' if x[1] else 'FAIL', x[0], x[2]))
        if a.selftest or a.plants:
            for n, c, i in run_plants(l, tx, base) + ([p for p in [('the shipped v3 mesh', any(not x[1] for x in judge(measure(*load(V3 + 'vehicles/%s.mmod' % u, V3 + 'textures')))), '')] if len(split(l[0])[0])] if a.selftest and os.path.exists(V3 + 'vehicles/%s.mmod' % u) else []):
                print('PLANT %s -> %s %s' % (n, 'caught' if c else 'NOT CAUGHT', i)); bad += not c
        print('CHECK_LOD5 %s %s' % (u, 'PASS' if ok else 'FAIL'))
    sys.exit(1 if bad else 0)
