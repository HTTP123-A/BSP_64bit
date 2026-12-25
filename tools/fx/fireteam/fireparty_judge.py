"""fireparty_judge.py - judges one FIREPARTY flight (fireparty_job.sh / fireparty_tail.lua): do the hose teams of [crew] fire_teams do what the owner asked for?

  python -B tools/fx/fireteam/fireparty_judge.py RUN [--want 23,19] [--no-pictures]    RUN = folder with guest64.log (engine.log), shots/
  python -B tools/fx/fireteam/fireparty_judge.py RUN --plant                            a good run: every fault planted in its log must be caught

Checks (the fixed places come from own/ships/fire_team_classes.h, the numbers from the log lines "deck_crew: hose:" / "fire teams:" and the tail's "FP ..."):
  F1 run     the mission ran to its end (QUIT: code 0 / MISSION RESULT), no STOP, no guest fault, no FP ERROR
  F2 layer   the three Effects rows are there: no 'is not loaded in this mission', no '1170-1173 "?" is wanted'
  F3 hose    every ship the tail set on fire gets a hose (a ship of --want without one: FAIL)
  F4 hydrant the hose starts at a hydrant of the class table (0.1 m)
  F5 choice  it is the first choice of the table's list for that fire among the hydrants not used by the fire's other hoses, or the nearest hydrant
  F6 water   the stream ends within 5 m of the fire
  F7 end     pictures: the stream is gone 4 s after the fire ended (not the log's '0 hoses now': deck_crew.cpp fireTick returns at a fire's end before it counts, train 3)
  F8 jet     pictures: with the camera still, a long white streak is there while she burns and neither before nor after (medians of frames; a man or a rail is no streak)
Exit 0 PASS, 1 FAIL, 2 INCONCLUSIVE.
"""
import glob, os, re, sys

HERE = os.path.dirname(os.path.abspath(__file__))
TABLE = os.path.join(HERE, '..', '..', '..', 'src', 'x64', 'clean', 'own', 'ships', 'fire_team_classes.h')
NEAR_END, JET_LONG = 5.0, 45.0                                                      # metres; pixels of 1280 x 720
WARM = 0.08     # water is neutral, the canvas hose is warm: (R - B) / max. ESMP01, 24.12: with water 240 / 63 / 77 / 115 px are left, on the flight without water (FIRE_N5_W, its hoses there) 0 / 0 / 0 / 0; without this rule those hoses passed as water. Other light: check again
NUM = r'(-?[\d.]+)'
HOSE = re.compile(r'deck_crew: hose: VehicleClass (\d+) ship (\w+) hose (\d+) from hydrant (\d+) \(%s, %s, %s\), %s m from fire (\d+) \(%s, %s, %s\): run %s m, stream %s m \(lob %s m\), ends %s m from it( \(far\))?, (\d+) on this fire' % ((NUM,) * 11))


def table(cls):
    t = open(TABLE, encoding='utf-8').read()
    def rows(name):
        m = re.search(r'%s\[\] = \{(.*?)\};' % (name + str(cls)), t, re.S)
        return m[1] if m else ''
    if not rows('kStations'): return None
    nums = lambda s: [float(x) for x in re.findall(r'-?\d+(?:\.\d+)?(?=f?[,}\s])', s)]
    stations = [nums(r)[:3] for r in re.findall(r'\{([^{}]*)\}', rows('kStations'))]
    water = [[int(x) for x in r.split(',')] for r in re.findall(r'\{([^{}]*)\}', rows('kWater'))]
    at = [int(x) for x in rows('kWaterAt').split(',') if x.strip()]
    return stations, water, at


def text_of(run):
    for d in (run, os.path.join(run, 'run')):
        p = os.path.join(d, 'guest64.log')
        if not os.path.isfile(p): continue
        s = open(p, encoding='latin-1').read(); e = os.path.join(d, 'engine.log')
        if 'lua: FP ' not in s and os.path.isfile(e): s += ''.join('lua: ' + m + '\n' for m in re.findall(r'\[lua\] (FP .*)', open(e, encoding='latin-1').read()))   # Windows: Lua's prints go to engine.log
        return s
    return None


def log_faults(t, want):
    bad, unsure = [], []
    if not re.search(r'QUIT: code 0|MISSION RESULT', t): bad.append('F1 the mission did not run to its end')
    for pat, what in ((r'^.*\bSTOP: .*$', 'STOP'), (r'^.*guest fault.*$', 'guest fault'), (r'^.*lua: FP ERROR.*$', 'tail error')):
        for l in re.findall(pat, t, re.M)[:2]: bad.append('F1 %s: %s' % (what, l.strip()[:140]))
    m = re.search(r'Effects\[(\d+)\] is not loaded in this mission', t) or re.search(r'number (117\d) "\?" is wanted', t)
    if m: bad.append('F2 Effects[%s] is not loaded: the data layer of the hoses is old or missing' % m[1])
    hoses = [m.groups() for m in HOSE.finditer(t)]
    order = re.findall(r'lua: FP spawned t \S+ (\d+) (\S+) .*? class (\d+)', t)
    lit = set(re.findall(r'lua: FP light t \S+ (\d+) ', t))
    classes = set(want or [int(c) for i, _, c in order if i in lit])
    if not classes: bad.append('F3 no ship was set on fire')
    for c in sorted(classes - {int(h[0]) for h in hoses}): bad.append('F3 class %d burned and got no hose' % c)
    used = {}
    for h in hoses:
        cls, ship, no, st, key = int(h[0]), h[1], int(h[2]), int(h[3]), int(h[8])
        at, fire, end = [float(x) for x in h[4:7]], [float(x) for x in h[9:12]], float(h[15])
        who = 'class %d hose %d' % (cls, no); T = table(cls)
        if not T: bad.append('F4 %s: the class is not in the table' % who); continue
        stations, water, wat = T
        if st >= len(stations) or max(abs(a - b) for a, b in zip(at, stations[st])) > 0.1: bad.append('F4 %s starts at %s, no hydrant of the table' % (who, at)); continue
        taken = {s for (sh, n), s in used.items() if sh == ship and n != no}
        nearest = min((i for i in range(len(stations)) if i not in taken), key=lambda i: (stations[i][0] - fire[0]) ** 2 + (stations[i][2] - fire[2]) ** 2)
        first = next((w[0] for w in water[wat[key]:wat[key + 1]] if w[0] not in taken), None) if key + 1 < len(wat) else None
        if st not in (nearest, first): bad.append("F5 %s takes hydrant %d; the nearest free one is %d, the table's first %s" % (who, st, nearest, first))
        if end > NEAR_END: bad.append('F6 %s: the stream ends %.1f m from the fire' % (who, end))
        used[(ship, no)] = st
    return bad, unsure, hoses


NIGHT = 48     # mean brightness of 255; LOMP05 at night 17 to 30, ESMP01 by day 70 and more


def stream_in(B, others):
    """the longest white streak of B that none of the other pictures has, length in pixels of 1280 x 720. A streak: connected, long : wide > 5 (no man), at least 2.5 wide on the average (no rail)"""
    import numpy as np
    from scipy import ndimage
    light = float(np.clip(np.percentile(B.max(2), 99.5) / 235.0, 0.35, 1.0))       # train 5: the night look darkens everything, white water too: white = near the brightest of this picture
    low = B.min(2); mask = (low > 150 * light) & (B.max(2) - low < 45) & ((B[..., 0] - B[..., 2]) < WARM * B.max(2))
    for o in others: mask &= low - o.min(2) > 45 * light
    marks, n = ndimage.label(ndimage.binary_dilation(mask, np.ones((3, 3))), np.ones((3, 3))); best = 0.0
    for i, box in enumerate(ndimage.find_objects(marks), 1):
        q = np.argwhere(mask[box] & (marks[box] == i)).astype(float)
        if len(q) < 60: continue
        c = q - q.mean(0); val = np.linalg.eigvalsh(c.T @ c / len(c)); long, wide = (12 * max(val[1], 0)) ** 0.5, (12 * max(val[0], 1e-6)) ** 0.5
        if long / wide > 5 and len(q) / long >= 2.5: best = max(best, long)
    return best


def streams(run, t, i=1):
    """ship i: (longest white streak that came with the fire, longest one that came and also went after it) in pixels from the frames of her first camera, which stands still in the ship's frame; None = not enough frames"""
    import numpy as np
    from PIL import Image
    lit = re.search(r'lua: FP light t ([\d.]+) %d ' % i, t); cams = [float(x) for x in re.findall(r'lua: FP cam t ([\d.]+) %d ' % i, t)]; dark = re.search(r'lua: FP dark t ([\d.]+) %d\b' % i, t)
    later = [float(x) for x in re.findall(r'lua: FP cam t ([\d.]+) %d ' % (i + 1), t)] + [float(x) for x in re.findall(r'lua: FP over t ([\d.]+)', t)]
    if not lit or not cams: return None, None
    lit = float(lit[1]); moved = [c for c in cams + later if c > lit + 1]; till = min(moved) if moved else 1e9; dark = float(dark[1]) if dark else 1e9
    shots = {int(re.search(r'clock(\d+)', p)[1]) / 10.0: p for p in glob.glob(os.path.join(run, 'shots', '*clock*'))}
    def middle(lo, hi, least):
        ps = [p for c, p in sorted(shots.items()) if lo < c < hi][:9]
        return np.median(np.stack([np.asarray(Image.open(p).convert('RGB').resize((1280, 720))).astype(np.int16) for p in ps]), 0) if len(ps) >= least else None
    A, B, C = middle(cams[0] + 0.5, lit + 3.5, 2), middle(lit + 8, min(till, dark) - 0.5, 3), middle(dark + 4, till - 0.5, 3)
    if A is None or B is None: return None, None
    if B.mean() < NIGHT: return 'night', 'night'            # the night look tints the water: no white to measure (LOMP05: three good streams, 0, 115 and 49 pixels)
    return stream_in(B, [A]), None if C is None else stream_in(B, [A, C])


def judge(run, want=None, pictures=True):
    t = text_of(run)
    if t is None: print('fireparty_judge: INCONCLUSIVE no guest64.log in', run); return 2
    bad, unsure, hoses = log_faults(t, want)
    seen = []
    for i, tag in re.findall(r'lua: FP light t \S+ (\d+) ', t) and [(int(i), tag) for i, tag in re.findall(r'lua: FP spawned t \S+ (\d+) (\S+)', t) if re.search(r'lua: FP light t \S+ %s ' % i, t)]:
        came, went = streams(run, t, i) if pictures else (None, None); seen.append('%s %s / %s' % (tag, *[x if x is None or x == 'night' else round(x) for x in (came, went)]))
        kind = re.search(r'lua: FP spawned t \S+ %d \S+ .*? class (\d+)' % i, t); metres = max([float(h[13]) for h in hoses if kind and h[0] == kind[1]] or [99.0])
        if came is None: unsure.append('F8 %s: no pictures (or too few) of the first camera' % tag)
        elif came == 'night': unsure.append('F8 %s: night, the streams (%.1f m in the log) are judged by eye' % (tag, metres))
        elif came < JET_LONG and metres < 5: unsure.append('F8 %s: the longest stream is only %.1f m (the log), %.0f pixels in the pictures: look at them' % (tag, metres, came))
        elif came < JET_LONG: bad.append('F8 %s: no stream of water in the pictures (the longest new white streak is %.0f pixels, want %.0f)' % (tag, came, JET_LONG))
        elif went is None: unsure.append('F7 %s: no pictures of the first camera after the fire was out' % tag)
        elif went < JET_LONG: bad.append('F7 / F8 %s: no white streak that is there only while she burns (%.0f pixels came and went, want %.0f): no stream, or it is still there after the fire' % (tag, went, JET_LONG))
    for h in hoses: print('  class %s hose %s: hydrant %s, %s m from fire %s, run %s m, stream %s m, ends %s m from it' % (h[0], h[2], h[3], h[7], h[8], h[12], h[13], h[15]))
    for b in bad: print('  FAIL', b)
    for u in unsure: print('  ?', u)
    print('fireparty_judge: %s %s: %d hoses; white streak in the pictures, came / came and went (pixels): %s' % ('FAIL' if bad else 'INCONCLUSIVE' if unsure else 'PASS', os.path.basename(run.rstrip('/\\')), len(hoses), '; '.join(seen)))
    return 1 if bad else 2 if unsure else 0


def plants(run, want):
    t = text_of(run); base = log_faults(t, want)
    if base[0] or base[1]: print('fireparty_judge: the run is not clean, no plants:', base[:2]); return 1
    h = HOSE.search(t); line = h[0]
    def sub(new): return t.replace(line, new)
    cases = {
        'F1 no end': re.sub(r'QUIT: code 0|MISSION RESULT', 'x', t), 'F1 stop': t + '\n[  1.0 t1] STOP: UnhandledExceptionFilter: code C0000005\n',
        'F2 old layer': t + '\n[ 34.7 t1] deck_crew: fire teams: Effects[1172] is not loaded in this mission (x)\n',
        'F3 no hose': HOSE.sub('', t), 'F4 no hydrant there': sub(re.sub(r'(from hydrant \d+ \()%s' % NUM, r'\g<1>1.9', line)),
        'F5 a far hydrant': None, 'F6 water misses': sub(re.sub(r'ends %s m' % NUM, 'ends 7.4 m', line)),
    }
    stations = table(int(h[1]))[0]; f = [float(x) for x in h.groups()[9:12]]
    far = max(range(len(stations)), key=lambda i: (stations[i][0] - f[0]) ** 2 + (stations[i][2] - f[2]) ** 2)
    cases['F5 a far hydrant'] = sub(re.sub(r'from hydrant \d+ \([^)]*\)', 'from hydrant %d (%.1f, %.1f, %.1f)' % ((far,) + tuple(stations[far])), line))
    missed = []
    for name, x in cases.items():
        got = log_faults(x, want)[0]; ok = x != t and any(b.startswith(name[:2]) for b in got)
        print('  plant %-20s -> %s' % (name, 'caught' if ok else 'NOT CAUGHT')); missed += [] if ok else [name]
    lit, dark = (float(re.search(r'lua: FP %s t ([\d.]+) 1' % k, t)[1]) if re.search(r'lua: FP %s t ([\d.]+) 1' % k, t) else None for k in ('light', 'dark'))
    if dark is None: print('fireparty_judge: no FP dark line, picture plants not possible'); return 1
    moved = lambda l, d: re.sub(r'(lua: FP dark t )[\d.]+( 1)', r'\g<1>%.1f\2' % d, re.sub(r'(lua: FP light t )[\d.]+( 1 )', r'\g<1>%.1f\2' % l, t))
    good = streams(run, t)[1]; stays = streams(run, moved(lit, lit + 25))[1]; none = streams(run, moved(dark + 1, dark + 20))[1]      # the log's light / dark moved: the same frames mean something else
    for name, x in (('F7 hose stays', stays), ('F8 no water', none)):
        ok = good is not None and good >= JET_LONG and x is not None and x < JET_LONG
        print('  plant %-20s -> %s' % (name, 'caught' if ok else 'NOT CAUGHT')); missed += [] if ok else [name]
    print('fireparty_judge: %s' % ('FAIL plants not caught: ' + ', '.join(missed) if missed else '%d plants caught' % (len(cases) + 2)))
    return 1 if missed else 0


def main():
    a = sys.argv[1:]
    want = [int(x) for x in a[a.index('--want') + 1].split(',')] if '--want' in a else None
    if not a or a[0].startswith('--'): sys.exit(__doc__)
    if '--plant' in a: return plants(a[0], want)
    return judge(a[0], want, '--no-pictures' not in a)


if __name__ == '__main__': sys.exit(main())
