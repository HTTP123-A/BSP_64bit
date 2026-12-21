"""dive_gate.py [REF.csv] [--selftest] - replays the release tests of the exe's push-over dive (DiveBomb/aimdive, 9C58D0) and torpedo
prepare (9D1500) on the recorded attack flights (reference_tracks.csv, 12 flights of the REF_tracks scene) and says, per flight, which test
keeps the weapon on the plane.

Dive (9C60A6..9C60FB): release when height above the target < ceiling +A8 (robots.lua DiveBombReleaseAlt, random in {350,450} SPNormal or
{250,300} veteran), the delay +1C <= 0 and |local| < 25 (CE3880). local = along-track distance to the aim point minus the bomb's throw;
the throw uses the exe's fall time 7BCC80: u = vy - 3, t = (u + sqrt(u*u + 2 g h)) / g, g = 9.8100004196167. The dive ends (flag +18,
9C6154) once height < ceiling * 0.5 (D7A280). Not modelled: the aim offsets (DiveBombTargetH/VError, AimPrecDist), the ramp factor of the
local (9C5C9B) and target lead; so the model is checked against the flights that did release (SBD, Emily): it must put the recorded
release where its gate opens.
Torpedo: reported only (height and range at the release, or the heights on the run); the gates need +98 / +90, which the log lacks.

Exit 1 when a flight disagrees with the model (a release where the gate never opens, or a gate that opens on a flight with no release).
--selftest: the real flights must agree, and a plant (the ship of the released flights moved 150 m along the run) must be caught."""
import csv
import math
import sys
from collections import OrderedDict
from pathlib import Path

G = 9.8100004196167
AIM = 25.0
CEILINGS = (250.0, 450.0)                           # robots.lua DiveBombReleaseAlt: veteran {250,300}, SPNormal {350,450}
TOL = 1.0                                         # s: the request (7BBBA0) comes up to this long before the recorded reloading flag
MARGIN = 20.0                                     # m: what the model leaves out (aim offsets, ramp factor, lead)


def flights(path, plant=0.0):
    jobs = OrderedDict()
    for r in csv.DictReader(open(path)):
        jobs.setdefault(r['job'], []).append(r)
    out = []
    for job, rows in jobs.items():
        cmd = [r['command'] for r in rows if r['command'] not in ('nocommand',)][0]
        rel = next((float(r['t']) for r in rows if r['reloading'] == 'true'), None)
        samples, prev = [], None
        for r in rows:
            if r['command'] == 'nocommand':
                continue
            if r['command'] != cmd:
                break
            t, x, y, z = (float(r[k]) for k in ('t', 'px', 'py', 'pz'))
            if prev and t - prev[0] > 1e-3:
                dt = t - prev[0]
                v = ((x - prev[1]) / dt, (y - prev[2]) / dt, (z - prev[3]) / dt)
                sx, sz = float(r['sx']), float(r['sz'])
                if plant and rel is not None:        # plant: the ship of a flight that released moves 150 m further along the run
                    hx, hz = rows[0]['fwd_x'], rows[0]['fwd_z']
                    n = math.hypot(float(hx), float(hz)) or 1.0
                    sx, sz = sx + plant * float(hx) / n, sz + plant * float(hz) / n
                samples.append(dict(t=t, h=y - float(r['sy']), x=x, z=z, v=v, sx=sx, sz=sz,
                                    roll=float(r['rot_z']), reloading=r['reloading'] == 'true'))
            prev = (t, x, y, z)
        out.append(dict(job=job, plane=rows[0]['plane'], cmd=cmd, release=rel, samples=samples))
    return out


def dive_local(s):
    vx, vy, vz = s['v']
    dx, dz = s['sx'] - s['x'], s['sz'] - s['z']
    vh = math.hypot(vx, vz)
    along = (dx * vx + dz * vz) / vh if vh > 1e-6 else math.hypot(dx, dz)
    u = vy - 3.0
    h = max(s['h'], 0.0)
    fall = (u + math.sqrt(u * u + 2 * G * h)) / G
    return along - vh * fall


def dive_released_ok(f):
    """a flight that released: some tick in the TOL before the recorded release passes the aim test within MARGIN, below the highest ceiling"""
    return any(f['release'] - TOL <= s['t'] <= f['release'] and s['h'] < max(CEILINGS) and abs(dive_local(s)) < AIM + MARGIN
               for s in f['samples'])


def dive_shut_ceiling(samples):
    """a flight that kept its bombs: the highest ceiling of robots.lua's range for which the gate stays shut on every tick of the dive window
    (ceiling/2 < h < ceiling) even with the model's MARGIN against it, or None when every ceiling would have released"""
    shut = None
    for c in [250.0 + 5 * i for i in range(41)]:
        window = [s for s in samples if c * 0.5 < s['h'] < c and not s['reloading']]
        if all(abs(dive_local(s)) >= AIM - MARGIN for s in window):
            shut = c
    return shut


def torpedo_run(f):
    """height and range on the run: at the release, or (no release) the lowest height inside 1000 m and the height in the release band
    450-650 m (robots.lua TorpReleaseDistNear/Far, SPNormal)"""
    def rng(s):
        return math.hypot(s['sx'] - s['x'], s['sz'] - s['z'])
    run = [s for s in f['samples'] if not s['reloading']]
    if f['release'] is not None:
        s = run[-1] if run else None
        return 'released at h %.0f m, range %.0f m' % (s['h'], rng(s)) if s else 'released'
    inside = [s for s in run if rng(s) < 1000]
    band = [s['h'] for s in run if 450 <= rng(s) <= 650]
    low = min(inside, key=lambda s: s['h']) if inside else None
    return 'no release: height %s m in the 450-650 m band, lowest %s inside 1000 m' % (
        '%.0f-%.0f' % (min(band), max(band)) if band else '-', '%.0f m at range %.0f m' % (low['h'], rng(low)) if low else '-')


def judge(path, plant=0.0, show=True):
    bad = []
    for f in flights(path, plant):
        if f['cmd'] == 'divebomb':
            near = [s for s in f['samples'] if s['h'] < max(CEILINGS) and not s['reloading']]
            best = min(((abs(dive_local(s)), s['h']) for s in near), default=(float('nan'), float('nan')))
            low = [abs(dive_local(s)) for s in near if s['h'] < min(CEILINGS) + 50]
            if f['release'] is not None:
                agree, why = dive_released_ok(f), 'aim test passed at the release'
            else:
                shut = dive_shut_ceiling(f['samples'])
                agree = shut is not None or not near
                why = 'no dive below %d m' % max(CEILINGS) if not near else (
                    'aim test holds it: |local| >= %d m below %d m (gate shut for ceilings up to %d m)' % (min(low) if low else -1, min(CEILINGS) + 50, shut or 0))
            if show:
                print('%-3s %-9s divebomb release %-7s min|local| %4.0f m at h %4.0f  %s%s' % (
                    f['job'], f['plane'], '%.2f' % f['release'] if f['release'] else 'none', best[0], best[1], why, '' if agree else '   DISAGREES'))
            if not agree:
                bad.append(f['job'])
        elif f['cmd'] == 'torpedo' and show:
            print('%-3s %-9s torpedo  %s (reported only: the torpedo gates 9D1500 / 9D2720 need the countdown +98 and the aim distance +90, which the flight log lacks)' % (
                f['job'], f['plane'], torpedo_run(f)))
    return bad


# --- the B20 change (own/ai/bot_state_dive_bomb_aim_glide_tick.cpp releaseCeiling, MOD_CHANGES 009C5180) on the gate rows of flight ATK_REF2 ---
# The port flies these dives in the glide state (9C5180, attack_trace gate=glide); its release needs delay, heading, spacing, upper and lower
# tests and height < ceiling. The exe's ceiling is reach + 50; a plane whose class pitches slower than SLOW_PITCH may release below
# SLOW_CEILING. ref2_glide_gates.tsv holds the recorded tests of every tick below 800 m (SBD 108, Catalina 125, Mavis 174, Emily 175).
SLOW_PITCH, SLOW_CEILING, EXE_ABOVE_REACH = 0.2, 450.0, 50.0
PITCH = {108: 0.436332, 125: 0.174533, 174: 0.174533, 175: 0.174533}   # vehicleclasses.lua PitchSpd


def glide_release(rows, rule):
    """first tick at which the glide gate drops the bombs under this ceiling rule, or None"""
    for r in rows:
        ceiling = rule(int(r['class']), float(r['reach']))
        if all(r[k] == '1' for k in ('delay', 'heading', 'spacing', 'upper', 'lower')) and float(r['height']) < ceiling:
            return float(r['t']), float(r['height'])
    return None


def exe_rule(cls, reach):
    return reach + EXE_ABOVE_REACH


def b20_rule(cls, reach):
    c = reach + EXE_ABOVE_REACH
    return SLOW_CEILING if PITCH.get(cls, 1.0) < SLOW_PITCH and c < SLOW_CEILING else c


def glide_check(path, rule, show=True):
    """every plane must release under the rule, and a plane that released in the flight (the exe's rule) at the same tick as recorded"""
    planes = OrderedDict()
    for r in csv.DictReader(open(path), delimiter='\t'):
        planes.setdefault(r['plane'], []).append(r)
    bad = []
    for p, rows in planes.items():
        got, cls, rec = glide_release(rows, rule), int(rows[0]['class']), rows[0]['request']
        exe = glide_release(rows, exe_rule)
        if show:
            print('glide plane %s class %d: recorded request %s, exe rule %s, this rule %s' % (p, cls, rec,
                  '%.2f at %.0f m' % exe if exe else 'none', '%.2f at %.0f m' % got if got else 'NONE'))
        if got is None or (rec != '-' and abs(got[0] - float(rec)) > 0.3):
            bad.append(p)
    return bad


def main(av):
    ref = next((a for a in av if not a.startswith('--')), str(Path(__file__).with_name('reference_tracks.csv')))
    if '--selftest' in av:
        bad = judge(ref, show=False)
        if bad:
            print('dive_gate selftest: real flights disagree with the model: jobs', bad)
            return 1
        planted_ship = planted = judge(ref, plant=150.0, show=False)
        if not planted:
            print('dive_gate selftest: the plant (ship moved 150 m on the released flights) was not caught')
            return 1
        gates = str(Path(__file__).with_name('ref2_glide_gates.tsv'))
        bad = glide_check(gates, b20_rule, show=False)
        if bad:
            print('dive_gate selftest: with the B20 ceiling these planes of ATK_REF2 still keep their bombs: %s' % bad)
            return 1
        planted = glide_check(gates, exe_rule, show=False)   # plant: the exe's ceiling, i.e. the recorded no-release runs of Catalina / Mavis / Emily
        if not planted:
            print('dive_gate selftest: the plant (the exe ceiling, the no-release runs) was not caught')
            return 1
        print('dive_gate selftest: ok (real flights agree; ship plant caught on jobs %s; B20 ceiling releases every ATK_REF2 dive; exe-ceiling plant caught on planes %s)' % (planted_ship, planted))
        return 0
    bad = judge(ref)
    bad += ['glide ' + p for p in glide_check(str(Path(__file__).with_name('ref2_glide_gates.tsv')), b20_rule)]
    print('dive_gate: %s' % ('ok' if not bad else 'model and flight disagree on jobs %s' % bad))
    return 1 if bad else 0


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
