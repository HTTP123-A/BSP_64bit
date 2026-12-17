# map_check.py - v9b: the trail map (128^2 bilinear, what the shaders read) against the exact path walk (v9), in the hard turn.
import sys, math, numpy as np
import wake_turn_render as w
OUT = sys.argv[1]
xs, zs, ps, Vs = w.manoeuvre(160.0)
snd = w.Sender(); path = None; times = [78.0, 94.0, 110.0, 118.0, 126.0, 145.0]
lines = ['trail map (v9b) vs exact path walk (v9), 1 m grid, Iowa 90 deg turn; region = where the wake is (|arm foam| or |h| > 0.01 in either)']
for i in range(len(xs)):
    t = i * w.DT; x, z, psi, V = xs[i], zs[i], ps[i], Vs[i]; fx, fz = math.cos(psi), math.sin(psi)
    om = snd.yaw(x, z, fx, fz, V)
    if path is None: path = w.Path(x, z, fx, fz, V, t)
    else: path.step(x, z, fx, fz, t)
    if not any(abs(t - s) < w.DT / 2 for s in times): continue
    p = w.prep(x, z, fx, fz, V, om, path, t, old=False)
    bx, bz = p['bx'], p['bz']
    gx, gz = np.meshgrid(np.arange(bx - 900, bx + 300, 1.0), np.arange(bz - 900, bz + 300, 1.0))
    tm = w.trail_new(p, gx, gz); te = w.trail_new_walk(p, gx, gz)
    am, ae = w.armT(p, 0.6, tm), w.armT(p, 0.6, te); hm, he = w.shipT(p, gx, gz, 0.6, tm), w.shipT(p, gx, gz, 0.6, te)
    reg = (np.abs(ae[0]) > 0.01) | (np.abs(am[0]) > 0.01) | (np.abs(he[0]) > 0.01) | (np.abs(hm[0]) > 0.01)
    near = reg & (te[0] > 0) & (te[0] < 8 * w.L)
    dy = np.abs(tm[1] - te[1])[near]; dx = np.abs(tm[0] - te[0])[near]
    df = np.abs(am[0] - ae[0])[reg]; dh = np.abs((hm[0] + am[3]) - (he[0] + ae[3]))[reg]; ds = np.hypot(hm[1] + am[1] - he[1] - ae[1], hm[2] + am[2] - he[2] - ae[2])[reg]
    s = (f"t={t:5.0f}s: trail |dx| mean {dx.mean():.3f} p99 {np.percentile(dx, 99):.3f} m, |dy| mean {dy.mean():.3f} p99 {np.percentile(dy, 99):.3f} m | arm foam |d| mean {df.mean():.4f} p99 {np.percentile(df, 99):.3f} | "
         f"height |d| mean {dh.mean():.4f} p99 {np.percentile(dh, 99):.3f} m | slope |d| mean {ds.mean():.4f} p99 {np.percentile(ds, 99):.3f}")
    lines.append(s); print(s, flush=True)
open(OUT + '/map_check.txt', 'w').write('\n'.join(lines) + '\n')
