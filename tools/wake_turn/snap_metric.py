# snap_metric.py - is the wake left behind in world space? For fixed sea points 2 L .. 6 L behind the ship (along its track), the trail
# coordinates must stay put (2 L .. 5 L = the reach of an Iowa at these speeds: past it nothing is drawn and the path end may move): y (metres from the track) constant, x growing only by the distance sailed. v8c (circle of the yaw rate now)
# vs v9 (sailed path). 1/30 s frames over 5 windows (straight, rudder over, mid turn, rudder back, straight again) + 10 s drift.
import sys, math, numpy as np
import wake_turn_render as w
OUT = sys.argv[1]
xs, zs, ps, Vs = w.manoeuvre(160.0)
snd = w.Sender(); path = None
wins = [(30.0, 'straight'), (62.0, 'rudder over'), (95.0, 'mid turn'), (117.0, 'rudder back'), (135.0, 'straight again')]
NF = 30   # frames per window (1 s)
gx, gz = np.meshgrid(np.arange(-200.0, 2000.0, 8.0), np.arange(-800.0, 1400.0, 8.0))
res = {}
for i in range(len(xs)):
    t = i * w.DT; x, z, psi, V = xs[i], zs[i], ps[i], Vs[i]; fx, fz = math.cos(psi), math.sin(psi)
    om = snd.yaw(x, z, fx, fz, V)
    if path is None: path = w.Path(x, z, fx, fz, V, t)
    else: path.step(x, z, fx, fz, t)
    for a, lab in wins:
        k = i - round(a / w.DT)
        if k in (0, NF) or 0 <= k <= NF and True:
            if not (0 <= k <= NF or k == round(10.0 / w.DT)): continue
        elif k != round(10.0 / w.DT): continue
        for tag in ('old', 'new'):
            pp = w.prep(x, z, fx, fz, V, om, path if tag == 'new' else None, t, old=(tag == 'old'))
            tr = w.trail_old(pp, gx, gz) if tag == 'old' else w.trail_new(pp, gx, gz)
            res.setdefault((a, lab, tag), []).append((k, tr[0].copy(), tr[1].copy(), path.odo))
    if t > 150: break
with open(OUT + '/snap_metric.txt', 'w') as f:
    f.write('fixed sea points 2-5 L behind the bow on the track (|y| < 0.4 x): change of their trail coordinates\n'
            '  dy = change of the distance from the track (0 = the wake stays where it was laid); dx_err = change of x minus the distance sailed\n')
    for (a, lab, tag), l in sorted(res.items()):
        l.sort(key=lambda r: r[0]); k0, x0, y0, o0 = l[0]
        m = (x0 > 2 * w.L) & (x0 < 5 * w.L) & (np.abs(y0) < 0.4 * x0)
        per = []
        for (ka, xa, ya, oa), (kb, xb, yb, ob) in zip(l[:-1], l[1:]):
            if kb - ka != 1: continue
            mm = m & (xb > 0) & (xa > 0); per.append(np.abs(yb - ya)[mm].max() if mm.any() else 0.0)
        kL, xL, yL, oL = l[-1]; mm = m & (xL > 0)
        dy10 = np.abs(yL - y0)[mm]; dx10 = np.abs((xL - x0) - (oL - o0))[mm]
        s = (f"t={a:5.0f}s {lab:15s} {tag}: per frame max |dy| {max(per):7.3f} m | over 10 s: |dy| mean {dy10.mean():7.2f} max {dy10.max():7.2f} m, "
             f"|dx_err| mean {dx10.mean():7.2f} max {dx10.max():7.2f} m")
        f.write(s + '\n'); print(s, flush=True)
