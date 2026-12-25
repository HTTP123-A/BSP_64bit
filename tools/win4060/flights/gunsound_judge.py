"""gunsound_judge.py - judge of the GUNSOUND flight (GUNSOUND.sh, gunsound_tail.lua): how loud each weapon really is in the game's own mix.
  python -B gunsound_judge.py RESULT_DIR [--set ww2|jet] [--before OLD_RESULT_DIR] [--need-log] [--banks N]      exit 0 PASS, 1 FAIL, 2 no usable flight
  python -B gunsound_judge.py --selftest                                                                         planted faults, each must be found
Reads RESULT_DIR/engine.log ("GSND ..." lines of the stage: which weapon fires from when to when, on the mission clock) and guest64.log:
  "sound meter:"  every 5 s of mixed sound: rms, peak, peak before the limiter, event starts so far: every build has it;
  "snd ev:"       one line for each started voice (event, bank, distance, gain): a build with the sound_log addition and sound_log=1;
  sound_mix.wav   (RESULT_DIR/logs) the mix itself: sound_log=2. PRIVATE, it holds pack audio: never into git, never uploaded.
The mission clock is laid on the seconds of guest64.log by "MISSION loaded" and the "MISSION played X s" lines. A meter window counts for a weapon only
when it lies wholly inside its firing time. One wav second = one mixed second: meter line n ends at frame n * 5 s.
Checks: the mixer and the sound layer are on; every phase of the set was flown, at its distance; no script error; each weapon is heard over the quiet
stage; the ladder of RULES (dB, first minus second, least .. most). The bounds are this file's proposal, made before the first flight: calibrate them there."""
import array, bisect, math, os, re, sys, tempfile, wave

PHASES = {'ww2': ['quiet', '5in_150', '40mm_150', '20mm_150', '5in_400', '40mm_400', 'f6f_60', 'hurri_60', 'zero_60', 'ki84_60', 'kikka_60', 'melee'],
          'jet': ['quiet', '5in_150', 'f6f_60', 'f86_60', 'mig15_60', 'f9f_60', 'f86_250', 'melee']}
# what, a, b, least a - b, most a - b (dB); peak = highest sample before the limiter, rms = power over the firing time
RULES = {'ww2': [('peak', '5in_150', '40mm_150', 3, None), ('peak', '40mm_150', '20mm_150', 0, None), ('peak', '5in_150', 'f6f_60', 3, None), ('peak', '5in_150', 'zero_60', 3, None),
                 ('peak', '5in_150', '5in_400', 2, 14), ('peak', '5in_400', '20mm_150', 0, None), ('rms', 'kikka_60', 'f6f_60', 0, 9), ('rms', 'hurri_60', 'f6f_60', -2, 6)],
         'jet': [('peak', '5in_150', 'f86_60', 3, None), ('peak', '5in_150', 'mig15_60', 0, None), ('rms', 'f86_60', 'f6f_60', -3, 3), ('rms', 'mig15_60', 'f86_60', 0, 9),
                 ('rms', 'f9f_60', 'f86_60', -2, 6), ('rms', 'f86_60', 'f86_250', 2, 20)]}
# with sound_mix.wav these take the place of the peak rules: loudness (BS.1770 K-weighted, 400 ms windows) as the ear has it; a peak says little about it and one
# explosion among the targets sets it (20mm_150, 24.12). Ship one-shots and their barrage: the 97 % level; running loops: the 75 % level
LOUD = {'ww2': [('5in_150', '40mm_150', 3), ('5in_400', '40mm_400', 3), ('40mm_150', '20mm_150', 0), ('5in_150', 'f6f_60', 3), ('5in_150', 'zero_60', 3), ('5in_150', 'kikka_60', 3)],
        'jet': [('5in_150', 'f86_60', 3), ('5in_150', 'mig15_60', 3), ('5in_150', 'f9f_60', 3)]}
# with "snd ev" lines: the weapons that must (True) / must not (False) use the same sound event
SAME = {'ww2': [('ki84_60', 'kikka_60', False), ('f6f_60', 'kikka_60', False), ('hurri_60', 'kikka_60', False), ('5in_150', '40mm_150', False)],
        'jet': [('f86_60', 'f6f_60', True), ('f86_60', 'mig15_60', False), ('f9f_60', 'f86_60', False)]}
# event starts are asked of the ship guns only: an aircraft gun is one running loop the counter may not see (flight BEFORE, 24.12)
HEARD = 6          # dB of rms or peak over the quiet stage (sea, engines, wind): less = not heard
WINDOW = 5.0


def db(x): return 20 * math.log10(max(x, 1e-6))
def read(p): return open(p, encoding='utf-8', errors='replace').read() if os.path.exists(p) else ''


class Flight:
    def __init__(self, folder, name=None):
        self.bad = []; g = read(folder + '/guest64.log') or read(folder + '/logs/guest64.log'); e = read(folder + '/engine.log') or read(folder + '/logs/engine.log')
        self.g, self.ok = g, False
        gs = [l[l.index('GSND ') + 5:].strip() for l in (e if 'GSND start' in e else g).splitlines() if 'GSND ' in l]     # Linux: the script lines are in guest64.log
        lines = [(float(m[1]), m[2]) for m in (re.match(r'\[\s*([\d.]+) t\d+\] (.*)', l) for l in g.splitlines()) if m]
        st = next((re.match(r'start set (\w+) phases (\d+)', l) for l in gs if l.startswith('start set')), None); self.set = name or (st[1] if st else None)
        if self.set not in PHASES: self.bad.append('the stage never started (no "GSND start" line)'); return
        if st and st[1] != self.set: self.bad.append('set %s was flown, %s asked' % (st[1], self.set))
        # mission clock -> seconds of guest64.log
        pts, clock = [], None
        for t, l in lines:
            m = re.match(r'MISSION game state \d+ -> 13  \(clock ([\d.]+)\)', l)
            if m: clock = float(m[1]); pts = [(clock, t)]
            m = re.match(r'MISSION played ([\d.]+) s game time', l)
            if m and clock is not None: pts.append((clock + float(m[1]), t))
        if len(pts) < 3: self.bad.append('no mission clock in guest64.log (%d points)' % len(pts)); return
        self.pts = pts; self.ok = True
        self.meter = []
        for t, l in lines:
            m = re.match(r'sound meter: ([\d.]+) s mixed, rms ([\d.]+), peak ([\d.]+), .*?(\d+) event starts, (\d+) channels started(?:, before the limiter peak ([\d.]+), limited frames (\d+))?', l)
            if m: self.meter.append((t, float(m[2]), float(m[6] or m[3]), int(m[4]), int(m[7] or 0)))
        self.ev = [(t, m) for t, m in ((t, re.match(r'snd ev: (.+) bank (\S+) idx (-?\d+) d (-?\d+) gain ([\d.]+) grp ([\d.]+) dB (-?[\d.]+) loop (\d)', l)) for t, l in lines) if m]
        self.wav = next((p for p in (folder + '/logs/sound_mix.wav', folder + '/sound_mix.wav') if os.path.exists(p)), None)
        self.phase, self.dist = {}, {}
        for l in gs:
            if 'ERROR' in l: self.bad.append('stage: ' + l[:150])
            m = re.match(r'P (\S+) (on|off) t ([\d.]+) dist (-?\d+) (?:plan|shots) (\d+)', l)
            if m:
                p = self.phase.setdefault(m[1], {}); p[m[2]] = float(m[3])
                if m[2] == 'on': p['plan'] = float(m[5]); self.dist[m[1]] = [float(m[4])]
                else: p['shots'] = int(m[5])
            m = re.match(r'D (\S+) t ([\d.]+) dist (-?\d+)', l)
            if m: self.dist.setdefault(m[1], []).append(float(m[3]))
        if not any(l.startswith('DONE') for l in gs): self.bad.append('the stage did not end (no "GSND DONE")')
        n = len(re.findall(r'lua error|LUA ERR', e + g, re.I))
        if n: self.bad.append('%d Lua error lines' % n)
        self.val = {}
        for k, p in self.phase.items():
            if 'on' in p and 'off' in p: self.val[k] = self.measure(p['on'], p['off'])
        if self.wav: self.wav_values()

    def at(self, clock):
        x = [p[0] for p in self.pts]; i = min(max(bisect.bisect(x, clock), 1), len(x) - 1); (a, s), (b, t) = self.pts[i - 1], self.pts[i]
        return s + (clock - a) * (t - s) / max(b - a, 1e-6)

    def measure(self, on, off):
        a, b = self.at(on), self.at(off); w = [i for i, m in enumerate(self.meter) if m[0] - WINDOW >= a - 0.3 and m[0] <= b + 0.3]
        v = {'a': a, 'b': b, 'n': len(w)}
        if w:
            v['rms'] = db(math.sqrt(sum(self.meter[i][1] ** 2 for i in w) / len(w))); v['peak'] = db(max(self.meter[i][2] for i in w))
            before = self.meter[w[0] - 1] if w[0] else (0, 0, 0, 0, 0); v['starts'] = self.meter[w[-1]][3] - before[3]; v['lim'] = (self.meter[w[-1]][4] - before[4]) / (len(w) * WINDOW * 48000)
        ev = [m for t, m in self.ev if a - 0.1 <= t <= b + 0.1]; v['ev'] = {}
        for m in ev:
            r = v['ev'].setdefault((m[1], m[2]), [0, 0.0, -999.0]); r[0] += 1; r[1] += float(m[4]); r[2] = max(r[2], float(m[7]))
        return v

    def wav_values(self):      # rms and peak of the whole firing time from the wav; meter line n (counted from 1) ends at mixed second n * 5
        with wave.open(self.wav, 'rb') as w:
            sr, ch, total = w.getframerate(), w.getnchannels(), w.getnframes(); T = [m[0] for m in self.meter]
            for k, v in self.val.items():
                def frame(t):
                    i = min(max(bisect.bisect_left(T, t), 0), len(T) - 1); return int(((i + 1) * WINDOW - (T[i] - t)) * sr)
                a, b = frame(v['a']), min(frame(v['b']), total)
                if a < 0 or b <= a: continue
                w.setpos(a); s = array.array('h', w.readframes(b - a)); v['wrms'] = db(math.sqrt(sum(x * x for x in s) / max(1, len(s))) / 32768); v['wpeak'] = db(max(map(abs, s), default=0) / 32768)
                v['loud'] = loudness(s, ch, sr, 97 if k.startswith(('5in', '40mm')) else 75)


def loudness(s, ch, sr, q):      # K-weighted level of 400 ms windows every 100 ms, the q % level
    os.environ.setdefault("OPENBLAS_NUM_THREADS", "1"); import numpy as np     # many threads fail to start on a PC short of memory
    from scipy.signal import lfilter
    x = np.asarray(s, dtype=float).reshape(-1, ch) / 32768.0
    if sr == 48000:              # the filters of BS.1770-4 are for 48 kHz (the game's mix); another rate (selftest) goes unweighted
        x = lfilter([1.53512485958697, -2.69169618940638, 1.19839281085285], [1, -1.69065929318241, 0.73248077421585], x, axis=0); x = lfilter([1, -2, 1], [1, -1.99004745483398, 0.99007225036621], x, axis=0)
    h = sr // 10; e = (x * x).sum(1); e = e[:len(e) // h * h].reshape(-1, h).mean(1)
    if len(e) < 4: return -120.0
    return float(np.percentile(-0.691 + 10 * np.log10(np.maximum(np.convolve(e, np.ones(4) / 4, 'valid'), 1e-12)), q))


def judge(f, need_log=False, banks=None):
    bad = list(f.bad)
    if not f.ok: return bad
    if not re.search(r'sound: mixer on', f.g): bad.append('the mixer is not on (sound=0?)')
    m = re.search(r'sfx layer: sfx_layer=(\d+), (\d+) banks from \S+: (\w+)', f.g)
    if not m: bad.append('no "sfx layer" line')
    elif m[1] == '0' or m[3] != 'on' or int(m[2]) == 0: bad.append('the sound layer is off: ' + m[0])
    elif banks is not None and int(m[2]) != banks: bad.append('the layer has %s banks, its layer.tsv %d' % (m[2], banks))
    for l in re.findall(r'(?:sfx layer: [^\n]*not readable|FMOD event bank [^\n]*error)[^\n]*', f.g)[:3]: bad.append('bank: ' + l[:140])
    q = f.val.get('quiet')
    for k in PHASES[f.set]:
        v = f.val.get(k)
        if not v: bad.append('%s: not flown' % k); continue
        if v['n'] < 2: bad.append('%s: only %d meter windows inside its firing time' % (k, v['n'])); continue
        if not v['a'] < v['b']: bad.append('%s: clock' % k)
        plan = f.phase[k]['plan']; d = sorted(f.dist.get(k, [-1])); mid = d[len(d) // 2]
        if not 0.5 * plan <= mid <= 1.6 * plan: bad.append('%s: listener at %.0f m, planned %.0f' % (k, mid, plan))
        if k == 'quiet': continue
        if q and q['n'] >= 2 and v['rms'] - q['rms'] < HEARD and v['peak'] - q['peak'] < HEARD: bad.append('%s: NOT HEARD: rms %.1f peak %.1f dB, the quiet stage %.1f / %.1f' % (k, v['rms'], v['peak'], q['rms'], q['peak']))
        if v['starts'] <= 0 and k[0].isdigit(): bad.append('%s: no sound event started' % k)
        if k != 'melee' and v['lim'] > 0.02: bad.append('%s: one weapon alone holds the limiter %.1f %% of the time' % (k, 100 * v['lim']))
    loud = all('loud' in v for v in f.val.values()) and bool(f.val)
    for what, a, b, lo, hi in [('loud', *x, None) for x in LOUD[f.set]] * loud + [x for x in RULES[f.set] if not (loud and x[0] == 'peak')]:
        x, y = f.val.get(a, {}).get(what), f.val.get(b, {}).get(what)
        if x is None or y is None: continue
        if x - y < lo or (hi is not None and x - y > hi): bad.append('ladder: %s of %s - %s = %.1f dB, wanted %s .. %s' % (what, a, b, x - y, lo, 'any' if hi is None else hi))
    if f.ev:
        top = {k: max(v['ev'].items(), key=lambda r: r[1][0] * (r[1][2] > -60))[0] for k, v in f.val.items() if v.get('ev')}
        guns = {k: {e for e, _ in v['ev'] if 'muzzle' in e.lower()} for k, v in f.val.items()}
        for a, b, same in SAME[f.set]:
            if a not in f.val or b not in f.val: continue
            if not guns[a] or not guns[b]: bad.append('%s: no muzzle event in its firing time' % (a if not guns[a] else b)); continue
            if same != bool(guns[a] & guns[b]): bad.append('events: %s %s must %suse the same event as %s %s' % (a, sorted(guns[a]), '' if same else 'not ', b, sorted(guns[b])))
        if any(b == '?' for _, b in top.values()): bad.append('an event without a bank')
    elif need_log: bad.append('no "snd ev" lines (build without the sound_log addition, or sound_log not set)')
    if need_log and not f.wav: bad.append('no sound_mix.wav')
    return bad


def table(f, old=None):
    print('  %-9s %5s %4s | %7s %7s %6s %6s %s' % ('weapon', 'm', 'win', 'rms dB', 'peak dB', 'starts', 'lim %', '| wav rms / peak' if f.wav else ''))
    for k in PHASES[f.set]:
        v = f.val.get(k)
        if not v or not v['n']: print('  %-9s -' % k); continue
        d = sorted(f.dist.get(k, [-1])); s = '  %-9s %5.0f %4d | %7.1f %7.1f %6d %6.2f' % (k, d[len(d) // 2], v['n'], v['rms'], v['peak'], v['starts'], 100 * v['lim'])
        if 'wrms' in v: s += ' | %.1f / %.1f' % (v['wrms'], v['wpeak'])
        o = old.val.get(k) if old and old.ok else None
        if o and o['n']: s += '   before: rms %+.1f peak %+.1f' % (v['rms'] - o['rms'], v['peak'] - o['peak'])
        print(s)
        for (e, b), r in sorted(v['ev'].items(), key=lambda x: -x[1][0])[:4]: print('      %4d x %s [%s] mean %.0f m, loudest %.1f dB' % (r[0], e.split('/')[-1], b, r[1] / r[0], r[2]))


# ---- planted flights
def plant(folder, name, fault=None, log=False):
    lev = {'quiet': (-50, -38), '5in_150': (-24, -3), '40mm_150': (-25, -9), '20mm_150': (-27, -14), '5in_400': (-31, -9), '40mm_400': (-32, -16), 'f6f_60': (-26, -13), 'hurri_60': (-25, -12),
           'zero_60': (-28, -14), 'ki84_60': (-26, -13), 'kikka_60': (-22, -9), 'melee': (-20, -1), 'f86_60': (-26, -13), 'mig15_60': (-22, -9), 'f9f_60': (-25, -12), 'f86_250': (-34, -21)}
    ev = {'5in_150': 'muzzle_5_inch', '5in_400': 'muzzle_5_inch', '40mm_150': 'muzzle_bofors', '40mm_400': 'muzzle_bofors', '20mm_150': 'muzzle_oerlikon', 'kikka_60': 'muzzle_jp_30mm', 'mig15_60': 'muzzle_jp_30mm',
          'hurri_60': 'muzzle_us_20mm', 'f9f_60': 'muzzle_us_20mm', 'zero_60': 'muzzle_jp_fighter'}
    if fault == 'quiet 5-inch': lev['5in_150'] = (-34, -16)
    if fault == 'not heard': lev['5in_400'] = (-49, -37)
    if fault == 'f86 as 30 mm': ev['f86_60'] = 'muzzle_jp_30mm'
    if fault == 'f86 too loud': lev['f86_60'] = (-20, -8)
    G0 = 60.0; g = ['[    1.000 t1] sound: mixer on, no sound card, 48000 Hz, 2 channels', '[   30.000 t1] sfx layer: sfx_layer=%s, %d banks from sound_layer\\layer.tsv: %s' % (('0', 0, 'off') if fault == 'layer off' else ('1', 29, 'on')), '[%9.3f t1] MISSION game state 12 -> 13  (clock 0.588)' % G0]
    e, t, spans = [], 19.0, []; X = '2026-12-24 03:03:03,556 INFO [lua] GSND '
    e.append(X + 'start set %s phases %d at 2831 -3285 t 10.0' % (name, len(PHASES[name])))
    for k in PHASES[name]:
        if fault == 'phase missing' and k == '40mm_150': continue
        d = float(k.split('_')[1]) if '_' in k else 150; on, off = t, t + (32 if k == 'melee' else 22); real = 900 if fault == 'camera lost' and k == '5in_150' else d
        e.append(X + 'P %s on t %.2f dist %.0f plan %.0f' % (k, on, real, d)); e.append(X + 'D %s t %.2f dist %.0f' % (k, on + 1, real)); e.append(X + 'P %s off t %.2f dist %.0f shots 9' % (k, off, real)); spans.append((k, on, off)); t = off + 11
    if fault == 'script error': e.append(X + 'ERROR tick attempt to index nil')
    if fault != 'no end': e.append(X + 'DONE t %.1f' % t)
    G = lambda c: G0 + (c - 0.588) * 1.05        # the mission clock runs 5 % slower than the wall clock here
    rows = [(G(0.588 + x), 'MISSION played %.1f s game time, 1 frames, 1 s real, 30 frames/s' % x) for x in range(10, int(t) + 11, 10)]; starts, n, m = 0, 0, 5.0; end = G(t)
    while m < end:
        c = lambda x: (x - G0) / 1.05 + 0.588
        k = next((k for k, a, b in spans if min(c(m), b) - max(c(m - 5), a) > 2), None); r, p = lev[k] if k else (-50, -38); n += 1; starts += 12 if k and k != 'quiet' else 0
        rows.append((m, 'sound meter: 5.0 s mixed, rms %.5f, peak %.4f, hash 0, %d event starts, %d channels started, before the limiter peak %.4f, limited frames 0 (limiter on) (line %d)' % (10 ** (r / 20), 10 ** (p / 20), starts, starts, 10 ** (p / 20), n))); m += 5
    if log:
        for k, a, b in spans:
            for i in range(5):
                if k not in ('quiet', 'melee'): x = ev.get(k, 'muzzle_us_fighter_50cal'); rows.append((G(a + 1 + i), 'snd ev: planes/muzzle/%s/%s bank %s idx 0 d 150 gain 0.5000 grp 1.0000 dB -6.0 loop 0' % (x.replace('_', ''), x, x)))
    if fault == 'bank error': rows.append((31, 'FMOD event bank muzzle_5_inch: error 23'))
    g += ['[%9.3f t1] %s' % r for r in sorted(rows)]; os.makedirs(folder, exist_ok=True)
    open(folder + '/guest64.log', 'w').write('\n'.join(g)); open(folder + '/engine.log', 'w').write('\n'.join(e if fault != 'no start' else []))


def selftest():
    fails = 0; want = {'quiet 5-inch': 'ladder: peak of 5in_150', 'not heard': 'NOT HEARD', 'layer off': 'layer is off', 'phase missing': '40mm_150: not flown', 'camera lost': 'listener at 900', 'script error': 'stage: ERROR',
                       'no end': 'did not end', 'bank error': 'bank: FMOD', 'no start': 'never started', 'f86 as 30 mm': 'f86_60', 'f86 too loud': 'ladder: rms of f86_60 - f6f_60'}
    with tempfile.TemporaryDirectory() as d:
        for name in PHASES:
            for log in (False, True):
                plant(d + '/ok', name, None, log); b = judge(Flight(d + '/ok'), False, 29); fails += bool(b); print('good %s%s: %s' % (name, ' + event log' if log else '', 'PASS' if not b else 'WRONG ' + str(b)))
        for x, w in want.items():
            name = 'jet' if x.startswith('f86') else 'ww2'; plant(d + '/x', name, x, x == 'f86 as 30 mm'); b = judge(Flight(d + '/x'), False, 29); hit = any(w in l for l in b); fails += not hit; print('planted %-14s: %s' % (x, 'found: ' + next(l for l in b if w in l)[:110] if hit else 'MISSED ' + str(b)))
        plant(d + '/ok', 'ww2'); b = judge(Flight(d + '/ok'), False, 31); hit = any('31' in l for l in b); fails += not hit; print('planted bank count  :', 'found' if hit else 'MISSED')
        b = judge(Flight(d + '/ok'), True, 29); hit = len(b) == 2; fails += not hit; print('planted no log      :', 'found' if hit else 'MISSED ' + str(b))
        # wav: a tone of -20 dB peak in the firing time of the 5-inch, silence elsewhere; the clock mapping must land on it
        f = Flight(d + '/ok'); v = f.val['5in_150']; sr = 4000; os.makedirs(d + '/ok/logs', exist_ok=True); n = int(f.meter[-1][0] * sr)
        with wave.open(d + '/ok/logs/sound_mix.wav', 'wb') as w: w.setnchannels(1); w.setsampwidth(2); w.setframerate(sr); w.writeframes(array.array('h', [3277 if v['a'] <= i / sr < v['b'] else 0 for i in range(n)]).tobytes())
        b = judge(Flight(d + '/ok'), False, 29); hit = any('ladder: loud of 5in_400 - 40mm_400' in l for l in b) and not any('loud of 5in_150' in l for l in b); fails += not hit; print('planted far 5-inch silent (wav):', 'found' if hit else 'MISSED ' + str(b))
        f = Flight(d + '/ok'); hit = abs(f.val['5in_150']['wrms'] + 20) < 0.2 and f.val['40mm_150']['wrms'] < -100; fails += not hit; print('wav alignment       :', 'PASS' if hit else 'WRONG %s' % f.val['5in_150'])
    print('gunsound_judge selftest: %s' % ('PASS' if not fails else '%d FAILED' % fails)); return 1 if fails else 0


def main(a):
    if '--selftest' in a: return selftest()
    opt = lambda k: a[a.index(k) + 1] if k in a else None
    if not a or a[0].startswith('--'): print(__doc__); return 2
    f = Flight(a[0], opt('--set')); old = Flight(opt('--before'), f.set) if opt('--before') else None
    if f.ok: table(f, old)
    bad = judge(f, '--need-log' in a, int(opt('--banks')) if opt('--banks') else None)
    for b in bad: print('  - ' + b)
    print('GUNSOUND %s: %s (%s%s)' % (f.set, 'PASS' if not bad else 'NO FLIGHT' if not f.ok else 'FAIL, %d faults' % len(bad), 'event log, ' if f.ok and f.ev else 'no event log, ' if f.ok else '', 'wav' if f.ok and f.wav else 'no wav'))
    return 0 if not bad else 1 if f.ok else 2


if __name__ == '__main__': sys.exit(main(sys.argv[1:]))
