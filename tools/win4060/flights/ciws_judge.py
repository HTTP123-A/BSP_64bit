"""ciws_judge.py LOG .. - reads the lines "ciws: t .." ([aa] ciws_log=0.25) and "CIWS ship .." of a CIWS flight (ciws_tail.lua) and says whether the mounts worked by themselves.
  J1 the ship was there, its AA group was chosen and the mouse moved (steps "move:" of the probe log), J2 without a target a mount stands still at its rest (it does not follow
  the mouse), J3 with a target it points at it: 0.05 rad from the wanted angle in 80 % of the lines from 1.5 s after it took it, J4 it had planes and missiles as targets, fired
  only on target, and its rounds went down, J5 it never fired without a target.      --selftest: a made-up flight passes, six planted ones fail"""
import re, sys
LINE = re.compile(r'ciws: t ([\d.]+) ship (\d+) mount (\d+) yaw (\S+) pitch (\S+) wanted (\S+) (\S+) target (\S+) rank (\d) fire (\d) rounds (\d+)')


def off(a, b): d = abs(a - b) % 6.2831853; return min(d, 6.2831853 - d)
def judge(text, moves=20):
    ship = re.search(r'CIWS ship (\d+)', text); bad = []
    if not ship: return ['J1 no line "CIWS ship": the ship never came'], ''
    rows = {}
    for m in LINE.finditer(text):
        if m[2] == ship[1]: rows.setdefault(int(m[3]), []).append((float(m[1]), float(m[4]), float(m[6]), m[8], int(m[10]), int(m[11])))
    if not rows: return ['J1 no "ciws:" line of ship %s ([aa] ciws_log is 0, or it has no CIWS)' % ship[1]], ''
    if not re.search(r'weapon aaflakrole', text): bad.append('J1 the AA group was never chosen')
    n = len(re.findall(r'move:', text))
    if n < moves: bad.append('J1 the mouse moved only %d times: nothing proven' % n)
    kinds, told = set(), []
    for mount, r in sorted(rows.items()):
        idle, since, held, close, good, shots = [], None, None, 0, 0, 0
        lastTarget = -1e9
        for t, yaw, wanted, target, fire, rounds in r:
            if target == '-':
                held = None
                if t - lastTarget > 6: idle.append(yaw)                       # 2 s hold, then the way to rest
                if fire: bad.append('J5 mount %d fired without a target at %.1f' % (mount, t))
                continue
            lastTarget = t; kinds.add(target); shots += fire
            if held != target: held, since = target, t
            if t - since >= 1.5: good += 1; close += off(yaw, wanted) < 0.05
            if fire and off(yaw, wanted) > 0.06: bad.append('J4 mount %d fired %.2f rad off at %.1f' % (mount, off(yaw, wanted), t))
        swing = max((off(a, idle[0]) for a in idle), default=0)
        if len(idle) < 20: bad.append('J2 mount %d: only %d lines without a target' % (mount, len(idle)))
        if swing > 0.02: bad.append('J2 mount %d moves %.2f rad without a target: it follows somebody' % (mount, swing))
        if good and close < 0.8 * good: bad.append('J3 mount %d on its target in %d of %d lines' % (mount, close, good))
        if shots and r[-1][5] >= r[0][5] and min(x[5] for x in r) >= r[0][5]: bad.append('J4 mount %d fired, its rounds did not go down' % mount)
        told.append('mount %d: %d lines, idle %d (swing %.3f), on target %d of %d, fire %d, rounds %d..%d' % (mount, len(r), len(idle), swing, close, good, shots, max(x[5] for x in r), min(x[5] for x in r)))
    bad += ['J4 never a %s as target' % k for k in ('plane', 'missile') if k not in kinds]
    return bad, '; '.join(told)


def made_up(follows=False, lags=False, blind=False, endless=False, wild=False, still=False):
    import math
    out, rounds, yaw = ['CIWS ship 7 test', 'CIWS t 20 hp 1.00 weapon aaflakrole'] + ([] if still else ['move:200:0   in front 1'] * 30), 1550, 0.0
    for i in range(800):
        t = 20 + i * 0.25; target = 'plane' if 70 < t < 100 else 'missile' if 150 < t < 170 and not blind else '-'
        wanted = 1.0 + 0.01 * (t - 70) if target == 'plane' else -2.0 if target == 'missile' else yaw
        yaw = (math.sin(t) if follows else 0.0) if target == '-' else wanted + (0.3 if lags else 0.0)
        fire = int(target != '-' and i % 8 < 6 and not lags or wild and i == 40); rounds -= 0 if endless else 16 * fire
        out.append('ciws: t %.2f ship 7 mount 5 yaw %.3f pitch 0.1 wanted %.3f 0.1 target %s rank 1 fire %d rounds %d' % (t, yaw, wanted, target, fire, rounds))
    return '\n'.join(out)


def selftest():
    missed = [] if not judge(made_up())[0] else ['the good flight fails: %s' % judge(made_up())[0]]
    for name, want, kw in (('follows the mouse', 'J2', {'follows': 1}), ('lags behind its target', 'J3', {'lags': 1}), ('never sees a missile', 'J4', {'blind': 1}), ('endless rounds', 'J4', {'endless': 1}),
                           ('fires at nothing', 'J5', {'wild': 1}), ('the mouse never moved', 'J1', {'still': 1})):
        got = judge(made_up(**kw))[0]; hit = any(b.startswith(want) for b in got); print('plant %-24s %s' % (name, 'caught: ' + got[0] if hit else 'NOT CAUGHT')); missed += [] if hit else [name]
    print('ciws_judge selftest: %s' % ('ok' if not missed else 'FAIL %s' % missed)); return int(bool(missed))


if __name__ == '__main__':
    if '--selftest' in sys.argv: sys.exit(selftest())
    if len(sys.argv) < 2: sys.exit(__doc__)
    bad, told = judge('\n'.join(open(p, encoding='latin-1').read() for p in sys.argv[1:])); print(told)
    for b in bad[:20]: print('ciws_judge:', b)
    print('CIWS flight: %s' % ('FAIL' if bad else 'PASS')); sys.exit(int(bool(bad)))
