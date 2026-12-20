# grade_retarget.py - check: the lost-target retarget of a datalink missile (Tomahawk, AGM-109; src/shared/msl_policy.h) is logged and obeys its rule.
# Bug class (19/12, INGAME_CHECK_1219 item 5): the retarget could not be seen in a flight, so "a Tomahawk that loses its target takes the next ship"
# was unproven in the game. ShotHost::Retarget (own/weapons/missiles/missile_host.h) now writes one line per ask that finds a target and one per
# missile that finds none, to guest64.log:
#   RETARGET <class> old <name|none> -> id <T> dist <m> fuel <m> committed <C> of <W>
#   RETARGET <class> old <name|none> -> none seen <n> in-reach <n> plan-full <n> fuel <m>
# Rule graded per line (msl_policy.h + the salvo plan): a new target is inside the fuel left (dist <= fuel, fuel >= 0) and not already planned full
# (committed < wanted); "none" is only allowed when no target was in reach and not planned full (seen/in-reach/plan-full add up: in-reach == plan-full).
# Only a datalink class may log RETARGET at all (Tomahawk, AGM-109); any other class (Harpoon ...) logging it is a policy break.
#   python -B tools/checks/grade_retarget.py LOG...      PASS / FAIL / INCONCLUSIVE (no RETARGET line: no datalink missile lost its target in this flight)
#   python -B tools/checks/grade_retarget.py --selftest  proves the grader: a good log passes, each planted break fails; also checks missile_host.h still has the format
import os, re, sys
R = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..'))
DATALINK = ('Tomahawk', 'AGM-109')
FOUND = re.compile(r'RETARGET (\S+) old (.+?) -> id (\d+) dist (-?\d+) fuel (-?\d+) committed (-?\d+) of (-?\d+)')
NONE = re.compile(r'RETARGET (\S+) old (.+?) -> none seen (\d+) in-reach (\d+) plan-full (\d+) fuel (-?\d+)')

def grade(lines):
    bad, found, none = [], 0, 0
    for l in lines:
        if 'RETARGET ' not in l: continue
        m = FOUND.search(l)
        if m:
            found += 1
            cls, old, tid, dist, fuel, c, w = m[1], m[2], m[3], int(m[4]), int(m[5]), int(m[6]), int(m[7])
            if cls not in DATALINK: bad.append('%s is not a datalink class but retargets: %s' % (cls, l.strip()))
            if fuel < 0 or dist > fuel: bad.append('retarget beyond the fuel left (dist %d > fuel %d): %s' % (dist, fuel, l.strip()))
            if c >= w: bad.append('retarget onto a target planned full (committed %d of %d): %s' % (c, w, l.strip()))
            continue
        m = NONE.search(l)
        if m:
            none += 1
            cls, seen, inr, full = m[1], int(m[3]), int(m[4]), int(m[5])
            if cls not in DATALINK: bad.append('%s is not a datalink class but asks for a target: %s' % (cls, l.strip()))
            if inr != full: bad.append('"none" although %d target(s) in reach were not planned full: %s' % (inr - full, l.strip()))
            if inr > seen: bad.append('in-reach %d above seen %d: %s' % (inr, seen, l.strip()))
            continue
        bad.append('RETARGET line not in the grammar: %s' % l.strip())
    return found, none, bad

def verdict(found, none, bad):
    if bad: return 'FAIL'
    return 'PASS' if found + none else 'INCONCLUSIVE'

GOOD = ['[ 51.0 t1] RETARGET Tomahawk old Kongo 2 -> id 15 dist 6100 fuel 11200 committed 1 of 3',
        '[ 53.0 t1] RETARGET Tomahawk old none -> none seen 2 in-reach 1 plan-full 1 fuel 9000']
def selftest():
    f, n, b = grade(GOOD); assert (f, n, b) == (1, 1, []), (f, n, b)
    plants = {'beyond fuel': GOOD[0].replace('dist 6100', 'dist 12000'), 'planned full': GOOD[0].replace('committed 1 of 3', 'committed 3 of 3'),
              'harpoon retargets': GOOD[0].replace('Tomahawk', 'Harpoon'), 'none with a free target': GOOD[1].replace('plan-full 1', 'plan-full 0'),
              'grammar': 'RETARGET Tomahawk lost'}
    for name, line in plants.items():
        f, n, b = grade([line])
        assert b, 'planted "%s" was not caught' % name
    assert verdict(*grade([])) == 'INCONCLUSIVE'
    host = open(os.path.join(R, 'src', 'x64', 'clean', 'own', 'weapons', 'missiles', 'missile_host.h'), encoding='utf-8', errors='replace').read()
    for fmt in ('RETARGET %s old %s -> id %.0f dist %.0f fuel %.0f committed %d of %d', 'RETARGET %s old %s -> none seen %d in-reach %d plan-full %d fuel %.0f'):
        assert fmt in host, 'missile_host.h lost the log format "%s" (update the grader with it)' % fmt
    print('grade_retarget selftest: ok (5 planted breaks caught, formats present in missile_host.h)')
    return 0

def main():
    if sys.argv[1:] == ['--selftest']: return selftest()
    lines = []
    for p in sys.argv[1:]:
        try: lines += open(p, encoding='latin1').read().splitlines()
        except OSError: pass
    found, none, bad = grade(lines)
    print('RETARGET lines: %d with a new target, %d with none left' % (found, none))
    for b in bad[:8]: print('  BAD', b)
    print('VERDICT retarget: %s' % verdict(found, none, bad))
    return 1 if bad else 0
sys.exit(main())
