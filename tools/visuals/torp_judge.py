"""torp_judge.py RUN_DIR [--least N] [--detail] | --selftest RUN_DIR - J9: is a ship's torpedo SEEN leaving its tube, falling into the water and splashing? One PASS / FAIL / INCONCLUSIVE line.
Reads the TORP lines of torp_tail.lua (engine.log: place of every torpedo each 0.05 s) and the picture burst (shots/*.png|jpg, frame_N_clockT with T in 0.1 s).
Way (Lua), every torpedo whose whole fall was sampled: starts >= 1.5 m over the sea and <= 8 m from the ship's centre line, in the water after 0.3 .. 1.5 s, falls without a jump.
Picture: the camera rides with the ship, so the hull stands still in the picture. A box at the place of the launch (puff, 0.20 .. 0.50 s after it) and one just aft of the water entry
(splash column, 0.12 .. 0.40 s after it; aft, because the flat wake strip starts ahead of it) are compared with the last picture before the FIRST launch: mean brightening, smoothed
pictures, median over the launches. Projection fitted on flight TORP_US1 (tube, torpedo in the air, horizon): only good for the camera of torp_jobs.list.
FAIL: no launch, a bad way, no splash, no puff, a Lua error, a guest fault or STOP. INCONCLUSIVE: no log / the set-up never ran / the mission did not end / no pictures of a launch."""
import glob, math, os, re, statistics as st, sys
WIDE = [1.0]                                                # horizontal stretch of this run's pictures (stretch())
CAM, LOOK, FOCAL = (50, 11, -10), (8, 3, -20), 1058 / 1280   # the ship's frame of torp_jobs.list (cam / look there + the fitted height), focal length / picture width
SPLASH_LEAST, PUFF_LEAST = 20.0, 2.0                       # calibration flights 24.12 (medians): good US 56.8 / 5.9, good IJN 60.6 / 25.7, plant without effects -9.7 / 0.2

def read(run):
    f = os.path.join(run, 'engine.log')
    return open(f, encoding='latin1').read().splitlines() if os.path.isfile(f) else None

def fields(lines):
    lines = list(dict.fromkeys(l[l.index('TORP'):].rstrip() for l in lines if 'TORP' in l))   # train 4 writes the Lua lines to engine.log itself, fx_lx.sh adds them once more: every place came twice = 'jumps' (25.12)
    way, ship, launch = {}, {}, []
    for l in lines:
        m = re.search(r'TORP p (\S+) t (\S+) (\S+) (\S+) (\S+) \| ship (\S+) (\S+) (\S+) yaw (\S+)', l)
        if m:
            t, x, y, z, *s = map(float, m.groups()[1:]); way.setdefault(m[1], []).append((t, x, y, z)); ship[t] = s
        m = re.search(r'TORP new (\S+) t (\S+)', l)
        if m: launch.append((m[1], float(m[2])))
    return way, ship, launch

def local(p, s):      # world -> the ship's frame (x starboard, y over the sea, z ahead)
    a = math.radians(s[3]); dx, dz = p[0] - s[0], p[2] - s[2]
    return dx * math.cos(a) - dz * math.sin(a), p[1], dx * math.sin(a) + dz * math.cos(a)

def fall(w):          # -> start height, time to water, entry (t, x, z), greatest vertical jump against free fall
    for a, b in zip(w, w[1:]):
        if a[2] > 0 >= b[2]:
            k = a[2] / (a[2] - b[2]); t = a[0] + (b[0] - a[0]) * k
            air = [p for p in w if p[0] <= a[0]]
            jump = max([abs(q[2] - 2 * p[2] + o[2] + 9.81 * (q[0] - p[0]) ** 2) for o, p, q in zip(air, air[1:], air[2:])], default=0)
            return air[0][2], t - air[0][0], (t, a[1] + (b[1] - a[1]) * k, a[3] + (b[3] - a[3]) * k), jump
    return None

def project(p, w, h):
    import numpy as np
    c, l = np.array(CAM, float), np.array(LOOK, float); f = l - c; f /= np.linalg.norm(f); r = np.cross([0, 1, 0], f); r /= np.linalg.norm(r); d = np.array(p) - c; z = d @ f
    return w / 2 + WIDE[0] * FOCAL * w * (d @ r) / z, h / 2 - FOCAL * w * (d @ np.cross(f, r)) / z, FOCAL * w / z

def pictures(run):    # (time, file): the clock in the name has 0.1 s, the frame number smooths it
    f = sorted((int(m[1]), int(m[2]) / 10 + 0.05, p) for p in glob.glob(run + '/shots/*.*') if (m := re.search(r'frame_(\d+)_clock(\d+)\.(png|jpg)$', p)))
    out = []
    for i, (n, c, p) in enumerate(f):
        q = f[max(0, i - 5):i + 6]
        if len(q) < 4: out.append((c, p)); continue
        mn, mc = st.mean(a[0] for a in q), st.mean(a[1] for a in q); s = sum((a[0] - mn) ** 2 for a in q)
        out.append((mc + (n - mn) * sum((a[0] - mn) * (a[1] - mc) for a in q) / s, p))
    return out

def luma(p, cache={}):
    if p not in cache:
        import numpy as np
        from PIL import Image
        m = Image.open(p).convert('L'); cache[p] = np.asarray(m.resize((240, 240 * m.height // m.width), Image.BOX), dtype='float32')   # 240 wide: foam specks and moving edges average out
    return cache[p]

def change(shots, ship, place, up, along, ref, frm, to):   # median over the pictures frm..to of the mean brightening in the box at a world place, along = metres ahead of it (ship's z)
    before = [s for s in shots if ref - 0.3 <= s[0] <= ref]
    if not before: return None
    b, v = luma(before[-1][1]), []
    h, w = b.shape
    for t, p in shots:
        if not frm <= t <= to: continue
        s = ship[min(ship, key=lambda k: abs(k - t))]; x, y, z = local(place, s)
        l = project((x, up[1], z + along[0]), w, h); q = project((x, up[0], z + along[1]), w, h)
        x0, x1, y0, y1 = round(l[0]), round(q[0]), round(l[1]), round(q[1])
        if x0 < 0 or y0 < 0 or x1 >= w or y1 >= h or y1 - y0 < 3: continue
        v.append(float((luma(p)[y0:y1, x0:x1] - b[y0:y1, x0:x1]).mean()))
    return st.median(v) if v else None

def stretch(shots, way, ship, launch, old=0.07):   # my hidden win4060 runs came out 4:3 stretched over 16:9 (24.12): 1 or 4/3 = the one with which the torpedoes in the air
    ref = [s for s in shots if s[0] <= launch[0][1] - 0.05]                # lie on their logged way (old: a picture is that much older than its clock, measured on TORP_LXG / LXF)
    if not ref: return 1.0, {}
    b = luma(ref[-1][1]); h, w = b.shape; score = {}
    for WIDE[0] in (1.0, 4 / 3):
        v = []
        for k, t0 in launch:
            f = fall(way.get(k, []))
            for t, p in shots if f else []:
                if not t0 + 0.35 <= t - old <= f[2][0] - 0.12: continue
                a = min(way[k], key=lambda q: abs(q[0] - t + old)); x, y, z = project(local(a[1:], ship[a[0]]), w, h); x, y, r = round(x), round(y), max(1, round(0.3 * z))
                if r < x < w - r - 1 and r < y < h - r - 1: v.append(float((luma(p)[y - r:y + r + 1, x - r:x + r + 1] - b[y - r:y + r + 1, x - r:x + r + 1]).mean()))
        score[round(WIDE[0], 2)] = (round(st.mean(v), 1), len(v)) if v else (0.0, 0)
    return (4 / 3 if score[1.33][0] > score[1.0][0] + 5 else 1.0), score

def judge(run, least=3, lines=None, detail=False):
    lines = lines if lines is not None else read(run)
    if lines is None: return 'INCONCLUSIVE', 'no engine.log'
    more = [open(p, encoding='latin1').read() for p in glob.glob(run + '/guest64.log') + glob.glob(run + '/out.txt')]; text = '\n'.join(lines)
    lua = len(re.findall(r'LUA ERR|[Ll]ua error|TORP ERROR', text)); fault = len(re.findall(r'guest fault|STOP:', '\n'.join([text] + more)))
    way, ship, launch = fields(lines); tail = f'Lua errors {lua}, guest faults/STOP {fault}'
    if lua or fault: return 'FAIL', tail
    if 'TORP camera' not in text: return 'INCONCLUSIVE', 'the set-up of the tail never ran; ' + tail
    if 'MISSION RESULT' not in '\n'.join([text] + more): return 'INCONCLUSIVE', 'the mission did not end; ' + tail
    if not launch: return 'FAIL', 'launches seen 0; ' + tail
    shots, rows, bad = pictures(run), [], []; WIDE[0], score = stretch(shots, way, ship, launch)
    if detail: print(f'  picture stretch {WIDE[0]:.2f} (torpedo in the air, brightening and samples per stretch: {score})')
    for k, t0 in launch:
        w = way.get(k, []); f = fall(w)
        if f is None:
            if w and w[-1][0] - w[0][0] > 2: bad.append(f'{k} never crossed the surface from above (first height {w[0][2]:.1f} m)')
            continue
        side = abs(local(w[0][1:], ship[w[0][0]])[0]); t, x, z = f[2]; v = math.dist(w[0][1::2], w[2][1::2]) / (w[2][0] - w[0][0]) if len(w) > 2 else 0
        splash = change(shots, ship, (x, 0, z), (-0.5, 2.0), (-3.5, -0.5), launch[0][1] - 0.05, t + 0.12, t + 0.40)
        puff = change(shots, ship, w[0][1:], (f[0] - 1.5, f[0] + 1.0), (-2.5, 0.5), launch[0][1] - 0.05, t0 + 0.20, t0 + 0.50)
        rows.append((f[0], side, f[1], v, splash, puff))
        if detail: print(f'  {k} t {t0:.2f} start {f[0]:.2f} m up, {side:.1f} m off the centre line, water after {f[1]:.2f} s, {v:.1f} m/s, jump {f[3]:.3f} m, splash {splash and round(splash, 1)} puff {puff and round(puff, 1)}')
        if f[0] < 1.5: bad.append(f'{k} starts {f[0]:.1f} m over the sea')
        if side > 8: bad.append(f'{k} starts {side:.1f} m off the centre line')
        if not 0.3 <= f[1] <= 1.5: bad.append(f'{k} in the water after {f[1]:.2f} s')
        if f[3] > 0.05: bad.append(f'{k} jumps {f[3]:.2f} m in the air')
    if bad: return 'FAIL', f'launches seen {len(launch)}; ' + '; '.join(bad[:4]) + '; ' + tail
    if len(rows) < least: return 'FAIL', f'launches seen {len(launch)}, only {len(rows)} of {least} with a whole fall; ' + tail
    col = lambda i: [r[i] for r in rows if r[i] is not None]; rng = lambda v, f: f'{min(v):{f}}..{max(v):{f}}'
    s, p = col(4), col(5)
    head = f'launches seen {len(launch)}, whole falls {len(rows)}: start {rng(col(0), ".2f")} m over the sea, {rng(col(1), ".1f")} m off the centre line, {rng(col(3), ".1f")} m/s over the ground, water after {rng(col(2), ".2f")} s'
    if len(s) < least or len(p) < least: return 'INCONCLUSIVE', f'{head}; pictures of only {len(s)} splashes and {len(p)} launches (least {least}); {tail}'
    ns, np_ = sum(v >= SPLASH_LEAST for v in s), sum(v >= PUFF_LEAST for v in p)
    say = f'{head}; splash in {ns}/{len(s)} (median brightening {st.median(s):.1f}, least {SPLASH_LEAST}), launch puff in {np_}/{len(p)} (median {st.median(p):.1f}, least {PUFF_LEAST}); picture stretch {WIDE[0]:.2f}; {tail}'
    return ('PASS' if st.median(s) >= SPLASH_LEAST and st.median(p) >= PUFF_LEAST else 'FAIL'), say

if __name__ == '__main__':
    a = sys.argv[1:]; least = int(a[a.index('--least') + 1]) if '--least' in a else 3
    run = [x for i, x in enumerate(a) if not x.startswith('--') and (i == 0 or a[i - 1] != '--least')][0]
    if '--selftest' in a:     # the good run's own log, spoilt: each must turn the verdict
        L = read(run)
        def sub(fn): return [re.sub(r'(TORP p \S+ t \S+ \S+ )(\S+)', lambda m: m[1] + f'{fn(float(m[2])):.3f}', l) for l in L]
        T = [('as flown', L, 'PASS'), ('starts in the water (-3.5 m)', sub(lambda y: y - 3.5), 'FAIL'), ('no launch', [l for l in L if 'TORP new' not in l and 'TORP p' not in l], 'FAIL'),
             ('a Lua error', L + ['[lua] TORP ERROR look x'], 'FAIL'), ('guest fault', L + ['guest fault C0000005'], 'FAIL'), ('no set-up', [l for l in L if 'TORP' not in l], 'INCONCLUSIVE')]
        r = [(n, judge(run, least, x)[0], want) for n, x, want in T]
        for n, got, want in r: print(f'  {n}: {got} (want {want})')
        print('SELFTEST', 'PASS' if all(g == w for _, g, w in r) else 'FAIL'); sys.exit(any(g != w for _, g, w in r))
    v, s = judge(run, least, detail='--detail' in a); print(f'TORP {v} {os.path.basename(os.path.normpath(run))}: {s}'); sys.exit({'PASS': 0, 'FAIL': 1}.get(v, 2))
