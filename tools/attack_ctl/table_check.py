"""table_check.py [--write] [--selftest] - the attack_ctl table of the game (steps 1-3: dive / glide bombing with our push-over, torpedo run;
the bomb choice: the classes that bomb level and never dive).

Source: params.tsv + results.tsv (tune.py: role dive = NewDive with the push-over of step 2, role torpedo = NewTorpedo of step 3), scale.tsv
(the one map-scale factor: dive / drop speeds x speed_scale; heights and ranges are machine metres and stay).
A class goes into the table only when its tuned controller beats the old path in tune.py's test (dive: score above the B20 exe path;
torpedo: hits above the exe surrogate); the others keep the exe logic. level.tsv (role level): the classes whose bombs go level (own row 7EE8F0,
script PilotBomb), from history; their Type in vehicleclasses.lua must be one the exe sends into the dive (TorpedoBomber, a recon plane).
Writes (--write) src/x64/clean/own/ai/attack_ctl.tsv and the compiled copy src/x64/clean/own/ai/attack_ctl_table.h.

Checks (exit 1 on a fault):
  1. both files are what this script writes from the tuned tables (nobody edits the copy by hand);
  2. every number of a row lies inside its historical box (bounds.tsv; dive h_min = the box's lowest release height); a torpedo row drops no
     higher than the class's MaxFall (50 m JP / 60 m US: higher the torpedo breaks) and its range window is not empty;
  3. every class of the table, flown in sim.py with its row (300 scenarios, seed 5), releases in >= 80 % of the attacks, never flies into the
     sea (crash = below 2 m), and hits more often than the old path (dive: B20 exe OriginalDive; torpedo: OriginalTorpedo) on the same
     scenarios;
  3b. a level class is of a Type the exe gives the dive (TorpedoBomber, SmallReconPlane, LargeReconPlane: not LevelBomber, which bombs level
     already, and not DiveBomber / Fighter / Kamikaze, which dive) and the row's type is the class's Type in vehicleclasses.lua;
  4. validate.py: the simulator still reproduces flight ATK_REF2 (kinematics, limits, release / no release 10 of 10), our rules flown from
     the recorded starts release and stay out of the sea, and our glide in flight ATK_B20 agrees with the simulator (check 5).
--selftest: the real table passes, and these plants fail: a number outside its box, a hand edit of the header, a dive row whose release
height window cannot be reached (h_rel under h_min), a torpedo row with an empty range window (r_hi under r_lo), a torpedo row inside its
box that cannot release in sim (release window 1 m wide: check 3), a dive bomber (SBD) in the level list and a level row whose type is not
its class's (check 3b), a torpedo run aimed 5 m under the sea from a recorded start (validate.py check 4),
flight ATK_B20 declared as aimed at the ship (validate.py check 5b: the B20.0 glide aimed at the exe's aim point) and with the throw share
0.75 instead of the 1.0 it flew (checks 5a / 5c), the simulator's brakes at the ATK_REF2 constant 13 (check 5d: 72 m/s where the game held 64)."""
import csv
import hashlib
import io
import sys
from pathlib import Path

HERE = Path(__file__).parent
sys.path.insert(0, str(HERE))
import classes    # noqa: E402
import sim        # noqa: E402
import validate   # noqa: E402

REPO = HERE.parent.parent
TSV = REPO / 'src/x64/clean/own/ai/attack_ctl.tsv'
LEVEL = HERE / 'level.tsv'
LEVEL_TYPES = ('TorpedoBomber', 'SmallReconPlane', 'LargeReconPlane')   # the Types the exe sends into the dive with bombs (kind not 10h)
HDR = REPO / 'src/x64/clean/own/ai/attack_ctl_table.h'
COLS = {'dive': ('gamma', 'h_rel', 'h_min', 'v_dive', 'tol', 'turn_r', 'push_rate', 'push_acc', 'pitch_acc'), 'torpedo': ('h_drop', 'v_drop', 'r_lo', 'r_hi', 'gamma_d'),
        'level': ('type',)}
FMT = {'gamma': '%.3f', 'h_rel': '%.1f', 'h_min': '%.1f', 'v_dive': '%.1f', 'tol': '%.2f', 'turn_r': '%.1f', 'push_rate': '%.4f', 'push_acc': '%.4f',
       'pitch_acc': '%.4f',
       'h_drop': '%.1f', 'v_drop': '%.1f', 'r_lo': '%.1f', 'r_hi': '%.1f', 'gamma_d': '%.3f', 'type': '%s'}
DERIVED = ('h_min', 'turn_r', 'push_rate', 'push_acc', 'pitch_acc')   # from the box / the class (sim.Plane), not tuned
SPEEDS = ('v_dive', 'v_drop')           # x speed_scale in the game (kSpeedScale) and in the check's flights
N, SEED = 300, 5


def boxes():
    out = {}
    for line in open(HERE / 'bounds.tsv'):
        if line.startswith('#') or not line.strip():
            continue
        role, cid, plane, param, lo, hi, _ = line.rstrip('\n').split('\t')
        out[(role, cid, param)] = (float(lo), float(hi))
    return out


def box(B, role, cid, param):
    return B.get((role, str(cid), param), B.get((role, '*', param)))


def rows():
    prm, score = {}, {}
    for r in csv.DictReader(open(HERE / 'params.tsv'), delimiter='\t'):
        prm.setdefault((r['role'], int(r['class'])), {'plane': r['plane']})[r['param']] = float(r['value'])
    for r in csv.DictReader(open(HERE / 'results.tsv'), delimiter='\t'):
        score.setdefault((r['role'], int(r['class'])), {})[r['logic']] = (float(r['score']), float(r['hit']))
    B, C = boxes(), classes.read(scale=1.0)
    out = []
    for (role, cid) in sorted(prm, key=lambda k: (k[0], k[1])):
        s, p = score[(role, cid)], prm[(role, cid)]
        if role == 'dive' and s['new'][0] > s['b20'][0]:
            pl = sim.Plane(C[cid], cid)
            out.append(dict(p, role=role, cls=cid, h_min=box(B, role, cid, 'h_rel')[0], turn_r=C[cid]['TurnCircleRadius'],
                            push_rate=pl.qdown, push_acc=pl.qacc_down, pitch_acc=pl.qacc))
        elif role == 'torpedo' and s['new'][1] > s['exe'][1]:
            out.append(dict(p, role=role, cls=cid))
    for r in csv.DictReader((l for l in open(LEVEL) if not l.startswith('#')), delimiter='\t'):
        out.append(dict(role='level', cls=int(r['class']), plane=r['plane'], type=r['type']))
    return out


def text(rs, scale):
    tsv = io.StringIO()
    tsv.write('# written by tools/attack_ctl/table_check.py --write (from params.tsv / results.tsv / scale.tsv); do not edit\n')
    tsv.write('speed_scale\t%g\n' % scale)
    for role, cols in COLS.items():
        tsv.write('\t'.join(('role', 'class', 'plane') + cols) + '\n')
        for r in rs:
            if r['role'] == role:
                tsv.write('\t'.join([role, str(r['cls']), r['plane']] + [FMT[c] % r[c] for c in cols]) + '\n')
    h = ['// attack_ctl_table.h - written by tools/attack_ctl/table_check.py --write from attack_ctl.tsv; do not edit (the check compares).',
         '// The plane classes (vehicleclasses.lua id) that fly our attack rules (attack_ctl=1, docs/proposals/attack_ctl.md); a class not',
         '// listed keeps the exe logic. Heights and ranges are machine metres; speeds are the tuned ones x kSpeedScale (tools/attack_ctl/scale.tsv).',
         '// Dive (push-over in the dive task, then own 9C5180): gamma = steepest dive (rad), hRel / hMin = release height window above the',
         '// target (m), vDive = dive speed (m/s), tol = largest predicted miss at the release (m), turnRadius = the class\'s TurnCircleRadius',
         '// (vehicleclasses.lua, m; x kSpeedScale as the plane rescale does; the room a plane too close for its dive turns in); pushRate,',
         '// pushAcc, pitchAcc = the push-over as the game flies it (sim.Plane qdown, qacc_down, qacc: rad/s, rad/s^2; the predictor pushOver).',
         '// Torpedo (own run in the torpedo task): hDrop = drop height (m), vDrop = drop speed (m/s), rLo / rHi = release range window to the',
         '// torpedo intercept point (m), gammaD = descent slope (rad).',
         '// Level (the bomb choice, own row 7EE8F0 and script PilotBomb; attack_ctl_level.h): with bombs a class listed bombs level (the exe\'s',
         '// level-bomb order E08F28, as its LevelBomber planes) and never gets the dive order E08F20; with a torpedo it keeps the torpedo order',
         '// (tools/attack_ctl/level.tsv: the history of each class).',
         '#pragma once',
         'namespace attack_ctl {',
         'inline constexpr float kSpeedScale = %.3ff;' % scale,
         'inline constexpr float kThrowShare = %.3ff;        // the bomb\'s throw / the drag-free throw (sim.THROW_K, fitted to ATK_REF2)' % sim.THROW_K,
         'inline constexpr char kTableHash[] = "%s";   // sha256 of attack_ctl.tsv (8 hex): logged once in the trace, checked by validate.py' % hashlib.sha256(tsv.getvalue().encode()).hexdigest()[:8],
         'struct Row { unsigned cls; float gamma, hRel, hMin, vDive, tol, turnRadius, pushRate, pushAcc, pitchAcc; };',
         'struct TorpedoRow { unsigned cls; float hDrop, vDrop, rLo, rHi, gammaD; };',
         'inline constexpr Row kRows[] = {']
    for r in rs:
        if r['role'] == 'dive':
            h.append('    {%d, %sf, %sf, %sf, %sf, %sf, %sf, %sf, %sf, %sf},   // %s' % ((r['cls'],) + tuple(FMT[c] % r[c] for c in COLS['dive']) + (r['plane'],)))
    h.append('};')
    h.append('inline constexpr TorpedoRow kTorpedoRows[] = {')
    for r in rs:
        if r['role'] == 'torpedo':
            h.append('    {%d, %sf, %sf, %sf, %sf, %sf},   // %s' % ((r['cls'],) + tuple(FMT[c] % r[c] for c in COLS['torpedo']) + (r['plane'],)))
    h.append('};')
    h.append('inline constexpr unsigned kLevelClasses[] = {')
    for r in rs:
        if r['role'] == 'level':
            h.append('    %d,   // %s (%s)' % (r['cls'], r['plane'], r['type']))
    h += ['};', '}  // namespace attack_ctl', '']
    return tsv.getvalue(), '\n'.join(h)


def read_tsv(t):
    out, cols, scale = [], None, None
    for line in t.splitlines()[1:]:
        f = line.split('\t')
        if f[0] == 'speed_scale':
            scale = float(f[1])
        elif f[0] == 'role':
            cols = f
        elif line.strip():
            out.append(dict(zip(cols, f)))
    return out, scale


def fly(r, plane, role, scale):
    prm = {k: float(r[k]) * (scale if k in SPEEDS else 1.0) for k in COLS[role] if k not in DERIVED or k == 'h_min'}
    if role == 'dive':
        prm['h_cruise'] = 1300.0
        new = sim.evaluate(plane, lambda: sim.NewDive(plane, prm), 'dive', n=N, seed=SEED)
        old = sim.evaluate(plane, lambda: sim.OriginalDive(plane, b20=True), 'dive', n=N, seed=SEED)
    else:
        new = sim.evaluate(plane, lambda: sim.NewTorpedo(plane, prm), 'torpedo', n=N, seed=SEED)
        old = sim.evaluate(plane, lambda: sim.OriginalTorpedo(plane), 'torpedo', n=N, seed=SEED)
    return new, old


def check(tsv_text, hdr_text, want, fly_rows=True, show=True, only=None):
    bad = []
    if (tsv_text, hdr_text) != want:
        bad.append('attack_ctl.tsv / attack_ctl_table.h are not what table_check.py --write makes')
    B = boxes()
    rs, scale = read_tsv(tsv_text)
    if scale is None or not 0.3 <= scale <= 1.0:
        bad.append('attack_ctl.tsv: speed_scale %s missing or outside 0.3-1.0' % scale)
        scale = 1.0
    C = classes.read(scale=scale)
    T = classes.types()
    for r in rs:
        role, cid = r['role'], r['class']
        if role == 'level':                                                     # check 3b
            have_type = T.get(int(cid))
            if have_type != r['type']:
                bad.append('level class %s %s: type %s, vehicleclasses.lua says %s' % (cid, r['plane'], r['type'], have_type))
            if have_type not in LEVEL_TYPES:
                bad.append('level class %s %s: Type %s is not one the exe sends into the dive (%s)' % (cid, r['plane'], have_type, ', '.join(LEVEL_TYPES)))
            continue
        for p in COLS[role]:
            if p in DERIVED:
                continue
            lo, hi = box(B, role, cid, p)
            if not lo - 1e-6 <= float(r[p]) <= hi + 1e-6:
                bad.append('%s class %s %s %s outside its historical box %g-%g' % (role, cid, p, r[p], lo, hi))
        plane = sim.Plane(C[int(cid)], int(cid))
        if role == 'dive' and abs(float(r['turn_r']) - C[int(cid)]['TurnCircleRadius'] / scale) > 0.5:
            bad.append('dive class %s: turn_r %s is not the class\'s TurnCircleRadius %g' % (cid, r['turn_r'], C[int(cid)]['TurnCircleRadius'] / scale))
        if role == 'dive':
            for k, want in (('push_rate', plane.qdown), ('push_acc', plane.qacc_down), ('pitch_acc', plane.qacc)):
                if abs(float(r[k]) - want) > 1e-3:
                    bad.append('dive class %s: %s %s is not the simulator\'s %.4f (sim.Plane)' % (cid, k, r[k], want))
        if role == 'dive' and float(r['h_rel']) < float(r['h_min']):
            bad.append('dive class %s: release window empty (h_rel %s < h_min %s)' % (cid, r['h_rel'], r['h_min']))
        if role == 'torpedo':
            if float(r['r_hi']) <= float(r['r_lo']):
                bad.append('torpedo class %s: range window empty (r_hi %s <= r_lo %s)' % (cid, r['r_hi'], r['r_lo']))
            if float(r['h_drop']) + 5.0 > plane.max_fall:
                bad.append('torpedo class %s: drop height %s + 5 above MaxFall %g (the torpedo breaks)' % (cid, r['h_drop'], plane.max_fall))
        if not fly_rows or (only and (role, cid) not in only):
            continue
        new, old = fly(r, plane, role, scale)
        if show:
            print('table_check: %-7s class %s %-5s released %3.0f %% hit %3.0f %% into the sea %.0f %% (old path hit %3.0f %%)' % (
                role, cid, r['plane'], 100 * new['released'], 100 * new['hit'], 100 * new['crashed'], 100 * old['hit']))
        if new['released'] < 0.8 or new['crashed'] > 0 or new['hit'] <= old['hit']:
            bad.append('%s class %s: released %.3f, into the sea %.3f, hit %.3f vs old %.3f' % (
                role, cid, new['released'], new['crashed'], new['hit'], old['hit']))
    return bad


def edit(tsv_text, role, cid, col, value):
    """a copy of the table text with one number changed (plants)"""
    out, cols = [], None
    for line in tsv_text.splitlines(True):
        f = line.rstrip('\n').split('\t')
        if f[0] == 'role':
            cols = f
        elif cols and f[0] == role and f[1] == str(cid):
            f[cols.index(col)] = value
            line = '\t'.join(f) + '\n'
        out.append(line)
    return ''.join(out)


def main(av):
    want = text(rows(), classes.speed_scale())
    if '--write' in av:
        TSV.write_text(want[0], newline='\n')
        HDR.write_text(want[1], newline='\n')
        print('table_check: wrote %s and %s (%d rows)' % (TSV.name, HDR.name, len(rows())))
    have = (TSV.read_text() if TSV.exists() else '', HDR.read_text() if HDR.exists() else '')
    if '--selftest' in av:
        bad = check(*have, want, show=False)
        if bad:
            print('table_check selftest: the real table fails: %s' % bad)
            return 1
        rs, _ = read_tsv(have[0])
        dive = next(r for r in rs if r['role'] == 'dive')
        torp = next(r for r in rs if r['role'] == 'torpedo')
        narrow = edit(edit(have[0], 'torpedo', torp['class'], 'r_lo', '450.0'), 'torpedo', torp['class'], 'r_hi', '451.0')
        plants = {'a number outside its box': (edit(have[0], 'dive', dive['class'], 'gamma', '1.300'), have[1], {}),
                  'a hand edit of the header': (have[0], have[1].replace('{', '{ ', 1) + '// edited\n', {}),
                  'an empty dive release window': (edit(have[0], 'dive', dive['class'], 'h_rel', '100.0'), have[1], {}),
                  'an empty torpedo range window': (edit(have[0], 'torpedo', torp['class'], 'r_hi', '%.1f' % (float(torp['r_lo']) - 10)), have[1], {}),
                  'a torpedo row that cannot release in sim': (narrow, have[1], {'only': {('torpedo', torp['class'])}}),
                  'a dive bomber (SBD) in the level list': (have[0] + 'level\t108\tSBD\tDiveBomber\n', have[1], {}),
                  'a level row whose type is not its class\'s': (edit(have[0], 'level', 162, 'type', 'LevelBomber'), have[1], {})}
        for name, (a, b, kw) in plants.items():
            same = (a, b) if name != 'a hand edit of the header' else want      # the plants other than the hand edit test the rows only
            if not check(a, b, same, fly_rows=bool(kw), show=False, **kw):
                print('table_check selftest: the plant "%s" was not caught' % name)
                return 1
        if validate.main() != 0:
            print('table_check selftest: validate.py fails')
            return 1
        low = validate.params()                       # plant of check 4: a torpedo run aimed 5 m under the sea flies into it
        low[('torpedo', 125)]['h_drop'] = -5.0
        if validate.new_rules(validate.tracks(), classes.read(scale=1.0), low):
            print('table_check selftest: the plant "a torpedo run into the sea (validate check 4)" was not caught')
            return 1
        C1 = classes.read(scale=1.0)                  # plants of check 5 (flight ATK_B20 of our glide)
        flights = {'the B20.0 glide aimed at the ship (validate 5b: it aimed at the exe\'s aim point)': dict(aim='ship'),
                   'the B20.0 throw share taken as 0.75 (validate 5a / 5c)': dict(throw_share=0.75)}
        for name, change in flights.items():
            if validate.glide_flights(C1, {'ATK_B20': dict(validate.FLIGHTS['ATK_B20'], **change)}):
                print('table_check selftest: the plant "%s" was not caught' % name)
                return 1
        b20_3 = {158: dict(gamma=0.877, h_rel=446.385, h_min=180.0, v_dive=101.944, tol=38.926),
                 162: dict(gamma=0.479, h_rel=355.871, h_min=220.0, v_dive=90.0, tol=10.108)}
        if validate.glide_flights(C1, {'ATK_B23': dict(validate.FLIGHTS['ATK_B23'], rows=b20_3, expect_fail='')}):
            print('table_check selftest: the plant "flight ATK_B23 (a stale B20.1 freeze) labelled with the B20.3 rows (validate 5 build)" was not caught')
            return 1
        flights['flight ATK_B23 (a stale B20.1 freeze) labelled with the B20.3 rows (validate 5 build)'] = None
        if validate.glide_flights(C1, {'ATK_B22': dict(validate.FLIGHTS['ATK_B22'], expect_fail='')}):
            print('table_check selftest: the plant "flight ATK_B22 taken as a good build (validate 5c/e/f/g)" was not caught')
            return 1
        flights['flight ATK_B22 taken as a good build (validate 5c/e/f/g)'] = None
        keep = sim.AVOID_T                            # plant of check 5g: no ground avoidance in the simulator
        sim.AVOID_T = 0.0
        try:
            caught = not validate.glide_flights(C1)
        finally:
            sim.AVOID_T = keep
        if not caught:
            print('table_check selftest: the plant "no ground avoidance in the simulator (validate 5g)" was not caught')
            return 1
        flights['no ground avoidance in the simulator (validate 5g)'] = None
        keep = sim.PILOT_GROUND                       # plant of check 4: the pilot keeps its avoid-zone map under the run (76 m off Midway)
        sim.PILOT_GROUND = 76.0
        try:
            caught = not validate.new_rules(validate.tracks(), classes.read(scale=1.0))
        finally:
            sim.PILOT_GROUND = keep
        if not caught:
            print('table_check selftest: the plant "the pilot\'s avoid-zone map under the torpedo run (validate 4)" was not caught')
            return 1
        flights['the pilot\'s avoid-zone map under the torpedo run (validate 4)'] = None
        keep = sim.PILOT_SHIP_AVOID                   # plant of check 4: the pilot climbs over its target from 600 m on the final run
        sim.PILOT_SHIP_AVOID = 600.0
        try:
            caught = not validate.new_rules(validate.tracks(), classes.read(scale=1.0))
        finally:
            sim.PILOT_SHIP_AVOID = keep
        if not caught:
            print('table_check selftest: the plant "the pilot avoids its target ship on the final run (validate 4)" was not caught')
            return 1
        flights['the pilot avoids its target ship on the final run (validate 4)'] = None
        keep = sim.PILOT_MARGIN                       # plant of check 4: the pilot keeps a flying boat's ground margin (45 m) on the final run
        sim.PILOT_MARGIN = 45.0
        try:
            caught = not validate.new_rules(validate.tracks(), classes.read(scale=1.0))
        finally:
            sim.PILOT_MARGIN = keep
        if not caught:
            print('table_check selftest: the plant "the pilot\'s ground margin on the final run (validate 4)" was not caught')
            return 1
        flights['the pilot\'s ground margin on the final run (validate 4)'] = None
        keep = sim.BRAKE_K                            # plant of check 5d: the ATK_REF2 brake constant (held 72 m/s where the game held 64)
        sim.BRAKE_K = 13.0
        try:
            caught = not validate.glide_flights(C1)
        finally:
            sim.BRAKE_K = keep
        if not caught:
            print('table_check selftest: the plant "the ATK_REF2 brake constant 13 (validate 5d)" was not caught')
            return 1
        print('table_check selftest: ok (%d rows; plants caught: %s, a torpedo run into the sea (validate 4), %s, the ATK_REF2 brake constant '
              '(validate 5d); validate.py ok)' % (len(rs), ', '.join(plants), ', '.join(flights)))
        return 0
    bad = check(*have, want)
    if '--no-validate' not in av and validate.main() != 0:
        bad.append('validate.py fails')
    print('table_check: %s' % ('ok' if not bad else 'FAULT: ' + '; '.join(bad)))
    return 1 if bad else 0


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
