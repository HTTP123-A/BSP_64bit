#!/usr/bin/env python3
"""mslvis_judge.py RUNDIR [--expect each|eight|twenty] | --plants - can every missile be seen from launch to hit? One verdict per missile:
  log       lines `MSL look s<id>` (own/weapons/missiles/missile_look.cpp; an older program has none: NOT MEASURED). Counted are only the seconds in which the
            missile was inside the picture (places and camera from the MSLVIS lines): model handed over in >= 99 % of the pictures, never hidden, from the
            start of the motor on fire or glow in >= 99 %, the booster's look changed at the right second, lines up to the end, an end line
  pictures  pix.tsv of mslvis_pix.py: seen in >= 90 % of the pictures up to 5 km that can be judged (at least 5), no blank picture. Works with every program
PASS needs both. A type that did not leave its launcher, or was not in the picture, is NOT MEASURED, never PASS. Exit 0 all PASS, 1 a FAULT, 3 the rest."""
import csv, os, re, sys, tempfile, shutil
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import numpy as np
import mslvis_pix as pix

END = 1e9
BOOST = {970: 3, 972: 6, 980: 5, 981: 5, 983: 5, 973: END, 997: END, 1010: END, 1011: END, 1029: END, 1000: 0, 1001: 0, 1013: 0, 1014: 0, 1015: 0, 994: 2.2, 995: 2.2, 1026: END}   # missile_look.h kLooks
MOTOR = {970: .6, 972: .3, 973: .2, 980: .6, 981: .3, 983: .3, 997: .2, 1000: .6, 1001: .6, 1010: .6, 1011: .22, 1013: 1.1, 1014: 1.1, 1015: 1.1, 1029: .6, 994: .3, 995: .3, 1026: .3}   # s after launch
JOBS = 'harpoon tomahawk standard p1000 s300f yj18 p700 agm109 kh55 agm109low85 agm109low58 aim9 aim120 r33 aim54 kalibr granat p700sub lsmr hvar tinytim'.split()
LOOK = re.compile(r'MSL look ([se]\d+): vehicle (\d+) age ([\d.]+) dist ([\d.]+) px ([\d.]+) frames (\d+) model (\d+) hidden (\d+) flame (\d+) glow (\d+) stage (\w+)')
SHARE, SEEN, SEEN_TO, LEAST = 0.99, 0.90, 5000.0, 5

def read(run):
    path = next((p for p in (run + '/run/guest64.log', run + '/guest64.log') if os.path.isfile(p)), None)
    if not path: raise SystemExit('no guest64.log in ' + run)
    L = dict(looks={}, ends={}, jobs={}, over={}, errors=[], done=False, burst=[])
    real = 0.0
    for line in open(path, errors='replace'):
        m = re.match(r'\[\s*([\d.]+)', line); real = float(m.group(1)) if m else real
        m = LOOK.search(line)
        if m: L['looks'].setdefault(m.group(1), []).append(dict(v=int(m.group(2)), age=float(m.group(3)), dist=float(m.group(4)), n=[int(m.group(i)) for i in range(6, 11)], stage=m.group(11))); continue
        m = re.search(r'MSL .*?(s\d+) end: (\w+)', line)
        if m: L['ends'][m.group(1)] = m.group(2); continue
        if re.search(r'MSL .*: burst at', line): L['burst'].append(real); continue
        m = re.search(r'MSLVIS (\w+)(.*)', line)
        if not m: continue
        w = m.group(2).split()
        if m.group(1) == 'job': L['jobs'][w[0]] = int(w[-1])
        elif m.group(1) == 'over': L['over'][w[0]] = float(w[2])
        elif m.group(1) == 'gone': L.setdefault('gonereal', {})[w[0]] = real
        elif m.group(1) == 'done': L['done'] = True
        elif m.group(1) == 'ERROR': L['errors'].append(m.group(2).strip())
    return L

def inside(s, cams, ct, a, b, W=2560, H=1440):
    """was the missile well inside the picture all the time from a to b (GameTime)?"""
    for t in np.arange(a, b + 0.01, 0.1):
        p = pix.place(s, float(np.clip(t, s['t'][0], s['t'][-1])))
        i = int(np.searchsorted(ct, t))
        for c in cams[max(0, i - 1):i + 2]:
            q = pix.project(c, p, W, H) if p is not None else None
            if not q or not (0.02 * W < q[0] < 0.98 * W and 0.02 * H < q[1] < 0.98 * H): return False
    return True

def judge_log(sid, s, L, cams, ct):
    """(faults, holes) of one missile from the lines of the program"""
    looks, v, faults = L['looks'].get(sid), s['v'], []
    end, killed = L['ends'].get(sid), s['end'] is not None and s['job'] in L['over'] and s['end'] >= L['over'][s['job']] - 0.05
    burst = any(abs(L.get('gonereal', {}).get(sid, -9) - r) < 1.0 for r in L['burst'])
    if s['end'] is not None and not end and not killed and not burst: faults.append('no end line')
    if not looks: return faults, ['no MSL look line (a program without them)' if not L['looks'] else 'no MSL look line']
    if L['looks'] and s['end'] is not None and s['end'] - s['born'] - looks[-1]['age'] > 1.6: faults.append('lines stop %.1f s before the end' % (s['end'] - s['born'] - looks[-1]['age']))
    total, fire = np.zeros(5), np.zeros(5); before = dict(age=0.0, n=[0] * 5, stage='none')
    for k in looks:
        if k['age'] > before['age'] and inside(s, cams, ct, s['born'] + before['age'], s['born'] + k['age']):
            d = np.array(k['n']) - np.array(before['n']); total += d
            if before['stage'] != 'none': fire += d
            if d[0] >= 10 and d[1] < 0.5 * d[0]: faults.append('model missing at age %.0f..%.0f s, %.0f m' % (before['age'], k['age'], k['dist']))
        before = k
    if total[0] < 30: return faults, ['only %d pictures with the missile inside' % total[0]]
    if total[1] < SHARE * total[0]: faults.append('model in %.1f %% of %d pictures' % (100 * total[1] / total[0], total[0]))
    if total[2] > (1 - SHARE) * total[0]: faults.append('hidden in %d pictures' % total[2])
    if fire[0] >= 30 and max(fire[3], fire[4]) < SHARE * fire[0]: faults.append('flame %.1f %% glow %.1f %% after motor start' % (100 * fire[3] / fire[0], 100 * fire[4] / fire[0]))
    faults += judge_stage(v, looks)
    return faults, ([] if fire[0] >= 30 else ['motor seen in %d pictures only' % fire[0]])

def judge_stage(v, looks):
    if v not in BOOST: return []
    st = [(k['age'], k['stage']) for k in looks]; start = MOTOR[v]
    late = [a for a, x in st if x == 'none' and a > start + 1.0]
    out = ['motor not started at age %.1f s' % late[-1]] if late else []
    boost, cruise = [a for a, x in st if x == 'boost'], [a for a, x in st if x == 'cruise']
    if BOOST[v] == END: return out + (['cruise look at %.1f s: it burns to the end' % cruise[0]] if cruise else [])
    if BOOST[v] == 0: return out + (['booster look, it has none'] if boost else [])
    want = start + BOOST[v]
    if boost and boost[-1] > want + 0.7: out.append('booster still at %.1f s, ends at %.1f' % (boost[-1], want))
    if cruise and cruise[0] < want - 0.7: out.append('cruise look at %.1f s, booster ends at %.1f' % (cruise[0], want))
    return out

def judge_pix(rows):
    faults = ['%d blank pictures' % n] if (n := sum(r['state'] == 'blank' for r in rows)) else []
    g = [r for r in rows if r['state'] in ('seen', 'unseen') and float(r['dist']) <= SEEN_TO]
    beside = sum(r['beside'] == '1' for r in g); lost = sum(r['state'] == 'unseen' for r in g)
    if lost >= 5 and beside > lost / 4: return faults, ['a flame stands beside the expected place in %d of %d pictures: the places are wrong' % (beside, lost)], 'pictures %d' % len(g)
    if len(g) < LEAST: return faults, ['only %d pictures to judge' % len(g)], 'pictures %d' % len(g)
    seen = [r for r in g if r['state'] == 'seen']; gone = [float(r['dist']) for r in g if r['state'] == 'unseen']
    if len(seen) < SEEN * len(g): faults.append('seen in %d of %d pictures up to 5 km, not seen from %.0f m on' % (len(seen), len(g), min(gone)))
    return faults, [], 'seen %d of %d' % (len(seen), len(g))

def judge(run, expect=None, out=print):
    L = read(run); shots, cams = pix.read_log(run); ct = np.array([c[0] for c in cams]); rows = {}
    if os.path.isfile(run + '/pix.tsv'):
        for r in csv.DictReader(open(run + '/pix.tsv'), delimiter='\t'): rows.setdefault(r['shot'], []).append(r)
    marks = []
    def say(mark, name, text): marks.append(mark); out('%-12s %-13s %s' % (mark, name, text))
    def one(sid, s, name):
        lf, lh = judge_log(sid, s, L, cams, ct) if len(s['t']) > 1 and cams else ([], ['no place or camera'])
        pf, ph, note = judge_pix(rows[sid]) if sid in rows else ([], ['no picture measured'], '-')
        mark = 'FAULT' if lf or pf else 'NOT MEASURED' if lh or ph else 'PASS'
        say(mark, name, 'vehicle %d %s lived %.1f s, %s | log: %s | pictures: %s (%s)' % (s['v'], sid, (s['end'] or (s['t'][-1] if len(s['t']) else s['born'])) - s['born'], L['ends'].get(sid, 'let go'),
            '; '.join(lf + lh) or 'ok', '; '.join(pf + ph) or 'ok', note))
    if expect == 'each' or (expect is None and L['jobs']):
        for j in JOBS:
            if j not in L['jobs']: say('NOT MEASURED', j, 'not flown'); continue
            want = L['jobs'][j]; own = sorted((s['born'], i) for i, s in shots.items() if s['job'] == j and s['v'] == want)
            if want == 0: say('NOT MEASURED', j, 'plain rockets: not in the list of missiles, no place known; look at the pictures'); continue
            if not own: say('NOT MEASURED', j, 'no missile of vehicle %d left the launcher' % want); continue
            one(own[0][1], shots[own[0][1]], j)                         # the one the camera follows
    else:
        n = {'eight': 8, 'twenty': 20}.get(expect, 1); most = max([sum(s['born'] <= t and (s['end'] or 1e9) > t for s in shots.values()) for t in {s['born'] for s in shots.values()}] or [0])
        if most < n: say('NOT MEASURED', 'scenario', '%d missiles in the air at once, wanted %d' % (most, n))
        for i, s in sorted(shots.items(), key=lambda k: k[1]['born']): one(i, s, i)
    if not L['done']: say('NOT MEASURED', 'script', 'no done line: the flight ended before the script')
    for e in L['errors'][:5]: out('note         script error: ' + e)
    code = 1 if 'FAULT' in marks else 0 if marks and set(marks) == {'PASS'} else 3
    out('VERDICT %s: %d PASS, %d FAULT, %d NOT MEASURED' % ({0: 'PASS', 1: 'FAULT', 3: 'NOT MEASURED'}[code], marks.count('PASS'), marks.count('FAULT'), marks.count('NOT MEASURED')))
    return code

# ---- plants: a made flight (log and pictures) is judged as PASS, and each planted fault as what it is
def make(d, plant):
    from PIL import Image
    os.makedirs(d + '/shots'); W, H = 640, 360; rng = np.random.default_rng(5); lines = []; v = 973 if plant == 'sam_cruise' else 970
    cam = (0.0, [0.0, 30.0, 0.0], 0.0, 90.0, 1.0, 'C'); pos = lambda a: np.array([150.0 + 230 * a, 60.0 + 4 * a, 8 * a]); LIFE = 18.0; count = np.zeros(5, int); said = 0
    for j in JOBS:
        lines.append('[ 1.0 t1] lua: MSLVIS job %s t 1 launcher x class 1 slot 1 want %d' % (j, v if j == 'harpoon' else 0))
    born = 10.0
    if plant != 'no_launch': lines.append('[ 2.0 t1] lua: MSLVIS new s1 vehicle %d job harpoon t %.2f' % (v, born))
    for i in range(int(LIFE * 20)):
        a = i / 20; t = born + a; lines.append('[ 2.0 t1] lua: MSLVIS cam t %.2f 0 30 0 rot 0 90 0 zoom 1.0 stage C' % t)
        if plant == 'no_launch': continue
        lines.append('[ 2.0 t1] lua: MSLVIS pos s1 t %.2f %.1f %.1f %.1f' % (t, *pos(a))); hid = plant == 'hidden' and 8 <= a < 9; motor = a >= MOTOR[v]
        count += np.array([3, 0 if hid else 3, 3 if hid else 0, 3 if motor and plant != 'no_effect' else 0, 3 if motor and plant != 'no_effect' else 0])
        if i % 20 == 19 and plant != 'no_lines' and not (plant == 'lines_stop' and a > 9):
            sw = MOTOR[v] + 3 + (2.5 if plant == 'late_stage' else 0); st = 'none' if not motor else 'cruise' if (v == 970 and a >= sw) or (plant == 'sam_cruise' and a > 7) else 'boost'
            lines.append('[ 2.0 t1] MSL look s1: vehicle %d age %.1f dist %.0f px 5.0 frames %d model %d hidden %d flame %d glow %d stage %s' % (v, a, np.linalg.norm(pos(a)), *count, st))
        if i % 10 == 0:
            y = np.linspace(150, 190, H)[:, None, None]; im = np.repeat(np.repeat(y, W, 1), 3, 2) + rng.normal(0, 1.2, (H, W, 3))
            q = pix.project(cam, pos(a + 0.05), W, H)
            if q and plant == 'wrong_place': q = (q[0] + 45, q[1] - 30)
            if q and 3 < q[0] < W - 4 and 3 < q[1] < H - 4 and not (plant == 'gone_far' and a > 4): im[int(q[1]) - 1:int(q[1]) + 2, int(q[0]) - 1:int(q[0]) + 2] = (255, 240, 200)
            if plant == 'blank': im[:] = 0
            Image.fromarray(np.clip(im, 0, 255).astype(np.uint8)).save(d + '/shots/frame_%d_clock%d.png' % (i, round(t * 10)))
    if plant != 'no_launch':
        if plant != 'no_end': lines.append('[ 3.0 t1] MSL Harpoon s1 end: hit at t=28.0 after 18.0 s (vehicle 970 owner 1 target 2, 4 m)')
        lines.append('[ 3.0 t1] lua: MSLVIS gone s1 t %.2f' % (born + LIFE))
    lines += ['[ 3.0 t1] lua: MSLVIS over harpoon t %.2f seen true' % (born + LIFE + 0.2), '[ 3.0 t1] lua: MSLVIS done t 30 missiles 1']
    open(d + '/guest64.log', 'w').write('\n'.join(lines) + '\n')

def plant_one(w):
    import contextlib, io
    name, mark, text = w; d = tempfile.mkdtemp(prefix='mslvis_')
    try:
        make(d, name); said = []
        with contextlib.redirect_stdout(io.StringIO()): pix.main([d, '--jobs', '1', '--crops', '1'])
        judge(d, 'each', said.append); line = next(l for l in said if ' harpoon ' in l); ok = line.startswith(mark) and text in line
        return ok, '%-7s plant %-11s %s' % ('caught' if ok else 'MISSED', name, line[:170])
    finally: shutil.rmtree(d, ignore_errors=True)

def plants():
    from multiprocessing import Pool
    want = [('clean', 'PASS', 'ok'), ('no_effect', 'FAULT', 'flame 0.0'), ('hidden', 'FAULT', 'model missing'), ('no_end', 'FAULT', 'no end line'), ('late_stage', 'FAULT', 'booster still'), ('sam_cruise', 'FAULT', 'burns to the end'),
            ('lines_stop', 'FAULT', 'lines stop'), ('blank', 'FAULT', 'blank pictures'), ('gone_far', 'FAULT', 'not seen from'), ('no_lines', 'NOT MEASURED', 'no MSL look'), ('no_launch', 'NOT MEASURED', 'left the launcher'), ('wrong_place', 'NOT MEASURED', 'places are wrong')]
    with Pool(6) as pool: done = list(pool.imap(plant_one, want))
    print('\n'.join(l for _, l in done)); bad = sum(not ok for ok, _ in done)
    print('PLANTS %s: %d of %d as expected' % ('PASS' if not bad else 'FAIL', len(want) - bad, len(want))); return 1 if bad else 0

if __name__ == '__main__':
    if '--plants' in sys.argv: sys.exit(plants())
    if len(sys.argv) < 2: sys.exit(__doc__)
    e = sys.argv[sys.argv.index('--expect') + 1] if '--expect' in sys.argv else None
    sys.exit(judge(sys.argv[1].rstrip('/'), e if e != 'probe' else None))
