# ddshore_judge.py FLIGHT_DIR MISSION - what the destroyers did to the guns on land (DDSHORE.sh). Exit 0 PASS, 1 FAIL, 2 no result
import os, re, sys
d, mission = sys.argv[1], sys.argv[2]
def text(n): p = os.path.join(d, n); return open(p, encoding='latin1').read() if os.path.exists(p) else ''
guest, engine = text('guest64.log'), text('engine.log')
faults = guest.count('guest fault')
last = {}                                                                    # target -> its last line: the counts are sums since the start
for t, body in re.findall(r'ddshore: t \d+ target (\w+) (.*)', guest): last[t] = body
for t, body in last.items(): print('  target %s %s' % (t, body))
shot = sum(1 for b in last.values() if int(re.search(r'shots (\d+)', b).group(1)) > 0)
if not last: print('  no "ddshore: t" line: a package from before 24.12, or no destroyer gun was ever asked about a target on land')
ok = shot > 0
if mission == 'PW04':
    bats = [list(map(int, x.split())) for x in re.findall(r'NEWMIS PW04 t \d+ .*?batteries%([ \d]+)', engine)]
    ends = re.findall(r'NEWMIS PW04 (?:silenced|won|lost) .*', engine)
    if len(bats) < 5: print('NO RESULT: %d battery lines, guest faults %d' % (len(bats), faults)); sys.exit(2)
    low = [min(b[i] for b in bats) for i in range(8)]; hit = sum(x < 100 for x in low)
    print('  batteries%% lowest %s: %d of 8 damaged | %s' % (low, hit, ' | '.join(ends)))
    ok = hit >= 4 and (not last or shot >= 4)
elif not last: print('  no "ddshore: t" line: a package from before 24.12, or no destroyer gun was ever asked about a target on land')
print('%s %s: targets on land fired at %s, guest faults %d' % ('PASS' if ok and not faults else 'FAIL', mission, shot if last else '?', faults)); sys.exit(0 if ok and not faults else 1)
