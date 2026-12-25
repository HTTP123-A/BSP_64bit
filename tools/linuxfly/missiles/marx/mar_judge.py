"""mar_judge.py guest64.log - usn_1_marshall, the owner steers SaltLakeCity (SAM type 973, weapon 6). Real seconds of the log.
CONTROL the crew launches SAMs by itself before weapon 6 is taken (else nothing below means anything)      HOLD none of the crew's while weapon 6 is taken
PRESS a press with a loaded cell: the player's own missile within 2 s, at an aircraft                      TOLD a press while loading: he is told (held / seconds)
BACK another weapon: the crew fires again                                                                  LEFT after he leaves the ship nothing of his is held and the crew fires"""
import re, sys
T = re.compile(r'^\[\s*([\d.]+)'); L = [(float(T.match(l)[1]), l.rstrip()) for l in open(sys.argv[1], errors='replace') if T.match(l)]
def all_(rx): return [(t, m) for t, l in L for m in [re.search(rx, l)] if m]
def one(rx): x = all_(rx); return x[0][0] if x else None
t0 = all_(r'MARX T0 ([\d.]+) ship (\d+) class (\d+)'); bad = []
def say(n, v, w): print('%-8s %-13s %s' % (n, v, w)); bad.append(n) if v != 'PASS' else None
if not t0: print('MAR_JUDGE FAIL no T0 (the mission did not reach phase 1)'); sys.exit(1)
ship = t0[0][1][2]; m = {k: one(r'INPUT mark MARX %s$' % k) for k in ('SEL6', 'PRESS1', 'PRESS2', 'PRESS3', 'BACK1', 'SEL6B')}; left = one(r'MARX LEFT'); end = L[-1][0]
print('T0 %.1f ship %s class %s | marks %s left %s' % (t0[0][0], ship, t0[0][1][3], m, left))
if None in m.values() or left is None: print('MAR_JUDGE FAIL a step was not reached'); sys.exit(1)
shots = [(t, x[2], x[4], x[1]) for t, x in all_(r'MSL shot (\S+): vehicle (\d+) owner (\d+) gun target \d+ target (\d+)') if x[3] == ship]
mine = [t for t, x in all_(r'weapon groups: fire group \d+ type (\d+) launcher')]; sam = [(t, v, k, any(0 <= t - f < 2 for f in mine)) for t, v, tg, k in shots if v == '973']
crew = lambda a, b: [round(t, 1) for t, v, k, my in sam if not my and a + 2 < t < b]; own = lambda a, b: [round(t, 1) for t, v, k, my in sam if my and a <= t < b]
c = crew(t0[0][0], m['SEL6']); say('CONTROL', 'PASS' if c else 'NOT MEASURED', 'crew launches before weapon 6: %s' % c)
h = crew(m['SEL6'], m['BACK1']); say('HOLD', 'PASS' if not h else 'FAULT', 'crew launches while weapon 6 is taken (%.0f s): %s' % (m['BACK1'] - m['SEL6'], h))
p = own(m['PRESS1'], m['PRESS1'] + 3); say('PRESS', 'PASS' if p else 'FAULT', 'press at %.1f, own missiles %s' % (m['PRESS1'], p))
q = [l[:150] for t, l in L if m['PRESS2'] <= t < m['PRESS2'] + 4 and 'weapon groups' in l]; hud = [l[:150] for t, l in L if t < m['PRESS2'] + 0.5 and 'HUD line' in l][-1:]   # the line is logged when its words change: the last one stands on the screen
say('TOLD', 'PASS' if any(re.search(r'\d+ s"', l) for l in hud) else 'FAULT', 'on the screen at the press while loading: %s' % (hud[0][-60:] if hud else None)); [print('   ', l) for l in q[:6]]
b = crew(m['BACK1'], m['SEL6B']); say('BACK', 'PASS' if b else 'FAULT', 'crew launches after the way back: %s' % b)
late = [l[:140] for t, l in L if t > left + 1 and 'held cell loaded' in l]; a = crew(left, end); say('LEFT', 'PASS' if a and not late else 'FAULT', 'crew launches after he left: %s, his held shot after that: %s' % (a, late))
print('all SAMs of the ship:', [(round(t, 1), 'own' if my else 'crew') for t, v, k, my in sam]); print('MARX errors: %d' % len(all_('MARX ERROR'))); print('MAR_JUDGE', 'PASS' if not bad else 'FAIL ' + ' '.join(bad)); sys.exit(bool(bad))
