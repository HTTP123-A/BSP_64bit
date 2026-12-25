# echo_judge.py LOG [--expect-idle] - did the ship of echo_tail.lua go for the echo on its radar ([realism] radar_contact, detection_log=1)?
#   PASS: "radar_contact: ... goes for" came, and within 60 s the ship had moved 100 m or more. The line alone is no proof (24.12: it stood in the log, and
#   the game's own search threw every echo beyond 3500 m away: the cruiser lay still for 700 s with 17 enemies on its radar).
#   --expect-idle: the flight with radar_contact=0 (or the package before): the ship must lie still, PASS = it did, so the test sees the difference
#   echo_judge.py --selftest   a good log passes, four broken ones fail
import math, re, sys
def judge(text, idle=False):
    at = [tuple(map(float, m)) for m in re.findall(r'ECHO t (\d+) at (-?\d+) (-?\d+) speed (-?[\d.]+)', text)]
    if 'ECHO put CA4' not in text or len(at) < 3: return False, 'the test ship was not placed'
    if at[0][0] > 60: return False, 'the first position came late (t %d)' % at[0][0]
    way = max(math.hypot(x - -7700, z - -22000) for t, x, z, _ in at if t <= at[0][0] + 60); goes = re.search(r'radar_contact: t ([\d.]+) s: side 0 class 18 .* goes for class (\d+) .* at (\d+) m', text)
    said = 'moved %d m in the first minute, %s' % (way, 'goes for class %s at %s m, t %s s' % (goes[2], goes[3], goes[1]) if goes else 'no line "goes for"')
    return (way < 30 and not goes) if idle else (way >= 100 and bool(goes)), said
def selftest():
    row = lambda t, x: 'ECHO t %d at %d -22000 speed 9.0 known 0\n' % (t, x)
    goes = 'radar_contact: t 21.9 s: side 0 class 18 (unit 72) goes for class 14 (unit 15) at 6603 m\n'; put = 'ECHO put CA4\n'
    move, still = ''.join(row(25 + 5 * i, -7700 + 40 * i) for i in range(10)), ''.join(row(25 + 5 * i, -7700) for i in range(10))
    cases = [('it goes', put + goes + move, False, True), ('only the line, no way made', put + goes + still, False, False), ('moves without the rule', put + move, False, False), ('never placed', goes + move, False, False),
             ('idle as before', put + still, True, True), ('not idle', put + goes + move, True, False)]
    bad = [n for n, text, idle, want in cases if judge(text, idle)[0] != want]; print('echo_judge selftest: ' + ('ok (%d cases)' % len(cases) if not bad else 'FAIL ' + ', '.join(bad))); return 1 if bad else 0
if __name__ == '__main__':
    if '--selftest' in sys.argv: sys.exit(selftest())
    ok, said = judge(open(sys.argv[1], encoding='latin-1').read(), '--expect-idle' in sys.argv); print('ECHO %s: %s' % ('PASS' if ok else 'FAIL', said)); sys.exit(0 if ok else 1)
