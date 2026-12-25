"""kate_judge.py RUN_DIR [--json]  |  --selftest  |  --plant RUN_DIR
Judges a KATE flight (KATE.sh, kate_tail.lua): engine.log "KAT ..." lines (lanes, orders) + guest64.log "ATTACK ..." lines (attack_trace=1: every 0.2 s
the bot task, height, pitch of each plane, and event=rack result=ordnance = something left the bomb rack).
PASS: bomb lanes of the level classes (B5N, B6N, H6K): task level only, never dive / glide, from SETTLE s after the first sample to the release pitch >= -15 deg and
  the plane sinks < 200 m, >= 2 of 3 planes release;  B5N torpedo lane: task torpedo only, >= 2 of 3 release, under 60 m;
  D3A lane (control): task dive, pitch below -30 deg, >= 1 releases;  no STOP / guest fault / K2_DEAD_CALL, no KAT ERROR.
SETTLE: the tail spawns the planes at about 20 m/s, 6-7 km from the ship; they dip to gain speed for up to 5 s (KATE_3: to -38 deg, 10-60 m lost, regained later). That dip is
  printed ("spawn dip") but not judged by its pitch; its task and its height loss still are.
--selftest: planted logs (made here); --plant: the same plants on the logs of a real flight. A second is enough for a 20 MB log."""
import math, os, re, sys

KV = re.compile(r'(\w+)=(\S+)')
FAULT = re.compile(r'STOP:|guest fault|K2_DEAD_CALL')
SETTLE = 10.0
LEVEL, TORP, DIVE = ('bombA', 'bombB', 'jill', 'mavis'), ('torp',), ('val',)


def judge(guest, engine):
    """-> (list of reasons to fail, list of table lines)"""
    why, table = [], []
    lanes = {}
    for m in re.finditer(r'KAT lane (\w+) class (\d+) equipment (\d+) x (-?\d+) z (-?\d+) planes (\d+) order (\w+)', engine):
        lanes[m[1]] = dict(cls=int(m[2]), x=float(m[4]), z=float(m[5]), n=int(m[6]), order=m[7])
    if not lanes: why.append('no "KAT lane" lines: the tail did not run')
    for m in list(dict.fromkeys(re.findall(r'KAT ERROR[^\r\n]*', engine)))[:3]: why.append(m)
    planes, racks = {}, {}
    for line in guest.splitlines():
        if FAULT.search(line): why.append(line.strip()[:160])
        if 'ATTACK t=' not in line: continue
        if 'event=sample' in line:
            d = dict(KV.findall(line))
            try: planes.setdefault(d['plane'], []).append((float(d['t']), int(d['class']), d['task'], float(d['x']), float(d['z']), float(d['height']), math.degrees(float(d['pitch'])), float(d['range'])))
            except (KeyError, ValueError): pass
        elif 'event=rack' in line and 'result=ordnance' in line:
            d = dict(KV.findall(line)); racks.setdefault(d['plane'], []).append(float(d['t']))
    for key in LEVEL + DIVE + TORP:
        if key not in lanes:
            if lanes: why.append('lane %s is missing' % key)
            continue
        l = lanes[key]; got = []
        for p, s in planes.items():      # the lane of a plane = where its first attack sample is (lanes are 3.5 km apart)
            s0 = s[0]
            if s0[1] == l['cls'] and abs(s0[3] - l['x']) < 1500 and abs(s0[4] - l['z']) < 4000: got.append(p)
        released = 0; tasks = {}; bad = []; low = 0.0; rel = []; sink = 0.0; dip = 0.0
        for p in got:
            s = planes[p]; r = [t for t in racks.get(p, []) if t >= s[0][0]]; end = r[0] if r else s[-1][0]
            run = [q for q in s if q[0] <= end + 0.05]
            for q in run: tasks[q[2]] = tasks.get(q[2], 0) + 1
            low = min([low] + [q[6] for q in run if q[0] >= s[0][0] + SETTLE]); dip = min([dip] + [q[6] for q in run if q[0] < s[0][0] + SETTLE]); sink = max(sink, max(q[5] for q in run) - run[-1][5])
            if r: released += 1; q = run[-1]; rel.append((q[5], q[6], q[7]))
        table.append('%-6s class %d order %-4s planes %d/%d task %s | spawn dip %.1f deg, then lowest pitch %.1f deg, sank %.0f m before the release | released %d%s' % (
            key, l['cls'], l['order'], len(got), l['n'], ' '.join('%s %d' % k for k in sorted(tasks.items())) or 'none', dip, low, sink, released,
            ': ' + ', '.join('h %.0f m pitch %.1f deg range %.0f m' % q for q in rel) if rel else ''))
        need = 1 if key in DIVE else 2
        if len(got) < need: bad.append('%d planes with an attack order' % len(got))
        want = {'level'} if key in LEVEL else {'torpedo'} if key in TORP else {'dive', 'glide'}
        if set(tasks) - want: bad.append('task %s' % '/'.join(sorted(set(tasks) - want)))
        if not set(tasks) & want: bad.append('never task %s' % '/'.join(sorted(want)))
        if released < need: bad.append('%d of %d released' % (released, l['n']))
        if key in LEVEL and low < -15: bad.append('pitch %.1f deg' % low)
        if key in LEVEL and sink >= 200: bad.append('sank %.0f m' % sink)
        if key in DIVE and low > -30: bad.append('the control did not dive (pitch %.1f deg)' % low)
        if key in TORP and rel and max(q[0] for q in rel) > 60: bad.append('torpedo released at %.0f m' % max(q[0] for q in rel))
        if bad: why.append('%s: %s' % (key, ', '.join(bad)))
    return why, table


def fake():
    """a clean flight's lines"""
    e, g = [], []
    for i, (k, c, o) in enumerate((('bombA', 162, 'set'), ('bombB', 162, 'bomb'), ('jill', 163, 'set'), ('mavis', 174, 'set'), ('val', 158, 'set'), ('torp', 162, 'set'))):
        x = -34000 + 3500 * i
        e.append('KAT lane %s class %d equipment 1 x %d z 11000 planes 3 order %s' % (k, c, x, o))
        for n in range(3):
            p = 1000 * i + n + 1; task = 'level' if k in LEVEL else 'dive' if k in DIVE else 'torpedo'
            for t in range(60):
                pitch, h = (0.01, 1300) if task == 'level' else (-0.9 if t > 40 else 0, 1300 - max(0, t - 40) * 50) if task == 'dive' else (-0.1, max(30, 1200 - 30 * t))
                g.append('[ 1 t1] ATTACK t=%d plane=%d event=sample order=1 class=%d task=%s state=1 slot=1 target=1 x=%d z=%d range=%d height=%.1f speed=67 pitch=%.3f roll=0 heading_error=0 cross_track=0 rounds=1' % (t, p, c, task, x + 50 * n, 11000 + 60 * t, 7000 - 100 * t, h, pitch))
            g.append('[ 1 t1] ATTACK t=59.1 plane=%d event=rack result=ordnance' % p)
    return '\n'.join(g), '\n'.join(e)


def lane_planes(g, e, key):
    m = re.search(r'KAT lane %s class (\d+) equipment \d+ x (-?\d+) z (-?\d+)' % key, e); out = set(); seen = set()
    for line in g.splitlines():
        if 'event=sample' not in line: continue
        d = dict(KV.findall(line))
        if d['plane'] in seen: continue
        seen.add(d['plane'])
        if d['class'] == m[1] and abs(float(d['x']) - float(m[2])) < 1500 and abs(float(d['z']) - float(m[3])) < 4000: out.add(d['plane'])
    return out


def edit(g, planes, fn):
    out = []
    for line in g.splitlines():
        m = re.search(r'plane=(\d+)', line)
        if m and m[1] in planes: line = fn(line)
        if line is not None: out.append(line)
    return '\n'.join(out)


def plants(g, e):
    P = lambda k: lane_planes(g, e, k)
    norack = lambda l: None if 'event=rack' in l else l
    yield 'Kate (PilotSetTarget) gets the dive task', edit(g, P('bombA'), lambda l: l.replace('task=level', 'task=dive')), e
    yield 'Kate (PilotBomb) gets the dive task', edit(g, P('bombB'), lambda l: l.replace('task=level', 'task=dive')), e
    yield 'Jill dives', edit(g, P('jill'), lambda l: l.replace('task=level', 'task=glide')), e
    yield 'Kate noses down 40 deg in the level task', edit(g, P('bombA'), lambda l: re.sub(r'pitch=\S+', 'pitch=-0.70', l)), e
    yield 'Kate keeps her bombs', edit(g, P('bombA'), norack), e
    yield 'torpedo Kate keeps the torpedo', edit(g, P('torp'), norack), e
    yield 'torpedo Kate bombs level', edit(g, P('torp'), lambda l: l.replace('task=torpedo', 'task=level')), e
    yield 'Val bombs level', edit(g, P('val'), lambda l: re.sub(r'pitch=\S+', 'pitch=0.0', l.replace('task=dive', 'task=level').replace('task=glide', 'task=level'))), e
    yield 'no Mavis planes', edit(g, P('mavis'), lambda l: None), e
    yield 'a STOP line', g + '\n[ 1 t1] STOP: 009D4850 planted', e
    yield 'a Lua error of the tail', g, e + '\nKAT ERROR planted'
    yield 'the tail never ran', g, ''


def prove(g, e, what):
    why, _ = judge(g, e)
    if why: print('KATE_JUDGE %s: the clean logs do not pass: %s' % (what, '; '.join(why))); return 1
    n = miss = 0
    for name, g2, e2 in plants(g, e):
        n += 1; w, _ = judge(g2, e2)
        print('  %-45s %s' % (name, 'caught: ' + w[0][:110] if w else 'NOT CAUGHT')); miss += not w
    print('KATE_JUDGE %s: %d of %d plants caught' % (what, n - miss, n)); return 1 if miss else 0


def load(d):
    r = lambda f: open(os.path.join(d, f), encoding='utf-8', errors='replace').read() if os.path.exists(os.path.join(d, f)) else ''
    return r('guest64.log'), r('engine.log')


if __name__ == '__main__':
    a = sys.argv[1:]
    if a[:1] == ['--selftest']: sys.exit(prove(*fake(), 'selftest'))
    if a[:1] == ['--plant']: sys.exit(prove(*load(a[1]), 'plants on ' + os.path.basename(a[1].rstrip('/\\'))))
    if not a: print(__doc__); sys.exit(2)
    why, table = judge(*load(a[0]))
    print('\n'.join(table)); print('KATE', 'FAIL' if why else 'PASS', os.path.basename(a[0].rstrip('/\\')), '|', '; '.join(why) or 'level bombers bomb level, torpedo Kates launch, the Val dives'); sys.exit(bool(why))
