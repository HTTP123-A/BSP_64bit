"""cut_behind.py IN.mmod OUT.mmod [--gap 0.24] [--only x0,y0,z0,x1,y1,z1 [--only ...]] [--min 0.5] [--loose] [--twins]
Cures surfaces that fight for the same depth: where a closed part (radar face, box, hatch) stands less than GAP in front of a wall turned the same way,
the piece of wall it covers is cut out (nobody can see it). A part is used only when its outline is sealed: every outer edge has a side face that reaches
the wall or beyond, so that no gap can open at a slant; the others are listed as OPEN and left alone.
--loose (only for places looked at one by one, with --only): sides may end 3 cm short of the wall, and a part without sides gets a smaller hole. Every level of detail. In two-sided models the front must be the outward face; behind it both a wall and the inward twin of the part's own back are cut.
--twins: inward copies of a two-sided model from which no line of sight leads out of the ship are cut behind thin plates as well;
a rim of 5 cm stays, it plugs the hairline seams of such models.
New corners get their data by interpolation inside the old triangle: texture and light stay the same. Old corners are not touched."""
import struct, sys, os
import numpy as np
sys.path[:0] = [os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', p) for p in ('checks', os.path.join('mod', 'validate'))]
import mmodio

def clip(poly, a, b):
    """convex polygon (2D) split by the line a->b: (left = inside of a ccw triangle, right)"""
    s = (b[0] - a[0]) * (poly[:, 1] - a[1]) - (b[1] - a[1]) * (poly[:, 0] - a[0]); s = np.where(np.abs(s) < 1e-7 * max(1.0, np.linalg.norm(b - a)), 0.0, s); L, R = [], []
    for i in range(len(poly)):
        p, q, sp, sq = poly[i], poly[(i + 1) % len(poly)], s[i], s[(i + 1) % len(poly)]
        if sp >= 0: L.append(p)
        if sp <= 0: R.append(p)
        if sp * sq < 0: x = p + (q - p) * (sp / (sp - sq)); L.append(x); R.append(x)
    f = lambda z: np.array(z) if len(z) >= 3 and area(np.array(z)) > 1e-6 else None
    return f(L), f(R)
def area(p): return abs(np.sum(p[:, 0] * np.roll(p[:, 1], -1) - p[:, 1] * np.roll(p[:, 0], -1))) / 2

def planes(P):
    n = np.cross(P[:, 1] - P[:, 0], P[:, 2] - P[:, 0]); l = np.linalg.norm(n, axis=1); return n / np.maximum(l, 1e-12)[:, None], l / 2

def unseen(P, N, cand):
    """candidates from which no line of sight leads out of the ship: points on the face (every 0.25 m, at least 7), 150 directions; then a look from outside, 96 views, rays 0.2 m apart; only faces turned to the viewer block"""
    import numba as nb, ship_face_gaps as c
    @nb.njit(parallel=True)
    def out(P, N, S, own, dirs, start, tri, lo, dim, cell):
        ok = np.zeros(len(S), nb.boolean)
        for k in nb.prange(len(S)):
            for r in range(len(dirs)):
                d = dirs[r]
                if (N[own[k]] * d).sum() < 0.05: continue
                o = S[k] + N[own[k]] * 0.002; t0 = 0.0; free = True
                while free:
                    p = o + d * t0; a = int(np.floor((p[0] - lo[0]) / cell)); b = int(np.floor((p[1] - lo[1]) / cell)); e = int(np.floor((p[2] - lo[2]) / cell))
                    if a < 0 or b < 0 or e < 0 or a >= dim[0] or b >= dim[1] or e >= dim[2]: break
                    q0 = (a * dim[1] + b) * dim[2] + e
                    for q in range(start[q0], start[q0 + 1] if q0 + 1 < len(start) else len(tri)):
                        j = tri[q]
                        if j == own[k] or (N[j] * d).sum() <= 0: continue
                        t, u, v = hit(P, j, o, d)
                        if t == t and t > 0: free = False; break
                    t0 += cell * 0.5
                if free: ok[k] = True; break
        return ok
    hit = c.hit; i = np.arange(150) + .5; y = 1 - 2 * i / 150; f = np.pi * (1 + 5 ** .5) * i; q = np.sqrt(1 - y * y); dirs = np.c_[q * np.cos(f), y, q * np.sin(f)]
    A = np.linalg.norm(np.cross(P[:, 1] - P[:, 0], P[:, 2] - P[:, 0]), axis=1) / 2; n = np.clip(np.ceil(A[cand] / .0625), 1, 400).astype(int); own = np.repeat(cand, n); rng = np.random.default_rng(3); r = rng.random((len(own), 2)); g = r.sum(1) > 1; r[g] = 1 - r[g]
    S = P[own, 0] + r[:, :1] * (P[own, 1] - P[own, 0]) + r[:, 1:] * (P[own, 2] - P[own, 0]); m = P[cand].mean(1); S = np.concatenate([S] + [P[cand, e] * .94 + m * .06 for e in range(3)] + [(P[cand, e] + P[cand, (e + 1) % 3]) * .47 + m * .06 for e in range(3)]); own = np.concatenate([own] + [cand] * 6)
    cell = 0.5; lo = P.min((0, 1)) - 1; dim = np.ceil((P.max((0, 1)) + 1 - lo) / cell).astype(np.int64); start, tri = c.grid(P, lo, dim, cell, 0.02); see = out(P, N, S, own, dirs, start, tri, lo, dim, cell)
    left = np.setdiff1d(cand, own[see]); hi = P.max((0, 1)) + 1; mid = (lo + hi) / 2; R = np.linalg.norm(hi - lo) / 2; hits = [np.zeros(0, int)]
    for el in (1, 9, 33, 68):
        for az in np.arange(24) * 15 + 8.9:
            e, z = np.radians(el), np.radians(az); d = -np.array([np.cos(e) * np.sin(z), np.sin(e), np.cos(e) * np.cos(z)]); x = np.cross([0, 1, 0], d); x /= np.linalg.norm(x); y2 = np.cross(d, x)
            gx, gy = np.meshgrid(np.arange(-R, R, .2), np.arange(-(hi - lo)[1] / 2 - 12, (hi - lo)[1] / 2 + 12, .2)); O = mid + gx.reshape(-1, 1) * x + gy.reshape(-1, 1) * y2 - d * (R + 5)
            t, j, u = c.first(P, O, d, start, tri, lo, dim, cell, 2 * R + 10); hits.append(np.unique(j[j >= 0]))
    return np.setdiff1d(left, np.concatenate(hits))

def main(src, dst, gap, only, least):
    root, raw = mmodio.load(src); assert mmodio.ser([root]) == raw; M = mmodio.Model(src); R = root.one('Resource').kids; total = 0.0; report = []
    where = {r: it['w'] for it in M.items for r in it['res']}
    for r, mesh in enumerate(R):
        if mesh.name.lower() != 'mesh' or r not in where: continue
        st, idx, subs, lods, wm = mmodio.mesh_parts(mesh)
        if len({s['stream'] for s in subs}) != 1 or sum(s['tc'] for s in subs) < 40: continue
        vs, cf = st[subs[0]['stream']]; fmt, a, rows, tr = mmodio.decode_stream(vs, cf); ms, dt = mmodio.stream_layout(fmt)
        W = (np.c_[a['p'][:, :3], np.ones(len(a['p']))] @ where[r])[:, :3]; add, new = [], [idx[s['i0']:s['i0'] + 3 * s['tc']].astype(np.int64).reshape(-1, 3).copy() for s in subs]; changed = False
        groups = sorted({tuple(range(x, y + 1)) for _, _, x, y in lods}) if lods else [tuple(range(len(subs)))]
        for g in groups:
            T = np.concatenate([new[k] for k in g]); sub = np.concatenate([np.full(len(new[k]), k) for k in g]); loc = np.concatenate([np.arange(len(new[k])) for k in g]); P = W[T]; N, A = planes(P); C = P.mean(1); real = (N * mmodio.nxf(a['n'][:, :3], where[r])[T].mean(1)).sum(1) > 0      # not the inward twin: there front and behind are swapped
            hidden = np.zeros(len(T), bool)
            if twins:
                k3 = np.round(P, 3); outward = {frozenset(map(tuple, k3[t])) for t in np.where(real)[0]}; cand = np.array([t for t in np.where(~real & (A > 1e-7))[0] if frozenset(map(tuple, k3[t])) in outward], int)
                gone = unseen(P, N, cand) if len(cand) else cand
                hidden = np.zeros(len(T), bool); hidden[gone] = True; print(f'  level-group {g[0]}: {len(gone)} of {len(cand)} inward twins are never seen')
            lo, hi = P.min(1), P.max(1); key = np.round(P, 3); edge = {}
            for t in range(len(T)):
                for e in range(3): edge.setdefault(frozenset((tuple(key[t, e]), tuple(key[t, (e + 1) % 3]))), []).append(t)
            cuts = {}                                                                          # wall triangle -> the front triangles that cover it
            big = np.where((A > 0.05) & real)[0]
            if only: big = np.array([t for t in big if any((C[t] >= o[:3]).all() and (C[t] <= o[3:]).all() for o in only)], int)
            wall = np.where(A > 0.05)[0]; wall = wall[np.argsort(N[wall, 1])]; ny = N[wall, 1]; WN, WL, WH = N[wall], lo[wall], hi[wall]   # sorted by slope: only faces turned the same way are compared
            for f in big:                                                                      # f = a triangle in front
                i0, i1 = np.searchsorted(ny, N[f, 1] - 0.175), np.searchsorted(ny, N[f, 1] + 0.175, 'right')
                near = wall[i0:i1][((WL[i0:i1] <= hi[f] + gap) & (WH[i0:i1] >= lo[f] - gap)).all(1) & (WN[i0:i1] @ N[f] > 0.985)]
                for w in near:
                    if w == f: continue
                    d = (P[f].mean(0) - P[w, 0]) @ N[w]; dd = (P[f] - P[w, 0]) @ N[w]
                    if dd.min() < 0.004 or dd.max() > gap: continue
                    cuts.setdefault(w, []).append((f, dd.max()))
            # sealed? every outline edge of the front part needs a side face going behind the wall
            sealed = {}; F = P.copy(); G = P.copy(); rimmed = {}                                     # G: the part made 5 cm smaller all round
            def seals(f, depth):
                part, todo = {f}, [f]; ok = True; rim = []
                while todo:
                    t = todo.pop()
                    for e in range(3):
                        k = frozenset((tuple(key[t, e]), tuple(key[t, (e + 1) % 3]))); mates = [m for m in edge[k] if m != t]
                        flat = [m for m in mates if N[m] @ N[f] > 0.985]
                        if flat: [(part.add(m), todo.append(m)) for m in flat if m not in part]; continue
                        rim.append((P[t, e], P[t, (e + 1) % 3]))
                        if not any(abs(N[m] @ N[f]) < 0.9 and ((P[m] - P[f, 0]) @ N[f]).min() <= -depth + (0.03 if loose else 0.003) for m in mates): ok = False
                # not sealed all round: the hole is made smaller than the part by 1.5 x the gap (only for an outline that sees its middle from every edge)
                how = 1.0 if ok else 0.0; far = 0.0; q = np.array(sorted(part)); mid = (C[q] * A[q, None]).sum(0) / A[q].sum()
                if rim: far = min(((mid0 - x) @ np.cross(N[f], (y - x) / max(np.linalg.norm(y - x), 1e-9))) for mid0 in [(C[np.array(sorted(part))] * A[np.array(sorted(part)), None]).sum(0) / A[np.array(sorted(part))].sum()] for x, y in rim)
                if not ok and rim and loose:
                    away = min(((mid - x) @ np.cross(N[f], (y - x) / max(np.linalg.norm(y - x), 1e-9))) for x, y in rim)
                    if away > 1.6 * depth + 0.3: how = 1 - 1.5 * depth / away
                for t in part: sealed[t] = how; F[t] = mid + (P[t] - mid) * how; rimmed[t] = far > 0.12; G[t] = mid + (P[t] - mid) * min(how if how > 0 else 1.0, 1 - 0.05 / far if far > 0.12 else 0)
                return how
            twin = {}
            for t in range(len(T)): twin.setdefault(frozenset(map(tuple, key[t])), []).append(t)
            for w, fs in cuts.items():
                for f, d in fs: sealed.get(f) is None and seals(f, d)
                good = [f for f, d in fs if (rimmed[f] if hidden[w] else (sealed[f] and rimmed[f]))]; Q = G
                n = N[w]; o = P[w, 0]; x = P[w, 1] - o; x /= np.linalg.norm(x); y = np.cross(n, x); to = lambda q: np.c_[(q - o) @ x, (q - o) @ y]
                def subtract(fl, Q=Q):
                    pcs = [to(P[w])]
                    for f in fl:
                        q = to(Q[f]); q = q if np.cross(q[1] - q[0], q[2] - q[0]) > 0 else q[::-1]; nxt = []
                        for p in pcs:
                            keep, inside = [], p
                            for e in range(3):
                                inside, out = clip(inside, q[e], q[(e + 1) % 3])
                                if out is not None: keep.append(out)
                                if inside is None: break
                            nxt += [p] if inside is None else keep                                # untouched when nothing is covered
                        pcs = nxt
                    return pcs
                open_ = [f for f, d in fs if f not in good]
                if open_:
                    m2 = A[w] - sum(area(p) for p in subtract(open_, P))
                    if m2 >= least: report.append((m2, 'OPEN', g[0], C[open_[0]].round(1).tolist()))
                if not good: continue
                pcs = subtract(good); m2 = A[w] - sum(area(p) for p in pcs)
                if m2 < 0.01: continue
                total += m2; report.append((m2, 'CUT', g[0], C[good[0]].round(1).tolist())); changed = True
                tri2 = to(P[w]); inv = np.linalg.inv(np.c_[tri2, np.ones(3)].T)
                for t in twin[frozenset(map(tuple, key[w]))]:
                    if (t != w) and (N[t] @ n > -0.9 or not real[w] or real[t]): continue       # an inward twin behind the part goes alone: its outward side may be seen from elsewhere
                    k = sub[t]; order = T[w]; flip = t != w; vv = T[t] if not flip else np.array([T[t][np.argmin(np.abs(P[t] - P[w, c]).sum(1))] for c in range(3)]); out = []
                    for p in pcs:
                        bc = (inv @ np.c_[p, np.ones(len(p))].T).T; bc = np.clip(bc, 0, 1); bc /= bc.sum(1, keepdims=True); ids = []
                        for c in bc:
                            h = int(np.argmax(c))
                            if c[h] > 1 - 1e-6: ids.append(int(vv[h])); continue
                            row = np.zeros(1, rows.dtype)
                            for i, m in enumerate(ms):
                                v = (rows[f'e{i}'][vv].astype(np.float64) * c[:, None]).sum(0); row[f'e{i}'][0] = np.round(v) if rows[f'e{i}'].dtype.kind in 'iu' else v
                            ids.append(len(rows) + len(add)); add.append(row)
                        if flip: ids = ids[::-1]
                        out += [(ids[0], ids[i], ids[i + 1]) for i in range(1, len(ids) - 1)]
                    new[k][loc[t]] = out[0] if out else (vv[0],) * 3
                    if len(out) > 1: extra.setdefault((r, k), []).extend(out[1:])
            for k in g:
                if (r, k) in extra: new[k] = np.concatenate([new[k], np.array(extra.pop((r, k)))])
        if not changed: continue
        count = len(rows) + len(add); ind = mesh.one('Indices'); cnt, code = struct.unpack_from('<II', ind.data, 0); assert code == 102 or count < 65535, count
        _, o = mmodio._str(vs.data, 4); vs.data = struct.pack('<I', count) + vs.data[4:o] + rows.tobytes() + b''.join(x.tobytes() for x in add); at = 0
        for s, t in zip(subs, new):
            h = list(struct.unpack_from('<5I', s['chunk'].head, 0)); h[2] = max(h[2], int(t.max()) + 1 - h[1]); h[3] = at; h[4] = len(t); s['chunk'].head = struct.pack('<5I', *h) + s['chunk'].head[20:]; at += 3 * len(t)
        ind.data = struct.pack('<II', at, code) + np.concatenate(new).astype('<u2' if code == 101 else '<u4').tobytes(); print(M.items[[i for i, it in enumerate(M.items) if r in it['res']][0]]['name'], '+%d corners' % len(add), '+%d triangles' % (at // 3 - cnt // 3))
    agg = {}
    for m2, w, l, c in report: k = (w, l, tuple(np.round(np.array(c) / 2) * 2)); agg[k] = agg.get(k, 0) + m2
    for (w, l, c), m2 in sorted(agg.items(), key=lambda x: (x[0][0], -x[1])):
        if m2 >= least: print(f'  {w:4} level-group {l:2} {m2:6.1f} m2 near {[float(v) for v in c]}')
    print('cut %.1f m2' % total); mmodio.save(dst, root)
extra = {}
if __name__ == '__main__':
    A = sys.argv[1:]; loose, twins = '--loose' in A, '--twins' in A; A = [x for x in A if x not in ('--loose', '--twins')]; opt = lambda n, d: (A.pop(A.index(n) + 1), A.remove(n))[0] if n in A else d
    gap, least = float(opt('--gap', .24)), float(opt('--min', .5)); only = []
    while '--only' in A: only.append(np.array([float(v) for v in opt('--only', '').split(',')]))
    main(A[0], A[1], gap, only, least)
