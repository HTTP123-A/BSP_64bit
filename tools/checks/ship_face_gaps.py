"""ship_face_gaps.py MODEL.mmod... [--tex DIR] [--detail] [--json OUT] [--selftest]
Surfaces of a model that fight for the same depth: a point on a drawn face has another face, turned the same way, closer behind it than
the depth buffer can tell apart (24 bit, near plane 1 m: step = z*z / 2^24 -> 6 cm at 1 km, 24 cm at 2 km, 54 cm at 3 km).
Every level of detail alone. Counted only where the point is seen from outside (one of 9 rays leaves the ship) and the two colours differ.
Row: model | level | square metres fighting [same plane <=1 cm | from 1 km (<=6 cm) | from 2 km (<=24 cm)] | worst parts."""
import json, math, os, struct, sys
import numpy as np, numba as nb
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'mod', 'validate'))
import mmodio
G, STEP = 0.24, 0.20; BANDS = (0.01, 0.06, 0.24); CONTRAST = 12.0

def rows(M, tex):
    """level -> triangles in ship space: P (n,3,3), UV (n,3,2), texture id, (item, subset, triangle)"""
    lv = {0: [], 1: [], 2: []}; names = []; cache = {}
    for ii, it in enumerate(M.items):
        nm = it['name'].lower()
        if 'fizika' in nm and 'ep_fizika' not in nm: continue                # wreck (roncs_fizika) and debris: hidden until the part breaks
        for r in it['res']:
            c = M.resources[r]
            if c.name.lower() not in ('mesh', 'matrixindexedmesh'): continue
            if r not in cache:
                try: cache[r] = mmodio.mesh_parts(c)
                except Exception: cache[r] = None
            if cache[r] is None: continue
            st, idx, subs, lods, _ = cache[r]; dec = {}
            for si, s in enumerate(subs):
                if s['tc'] == 0: continue
                if s['stream'] not in dec:
                    fmt, a, raw, tr = mmodio.decode_stream(*st[s['stream']]); dec[s['stream']] = a
                a = dec[s['stream']]
                if 'p' not in a: continue
                T = idx[s['i0']:s['i0'] + 3 * s['tc']].astype(np.int64).reshape(-1, 3)      # absolute vertex numbers
                if T.min() < s['v0'] or T.max() >= s['v0'] + s['vc']: raise ValueError(f"{it['name']} subset {si}: vertex numbers {T.min()}..{T.max()} outside {s['v0']}+{s['vc']}")
                P = (np.c_[a['p'][:, :3], np.ones(len(a['p']))] @ it['w'])[:, :3][T]
                N = mmodio.nxf(a['n'][:, :3], it['w'])[T].mean(1) if 'n' in a else np.zeros((len(T), 3))
                UV = (a.get('u0', np.zeros((len(a['p']), 4)))[:, :2])[T]
                t = next((n for k, n in s['tex'] if k == 0), '')
                if t not in names: names.append(t)
                lod = [k for k, (f, e, x, y) in enumerate(lods) if x <= si <= y] if lods else [0, 1, 2]
                if lods and lods[0][0] > 0.5 and len(lods) == 1: lod = []      # the far block model
                for k in lod:
                    if k in lv: lv[k].append((P, UV, N, np.full(len(T), names.index(t)), np.c_[np.full(len(T), ii), np.full(len(T), si), np.arange(len(T))]))
    return {k: [np.concatenate(z) for z in zip(*v)] for k, v in lv.items() if v}, names

@nb.njit(cache=True)
def grid(P, lo, dim, cell, pad):
    n = len(P); tot = 0; out = np.empty(0, np.int32); cnt = np.zeros(dim[0] * dim[1] * dim[2] + 1, np.int64)
    for ps in (0, 1):
        fill = cnt.copy()
        if ps:
            cnt = np.concatenate((np.zeros(1, np.int64), np.cumsum(cnt)[:-1])); out = np.empty(tot, np.int32); fill = cnt.copy()
        tot = 0
        for i in range(n):
            a = [max(0, int((P[i, :, k].min() - pad - lo[k]) / cell)) for k in range(3)]; b = [min(dim[k] - 1, int((P[i, :, k].max() + pad - lo[k]) / cell)) for k in range(3)]
            for x in range(a[0], b[0] + 1):
                for y in range(a[1], b[1] + 1):
                    for z in range(a[2], b[2] + 1):
                        c = (x * dim[1] + y) * dim[2] + z
                        if ps: out[fill[c]] = i; fill[c] += 1
                        else: cnt[c] += 1
                        tot += 1
    return cnt, out

@nb.njit(cache=True)
def hit(P, i, o, d):
    """ray / triangle: distance along d and barycentrics, or t = nan"""
    a = P[i, 0]; e1 = P[i, 1] - a; e2 = P[i, 2] - a
    h = np.cross(d, e2); det = e1[0] * h[0] + e1[1] * h[1] + e1[2] * h[2]
    if abs(det) < 1e-12: return np.nan, 0.0, 0.0
    s = o - a; u = (s[0] * h[0] + s[1] * h[1] + s[2] * h[2]) / det
    if u < -1e-5 or u > 1 + 1e-5: return np.nan, 0.0, 0.0
    q = np.cross(s, e1); v = (d[0] * q[0] + d[1] * q[1] + d[2] * q[2]) / det
    if v < -1e-5 or u + v > 1 + 1e-5: return np.nan, 0.0, 0.0
    return (e2[0] * q[0] + e2[1] * q[1] + e2[2] * q[2]) / det, u, v

@nb.njit(parallel=True, cache=True)
def behind(P, N, S, own, start, tri, lo, dim, cell, g):
    """nearest same-facing triangle at 0..g behind every sample"""
    J = np.full(len(S), -1, np.int64); D = np.full(len(S), np.inf); U = np.zeros((len(S), 2))
    for k in nb.prange(len(S)):
        o = S[k]; n = N[own[k]]; c0 = int((o[0] - lo[0]) / cell); c1 = int((o[1] - lo[1]) / cell); c2 = int((o[2] - lo[2]) / cell)
        c = (c0 * dim[1] + c1) * dim[2] + c2
        for q in range(start[c], start[c + 1] if c + 1 < len(start) else len(tri)):
            j = tri[q]
            if j == own[k] or N[j, 0] * n[0] + N[j, 1] * n[1] + N[j, 2] * n[2] < 0.985: continue
            t, u, v = hit(P, j, o, -n)
            if t == t and t > -2e-3 and t <= g and t < D[k]: D[k] = max(t, 0.0); J[k] = j; U[k, 0] = u; U[k, 1] = v
    return J, D, U

@nb.njit(parallel=True, cache=True)
def seen(P, N, S, own, skip, start, tri, lo, dim, cell, far):
    ok = np.zeros(len(S), nb.boolean)
    for k in nb.prange(len(S)):
        n = N[own[k]]; a = np.array([0.0, 1.0, 0.0]) if abs(n[1]) < 0.9 else np.array([1.0, 0.0, 0.0])
        x = np.cross(a, n); x /= np.sqrt((x * x).sum()); y = np.cross(n, x)
        for r in range(9):
            tilt = 0.0 if r == 0 else (0.7 if r < 5 else 1.2); f = 1.5707963 * r + (0.0 if r < 5 else 0.785)
            d = n + tilt * (np.cos(f) * x + np.sin(f) * y); d /= np.sqrt((d * d).sum()); o = S[k] + n * 0.012; free = True; t0 = 0.0
            if d[1] < -0.35: continue                    # nobody looks up from under the water
            while free and t0 < far:
                p = o + d * t0; c0 = int(np.floor((p[0] - lo[0]) / cell)); c1 = int(np.floor((p[1] - lo[1]) / cell)); c2 = int(np.floor((p[2] - lo[2]) / cell))
                if c0 < 0 or c1 < 0 or c2 < 0 or c0 >= dim[0] or c1 >= dim[1] or c2 >= dim[2]: break
                c = (c0 * dim[1] + c1) * dim[2] + c2
                for q in range(start[c], start[c + 1] if c + 1 < len(start) else len(tri)):
                    j = tri[q]
                    if j == own[k] or j == skip[k]: continue
                    t, u, v = hit(P, j, o, d)
                    if t == t and t > 0.0: free = False; break
                t0 += cell * 0.5
            if free: ok[k] = True; break
    return ok

@nb.njit(parallel=True, cache=True)
def first(P, O, d, start, tri, lo, dim, cell, far):
    n = len(O); T = np.full(n, np.inf); J = np.full(n, -1, np.int64); U = np.zeros((n, 2))
    for k in nb.prange(n):
        t0 = 0.0; o = O[k]
        while t0 < far:
            p = o + d * t0; a = int(np.floor((p[0] - lo[0]) / cell)); b = int(np.floor((p[1] - lo[1]) / cell)); e = int(np.floor((p[2] - lo[2]) / cell))
            if a >= 0 and b >= 0 and e >= 0 and a < dim[0] and b < dim[1] and e < dim[2]:
                q0 = (a * dim[1] + b) * dim[2] + e
                for q in range(start[q0], start[q0 + 1] if q0 + 1 < len(start) else len(tri)):
                    j = tri[q]; e1 = P[j, 1] - P[j, 0]; e2 = P[j, 2] - P[j, 0]; g = np.cross(e1, e2)
                    if g[0] * d[0] + g[1] * d[1] + g[2] * d[2] >= 0: continue            # back face: culled
                    t, u, v = hit(P, j, o, d)
                    if t == t and t > 0 and t < T[k]: T[k] = t; J[k] = j; U[k, 0] = u; U[k, 1] = v
            if T[k] <= t0 - cell: break
            t0 += cell * 0.5
    return T, J, U

def picture(name, tex, cache={}):
    if name not in cache:
        cache[name] = None
        try:
            import dds; from PIL import Image
            im = Image.open(os.path.join(tex, name)).convert('RGB'); im.thumbnail((2048, 2048), Image.BOX); cache[name] = np.asarray(im).astype(np.float32)
        except Exception: pass
    return cache[name]

def colour(ids, uv, names, tex):
    out = np.full((len(ids), 3), np.nan)
    for i in np.unique(ids):
        im = picture(names[i], tex) if tex else None
        if im is None: continue
        m = ids == i; h, w = im.shape[:2]; x = np.floor((uv[m, 0] % 1) * w).astype(int) % w; y = np.floor((uv[m, 1] % 1) * h).astype(int) % h
        out[m] = im[y, x]
    return out

def scan(P, UV, Nv, tid, src, names, tex, g=G):
    n = np.cross(P[:, 1] - P[:, 0], P[:, 2] - P[:, 0]); l = np.linalg.norm(n, axis=1); keep = l > 2e-4
    P, UV, Nv, tid, src, n, l = P[keep], UV[keep], Nv[keep], tid[keep], src[keep], n[keep], l[keep]; N = n / l[:, None]; area = l / 2
    # the drawn side is the winding (back faces are culled); a two-sided model holds a twin of every triangle turned the other way
    cnt = np.clip(np.ceil(area / STEP ** 2), 1, 4000).astype(int); own = np.repeat(np.arange(len(P)), cnt); rng = np.random.default_rng(7)
    r = rng.random((len(own), 2)); f = r.sum(1) > 1; r[f] = 1 - r[f]; w = area[own] / cnt[own]
    at = lambda A, i, u: A[i, 0] + u[:, :1] * (A[i, 1] - A[i, 0]) + u[:, 1:] * (A[i, 2] - A[i, 0])
    S = at(P, own, r); cell = 0.5; lo = P.min((0, 1)) - 1.0; dim = (np.ceil((P.max((0, 1)) + 1.0 - lo) / cell)).astype(np.int64)
    start, tri = grid(P, lo, dim, cell, 0.02)
    # the triangle behind may lie in the next cell: a second grid would cost more than padding by the gap
    startg, trig = grid(P, lo, dim, cell, g)
    J, D, U = behind(P, N, S, own, startg, trig, lo, dim, cell, g); k = np.where(J >= 0)[0]
    if not len(k): return dict(m2=[0, 0, 0], k=k)
    ca = colour(tid[own[k]], at(UV, own[k], r[k]), names, tex); cb = colour(tid[J[k]], at(UV, J[k], U[k]), names, tex)
    dc = np.abs(ca - cb).max(1); dc = np.where(np.isnan(dc), np.where(tid[own[k]] == tid[J[k]], 0, 99), dc)
    dc = np.where((Nv[own[k]] * Nv[J[k]]).sum(1) < 0.5, 99, dc)              # an inward twin: same colour, but lit from the other side
    k = k[dc >= CONTRAST]; dc = dc[dc >= CONTRAST]
    vis = seen(P, N, S[k], own[k], J[k], start, tri, lo, dim, cell, 40.0); k, dc = k[vis], dc[vis]; w = w * np.where(D <= 2e-3, 0.5, 1.0)      # two faces in one plane see each other
    return dict(m2=[float(w[k][D[k] <= b].sum()) for b in BANDS], S=S[k], N=N[own[k]], D=D[k], w=w[k], a=src[own[k]], b=src[J[k]], dc=dc, k=k)

def model(path, tex, detail=False):
    M = mmodio.Model(path); lv, names = rows(M, tex); out = {}
    for k, v in lv.items():
        r = scan(*v, names, tex); out[k] = r
    return M, names, out

def selftest():
    """a wall 4 x 4 m with a panel 2 x 2 m of another texture 3 cm in front of it: 4 m2 at 1 km; moved to 30 cm: 0; behind a closed box: 0"""
    def quad(z, s, t): p = np.array([[-s, 2 - s, z], [s, 2 - s, z], [s, 2 + s, z], [-s, 2 + s, z]], float); return p[[[0, 1, 2], [0, 2, 3]]], np.full(2, t)
    def twin(q): return np.concatenate([q[0], q[0][:, ::-1]]), np.r_[q[1], q[1]]
    def run(gap, box=False, tid=1, two=False):
        q = [quad(0, 2, 0), quad(gap, 1, tid)]; q = [twin(x) for x in q] if two else q; q = q + ([quad(gap + 1, 60, 2)] if box else []); P = np.concatenate([a for a, _ in q]); T = np.concatenate([b for _, b in q])
        Nv = np.tile([0., 0., 1.], (len(P), 1)); return scan(P, np.zeros((len(P), 3, 2)), Nv, T, np.zeros((len(P), 3), int), ['a', 'b', 'c'], None)['m2']
    def thin():                                                            # a two-sided closed plate 5 cm thick, one colour: its own back shows through
        a, b = quad(0.05, 1, 0), quad(0, 1, 0); b = (b[0][:, ::-1], b[1]); q = [twin(a), twin(b)]; P = np.concatenate([x for x, _ in q]); T = np.concatenate([y for _, y in q])
        Nv = np.repeat([[0., 0., 1.], [0., 0., -1.]], 4, 0); return scan(P, np.zeros((len(P), 3, 2)), Nv, T, np.zeros((len(P), 3), int), ['a'], None)['m2']
    got = dict(near=run(0.03), same_plane=run(0.0), far=run(0.30), hidden=run(0.03, True), same_picture=run(0.03, tid=0), two_sided=run(0.03, two=True), twin_of_back=thin()); print({k: [round(x, 2) for x in v] for k, v in got.items()})
    ok = abs(got['near'][1] - 4) < .1 and abs(got['two_sided'][1] - 8) < .8 and got['twin_of_back'][1] > 7.5 and got['near'][0] == 0 and abs(got['same_plane'][0] - 4) < .1 and got['far'][2] == 0 and got['hidden'][2] == 0 and got['same_picture'][2] == 0
    print('selftest', 'PASS' if ok else 'FAIL'); return 0 if ok else 1

if __name__ == '__main__':
    A = sys.argv[1:]; opt = lambda n: A.pop(A.index(n) + 1) if n in A else None
    tex, js = opt('--tex'), opt('--json')
    if '--selftest' in A: sys.exit(selftest())
    detail = '--detail' in A; res = {}
    for f in [a for a in A if not a.startswith('--')]:
        try: M, names, out = model(f, tex, detail)
        except Exception as e: print(os.path.basename(f), 'ERR', type(e).__name__, e, flush=True); continue
        res[os.path.basename(f)] = {k: r['m2'] for k, r in out.items()}
        for k, r in out.items():
            print(f'{os.path.basename(f):34} level {k}  ' + ' '.join(f'{x:8.1f}' for x in r['m2']) + ' m2', flush=True)
            if '--parts' in A and len(r['k']):
                pr = {}
                for x, y, ww in zip(r['a'][:, :2], r['b'][:, :2], r['w']): q = tuple(sorted((M.items[x[0]]['name'], M.items[y[0]]['name']))); pr[q] = pr.get(q, 0) + ww
                for q, z in sorted(pr.items(), key=lambda x: -x[1])[:8]: print(f'     {z:7.1f} m2 {q[0]} / {q[1]}')
            if detail and len(r['k']):
                C = np.round(r['S'] / 4).astype(int); u, inv = np.unique(np.c_[C, np.round(r['N'] * 2).astype(int)], axis=0, return_inverse=True); inv = inv.ravel(); s = np.bincount(inv, r['w'])
                for q in np.argsort(-s)[:14]:
                    m = inv == q; print(f"     {s[q]:6.1f} m2 at {r['S'][m].mean(0).round(1).tolist()} facing {r['N'][m].mean(0).round(2).tolist()} gap {np.percentile(r['D'][m], [10, 50, 90]).round(3).tolist()} m, colour step {r['dc'][m].mean():.0f}")
    if js: json.dump(res, open(js, 'w'))
