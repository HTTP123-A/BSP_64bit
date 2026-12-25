"""rocket_judge.py RUN... [--least 12] [--table FILE] - judges flights of the rocket attack scene (rocket_scene.py); --plant RUN: a good log with altered values must fail.

RUN = a folder with out.txt (the log) and rc.txt (its end), or a log file. The log needs the lines "ATTACK ... gate=rocket_aim" (attack trace) and "RKT ..." of
the measuring unit of the rocketaim flights (D:/BSP_work/rocketaim/flight/rocket_probe.cpp, linked into the package of the test only):
  aim / release  a tick of the aim state 7B5430 (each plane every 0.1 s, and each release): the pitch it must hand on and the word that arrived, the direction the
                 gun control got, the nose of the plane and the line to the aim point
  homing         80AA20: the word that arrived as the turn rate of the rocket (rad/s) and StrikeHomingAngle of the pilot's table (robots.lua), want=
  end            a rocket that hit: how long it flew, how much and how fast its homing turned it, how near it came to the aim point
PASS = all of: the flight ended by itself without a fault; at least --least rockets released out of the aim state; every one of them got exactly the pilot's
StrikeHomingAngle; every tick handed on the pitch it had worked out, and the direction points along it (0.05 degrees); no rocket turned faster than allowed.
With argcheck=1 in the package's replace.ini also: none of the calls of the aim state has wrong argument words (other addresses are only named)."""
import argparse, math, os, re, sys

BAD = re.compile(r'guest fault|unhandled|STOP:|import without shim|gstop|found problems|terminate called|Segmentation|argcheck \w+ (?:7B5400|80AA20|9FABE0|9A1A20|7B5390|9F9E40) |\bERROR\b|spawn failed')
DEG = 180 / math.pi
number = lambda t: float(t) if re.fullmatch(r'[-+]?(\d+\.?\d*|\.\d+)(e[-+]?\d+)?|[-+]?(inf|nan)', t, re.I) else t


def rows(log, mark):
    for line in log.splitlines():
        a = line.find(mark)
        if a >= 0: yield {k: v if k in ('word', 'pitchWord', 'rateWord', 'dir', 'gate', 'event', 'by') else number(v) for k, v in (t.split('=', 1) for t in line[a + len(mark):].split() if '=' in t)}


def middle(v):
    v = sorted(x for x in v if x == x)
    return v[len(v) // 2] if v else float('nan')


def judge(log, rc, least):
    """-> (reasons why it fails, facts)"""
    why, f = [], {}
    bad = [l.strip() for l in log.splitlines() if BAD.search(l)]
    if bad: why.append('%d fault lines: %s' % (len(bad), bad[0][:140]))
    if 'argcheck on' in log: f['argcheck=1: calls with wrong argument words (address of the callee)'] = ' '.join(sorted(set(re.findall(r'argcheck (?:WRONG|DOUBTFUL) (\w+)', log)))) or 'none'
    if rc != 0: why.append('rc %s' % rc)
    if 'QUIT: code 0, end of the test' not in log or 'MISSION RESULT' not in log: why.append('the flight did not end by itself')
    rkt = list(rows(log, 'RKT ')); kind = lambda k: [r for r in rkt if r.get('event') == k]
    gates = [r for r in rows(log, 'ATTACK ') if r.get('event') == 'gate' and r.get('gate') == 'rocket_aim']
    ticks = kind('aim') + kind('release'); shots = kind('release'); homing = [r for r in kind('homing') if r['by'] == 'aim']; ends = kind('end')
    f['ticks of the aim state (trace gate=rocket_aim)'] = len(gates)
    f['planes in the aim state'] = len({r['plane'] for r in ticks}); f['targets attacked'] = len({r['target'] for r in ticks})
    f['classes'] = ' '.join(str(int(c)) for c in sorted({r['class'] for r in ticks}))
    f['rockets released by the aim state'] = len(homing); f['rockets released by the way (strafing, control)'] = len(kind('homing')) - len(homing)
    if not gates: why.append('the aim state never ran')
    if len(homing) < least: why.append('only %d rockets released, wanted %d' % (len(homing), least))
    # 1. the turn rate handed to the rocket
    wrong = [r for r in homing if not (r['value'] == r['want'] and r['stored'] == r['want'] and 0 < r['want'] < 0.1)]
    f['turn rate wanted, deg/s'] = ' '.join('%.3g' % x for x in sorted({r['want'] * DEG for r in homing}))
    f['turn rate handed on, deg/s (least, middle, most)'] = '%.4g  %.4g  %.4g' % ((min(r['value'] for r in homing) * DEG, middle([r['value'] for r in homing]) * DEG, max(r['value'] for r in homing) * DEG) if homing else (0, 0, 0))
    f['rockets with a wrong turn rate'] = '%d of %d' % (len(wrong), len(homing))
    f['  of them: free to turn at will (> 10 x) / no homing at all (0, negative, tiny)'] = '%d / %d' % (sum(r['value'] > 10 * r['want'] for r in wrong), sum(not r['value'] > 0.1 * r['want'] for r in wrong))
    if wrong: why.append('%d of %d rockets got a wrong turn rate, e.g. word %s = %.6g rad/s instead of %.6g' % (len(wrong), len(homing), wrong[0]['word'], wrong[0]['value'], wrong[0]['want']))
    # 2. the pitch handed to the gun control
    last = {}
    for r in ticks: last[r['plane']] = r if r['ticks'] >= last.get(r['plane'], {'ticks': 0})['ticks'] else last[r['plane']]
    n, m = sum(int(r['ticks']) for r in last.values()), sum(int(r['badPitch']) for r in last.values())
    f['ticks with a wrong pitch word'] = '%d of %d' % (m, n)
    if m: why.append('%d of %d ticks handed on a wrong pitch' % (m, n))
    err = []
    for r in ticks:
        d = [float(x) for x in r['dir'].split(',')]
        err.append(abs(math.degrees(math.asin(max(-1, min(1, d[1])))) - r['pitchWant'] * DEG) if all(math.isfinite(x) for x in d) else 180.0)
    f['direction for the gun control against the line to the aim, deg (middle, most)'] = '%.3f  %.3f' % (middle(err), max(err or [0]))
    if err and max(err) > 0.05: why.append('the direction is up to %.1f degrees off the wanted pitch' % max(err))
    f['ticks in which the gun control took the stick / fired because of it'] = '%d / %d' % (sum(int(r['gunTook']) for r in last.values()), sum(int(r['gunFired']) for r in last.values()))
    # 3. what the planes did (for the reader, no rule: both programs steer with the same pitch, 2BCh of the pilot's plan)
    f['release: distance to the aim point, m (least, middle, most)'] = '%.0f  %.0f  %.0f' % ((min(r['range'] for r in shots), middle([r['range'] for r in shots]), max(r['range'] for r in shots)) if shots else (0, 0, 0))
    f['release: nose, deg (middle)'] = '%.1f' % middle([r['nose'] for r in shots]); f['release: line to the aim, deg (middle)'] = '%.1f' % middle([r['line'] for r in shots])
    f['aim: |nose - line|, deg (middle)'] = '%.2f' % middle([abs(r['nose'] - r['line']) for r in kind('aim')])
    f['release: |nose - line| / nose off the aim point, deg (middle)'] = '%.2f / %.2f' % (middle([abs(r['nose'] - r['line']) for r in shots]), middle([r['off'] for r in shots]))
    # 4. what the rockets did
    hit = [r for r in ends if r['onTarget'] == 1]
    f['rockets that ended (rest: time run out or flight over)'] = '%d of %d' % (len(ends), len(homing)); f['  on the target'] = len(hit)
    f['  miss, from the aim point where it hit, m (middle, most)'] = '%.1f  %.1f' % (middle([r['miss'] for r in ends]), max([r['miss'] for r in ends] or [0]))
    f['rocket: turned by its homing in the whole flight, deg (middle, most)'] = '%.2f  %.2f' % (middle([r['turned'] for r in ends]), max([r['turned'] for r in ends] or [0]))
    f['rocket: fastest turn, deg/s (middle, most)'] = '%.2f  %.2f' % (middle([r['maxTurnRate'] for r in ends]), max([r['maxTurnRate'] for r in ends] or [0]))
    for name, group in (('that may turn at will', [r for r in ends if r['rate'] > 10 * r['want']]), ('without homing', [r for r in ends if not r['rate'] > 0.1 * r['want']]), ('with a rate near the right one', [r for r in ends if 0.1 * r['want'] < r['rate'] <= 10 * r['want']])):
        f['rockets %s: on the target; turned, deg (middle)' % name] = '%d of %d; %.1f' % (sum(r['onTarget'] == 1 for r in group), len(group), middle([r['turned'] for r in group]) if group else 0)
    fast = [r for r in ends if r['maxTurnRate'] > r['want'] * DEG * math.sqrt(2) * 1.05 + 0.02]                       # each of two axes may turn at the rate
    if fast: why.append('%d of %d rockets turned faster than the pilot table allows, up to %.1f deg/s' % (len(fast), len(ends), max(r['maxTurnRate'] for r in fast)))
    if homing and not ends: why.append('no rocket was followed to its end')
    return why, f


def read(run):
    if os.path.isfile(run): return open(run, encoding='utf-8', errors='replace').read(), 0
    rc = re.search(r'rc=(\d+)', open(run + '/rc.txt').read()) if os.path.exists(run + '/rc.txt') else None
    return open(run + '/out.txt', encoding='utf-8', errors='replace').read(), int(rc.group(1)) if rc else 'none: still flying?'


def plant(run, least):
    log, rc = read(run); why, _ = judge(log, rc, least)
    if why: print('PLANT: %s is no good log: %s' % (run, why[0])); return 1
    def change(mark, pattern, to):                                       # only the FIRST line with the mark: one bad value among many good ones must be enough
        a = log.index(mark); e = log.index('\n', a); line, k = re.subn(pattern, to, log[a:e], count=1); assert k == 1, mark
        return log[:a] + line + log[e:]
    home, aim, end = 'event=homing', 'RKT event=aim', 'RKT event=end'; home = re.search(r'RKT event=homing t=\S+ by=aim', log).group(0)
    last = [l for l in log.splitlines() if 'RKT event=release' in l or 'RKT event=aim' in l][-1]
    plants = {'one rocket gets 413.5 rad/s': change(home, r'value=\S+ stored=\S+', 'value=413.499573 stored=413.499573'),
              'one rocket gets 0 (no homing)': change(home, r'value=\S+ stored=\S+', 'value=0 stored=0'),
              'one rocket gets a rate 1 % too high': change(home, r'value=(\S+) stored=\S+', lambda m: 'value=%.9g stored=%.9g' % ((float(m.group(1)) * 1.01,) * 2)),
              'one tick with a wrong pitch word': log.replace(last, re.sub(r'badPitch=0', 'badPitch=1', last)),
              'one direction off by 1 degree': change(aim, r'dir=([^,]+),([^,]+),', lambda m: 'dir=%s,%.6g,' % (m.group(1), float(m.group(2)) + 0.0175)),
              'one rocket turns with 77 deg/s': change(end, r'maxTurnRate=\S+', 'maxTurnRate=77.7'),
              'no releases': '\n'.join(l for l in log.splitlines() if 'event=homing' not in l) + '\n',
              'the aim state never ran': '\n'.join(l for l in log.splitlines() if 'gate=rocket_aim' not in l) + '\n',
              'an argcheck line of this state': log + 'argcheck WRONG 80AA20 takes 12 bytes, given 8, ecx 0\n',
              'a STOP line': log + 'STOP: planted\n', 'cut off': log.replace('QUIT: code 0', 'QUIT: code 99')}
    ok = 0
    for name, text in plants.items():
        got = judge(text, rc, least)[0]; ok += bool(got) and text != log; print('  %-36s %s' % (name, 'FAIL as it must: ' + got[0][:110] if got else 'NOT CAUGHT'))
    got = judge(log, 139, least)[0]; ok += bool(got); print('  %-36s %s' % ('exit code 139', 'FAIL as it must: ' + got[0][:110] if got else 'NOT CAUGHT'))
    print('PLANT %s: %d of %d altered logs fail' % ('PASS' if ok == len(plants) + 1 else 'FAIL', ok, len(plants) + 1)); return ok != len(plants) + 1


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('runs', nargs='+'); ap.add_argument('--least', type=int, default=12); ap.add_argument('--plant', action='store_true'); ap.add_argument('--table')
    a = ap.parse_args()
    if a.plant: return max(plant(r, a.least) for r in a.runs)
    all_ = [(os.path.basename(os.path.normpath(r)), *judge(*read(r), a.least)) for r in a.runs]
    text = '\t'.join(['measured'] + [n for n, _, _ in all_]) + '\n' + ''.join('\t'.join([k] + [str(f.get(k, '')) for _, _, f in all_]) + '\n' for k in dict.fromkeys(k for _, _, f in all_ for k in f))
    if a.table: open(a.table, 'w', encoding='utf-8', newline='\n').write(text)
    print(text)
    for name, why, _ in all_: print('%s ROCKET_JUDGE %s%s' % (name, 'FAIL' if why else 'PASS', ''.join('\n    ' + w for w in why)))
    return int(any(why for _, why, _ in all_))


if __name__ == '__main__':
    sys.exit(main())
