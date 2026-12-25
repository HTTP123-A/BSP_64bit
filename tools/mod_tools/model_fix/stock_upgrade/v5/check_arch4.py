"""v4 check for the arch4 hook (units with cfg v4.arch): Tripo wheel arches fitted to the stock wheels.
Body = every SU_ LOD0 component that is not a wheel part (wheel part = component lying completely inside a stock tyre envelope).
Per stock wheel (both sides):
- clearance: vertical rays from the tyre top (5 points across the tread) and radial rays at +-30 deg -> nearest body surface;
  the closest one must be CLEAR (3-12 cm) above the tyre
- arch radius: outer arch edge = body vertices over / outboard of the tyre tread (x in tyre_out - 0.12 .. + 0.25), angle |th| <= 60 deg
  from vertical, lowest per 10-deg bin; median radius about the stock axle must be <= r + 0.15 (v3 Tripo arches: r + 0.45..0.5)
- intersection: no body vertex / triangle sample point inside the tyre (|dx| < w/2 - 2 cm, rho < r - 2 cm)
plants: 'arch_up' (arch-region body verts scaled radially x1.35 about the axle, back to the Tripo size) and 'arch_down' (moved 8 cm down)
must both FAIL.   checks(u, P, T) / plants(u, P, T): P, T = check2.body() (LOD0 SU_ subsets, game frame)"""
import sys as _s4, os as _o4; _s4.path.insert(0, _o4.path.dirname(_o4.path.abspath(__file__))) if '__file__' in dir() else None
from paths5 import R, merged
import sys, json, numpy as np
from scipy.sparse.csgraph import connected_components
from scipy.sparse import coo_matrix
CLEAR = (0.03, 0.12); RAD = 0.15

def cfg(u):
    v = merged(json.load(open(R + u + '/cfg.json'))); return v if v.get('arch') else None

def wheels(u, v2):
    import arch4
    out = []
    for w in arch4.wheel_list(u, v2):
        for s in (-1, 1): out.append(dict(w, x=s * w['x'], side=s))
    return out

def split(P, T, wl):
    """face mask of body triangles (components not completely inside a tyre envelope)"""
    q = np.unique(np.round(P * 500).astype(np.int64), axis=0, return_inverse=True)[1].ravel(); TT = q[T]; n = q.max() + 1
    e = np.r_[TT[:, [0, 1]], TT[:, [1, 2]]]; lab = connected_components(coo_matrix((np.ones(len(e)), (e[:, 0], e[:, 1])), (n, n)), directed=False)[1][q]
    inw = np.zeros(len(P), bool)
    for w in wl: inw |= (np.abs(P[:, 0] - w['x']) <= w['w'] / 2 + 0.03) & (np.hypot(P[:, 1] - w['y'], P[:, 2] - w['z']) <= w['r'] + 0.012)
    bad = np.bincount(lab, ~inw, minlength=lab.max() + 1) > 0      # component has a vertex outside every tyre envelope -> body
    return bad[lab[T[:, 0]]]

def ray_hits(P, T, o, d):
    """distances along unit ray d from origins o (k,3) to the triangles (Moller-Trumbore), inf if none"""
    A, B, C = P[T[:, 0]], P[T[:, 1]], P[T[:, 2]]; e1 = B - A; e2 = C - A; out = []
    for oo in o:
        h = np.cross(d, e2); a = (e1 * h).sum(1); ok = np.abs(a) > 1e-12; f = np.where(ok, 1 / np.where(ok, a, 1), 0)
        s = oo - A; uu = f * (s * h).sum(1); qq = np.cross(s, e1); vv = f * (qq @ d); t = f * (e2 * qq).sum(1)
        m = ok & (uu >= 0) & (vv >= 0) & (uu + vv <= 1) & (t > 1e-4); out.append(float(t[m].min()) if m.any() else np.inf)
    return np.array(out)

def measure(u, P, T, plant=None):
    v2 = cfg(u)
    if not v2: return []
    wl = wheels(u, v2); P = P.copy(); fb = split(P, T, wl); Tb = T[fb]; vb = np.zeros(len(P), bool); vb[np.unique(Tb)] = True
    if plant:   # arch region of the body around every wheel: back to the Tripo size / moved down into the tyre
        for w in wl:
            dz = P[:, 2] - w['z']; dy = P[:, 1] - w['y']; rho = np.hypot(dz, dy); th = np.degrees(np.arctan2(dz, dy))
            m = vb & (np.abs(P[:, 0] - w['x']) < w['w'] / 2 + 0.3) & (rho > w['r']) & (rho < w['r'] + 0.45) & (np.abs(th) < 95)
            if plant == 'arch_up': f = 1.35; P[m, 1] = w['y'] + dy[m] * f; P[m, 2] = w['z'] + dz[m] * f
            if plant == 'arch_down': P[m, 1] -= 0.08
    res_c, res_r, res_i = [], [], []
    for w in wl:
        c = np.array([w['x'], w['y'], w['z']]); r = w['r']; hw = w['w'] / 2; sx = np.sign(w['x'])
        xs = w['x'] + np.linspace(-0.8, 0.8, 5) * hw; gaps = []
        o = np.c_[xs, np.full(5, w['y'] + r + 0.002), np.full(5, w['z'])]; gaps += list(ray_hits(P, Tb, o, np.array([0, 1.0, 0])) + 0.002)
        for a in (-30, 30):
            d = np.array([0, np.cos(np.radians(a)), np.sin(np.radians(a))]); o = c + r * d + 0.002 * d; o = np.tile(o, (5, 1)); o[:, 0] = xs
            gaps += list(ray_hits(P, Tb, o, d) + 0.002)
        res_c.append(min(gaps))
        # outer arch edge
        x0, x1 = abs(w['x']) + hw - 0.12, abs(w['x']) + hw + 0.25
        m = vb & (np.abs(P[:, 0]) >= x0) & (np.abs(P[:, 0]) <= x1) & (np.sign(P[:, 0]) == sx)
        dz = P[m, 2] - w['z']; dy = P[m, 1] - w['y']; rho = np.hypot(dz, dy); th = np.degrees(np.arctan2(dz, dy)); edge = []
        for b in range(-60, 61, 10):
            k = (np.abs(th - b) <= 5) & (rho > r + 0.005)
            if k.any(): edge.append(rho[k].min())
        res_r.append(float(np.median(edge)) if edge else np.inf)
        # tyre volume: body vertices + triangle sample points
        A, B, C = P[Tb[:, 0]], P[Tb[:, 1]], P[Tb[:, 2]]; S = np.vstack([P[vb], (A + B + C) / 3, (A + B) / 2, (B + C) / 2, (C + A) / 2])
        inside = (np.abs(S[:, 0] - w['x']) < hw - 0.02) & (np.hypot(S[:, 1] - w['y'], S[:, 2] - w['z']) < r - 0.02); res_i.append(int(inside.sum()))
    tag = ['%s%+.2f' % ('LR'[w['x'] > 0], w['z']) for w in wl]
    return [('arch clearance: nearest body surface above each tyre (vertical + 30 deg rays) %.0f-%.0f cm' % (CLEAR[0] * 100, CLEAR[1] * 100),
             all(CLEAR[0] <= g <= CLEAR[1] for g in res_c), ' '.join('%s %.3f' % (t, g) for t, g in zip(tag, res_c))),
            ('arch radius: outer arch edge median radius about the stock axle <= r + %.2f' % RAD,
             all(rr <= w['r'] + RAD for rr, w in zip(res_r, wl)), ' '.join('%s %.3f (r %.3f)' % (t, rr, w['r']) for t, rr, w in zip(tag, res_r, wl))),
            ('no body geometry inside the tyre volumes', sum(res_i) == 0, ' '.join('%s %d' % (t, n) for t, n in zip(tag, res_i)))]

def checks(u, P, T): return measure(u, P, T)

def plants(u, P, T):
    if not cfg(u): return []
    out = []
    for p in ('arch_up', 'arch_down'):
        r = measure(u, P, T, plant=p); out.append((p, not all(ok for _, ok, _ in r), str([n.split(':')[0] + ' ' + i for n, ok, i in r if not ok])[:200]))
    return out

if __name__ == '__main__':      # python check_arch4.py unit [overlay dir] : print the measures (e.g. on the v3 overlay for the before numbers)
    import check2, paths5
    if len(sys.argv) > 2: check2.OVL = sys.argv[2]
    P, T = check2.body(sys.argv[1])
    for n, ok, i in checks(sys.argv[1], P, T): print('PASS' if ok else 'FAIL', n, i)
    for n, c, i in plants(sys.argv[1], P, T): print('PLANT', n, 'caught' if c else 'NOT CAUGHT', i)
