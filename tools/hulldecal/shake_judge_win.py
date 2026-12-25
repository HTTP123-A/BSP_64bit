"""shake_judge_win.py RUN [--expect-fail] | --plant : the judge of a shake flight on Windows (shake_fly_win.sh). There the renderer's log is part of out.txt.
Gate, as shake_judge.py's meter: closing line of the meter with >= 1000 samples on the hull and no frame over 0.1 px, >= 120 measured frames in a row, the ship >= 10 m/s while
she is looked at (not asked in the view "turrets", where she turns and slows down, and in "end"), no STOP / fault / script error. Per view: the worst hull mark of each frame. Turned parts: no sample over
0.1 px either; a flight whose shells hit none of them says so and proves nothing about them. Exit 0 PASS, 1 FAIL. --expect-fail (a plant): PASS only if a mark slid and
nothing else is wrong; a plant whose program stopped proves nothing (SHKW_PLANT3, 25.12)."""
import os, re, sys
GATE, LEAST, ROW, SPEED = 0.1, 1000, 120, 10.0
clock = lambda s: int(s[:2]) * 3600 + int(s[3:5]) * 60 + float(s[6:].replace(',', '.'))
def judge(out, eng, guest):
    why, say = [], []; tot = {}
    for m in re.finditer(r'shake of the marks on (the hull|turned parts): (\d+) samples in (\d+) frames, mean ([\d.]+) px a frame, 99 % under ([\d.]+), most ([\d.]+) px \(([\d.]+) m\), over 0\.1 px: (\d+) -> (BSPCHECK \S+ .*)', out):
        tot[m[1]] = m; say.append('%-12s samples %8s frames %6s mean %8s  99 %% < %6s  most %8s px (%s m)  over 0.1 px %8s  %s' % (m[1], *m.groups()[1:]))
    fr = [(clock(m[1]), int(m[2]), float(m[3]), float(m[5]), float(m[6])) for m in re.finditer(r'\[(\d\d:\d\d:\d\d\.\d+)\] hdshake frame (\d+) ms ([\d.]+) marks (\d+) hull ([\d.]+) px parts ([\d.]+) px', out)]
    h = tot.get('the hull')
    if not h: why.append('no closing line of the meter')
    else:
        if int(h[2]) < LEAST: why.append('%s samples, %d needed' % (h[2], LEAST))
        if float(h[6]) > GATE: why.append('a hull mark slid %s px in one frame' % h[6])
    p = tot.get('turned parts')
    if p and float(p[6]) > GATE: why.append('a mark on a turned part slid %s px in one frame' % p[6])
    row = best = 0; last = None
    for f in fr: row = row + 1 if last is not None and f[1] == last + 1 else 1; best = max(best, row); last = f[1]
    if best < ROW: why.append('%d frames in a row, %d needed' % (best, ROW))
    if fr and max(f[3] for f in fr) > GATE and h and float(h[6]) <= GATE: why.append('a frame line over the gate that the closing line does not have')
    ev = [(clock(m[1]), float(m[2]), m[3]) for m in re.finditer(r' (\d\d:\d\d:\d\d,\d+) INFO \[lua\] SHK t ([\d.]+) (.*)', eng)]
    views = [(t, w.split()[1]) for t, _, w in ev if w.startswith('view ')]; go = [(t, float(w.split()[1])) for t, _, w in ev if w.startswith('go ')]
    if not views: why.append('the script reached no view')
    parts = ([(fr[0][0], 'under fire')] if fr else []) + views
    for i, (t, name) in enumerate(parts):
        e = parts[i + 1][0] if i + 1 < len(parts) else 1e9; s = [f for f in fr if t <= f[0] < e]; v = [g for u, g in go if t <= u < e]
        if s: q = sorted(f[3] for f in s); ms = sorted(f[2] for f in s); say.append('  view %-10s %5d frames, worst hull mark of a frame: mean %7.3f  99 %% %7.3f  most %7.3f px; parts most %7.3f px; frame ms median %.1f, 99 %% %.1f; ship %s m/s' % (name, len(s), sum(q) / len(q), q[int(.99 * (len(q) - 1))], q[-1], max(f[4] for f in s), ms[len(ms) // 2], ms[int(.99 * (len(ms) - 1))], '%.1f .. %.1f' % (min(v), max(v)) if v else '?'))
        if name not in ('under fire', 'turrets', 'end') and v and min(v) < SPEED: why.append('the ship made %.1f m/s in the view %s, %.0f needed' % (min(v), name, SPEED))
    bad = sorted(set(re.findall(r'STOP: [^\n]*|guest fault[^\n]*|SHK ERROR[^\n]*|LUA ERROR[^\n]*', out + eng + guest)))[:4]
    if bad: why.append('faults: ' + ' | '.join(b[:120] for b in bad))
    for m in re.finditer(r'hull decals: \d+ packets[^\n]*', out): say.append(m[0][:330])
    say.append('turned parts: %s' % ('no line' if not p else p[9]))
    return why, say
def main(a):
    if '--plant' in a:
        L = ''.join('[06:00:%06.3f] hdshake frame %d ms 16.70 marks 12 hull 0.0031 px parts 0.0000 px\n' % (i * .1, 500 + i) for i in range(400)); E = 'hull decals: shake of the marks on the hull: %d samples in 400 frames, mean 0.0030 px a frame, 99 %% under 0.01, most %.3f px (0.000 m), over 0.1 px: %d -> BSPCHECK hull_shake_hull ok\n'
        g = '2026-12-25 06:00:05,000 INFO [lua] SHK t 98.0 view beam hp 0.8\n' + ''.join('2026-12-25 06:00:%02d,000 INFO [lua] SHK t %d.0 go %s hp 0.8\n' % (t, 90 + t, '%.1f') for t in (10, 20, 30)); G = g % (15, 15, 15); T = L + E % (4800, .009, 0); wrong = 0
        for name, good, args in (('a good flight', 1, (T, G)), ('one slide of 0.31 px', 0, (L + E % (4800, .31, 1), G)), ('a frame line over the gate', 0, (T.replace('hull 0.0031', 'hull 0.4', 1), G)), ('no meter', 0, ('', G)), ('a turret whose few marks slide', 0, (T + E.replace('the hull:', 'turned parts:') % (352, .731, 352), G)), ('700 samples', 0, (L + E % (700, .009, 0), G)), ('gaps', 0, (''.join(x + '\n' for i, x in enumerate(T.split('\n')) if i % 10), G)), ('a ship that lies still', 0, (T, g % (15, 15, .4))), ('STOP', 0, (T + 'STOP: address 0\n', G)), ('no view', 0, (T, ''))):
            w = judge(*args, '')[0]; ok = bool(w) != bool(good); wrong += not ok; print('%-28s %s %s' % (name, 'ok' if ok else 'WRONG', '; '.join(w)[:100]))
        print('JUDGE PLANT %s' % ('CAUGHT' if not wrong else 'MISSED')); return wrong
    d = a[0]; rd = lambda n: open(os.path.join(d, n), encoding='utf-8', errors='replace').read() if os.path.exists(os.path.join(d, n)) else ''; why, say = judge(rd('out.txt'), rd('engine.log'), rd('guest64.log')); print('\n'.join(say)); want = '--expect-fail' in a; slid = bool(why) and all(' slid ' in w for w in why); good = slid if want else not why
    print('SHAKE %s%s %s: %s' % ('PASS' if good else 'FAIL', ' (a fault was expected)' if want else '', os.path.basename(os.path.normpath(d)), '; '.join(why) or 'every gate kept')); return not good
if __name__ == '__main__': sys.exit(main(sys.argv[1:]))
