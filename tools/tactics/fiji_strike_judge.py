"""fiji_strike_judge.py LOG | --selftest - judge of the STRIKE flight (USNFJ with fiji_ph2_tail.lua): do the airfields' bombers go for the carriers?
PASS: phase 2 began; no FJ ERROR; at least 2 bomber squadrons were seen moving; every order is at a MotherShip; every squadron followed for 60 s after
it began to move flies within 30 deg of the bearing to its target from then on, as long as it is more than 5 km away (nearer it lines up its run).
Exit 0 PASS, 1 FAIL, 2 INCONCLUSIVE (phase 2 or the bombers never came)."""
import re, sys
LINE = re.compile(r'FJ t (\d+) sq (\S+) class (\d+) base (\S+) target (\S+) type (\S+) dist (-?\d+) y (-?\d+) moved (\d+) offtarget (-?\d+) offcarrier (-?\d+)')
SETTLE, NEAR, MOST = 60, 5000, 30


def judge(text):
    if 'FJ ERROR' in text: return 1, 'FAIL ' + text[text.index('FJ ERROR'):][:200].split('\n')[0]
    if 'phase 2 now' not in text: return 2, 'INCONCLUSIVE phase 2 did not begin'
    sq = {}
    for m in LINE.finditer(text): sq.setdefault(m[2], []).append((int(m[1]), m[3], m[4], m[5], m[6], int(m[7]), int(m[9]), int(m[10])))
    bad, moving, held = [], 0, 0
    for s, rows in sq.items():
        start = next((r[0] for r in rows if r[6] > 100), None)
        if start is None: continue
        moving += 1
        wrong = [r for r in rows if r[4] not in ('MotherShip', 'none')]
        if wrong: bad.append('squadron %s (class %s, %s) sent at %s (%s)' % (s, wrong[0][1], wrong[0][2], wrong[0][3], wrong[0][4]))
        if all(r[4] == 'none' for r in rows): bad.append('squadron %s never had a target' % s)
        late = [r for r in rows if r[0] >= start + SETTLE and r[5] > NEAR and r[7] >= 0]
        held += bool(late); off = [r for r in late if r[7] > MOST]
        if len(off) * 10 > len(late): bad.append('squadron %s off the bearing by up to %d deg, %d of %d lines' % (s, max(r[7] for r in off), len(off), len(late)))
    if moving < 2 or not held: return 2, 'INCONCLUSIVE %d bomber squadrons moved, %d followed for %d s' % (moving, held, SETTLE)
    return (1, 'FAIL ' + '; '.join(bad[:6])) if bad else (0, 'PASS %d bomber squadrons, all sent at carriers, %d followed on the bearing' % (moving, held))


def row(t, s, typ='MotherShip', off=4, moved=450): return 'FJ t %d sq %s class 167 base Airfield1 target X type %s dist %d y 500 moved %d offtarget %d offcarrier 3\n' % (t, s, typ, 50000 - 90 * t, moved, off)


def selftest():
    def log(**k): return 'FJ t 25 phase 2 now\n' + ''.join(row(t, s, **(k if s == '8' else {})) for s in '78' for t in range(30, 200, 5))
    cases = {'good': (log(), 0), 'at a transport': (log(typ='Cargo'), 1), 'flies away': (log(off=120), 1), 'no target': (log(typ='none', off=-1), 1),
             'lua error': (log() + 'FJ ERROR x', 1), 'no phase 2': ('nothing', 2), 'nobody took off': (log().replace('moved 450', 'moved 0'), 2)}
    bad = [n for n, (t, want) in cases.items() if judge(t)[0] != want]
    for n in cases: print('  case %-16s %s' % (n, 'WRONG' if n in bad else 'ok'))
    return 1 if bad else 0


if __name__ == '__main__':
    if len(sys.argv) != 2: sys.exit(__doc__)
    if sys.argv[1] == '--selftest': sys.exit(selftest())
    c, s = judge(open(sys.argv[1], encoding='latin-1').read()); print('STRIKE ' + s); sys.exit(c)
