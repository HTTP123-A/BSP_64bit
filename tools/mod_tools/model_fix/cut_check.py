"""cut_check.py OLD.mmod NEW.mmod: nothing that can be seen changed. Rays from outside (3 heights x 24 bearings, 0.15 m apart) meet the ship: the first face hit must lie at the same depth
(within 5 mm) with the same texture place (within 1/500 of the picture). Prints the share of different rays per level; > 0.02 % = FAIL; so do more than 0.002 % that now see more than 0.5 m deeper
(a gap: a frigate's deck edge let the white sea through at 0.016 %)."""
import sys, os; sys.path[:0] = [os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', p) for p in ('checks', os.path.join('mod', 'validate'))]; import ship_face_gaps as c, mmodio, numpy as np
def look(f):
    M = mmodio.Model(f); lv, names = c.rows(M, None); return lv
A, B = look(sys.argv[1]), look(sys.argv[2]); bad = 0
for k in A:
    S = []
    for lv in (A, B):
        P = lv[k][0]; n = np.cross(P[:, 1] - P[:, 0], P[:, 2] - P[:, 0]); m = np.linalg.norm(n, axis=1) > 1e-7; S.append((P[m], lv[k][1][m]))
    lo = np.minimum(S[0][0].min((0, 1)), S[1][0].min((0, 1))) - 1; hi = np.maximum(S[0][0].max((0, 1)), S[1][0].max((0, 1))) + 1; cell = 0.6; dim = np.ceil((hi - lo) / cell).astype(np.int64); G = [c.grid(P, lo, dim, cell, 0.02) for P, _ in S]; rays = diff = deep = through = 0; spots = []; far_ = []
    mid = (lo + hi) / 2; R = np.linalg.norm(hi - lo) / 2
    for el in (3, 20, 50):
        for az in range(0, 360, 15 if el < 50 else 45):
            e, z = np.radians(el), np.radians(az + 2.3); d = -np.array([np.cos(e) * np.sin(z), np.sin(e), np.cos(e) * np.cos(z)]); x = np.cross([0, 1, 0], d); x /= np.linalg.norm(x); y = np.cross(d, x)
            g = np.arange(-R, R, 0.3); gx, gy = np.meshgrid(g, np.arange(-22, 32, 0.3)); O = mid + gx.reshape(-1, 1) * x + gy.reshape(-1, 1) * y - d * (R + 5)
            h = [c.first(P, O, d, *G[i], lo, dim, cell, 2 * R + 10) for i, (P, _) in enumerate(S)]; hitany = np.isfinite(h[0][0]) | np.isfinite(h[1][0]); rays += hitany.sum()
            with np.errstate(invalid='ignore'): dt = np.abs(h[0][0] - h[1][0])
            uv = [];
            for i, (P, UV) in enumerate(S): j, u = h[i][1], h[i][2]; q = UV[j]; uv.append(q[:, 0] + u[:, :1] * (q[:, 1] - q[:, 0]) + u[:, 1:] * (q[:, 2] - q[:, 0]))
            w = hitany & ~((dt < 0.005) & (np.abs(uv[0] - uv[1]).max(1) < 0.004)); diff += w.sum(); hole = hitany & ~(dt < 0.005); deep += hole.sum(); through += (hitany & (h[1][0] > h[0][0] + 0.5)).sum(); far_ += np.minimum(np.nan_to_num(dt[hole], nan=99, posinf=99), 99).round(2).tolist(); spots += [(O[i] + d * min(h[0][0][i], h[1][0][i], 999)).round(1).tolist() for i in np.where(w)[0][:3]]
    p = 100 * diff / max(rays, 1); pt = 100 * through / max(rays, 1); bad |= p > 0.02 or pt > 0.002; print(f'level {k}: {rays} rays on the ship, {diff} different = {p:.4f} %, SEEN THROUGH {through} = {pt:.4f} %, {deep} at another depth (m: {sorted(far_)[::max(1, len(far_) // 6)][:7]})', spots[:4])
print('cutcheck', 'FAIL' if bad else 'PASS'); sys.exit(int(bad))
