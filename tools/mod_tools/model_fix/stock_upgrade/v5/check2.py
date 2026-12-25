"""v2 check = structural check (check_base: hierarchy/resources/nodes/streams/winding/open edges) + geometry checks on the new body (LOD0, SU_ subsets):
symmetry (p95 mirror distance < 2 % width), wheels (count + centres within 2 cm of stock, upright < 1 deg, on the ground), side panels flat/vertical,
LOD0 tris <= 12000, texture 2048 DXT1, brightness 1.0-1.1 x stock. Plants (in memory): asymmetry, wheel moved 5 cm, wheel tilted 3 deg -> each must FAIL.
python check2.py unit [--json]"""
import sys as _s4, os as _o4; _s4.path.insert(0, _o4.path.dirname(_o4.path.abspath(__file__))) if '__file__' in dir() else None
from paths5 import R, WORK, OVL, TAG, T4, merged
import sys, os, json, numpy as np
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import mmodio, check_base, stock
from scipy.spatial import cKDTree
from scipy.sparse.csgraph import connected_components; from scipy.sparse import coo_matrix
R = 'D:/BSP_work/vehtex/'
def body(u):
    m = mmodio.Model(OVL + 'models/vehicles/%s.mmod' % u); Ps, Ts, o = [], [], 0
    for it in m.items:
        if any(k in it['name'].lower() for k in (':lod 4', ':layer')): continue
        for r in it['res']:
            c = m.resources[r]
            if c.name != 'Mesh': continue
            st, idx, subs, lods, wm = mmodio.mesh_parts(c); L = lods[0] if lods else (0, 1, 0, len(subs) - 1)
            for si in range(L[2], L[3] + 1):
                s = subs[si]
                if not s['tex'][0][1].startswith('SU_'): continue
                _, a, _, _ = mmodio.decode_stream(*st[s['stream']]); T = idx[s['i0']:s['i0'] + 3 * s['tc']].reshape(-1, 3).astype(int)
                u_ = np.unique(T); rm = np.full(len(a['p']), -1); rm[u_] = np.arange(len(u_)); Ps.append(a['p'][u_, :3].astype(float)); Ts.append(rm[T] + o); o += len(u_)
    return np.vstack(Ps), np.vstack(Ts)
def wheel_groups(P, T, H):
    w = np.unique(np.round(P * 500).astype(int), axis=0, return_inverse=True)[1].ravel(); TT = w[T]; n = w.max() + 1
    e = np.r_[TT[:, [0, 1]], TT[:, [1, 2]]]; lab = connected_components(coo_matrix((np.ones(len(e)), (e[:, 0], e[:, 1])), (n, n)), directed=False)[1][w]
    G = []
    for k in np.unique(lab):
        q = P[lab == k]; lo, hi = q.min(0), q.max(0); d = hi - lo
        if lo[1] < 0.05 * H and d[1] > 0.3 and abs(d[1] - d[2]) < 0.1 * d[1] and d[0] < 0.6 * d[1]: G.append(np.where(lab == k)[0])
    out = []   # merge twins (same side, same axle)
    for g in G:
        c = (P[g].min(0) + P[g].max(0)) / 2
        for o in out:
            if np.sign(o['c'][0]) == np.sign(c[0]) and np.hypot(*(o['c'][1:] - c[1:])) < 0.05: o['v'] = np.r_[o['v'], g]; o['c'] = (P[o['v']].min(0) + P[o['v']].max(0)) / 2; break
        else: out.append(dict(v=g, c=c))
    return out
def geo(u, P, T, plant=None):
    res = []; ok = True
    def chk(n, c, i=''):
        nonlocal ok; ok &= bool(c); res.append('%s %s %s' % ('PASS' if c else 'FAIL', n, i))
    H = P[:, 1].max(); Wd = P[:, 0].max() - P[:, 0].min(); sw = stock.wheels(u); rs = [w['r'] for w in sw]
    filt = lambda G: [g for g in G if any(abs((P[g['v'], 1].max() - P[g['v'], 1].min()) / 2 - r) < 0.2 * r for r in rs)]   # track road wheels are not stock road wheels
    WG = filt(wheel_groups(P, T, H))
    P = P.copy()
    if plant == 'asym': P[P[:, 0] > 0.2, 2] += 0.08
    if plant == 'move' and WG: P[WG[0]['v'], 2] += 0.05; WG = filt(wheel_groups(P, T, H))
    if plant == 'tilt' and WG:
        v = WG[0]['v']; c = WG[0]['c']; a = np.radians(3); Rm = np.array([[np.cos(a), -np.sin(a), 0], [np.sin(a), np.cos(a), 0], [0, 0, 1]]); P[v] = (P[v] - c) @ Rm.T + c
    # symmetry: mirrored vertices vs a dense surface sample
    A, B, C = P[T[:, 0]], P[T[:, 1]], P[T[:, 2]]; smp = [A]
    for wa, wb in [(1/3, 1/3), (.5, .5), (.5, 0), (0, .5), (2/3, 1/6), (1/6, 2/3), (1/6, 1/6)]: smp.append(A + wa * (B - A) + wb * (C - A))
    d = cKDTree(np.vstack(smp)).query(P * [-1, 1, 1])[0]; p95 = np.percentile(d, 95)
    chk('symmetry p95 mirror distance < 2% width', p95 < 0.02 * Wd, '%.4f m = %.2f %% of %.2f' % (p95, 100 * p95 / Wd, Wd))
    if sw:
        chk('wheel count = stock', len(WG) == len(sw), '%d vs %d' % (len(WG), len(sw)))
        errs, tilts, grounds = [], [], []
        for w in sw:
            c = np.array([w['x'], w['y'], w['z']]); g = min(WG, key=lambda o: np.linalg.norm(o['c'] - c)) if WG else None
            errs.append(np.linalg.norm(g['c'] - c) if g else 9)
        for g in WG:
            q = P[g['v']] - P[g['v']].mean(0); ev, evec = np.linalg.eigh(q.T @ q); ax = evec[:, 0]
            tilts.append(np.degrees(np.arccos(min(1, abs(ax[0]))))); sb = min(sw, key=lambda w: np.linalg.norm(np.array([w['x'], w['y'], w['z']]) - g['c'])); grounds.append(P[g['v'], 1].min() - (sb['lo'][1]))
        chk('wheel centres within 2 cm of stock', max(errs) < 0.02, 'max %.4f m' % max(errs))
        chk('wheels upright/parallel (axle // x, < 1 deg)', max(tilts) < 1.0, 'max %.3f deg' % max(tilts))
        chk('wheels on the ground (lowest point within 3 cm of the stock wheel bottom)', max(abs(g) for g in grounds) < 0.03, 'max %.4f' % max(abs(g) for g in grounds))
    # side panels: the largest near-vertical +/-x panel per side: tilt from vertical < 1.5 deg, rms < 1 cm
    cr = np.cross(B - A, C - A); ar = np.linalg.norm(cr, axis=1); n = cr / np.maximum(ar, 1e-12)[:, None]; cen = (A + B + C) / 3; tilt_l = []
    for s in (-1, 1):
        m = (np.abs(n[:, 0]) > np.cos(np.radians(6))) & (s * cen[:, 0] > 0.2)
        v = np.abs(cen[m, 0]); h, e = np.histogram(v, bins=150, weights=ar[m]); k = np.argmax(h); sel = np.where(m)[0][(v >= e[k] - 0.012) & (v <= e[k + 1] + 0.012)]
        q = cen[sel]; wq = ar[sel]; U = np.c_[np.ones(len(q)), q[:, 1], q[:, 2]]; coef = np.linalg.lstsq(U * wq[:, None] ** .5, q[:, 0] * wq ** .5, rcond=None)[0]
        tl = np.degrees(np.arctan(np.hypot(coef[1], coef[2]))); rms = np.sqrt(np.average((q[:, 0] - U @ coef) ** 2, weights=wq)); tilt_l.append((tl, rms, ar[sel].sum() / 2))
    chk('largest side panels vertical (< 1.5 deg) and flat (rms < 1 cm)', all(t < 1.5 and r < 0.01 for t, r, a in tilt_l), str([tuple(round(float(x), 4) for x in t) for t in tilt_l]))
    cfg = json.load(open(R + u + '/cfg.json'))
    if cfg.get('keep_comps') and not merged(cfg).get('keep_all_lods'):   # kept stock weapon parts: base must sit on the new body (gap < 6 cm)
        Sp, St, tl, comps = stock.body_parts(u); kv = Sp[np.unique(St[np.isin(tl, cfg['keep_comps'])])]
        y0 = kv[:, 1].min(); base = kv[kv[:, 1] < y0 + 0.03]; gaps = []
        for p in base[:: max(1, len(base) // 12)]:
            v0 = np.c_[B[:, 0] - A[:, 0], B[:, 2] - A[:, 2]]; v1 = np.c_[C[:, 0] - A[:, 0], C[:, 2] - A[:, 2]]; v2_ = np.c_[p[0] - A[:, 0], p[2] - A[:, 2]]
            den = v0[:, 0] * v1[:, 1] - v1[:, 0] * v0[:, 1]; okd = np.abs(den) > 1e-12; den = np.where(okd, den, 1)
            b1 = (v2_[:, 0] * v1[:, 1] - v1[:, 0] * v2_[:, 1]) / den; b2 = (v0[:, 0] * v2_[:, 1] - v2_[:, 0] * v0[:, 1]) / den
            hit = okd & (b1 >= 0) & (b2 >= 0) & (b1 + b2 <= 1); hy = A[:, 1] + b1 * (B[:, 1] - A[:, 1]) + b2 * (C[:, 1] - A[:, 1])
            below = hy[hit & (hy <= p[1] + 0.05)]; gaps.append(p[1] - below.max() if len(below) else 9)
        chk('kept stock weapon base sits on the new body (gap < 6 cm)', np.median(gaps) < 0.06, 'base y %.3f, median gap %.3f m' % (y0, np.median(gaps)))
    return ok, res
def roundness(u, P, plant=None):
    """v3: every procedural round part listed in post.json (wheels, tyres, lamps, barrels, spare, sprockets, road wheels):
    rim vertices (0.93..1.005 r, inside the part width) must cover the circle with angular gaps <= 360/30 deg (30+ segments,
    facet sag <= 0.55 % r) and their least-squares circle centre must be within 5 mm of the part axis.
    plants: 'facet' snaps one wheel's rim to a 12-gon, 'offset' moves one rim 2 cm sideways -> both must FAIL"""
    rp = json.load(open(WORK + '%s/post.json' % u)).get('round', []); bad = []; worst = [0, 0]; P = P.copy()
    for k, it in enumerate(rp):
        c = np.array(it['c']); ax = np.array(it['axis']); ax /= np.linalg.norm(ax); r = it['r']; w = it['w']
        d = P - c; a = d @ ax; rv = d - a[:, None] * ax; rad = np.linalg.norm(rv, axis=1)
        m = (np.abs(a) <= w / 2 + 0.03) & (rad > 0.93 * r) & (rad < 1.005 * r)
        if it['kind'] == 'barrel': m = (np.abs(a) <= w / 2) & (rad > 0.6 * r) & (rad < 1.35 * r)
        if m.sum() < 8: bad.append('%s#%d no rim verts' % (it['kind'], k)); continue
        e1 = np.cross(ax, [0, 1, 0] if abs(ax[1]) < 0.9 else [1, 0, 0]); e1 /= np.linalg.norm(e1); e2 = np.cross(ax, e1)
        x, y = rv[m] @ e1, rv[m] @ e2
        if plant == 'facet' and k == 0:
            th = np.round(np.arctan2(y, x) / (np.pi / 6)) * (np.pi / 6); rr = np.hypot(x, y); x, y = rr * np.cos(th), rr * np.sin(th)
        if plant == 'offset' and k == 0: x = x + 0.02
        th = np.sort(np.arctan2(y, x)); gap = np.degrees(np.max(np.r_[np.diff(th), th[0] + 2 * np.pi - th[-1]]))
        A = np.c_[x, y, np.ones(len(x))]; sol = np.linalg.lstsq(A, x ** 2 + y ** 2, rcond=None)[0]; off = np.hypot(sol[0] / 2, sol[1] / 2)
        worst = [max(worst[0], gap), max(worst[1], off)]
        if gap > 12.5 or off > 0.005: bad.append('%s#%d gap %.1f deg off %.4f m' % (it['kind'], k, gap, off))
    return len(rp) > 0 and not bad, '%d parts, worst gap %.2f deg (sag %.2f %% r), worst centre offset %.4f m %s' % (len(rp), worst[0], 100 * (1 - np.cos(np.radians(worst[0] / 2))), worst[1], bad[:4])
def run(u):
    ok, out = check_base.run(u)
    P, T = body(u); g, r = geo(u, P, T); out = out[:-1] + r; ok &= g
    tris = sum(int(l.split()[-1]) for l in out if l.startswith('INFO') and 'LOD0 tris' in l)
    def chk(n, c, i=''):
        nonlocal ok; ok &= bool(c); out.append('%s %s %s' % ('PASS' if c else 'FAIL', n, i))
    cfg = json.load(open(R + u + '/cfg.json')); capt = 30000 if merged(cfg).get('tracks') else 22000
    chk('LOD0 tris <= %d (v3 budget: round parts at 30-40 segments; tracked units carry 14-20 road wheels)' % capt, tris <= capt, str(tris))
    okr, info = roundness(u, P); chk('round parts round (rim gaps <= 12.5 deg = 29+ segments, centred < 5 mm)', okr, info)
    import importlib; EXTRA = [importlib.import_module(m) for m in ('check_smooth4', 'check_arch4', 'check_kachi4', 'check_lod5') if os.path.exists(T4 + m + '.py')]
    for mod in EXTRA:   # v4: each module: checks(u, P, T) -> [(name, ok, info)], plants(u, P, T) -> [(name, caught, info)] ([] when not applicable)
        for n_, c_, i_ in mod.checks(u, P, T): chk(n_, c_, i_)
    from PIL import Image
    dd = OVL + 'models/textures/SU_%s.dds' % u; b = open(dd, 'rb').read(128)
    chk('texture 2048 DXT1', Image.open(dd).size == (2048, 2048) and b[84:88] == b'DXT1', '%d bytes' % os.path.getsize(dd))
    br = json.load(open(R + u + '/bright_%s.json' % TAG))['ratio_after']; chk('brightness 1.0-1.1 x stock body', 1.0 <= br <= 1.1, '%.3f' % br)
    out.append('RESULT %s' % ('PASS' if ok else 'FAIL'))
    pl = []
    okp, _ = check_base.run(u, plant=True); pl.append('node renamed -> %s' % ('caught' if not okp else 'NOT CAUGHT'))
    for p in ('asym', 'move', 'tilt'):
        if p != 'asym' and not stock.wheels(u): continue
        okp, rp = geo(u, P, T, plant=p); pl.append('%s -> %s %s' % (p, 'caught' if not okp else 'NOT CAUGHT', [l for l in rp if l.startswith('FAIL')]))
    for p in ('facet', 'offset'):
        okp, info = roundness(u, P, plant=p); pl.append('round %s -> %s %s' % (p, 'caught' if not okp else 'NOT CAUGHT', info[:120]))
    for mod in EXTRA:
        for n_, c_, i_ in mod.plants(u, P, T): pl.append('%s -> %s %s' % (n_, 'caught' if c_ else 'NOT CAUGHT', i_))
    out += ['PLANT ' + x for x in pl]; return ok, out
if __name__ == '__main__':
    u = sys.argv[1]; ok, out = run(u); open(R + u + '/check_%s.txt' % TAG, 'w').write('\n'.join(out) + '\n'); print('\n'.join(out))
