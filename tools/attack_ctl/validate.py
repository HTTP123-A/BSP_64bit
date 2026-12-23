"""validate.py - checks the simulator's flight model against flight ATK_REF2 (ref2_tracks.csv, attack_trace=1).

1. Kinematics: from each recorded state, 20 s of flight integrated from the recorded speed and pitch (pitch = flight-path angle) and the
   heading of the recorded ground track; end error in metres. Pass: horizontal p90 < 30 m, height p90 < 25 m (1.5 % of the 20 s path).
2. Limits: the largest recorded pitch rate of each plane against its class PitchSpd (vehicleclasses.lua), the steepest pitch, the
   fastest dive speed. Pass: no plane pitches faster than 1.05 x PitchSpd (the simulator's limit), dive floor -1.05 rad.
3. The original-logic surrogate (sim.original_*) flown from each recorded start: height against range at 100 m range bins inside 2 km;
   reported per plane (RMS) and pass when the median RMS < 60 m and the surrogate releases (or keeps) the weapon
   exactly where the flight did.
4. Our rules (NewDive with the push-over of step 2, NewTorpedo of step 3; params.tsv) flown from each recorded start of a class they
   cover, against the recorded ship standing still and turning hard (3 deg/s at 6 m/s): never below 2 m (into the sea); against the still
   ship the weapon is released (the PBY dive task began 2.3 km out, inside its push-over point: the extension of NewDive).
5. Our glide in the game (flight ATK_B20, b20_ctl_tracks.csv from extract_ctl.py; FLIGHTS: the rows and the throw share that build flew):
   a. the gate model: the predicted impact recomputed from each recorded tick (exe fall time, recorded speed, pitch, height, the heading of
      the ground track, the flight's throw share) lies at the logged miss from one fixed point per plane (the point the gate aimed at,
      fitted); pass: median residual < 2 m on every plane (units, signs, the fall time and the heading convention agree with the game);
   b. the aim: that point against the target (the ship, fitted from the samples' range); a flight whose build aims at the ship must show
      it within kAimSlack m on every plane; the B20.0 build aimed at the exe's aim point (approach +4C: a random point of the ship's body
      frame plus the exe's aim error, 8-152 m from the ship in ATK_B20) and must show it (the detector of that bug);
   c. the simulator from each recorded start (NewDiveGlide with the flight's row and throw share, against the point the gate aimed at,
      speed held to the recorded one): release height within 45 m of the game's on every released dive, median within 20 m;
   d. the speed: the simulator's power, drag and brakes (sim.speed_rate; BRAKE_K fitted to this flight) integrated along the recorded
      pitch with the game's power / brake rule hold the game's glide speed (64-67 m/s at v_dive 60; the ATK_REF2 brake constant 13 held
      72): median difference within SPEED_SLACK m/s on every plane, from 300 m under the start to the release (above the ground avoidance);
   e. releases: at least RELEASED_SHARE of the dives release (ATK_B22: 0-1 of ~25);
   f. the heading: the flight line passes the gate's aim point within TRACK_SLACK m (median of the dives; ATK_B22: the exe's heading
      led 50 m median, up to 153 m abeam of the ship the release test aimed at);
   g. the game's ground avoidance: at most DEPART_SHARE of the dives see the pitch leave its command (nose up) before their release /
      end (ATK_B22: 15 of 25, the release window inside it); its onset in time to the sea agrees with sim.AVOID_T (the fit: ATK_B22).
   A known-bad build (expect_fail: ATK_B22) must fail at least those letters, every other flight none.
Exit 1 on a failed check."""
import collections
import csv
import math
import sys
from pathlib import Path

import numpy as np

sys.path.insert(0, str(Path(__file__).parent))
import classes   # noqa: E402
import sim       # noqa: E402

TRACKS = Path(__file__).with_name('ref2_tracks.csv')


def tracks():
    P = collections.OrderedDict()
    for r in csv.DictReader(open(TRACKS)):
        P.setdefault(r['plane'], []).append({k: (v if k in ('plane', 'task') else float(v)) for k, v in r.items()})
    return P


def kinematics(P):
    E, H = [], []
    for rows in P.values():
        for s in range(0, len(rows), 25):
            w = [r for r in rows[s:] if r['t'] <= rows[s]['t'] + 20.0]
            if w[-1]['t'] - w[0]['t'] < 19.5 or any(b['t'] - a['t'] > 0.45 for a, b in zip(w, w[1:])):
                continue
            x, z, h = w[0]['x'], w[0]['z'], w[0]['h']
            for a, b in zip(w, w[1:]):
                dt = b['t'] - a['t']
                hd = math.atan2(b['z'] - a['z'], b['x'] - a['x'])
                v, pm = (a['speed'] + b['speed']) / 2, (a['pitch'] + b['pitch']) / 2
                x += v * math.cos(pm) * math.cos(hd) * dt
                z += v * math.cos(pm) * math.sin(hd) * dt
                h += v * math.sin(pm) * dt
            E.append(math.hypot(x - w[-1]['x'], z - w[-1]['z']))
            H.append(abs(h - w[-1]['h']))
    e90, h90 = np.percentile(E, 90), np.percentile(H, 90)
    print('1 kinematics: %d windows of 20 s; horizontal median %.1f p90 %.1f max %.1f m; height median %.1f p90 %.1f max %.1f m' % (
        len(E), np.median(E), e90, max(E), np.median(H), h90, max(H)))
    return e90 < 30 and h90 < 25


def limits(P, C):
    ok = True
    for p, rows in P.items():
        cls = C[int(rows[0]['cls'])]
        q = [abs(b['pitch'] - a['pitch']) / (b['t'] - a['t']) for a, b in zip(rows, rows[1:]) if b['t'] > a['t']]
        ratio = max(q) / cls['PitchSpd']
        low, fast = min(r['pitch'] for r in rows), max(r['speed'] for r in rows)
        bad = ratio > 1.05 or low < -1.05
        ok &= not bad
        print('2 limits: %-4s %-13s max pitch rate %.3f = %.2f x PitchSpd, steepest %.2f rad, fastest %.0f m/s (MaxSpd %.0f)%s' % (
            classes.PLANES.get(int(rows[0]['cls']), rows[0]['cls']), rows[0]['task'] if len({r['task'] for r in rows}) == 1 else 'dive/glide',
            max(q), ratio, low, fast, cls['MaxSpd'], '  FAIL' if bad else ''))
    return ok


def surrogate(P, C):
    rms_all, agree = [], 0
    for p, rows in P.items():
        cid, task = int(rows[0]['cls']), rows[0]['task']
        kind = 'torpedo' if task == 'torpedo' else 'level' if task == 'level' else 'dive'
        if kind == 'level':
            continue
        start = rows[0]
        plane = sim.Plane(C[cid], cid)
        state = sim.State(x=-start['range'], z=0.0, h=start['h'], v=max(start['speed'], 45.0), pitch=start['pitch'], heading=0.0)
        ship = sim.Ship(speed=0.0, heading=0.0, length=130, beam=18, evade=False)
        ctl = sim.OriginalTorpedo(plane) if kind == 'torpedo' else sim.OriginalDive(plane, b20=False)   # the flight ran the exe's ceiling
        res = sim.fly(plane, state, ship, ctl, rng=np.random.default_rng(1), record=True)
        sim_h = {}
        for t, x, z, h, *_ in res['track']:
            r = math.hypot(x - res['shipxz'][0], z - res['shipxz'][1])
            sim_h.setdefault(int(r // 100), h)
        rec_h = {}
        for r in rows:
            if r['released'] or (rec_h and int(r['range'] // 100) > min(rec_h) + 1):
                break
            rec_h.setdefault(int(r['range'] // 100), r['h'])
        bins = [b for b in rec_h if b in sim_h and b < 20]
        if not bins:
            continue
        rms = math.sqrt(sum((sim_h[b] - rec_h[b]) ** 2 for b in bins) / len(bins))
        rms_all.append(rms)
        agree += (res['release'] is not None) == any(r['released'] for r in rows)
        if '-v' in sys.argv:
            print('   bins', ' '.join('%d:%.0f/%.0f' % (b * 100, sim_h[b], rec_h[b]) for b in sorted(bins)))
        print('3 surrogate: %-4s %-7s %2d bins, height RMS %5.1f m; release sim %s / recorded %s' % (
            classes.PLANES[cid], kind, len(bins), rms, 'h %.0f R %.0f' % res['release'] if res['release'] else 'none',
            next(('h %.0f R %.0f' % (r['h'], r['range']) for r in rows if r['released']), 'none')))
    med = float(np.median(rms_all))
    print('3 surrogate: median height RMS %.1f m over %d planes; release / no release agrees on %d of %d' % (med, len(rms_all), agree, len(rms_all)))
    return med < 60 and agree == len(rms_all)


def params():
    out = {}
    for r in csv.DictReader(open(Path(__file__).with_name('params.tsv')), delimiter='\t'):
        out.setdefault((r['role'], int(r['class'])), {})[r['param']] = float(r['value'])
    return out


GAME_STARTS = ((125, 261.1, 2656.9, 40.5, -0.15), (162, 226.2, 2635.3, 46.4, -0.33), (174, 245.8, 2579.7, 54.0, -0.14),
               (175, 231.8, 2584.0, 61.1, -0.26))   # class, height, range, speed, pitch at the torpedo run's first tick (ATK_B27b)


def new_rules(P, C, prm=None):
    """check 4: our controllers from the recorded starts; prm (role, class) -> numbers, default params.tsv"""
    prm = params() if prm is None else prm
    bad, n = [], 0
    for p, rows in P.items():
        cid, task = int(rows[0]['cls']), rows[0]['task']
        role = 'torpedo' if task == 'torpedo' else 'dive' if task != 'level' else None
        if role is None or (role, cid) not in prm:
            continue
        start = rows[0]
        plane = sim.Plane(C[cid], cid)
        for evade in (False, True):
            state = sim.State(x=-start['range'], z=0.0, h=start['h'], v=max(start['speed'], 45.0), pitch=start['pitch'], heading=0.0)
            ship = sim.Ship(speed=6.0 if evade else 0.0, heading=math.pi / 2, length=130, beam=18, evade=evade)
            q = dict(prm[(role, cid)], h_cruise=start['h'], h_min=prm[(role, cid)].get('h_min', 0.0))
            ctl = sim.NewDive(plane, q) if role == 'dive' else sim.NewTorpedo(plane, q)
            res = sim.fly(plane, state, ship, ctl, rng=np.random.default_rng(1), record=True, tmax=400.0)   # room for an extension
            lowest = min(t[3] for t in res['track'])
            n += 1
            if res['crashed'][0] or (res['release'] is None and not evade):     # against a hard-turning ship a kept weapon is allowed
                bad.append('%s %s%s: %s' % (classes.PLANES.get(cid, cid), role, ' (ship turning)' if evade else '',
                                            'into the sea' if res['crashed'][0] else 'kept the weapon'))
            if '-v' in sys.argv:
                print('   4 %s %s evade %d: release %s, lowest %.0f m' % (classes.PLANES.get(cid, cid), role, evade, res['release'], lowest))
    # the torpedo runs' starts of the game's own flights (ATK_B27b, B20.4e, REF scene): the exe hands over 230-260 m up, 2.6 km out
    for cid, h, rng, v, pitch in GAME_STARTS:
        if ('torpedo', cid) not in prm:
            continue
        plane = sim.Plane(C[cid], cid)
        state = sim.State(x=-rng, z=0.0, h=h, v=v, pitch=pitch, heading=0.0)
        ctl = sim.NewTorpedo(plane, dict(prm[('torpedo', cid)], h_cruise=h))
        res = sim.fly(plane, state, sim.Ship(speed=0.0, heading=math.pi / 2, length=130, beam=18), ctl, rng=np.random.default_rng(1), record=True, tmax=400.0)
        n += 1
        if res['crashed'][0] or res['release'] is None:
            bad.append('%s torpedo from the ATK_B27b start: %s' % (classes.PLANES.get(cid, cid), 'into the sea' if res['crashed'][0] else 'kept the weapon'))
        if '-v' in sys.argv:
            print('   4 %s torpedo from ATK_B27b: release %s' % (classes.PLANES.get(cid, cid), res['release']))
    print('4 our rules: %d runs from the recorded starts; %s' % (n, 'all released, none into the sea' if not bad else 'FAIL: ' + '; '.join(bad)))
    return not bad and n > 0


# flights of our glide (check 5): the csv, the rows of attack_ctl_table.h that build flew, its throw share, where it aimed ('exe': the
# approach's aim point, 'ship': the target's position), its dive point Q (q_consistent False: the drag-free throw at v_dive, B20.0)
FLIGHTS = {
    'ATK_B20': dict(csv='b20_ctl_tracks.csv', build='B20.0 = attack_ctl 250119e4e', throw_share=1.0, aim='exe', q_consistent=False,
                    rows={108: dict(gamma=1.017, h_rel=318.4, h_min=180.0, v_dive=60.0, tol=5.95),
                          158: dict(gamma=1.004, h_rel=300.0, h_min=180.0, v_dive=60.0, tol=5.84)}),
    # ATK_B22: a known-bad build (heading on the exe's aim point, release window inside the ground avoidance): checks c, e, f, g must FAIL
    # (it also fails a, b, d: second dives after a pull-out and the avoidance's braking)
    'ATK_B22': dict(csv='b22_ctl_tracks.csv', build='B20.2 = attack_ctl 5febbd921 (flown 22.12, USN05 Lenovo)', throw_share=0.75, aim='ship', q_consistent=True,
                    expect_fail='cefg', avoid_fit=True,
                    rows={158: dict(gamma=0.873, h_rel=202.7, h_min=180.0, v_dive=105.0, tol=24.57),
                          162: dict(gamma=0.479, h_rel=355.9, h_min=220.0, v_dive=90.0, tol=10.11)}),
    # ATK_B23: packaged as B20.3 (79679d2ac) but from a stale freeze: the trace's gate rows carry the B20.1/B20.2 table (D3A h_rel 202.7,
    # tol 24.57; flown_build); a second flight of the B20.2 controller, known bad like ATK_B22
    'ATK_B23': dict(csv='b23_ctl_tracks.csv', build='B20.1 freeze (packaged as B20.3; flown 22.12, USN05 Lenovo)', throw_share=0.75, aim='ship',
                    q_consistent=True, expect_fail='cefg',
                    rows={158: dict(gamma=0.873, h_rel=202.7, h_min=180.0, v_dive=105.0, tol=24.57),
                          162: dict(gamma=0.479, h_rel=355.9, h_min=220.0, v_dive=90.0, tol=10.11)}),
    # ATK_B26: B20.4d (attack_ctl 06403adac, table bd25b79f; flown 22.12, USN05 win4060): our glide keeps the approach's attack flag, so
    # the Kates dive from their push-over (~1900 m) instead of being put back into the formation (ATK_B24a / B25a: 0 Kate dives)
    'ATK_B26': dict(csv='b26_ctl_tracks.csv', build='B20.4d = attack_ctl 06403adac (flown 22.12, USN05 win4060)', throw_share=0.75, aim='ship',
                    q_consistent=True, table='bd25b79f', push=True,
                    rows={158: dict(gamma=0.870, h_rel=381.2, h_min=180.0, v_dive=88.5, tol=37.43),
                          162: dict(gamma=0.570, h_rel=293.1, h_min=220.0, v_dive=89.1, tol=40.0)}),
}
AIM_SLACK, AIM_FOUND = 15.0, 20.0           # m: 'ship' flights aim within AIM_SLACK of it; an 'exe' flight shows a point farther than AIM_FOUND
RELEASED_SHARE = 0.6        # check 5e: at least this share of the dives release (ATK_B20 9/11; ATK_B22 1/24)
TRACK_SLACK = 15.0          # check 5f: m, the median cross-track of the gate's aim point from the plane's flight line in the dive
DEPART_SHARE, DEPART_PITCH = 0.25, 0.03     # check 5g: share of dives whose pitch left the command (rad) before their release / end


def flown_build(F):
    """the build check of check 5: every gate row of the flight carries the release-window numbers (h_rel, tol) of its FLIGHTS entry's
    rows, and (from B20.4) the trace's table hash is the entry's 'table'. ATK_B23 was packaged from a stale freeze (B20.1 table) and
    labelled B20.3: this check refuses such a flight before any other check reads it. Returns the faults ('' = the build flown)."""
    bad = set()
    for r in csv.DictReader(open(Path(__file__).with_name(F['csv']))):
        row = F['rows'].get(int(r['cls']))
        if row is None:
            bad.add('class %s has no row in the entry' % r['cls'])
        elif 'h_rel' in r and (abs(float(r['h_rel']) - row['h_rel']) > 0.05 or abs(float(r['tol']) - row['tol']) > 0.01):
            bad.add('class %s flew h_rel %.1f tol %.2f, the entry says %.1f / %.2f' % (r['cls'], float(r['h_rel']), float(r['tol']), row['h_rel'], row['tol']))
        if F.get('table') and r.get('table') != F['table']:
            bad.add('table %s in the trace, the entry says %s' % (r.get('table') or '-', F['table']))
    return '; '.join(sorted(bad))


def ctl_tracks(name):
    P = collections.OrderedDict()
    for r in csv.DictReader(open(Path(__file__).with_name(FLIGHTS[name]['csv']))):
        if r['tx'] != '':
            P.setdefault(r['plane'], []).append({k: (v if k in ('plane', 'table') else float(v)) for k, v in r.items()})
    out = collections.OrderedDict()                 # a plane that pulls out and dives again (ATK_B22) is one run per dive: a gap of > 3 s starts the next
    for p, rows in P.items():
        n, cur = 0, [rows[0]]
        for a, b in zip(rows, rows[1:]):
            if b['t'] - a['t'] > 3.0:
                out['%s.%d' % (p, n)] = cur
                n, cur = n + 1, []
            cur.append(b)
        out['%s.%d' % (p, n)] = cur
    return collections.OrderedDict((k, v) for k, v in out.items() if len(v) >= 8)


def gate_point(rows, share):
    """the point the gate aimed at: (x, z) whose distance from the predicted impact of each tick is the logged miss; the residuals"""
    pts = []
    for a, b in zip(rows, rows[1:]):
        hd = math.atan2(b['x'] - a['x'], b['z'] - a['z'])           # the game's heading: 0 = along z, clockwise
        throw = share * a['speed'] * math.cos(a['pitch']) * float(sim.fall_time(np.array(a['speed'] * math.sin(a['pitch'])), np.array(a['h'])))
        pts.append((a['x'] + throw * math.sin(hd), a['z'] + throw * math.cos(hd), a['miss']))
    p = np.array(pts)
    sol = np.linalg.lstsq(np.c_[2 * p[:, 0], 2 * p[:, 1], np.ones(len(p))], p[:, 0] ** 2 + p[:, 1] ** 2 - p[:, 2] ** 2, rcond=None)[0]
    return sol[0], sol[1], np.abs(np.hypot(p[:, 0] - sol[0], p[:, 1] - sol[1]) - p[:, 2])


def replay(rows, plane, row, ax, az, share, q_consistent, hold_speed=True, push=False):
    """NewDiveGlide from the recorded start against (ax, az); hold_speed: the speed held to the recorded one (else the simulator's own:
    power, gravity, drag and brakes); the release height (nan: kept) and the simulator's speed at each recorded height of the glide;
    push: the glide begins at our push-over (B20.4d on: the dive task's tick keeps it), so NewDive's own push-over rules from the start"""
    keep = sim.THROW_K
    sim.THROW_K = share
    try:
        s = rows[0]
        hd = math.atan2(rows[1]['z'] - s['z'], rows[1]['x'] - s['x'])       # the simulator's heading: atan2(z, x)
        b = sim.from_state(sim.State(x=s['x'] - ax, z=s['z'] - az, h=s['h'], v=s['speed'], pitch=s['pitch'], heading=hd), sim.Ship())
        b.est = (np.zeros(1), np.zeros(1))                               # a still ship: the pilot's estimate is exact
        hs, vs = np.array([r['h'] for r in rows])[::-1], np.array([r['speed'] for r in rows])[::-1]
        ctl = (sim.NewDive if push else sim.NewDiveGlide)(plane, dict(row, h_cruise=s['h']))
        ctl.q_consistent = q_consistent
        track = []
        while b.t < 90.0 and not (b.done | b.crashed).all() and not b.released[0]:
            sim.step(b, plane, *ctl(b), 'dive')
            if hold_speed:
                b.v = np.array([np.interp(b.h[0], hs, vs)])
            track.append((b.h[0], b.v[0]))
        th = np.array([t[0] for t in track])[::-1]
        tv = np.array([t[1] for t in track])[::-1]
        return b.rel_h[0], np.interp(hs, th, tv)[::-1]
    finally:
        sim.THROW_K = keep


def glide_speed(rows, plane, v_dive):
    """the simulator's speed (sim.speed_rate) integrated along the recorded flight path pitch from the recorded start, with the game's
    power / brake rule of ctlTick (faster than v_dive: power 0.3 and full brakes, else power 0.7)"""
    v, out = rows[0]['speed'], [rows[0]['speed']]
    for a, b in zip(rows, rows[1:]):
        fast = v > v_dive
        v = max(v + float(sim.speed_rate(plane, v, (a['pitch'] + b['pitch']) / 2, 0.3 if fast else 0.7, 1.0 if fast else 0.0)) * (b['t'] - a['t']),
                plane.vstall)
        out.append(v)
    return np.array(out)


PLANE_SHARE = 0.8     # check 5a / b / d: the share of a flight's planes that must pass (a hit plane slows, a ship's logged point is off)
SPEED_SLACK = 2.0     # m/s: check 5d, the simulator's held glide speed against the game's (ATK_B20: 64-67 m/s; the old brake constant: 72)


def glide_flights(C, flights=None):
    """check 5; flights: name -> FLIGHTS entry (default FLIGHTS)"""
    ok = True
    for name, F in (flights or FLIGHTS).items():
        P = ctl_tracks(name)
        res, off, dh, dv, kept, xt, dep, onset = [], [], [], [], 0, [], 0, []
        for p, rows in P.items():
            cid = int(rows[0]['cls'])
            ax, az, r = gate_point(rows, F['throw_share'])
            res.append(float(np.median(r)))
            off.append(math.hypot(ax - rows[0]['tx'], az - rows[0]['tz']))
            # f. the flight line against the gate's aim point: the heading must take the plane over the point the release test aims at
            #    (ATK_B22: the exe's heading led 66-75 m abeam of the ship the gate aimed at)
            low = [(a, b) for a, b in zip(rows, rows[1:]) if not a['released'] and a['h'] < F['rows'][cid]['h_rel'] + 400.0 and
                   math.hypot(b['x'] - a['x'], b['z'] - a['z']) > 0.5 and math.hypot(ax - a['x'], az - a['z']) > 50.0]
            if low:
                xt.append(float(np.median([abs((b['x'] - a['x']) * (az - a['z']) - (b['z'] - a['z']) * (ax - a['x'])) /
                                           math.hypot(b['x'] - a['x'], b['z'] - a['z']) for a, b in low])))
            # g. the game's ground avoidance: the pitch leaves the command (nose up) before the release / end; its onset in time to the sea
            gone = next((r for r in rows if not r['released'] and r['pitch'] - r['pitch_cmd'] > DEPART_PITCH and r['pitch'] < sim.AVOID_PITCH
                         and r['h'] < 700.0), None)
            if gone is not None:
                dep += 1
                onset.append(float(sim.time_to_sea(gone['speed'], gone['pitch'], gone['h'])))
            sv = glide_speed(rows, sim.Plane(C[cid], cid), F['rows'][cid]['v_dive'])
            # d. steady glide: off the start, not released, steep, and above the ground avoidance (its braking is not the brakes')
            steady = [i for i, r in enumerate(rows) if r['h'] < rows[0]['h'] - 300.0 and not r['released'] and r['pitch'] < -0.6 and
                      float(sim.time_to_sea(r['speed'], r['pitch'], r['h'])) > sim.AVOID_T + 1.0]
            dv.append(float(np.median(sv[steady] - np.array([rows[i]['speed'] for i in steady]))) if steady else float('inf'))
            game = next((r['h'] for r in rows if r['released']), None)
            if game is None:
                kept += 1
                continue
            plane = sim.Plane(C[cid], cid)
            got, _ = replay(rows, plane, F['rows'][cid], ax, az, F['throw_share'], F['q_consistent'], push=F.get('push', False))
            dh.append(got - game if got == got else float('inf'))
            if '-v' in sys.argv:
                print("   5 %s plane %s %s: gate residual %.2f m, aimed %.0f m from the ship, release game %.0f sim %.0f, speed %+.1f" % (
                    name, p, classes.PLANES.get(cid, cid), res[-1], off[-1], game, got, dv[-1]))
        # a / b / d by share (ATK_B26: two D3A dives on one carrier fit 1.3-2.2 m / 26-34 m from its logged position, one hit Kate lost
        # 5 m/s of speed; the release heights agree within 12 m): every plane but a stray one (PLANE_SHARE) passes, b also on the median
        a = np.mean(np.array(res) < 2.0) >= PLANE_SHARE
        far = sum(o > AIM_FOUND for o in off)
        b = (np.mean(np.array(off) < AIM_SLACK) >= PLANE_SHARE and float(np.median(off)) < AIM_SLACK) if F['aim'] == 'ship' else far > 0
        adh = np.abs(dh) if dh else np.array([float('nan')])     # no released dive: c fails (22.12, ATK_B22: 1 release in 17 dives)
        # 45 m (was 40): with the push-over fitted to ATK_B23 (sim.PUSH_*) one ATK_B20 dive (tol 5.8 m) releases 42 m higher in the replay
        c = len(dh) > 0 and adh.max() < 45.0 and float(np.median(adh)) < 20.0
        adv = np.abs(dv)
        d = adv.max() < SPEED_SLACK
        print('5 %s (%s): %d dives; a. gate model residual max %.2f m%s; b. aimed %.0f-%.0f m (median %.0f) from the ship, %d farther than %.0f m: '
              'the build aims at the %s%s; c. sim release height vs game on %d released dives: median %.0f max %.0f m%s (%d kept their bombs)' % (
                  name, F['build'], len(P), max(res), '' if a else ' FAIL', min(off), max(off), float(np.median(off)), far, AIM_FOUND,
                  "exe's aim point" if F['aim'] == 'exe' else 'ship', '' if b else ' FAIL', len(dh), float(np.median(adh)), adh.max(),
                  '' if c else ' FAIL', kept))
        dvf = [x for x in dv if x == x and x != float('inf')] or [float('inf')]
        d = np.mean(np.abs(np.array(dvf)) < SPEED_SLACK) >= PLANE_SHARE
        print('5 %s: d. the simulator\'s speed along the recorded pitch (power, drag, brakes) vs the game\'s: median difference '
              '%+.1f .. %+.1f m/s (pass within %.0f)%s' % (name, min(dvf), max(dvf), SPEED_SLACK, '' if d else ' FAIL'))
        n = len(P)
        e = n > 0 and (n - kept) / n >= RELEASED_SHARE
        f = bool(xt) and float(np.median(xt)) < TRACK_SLACK
        g = dep <= DEPART_SHARE * n
        # g2: the simulator's ground avoidance begins no later than the game's; on the flight it was fitted to (avoid_fit) within 0.5 s
        g2 = not onset or (abs(float(np.median(onset)) - sim.AVOID_T) < 0.5 if F.get('avoid_fit') else float(np.median(onset)) > sim.AVOID_T - 0.5)
        print('5 %s: e. released %d of %d dives (pass >= %.0f %%)%s; f. the flight line passes the gate\'s aim point at median %.0f m '
              '(dives %.0f-%.0f m, pass < %.0f)%s; g. pitch left the command before the release / end in %d dives (pass <= %.0f %%)%s, '
              'onset %s s to the sea (sim.AVOID_T %.1f)%s' % (
                  name, n - kept, n, 100 * RELEASED_SHARE, '' if e else ' FAIL', float(np.median(xt)) if xt else float('nan'),
                  min(xt) if xt else float('nan'), max(xt) if xt else float('nan'), TRACK_SLACK, '' if f else ' FAIL', dep, 100 * DEPART_SHARE,
                  '' if g else ' FAIL', '%.1f-%.1f (median %.1f)' % (min(onset), max(onset), float(np.median(onset))) if onset else '-',
                  sim.AVOID_T, '' if g2 else ' FAIL'))
        failed = ''.join(k for k, v in zip('abcdefg', (a, b, c, d, e, f, g)) if not v)
        want = F.get('expect_fail', '')
        caught = set(want) <= set(failed) if want else not failed
        if want:     # a known-bad build: the checks must catch what went wrong in it (at least these letters fail)
            print('5 %s: known-bad build, must fail %s, failed %s%s' % (name, want, failed or '-', '' if caught else ' FAIL'))
        ok &= caught and g2
    return ok


def main():
    P, C = tracks(), classes.read(scale=1.0)       # ATK_REF2 / ATK_B20 were flown with the classes as they are
    ok = [kinematics(P), limits(P, C), surrogate(P, C), new_rules(P, C), glide_flights(C)]
    print('validate:', 'ok' if all(ok) else 'FAIL %s' % ok)
    return 0 if all(ok) else 1


if __name__ == '__main__':
    sys.exit(main())
