"""ga_judge.py guest64.log --data GAME --tables TABLES.json - did a gun fire through its own ship? (flight ga_run.sh, lines "ATTACK .. event=shot": gun_fire.h traceShot)

Every round of the test ships is laid against the ship's own model, with the geometry of tools/mod/validate/gun_arcs.py (blocked elevations at a yaw):
THROUGH  rounds whose barrel pointed more than half a degree inside a blocked range (half a degree outside a window the game lets a gun fire)
RAY      the same asked in another way: the line from the logged muzzle along the logged barrel against the triangles, in the ship's frame (counts thin things, too)
FIRED    rounds per 30 degrees of bearing from the bow; a ship with less than MIN rounds or fewer than SECTORS of 12 sectors is NOT MEASURED, so that
         "0 through the ship" cannot mean "nothing fired"
MATCH    the logged muzzle against the muzzle this tool works out from yaw, pitch and the models: more than 1 m apart (median) = NOT MEASURED
Exit 0 = PASS, 1 = FAIL, 2 = NOT MEASURED."""
import argparse, collections, json, math, os, re, sys
from concurrent.futures import ProcessPoolExecutor
for _v in ('OPENBLAS_NUM_THREADS', 'OMP_NUM_THREADS', 'MKL_NUM_THREADS'): os.environ.setdefault(_v, '1')     # before numpy: its 100 threads for a 3 x 3 matrix only burn the machine
import numpy as np
H = os.path.dirname(os.path.abspath(__file__))
for d in (os.path.join(os.path.dirname(os.path.dirname(H)), 'mod', 'validate'), H): sys.path.insert(0, d) if os.path.isfile(os.path.join(d, 'gun_arcs.py')) else None
import gun_arcs as G
MIN, SECTORS = 60, 10
SHOT = re.compile(r'ATTACK t=([\d.e+-]+) plane=\d+ event=shot unit=(\d+) class=(\d+) mount=(-?\d+) yaw=(\S+) pitch=(\S+) from=(\S+),(\S+),(\S+) way=(\S+),(\S+),(\S+)')


def rays(T, o, d, far=400.0):
    """nearest hit of the line o + t d (t > 0.3 m) with the triangles T, None = free (Moeller-Trumbore)"""
    e1, e2 = T[:, 1] - T[:, 0], T[:, 2] - T[:, 0]; h = np.cross(d, e2); a = (e1 * h).sum(1); ok = np.abs(a) > 1e-9; f = np.where(ok, 1 / np.where(ok, a, 1), 0)
    s = o - T[:, 0]; u = f * (s * h).sum(1); q = np.cross(s, e1); v = f * (q @ d); t = f * (e2 * q).sum(1)
    k = ok & (u >= 0) & (v >= 0) & (u + v <= 1) & (t > 0.3) & (t < far); return float(t[k].min()) if k.any() else None


def ship(job):
    """one test ship: (printed lines, state, numbers)"""
    a, cid, name, S = job; C, D = json.load(open(a.tables)); data = G.Data([a.data]); L = []
    c = C[str(cid)]; T, N, slots = G.ship_model(data.path(c['mesh'])); guns = {}; dist = []; through, ray, fired = (collections.Counter() for _ in range(3)); sect = np.zeros((2, 12), int); seenA, seenR, ex = {}, {}, {}
    for p, t, yaw, pitch, fx, fy, fz, wx, wy, wz in S:                                      # mount p = Platforms[p] (MATCH would show it)
        q = c['platforms'].get(str(p))
        if q is None or p not in slots or str(q['dev']) not in D or not G.is_gun(D[str(q['dev'])]): fired['other'] += 1; continue
        if p not in guns:
            piv, muz = G.gun_model(data.path(D[str(q['dev'])]['mesh'])); guns[p] = (piv, muz, [G.Around(T, N, slots[p], piv, [g], -25) for g in muz], 'ARTILLERY' in D[str(q['dev'])]['fn'].upper())
        piv, muz, As, art = guns[p]; fired[p] += 1; way = np.array([wx, wy, wz]); at = np.array([fx, fy, fz])
        sect[0 if art else 1, int((math.degrees(math.atan2(wx, wz)) % 360) // 30)] += 1
        y, e = math.radians(-yaw), math.radians(pitch); R = np.array([[math.cos(y), 0, -math.sin(y)], [0, 1, 0], [math.sin(y), 0, math.cos(y)]]) @ As[0].F[:3, :3]; far = []
        for g in muz:                                                                       # which muzzle fired, and how far from the one of the models
            up, out = g[1] - piv[1], g[2] - piv[2]; far.append(float(np.linalg.norm(As[0].F[3, :3] + np.array([g[0], piv[1] + up * math.cos(e) + out * math.sin(e), piv[2] + out * math.cos(e) - up * math.sin(e)]) @ R - at)))
        gun = int(np.argmin(far)); dist.append(far[gun]); k = p, gun, round(yaw * 4) / 4
        if k not in seenA: seenA[k] = G.blocked_at(As[gun], k[2])[::2]
        B, who = seenA[k]
        if any(lo + G.HALF < pitch < hi - G.HALF for lo, hi in B): through[p] += 1; ex.setdefault(p, (t, yaw, pitch, max(who, key=who.get) if who else '?'))
        k = p, gun, round(yaw * 2), round(pitch * 2)
        if k not in seenR: near = As[gun]; seenR[k] = rays(near.R[near.near(-yaw)].astype('f8') + near.F[3, :3], at, way)   # only the triangles on that bearing
        ray[p] += seenR[k] is not None
    n = sum(v for k, v in fired.items() if k != 'other'); s = int((sect.sum(0) > 0).sum()); match = float(np.median(dist)) if dist else 99.0; x = sum(through.values())
    state = 'FAIL' if x else 'NOT MEASURED' if n < MIN or s < SECTORS or match > 1 else 'PASS'
    L.append('%-12s %-10s class %d: %d rounds of %d guns, THROUGH its own ship %d (%d guns), RAY %d, MATCH %.2f m, sectors %d of 12' % (state, name, cid, n, len(guns), x, len(through), sum(ray.values()), match, s))
    L.append('     FIRED artillery per 30 deg from the bow ' + ' '.join(map(str, sect[0])) + ' | light AA ' + ' '.join(map(str, sect[1])))
    for p, k in through.most_common(6): L.append('     mount %d %s: %d of %d rounds, first t %.1f yaw %.1f pitch %.1f (%s)' % (p, c['platforms'][str(p)]['name'], k, fired[p], *ex[p]))
    return L, state, dict(name=name, rounds=n, guns=len(guns), through=x, through_guns=len(through), ray=sum(ray.values()), match=match, sectors=sect.tolist(), per_gun={str(p): [fired[p], through[p], ray[p]] for p in guns})


def main():
    ap = argparse.ArgumentParser(); ap.add_argument('log'); ap.add_argument('--data', required=True); ap.add_argument('--tables', required=True); ap.add_argument('--json'); a = ap.parse_args()
    shots = collections.defaultdict(list); ships = {}
    for l in open(a.log, errors='replace'):
        m = SHOT.search(l)
        if m: shots[int(m[3])].append((int(m[4]), float(m[1]), *[float(x) for x in m.groups()[4:]]))
        m = re.search(r'GA ship (\d+) class (\d+) (.*)', l)
        if m: ships[int(m[2])] = m[3].strip()
    if not ships: print('GA_JUDGE NOT MEASURED: no test ships in the log'); return 2
    with ProcessPoolExecutor(5) as ex: got = list(ex.map(ship, [(a, c, n, shots.get(c, [])) for c, n in ships.items()]))
    for L, _, _ in got: print('\n'.join(L))
    if a.json: json.dump({c: g[2] for c, g in zip(ships, got)}, open(a.json, 'w'))
    bad, unknown = (sum(g[1] == s for g in got) for s in ('FAIL', 'NOT MEASURED'))
    print('GA_JUDGE', 'FAIL: guns fired through their own ship on %d of %d ships' % (bad, len(ships)) if bad else 'NOT MEASURED: %d ships' % unknown if unknown else 'PASS: %d ships, no round through its own ship' % len(ships))
    return 1 if bad else 2 if unknown else 0


if __name__ == '__main__': sys.exit(main())
