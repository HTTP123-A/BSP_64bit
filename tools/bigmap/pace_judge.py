"""pace_judge.py FLIGHT_DIR [--mode win|help|noeffect|loss|ckpt|soak|none] [--design okin_pace.json] [--log-id ID] [--no-svg]
pace_judge.py --compare DIR_WITH DIR_WITHOUT      effects: wave sizes, own hull and losses per stage of two flights (help and noeffect) side by side
pace_judge.py --plant                             every rule against a planted log; the last line is 'JUDGE PLANTS PASS'

Reads FLIGHT_DIR/run/engine.log + guest64.log (or directly in FLIGHT_DIR: Windows flights; mode ckpt: run2/ = the start after the load) and prints a table of
the stages, contacts, checkpoints, effects, frame times, then 'PACE <log id> <mode> PASS|FAIL | reasons'. Writes pace.json and pace.svg into FLIGHT_DIR.
Clocks: t = mission clock (s since MK_Start, as in the MK lines); min = the PLAYER's minutes = t with each compressed stretch divided by its factor. The test
driver's own speed (G64_TEST speed=N) is in neither. Lines without a t (stage / wave lines) get it from the engine.log time stamps between two lines that have one.
Rules, each FAIL says why:
  R1 no Lua error before the mission's end line (errors after it are named: the test driver's way through the debriefing), no "MK .. ERROR" / "OKT ERROR"
  R2 the mission ran: init line, no STOP / guest fault / hang before the end
  R3 the end fits the mode: win help noeffect: won, never lost; loss: lost, never won
  R4 stages 1..N started in order (win help noeffect)
  R5 time of each stage and in total within the design's tolerance, player's minutes (win only; planned_min null: shown, not judged)
  R6 time compression: every quiet stage compressed for at least min_compressed_share of its clock (win only for the share), never on in a battle stage, off at the end; the
     clock really ran faster ("MISSION played" lines: game seconds per real second, compressed against not, at least min_rate_gain); no native = FAIL
  R7 contact: at most contact_delay_s of mission clock from an enemy in range to x1 (the runtime's contact lines, and the tail's own measure "OKT near")
  R8 each checkpoint of the design saved at the start of its stage; ckpt: the second start loaded it, went on in the same stage, at the same clock (5 s), with the
     same effect counts, every ship put back, for 120 s at least
  R9 each effect of the design was applied (win help); none was (noeffect)
  R10 fair play: no "FORCED" line in mode win
  R11 frame time near the peak of living units within ms_mean_max / ms_worst10_max: only a flight at speed 1 is judged (at speed N one frame carries N times the simulation)
  R12 the scene's Player1 is of the side that plays the mission (line "SCENE PARTY" of stage_tar.py in FLIGHT_DIR/stage.txt)
  R13 the leader of a group under a course order gets nearer to its end: never more than slack_m further away than it was already (lines "OKT pos"; design
      "courses"); flight R3: Task Force 54 went round its first corner in a circle, 1.4 km wide, for 800 s
  R14 the player holds a living ship of his side when play begins and after a load, before the bot selects one (line "OKT holds"; only with "holds": true in the design)
  R15 the level asked for (DIFF in FLIGHT_DIR/flight.conf) is the one the mission's script saw ("start difficulty N"), in every start
"""
import argparse, glob, json, math, os, re, sys, tempfile, time
HERE = os.path.dirname(os.path.abspath(__file__)); STAMP = re.compile(r'^(\d{4}-\d\d-\d\d \d\d:\d\d:\d\d),(\d+) \w+ \[(\w+)\] ?(.*)$')
ERR = re.compile(r'lua error|LUA ERR|attempt to (?:call|index|compare|perform)|bad argument #', re.I); NOWIN = ('soak', 'none', 'ckpt'); STYLES = {'careful': 'win', 'average': 'win', 'careless': 'none'}      # a careless player may lose


def rd(p):
    try: return open(p, encoding='latin-1').read()
    except OSError: return ''


def lines(e):
    out = []
    for l in e.split('\n'):
        m = STAMP.match(l.rstrip('\r')); out.append((time.mktime(time.strptime(m[1], '%Y-%m-%d %H:%M:%S')) + int(m[2]) / 1000, m[4]) if m else (None, l.rstrip('\r')))
    return out


def lua_lines(e, g):
    """the lines the scripts print: engine.log on Windows; on Linux they are only in guest64.log, "[ 51.4 t99] lua: ..." (flight T1, 24.12.)"""
    if re.search(r'\] (MK|OKT|MKT|NMA) ', e): return lines(e)
    out = []
    for l in g.split('\n'):
        m = re.match(r'\[\s*([\d.]+) t\d+\] (?:lua: ?)?(.*)$', l.rstrip('\r')); out.append((float(m[1]), m[2]) if m else (None, l.rstrip('\r')))
    return out


def clock(L):
    """second of mission clock for every line: its own t, else between its neighbours by the time stamps"""
    own = [None] * len(L)
    for i, (w, s) in enumerate(L):
        if not re.search(r'\b(MK|OKT|MKT) ', s): continue
        m = re.search(r'^(?:OKT|MKT) t ([\d.]+)', s) or re.search(r'\bt (-?[\d.]+)\s*$', s) or re.search(r'status t ([\d.]+)', s)
        if m: own[i] = float(m[1])
    A = [(i, L[i][0], own[i]) for i in range(len(L)) if own[i] is not None and L[i][0] is not None]; out, k = [], 0
    for i, (w, s) in enumerate(L):
        if own[i] is not None: out.append(own[i]); continue
        while k + 1 < len(A) and A[k + 1][0] <= i: k += 1
        if not A or w is None: out.append(out[-1] if out else 0.0); continue
        a = A[k]; b = A[k + 1] if k + 1 < len(A) else a
        if i < a[0] or b is a: out.append(a[2]); continue
        out.append(a[2] + (b[2] - a[2]) * min(1, max(0, (w - a[1]) / ((b[1] - a[1]) or 1))))
    return out


def parse(d, log_id=None):
    e, g = rd(d + '/engine.log'), rd(d + '/guest64.log') + '\n' + rd(d + '/out.txt'); r = dict(dir=d, have=bool(e), hang=os.path.exists(d + '/HANG'), errors=[], post=0, forced=[], stages=[], done={}, waves=[], comp=[], contacts=[], near=[], pos=[], ck=[], fx=[], samples=[], lost=[], none=False, end=None, n=0, id=log_id)
    L = lua_lines(e, rd(d + '/guest64.log')); T = clock(L)
    if not r['id']: m = re.search(r'\bMK (\S+) init', e + g); r['id'] = m[1] if m else None
    I = re.escape(r['id'] or '?'); last = 0; k = next((i for i, x in enumerate(L) if 'MISSION RESULT ' in x[1]), None)
    if k is not None: L, T = L[:k], T[:k]                            # after the driver's RESULT line the world is taken down: every unit is 'Dead' then
    for i, ((w, s), t) in enumerate(zip(L, T)):
        def M(p): return re.search(p, s)
        if ERR.search(s) or 'stack traceback:' in s or M(r'\bMK \S+ ERROR|\b(OKT|MKT|NMA) ERROR'):
            if r['end']: r['post'] += 1
            else: r['errors'].append(s.strip()[:200])
        m = M(r'\bMK %s (.*)' % I); k = m[1] if m else ''
        if m:
            last = max(last, t)
            if q := re.match(r'init (\d+) stages', k): r['n'] = int(q[1])
            elif q := re.match(r'stage (\d+) (start|done)', k):
                if q[2] == 'start': r['stages'].append((int(q[1]), t))
                else: r['done'][int(q[1])] = t
            elif q := re.match(r'wave (\S+) (\d+) units', k): r['waves'].append((q[1], int(q[2]), t))
            elif k.startswith('timecomp none'): r['none'] = True
            elif q := re.match(r'timecomp x([\d.]+) (on|off) ?(\S*)', k): r['comp'].append((t, float(q[1]) if q[2] == 'on' else 1.0, q[3], w))
            elif q := re.match(r'contact (.+) (ship|sub|plane|hit|busy) ([\d.]+) t', k): r['contacts'].append((t, q[1], q[2], float(q[3])))
            elif q := re.match(r'checkpoint (\d+) (saved|loaded) stage (\d+)', k): r['ck'].append((int(q[1]), q[2], int(q[3]), t))
            elif q := re.match(r'effect (\S+) (\d+)/(\d+) ?(.*?) t [\d.]+$', k): r['fx'].append((q[1], int(q[2]), int(q[3]), q[4], t))
            elif q := re.match(r'(won|lost)\b', k): r['end'] = r['end'] or (q[1], t); r.setdefault('ends', []).append(q[1])
            elif q := re.match(r'restored (\d+) ships, (\d+) removed, (\d+) not possible', k): r['notback'] = int(q[3])
        if M(r'\b(OKT|MKT) FORCED'): r['forced'].append((s[s.index('FORCED') + 7:].strip(), t))
        if q := M(r'OKT lost (own|foe) (.+) (\S+) t'): r['lost'].append((q[1], q[2], q[3], t))
        if 'OKT pos ' in s:
            for q in re.finditer(r' (\S+) (-?\d+) (-?\d+) [\d.]+m/s of \S+ (\S+)', s): r['pos'].append((t, q[1], int(q[2]), int(q[3]), q[4]))
        if q := M(r'OKT holds (.+) party (\S+) player (\S+) t'): r.setdefault('holds', q.groups())
        if q := M(r'OKT near (.+) (\d+) x([\d.]+) t'): r['near'].append((t, q[1], int(q[2])))
        if q := M(r'OKT t ([\d.]+) game ([\d.]+) stage (\d+) own (\d+) (\d+) (\d+) (\d+) foe (\d+) (\d+) (\d+) (\d+) known (\d+) left (\d+) hull (\d+) (\d+) sel (.*?) ticks'):
            v = [float(x) for x in q.groups()[:15]]; last = max(last, v[0]); r['samples'].append(dict(t=v[0], game=v[1], stage=int(v[2]), own=v[3:7], foe=v[7:11], known=v[11], left=v[12], hull=v[13:15], sel=q[16]))
        elif q := M(r'MKT t ([\d.]+) own (\d+)/\d+ foe (\d+)/'): last = max(last, float(q[1])); r['samples'].append(dict(t=float(q[1]), game=float(q[1]), stage=0, own=[float(q[2]), 0, 0, 0], foe=[float(q[3]), 0, 0, 0], known=0, left=0, hull=[0, 0], sel='?'))
    if L and not re.search(r'\] (MK|OKT|MKT|NMA) ', e):                      # Linux: the error handler writes into engine.log while the scripts' prints are in guest64.log
        X = [x for x in lines(e) if x[0] is not None]; W = next((w for w, s in L if re.search(r'\bMK %s (won|lost)' % I, s)), None)
        for w, s in X:
            if ERR.search(s) or 'stack traceback:' in s:
                if W and w - X[0][0] > W + 3: r['post'] += 1
                else: r['errors'].append(s.strip()[:200])
    r['last'] = r['end'][1] if r['end'] else last; pre = g if not r['end'] else re.split(r'\bMK %s (?:won|lost)\b' % I, g)[0]
    m = re.search(r'STOP: [^\n]*|guest fault [^\n]*|Segmentation fault[^\n]*', pre); r['fault'] = m[0][:160] if m else ''; r['quit'] = ''
    if m and re.search(r'QUIT: code \d+, asked from outside', pre[:m.start()]): r['quit'], r['fault'] = r['fault'], ''      # the test itself had told the process to end: a fault of the engine's way out, not of the mission
    r['speed'] = float((re.search(r'(?:speed=|\(speed |FRAMES speed )([\d.]+)', g) or [0, '1'])[1]); off = (r['samples'][0]['game'] - r['samples'][0]['t'] - 0.6) if r['samples'] else 0
    pl = list(dict.fromkeys((float(a), int(b), float(c)) for a, b, c in re.findall(r'MISSION played ([\d.]+) s game time, (\d+) frames, ([\d.]+) s real', g))); r['blocks'] = []
    for a, b in zip(pl, pl[1:]):
        if b[1] > a[1] and b[2] > a[2]: r['blocks'].append(dict(t0=a[0] - off, t1=b[0] - off, s=b[2] - a[2], n=b[1] - a[1]))
    f = re.findall(r'FRAMES speed [\d.]+: (\d+) frames in battle.*?clamped \(>50 ms\) (\d+)', g); r['clamped'] = 100 * sum(int(x[1]) for x in f) / (sum(int(x[0]) for x in f) or 1) if f else None
    return r


def factor(r, t):
    f = 1.0
    for x in r['comp']:
        if x[0] <= t: f = x[1]
    return f


def player(r, a, b):
    """(player's seconds, compressed seconds of clock) between two moments of the clock"""
    cuts = [a] + [x[0] for x in r['comp'] if a < x[0] < b] + [b]; p = c = 0
    for x, y in zip(cuts, cuts[1:]):
        f = factor(r, x); p += (y - x) / f; c += (y - x) if f > 1 else 0
    return p, c


def ms(bl): n = sum(b['n'] for b in bl); return 1000 * sum(b['s'] for b in bl) / n if n else None


def worst10(bl):
    w = None
    for i in range(len(bl)):
        s = n = 0
        for b in bl[i:]:
            s += b['s']; n += b['n']
            if s >= 10: x = 1000 * s / n; w = x if w is None or x > w else w; break
    return w


def table(r, D):
    out, S = [], r['stages']; ds = {s['n']: s for s in (D or {}).get('stages', [])}; p0 = 0
    for i, (n, t) in enumerate(S):
        e = S[i + 1][1] if i + 1 < len(S) else r['last']; p, c = player(r, t, e); d = ds.get(n, {}); bl = [b for b in r['blocks'] if b['t0'] >= t and b['t1'] <= e]
        sm = [s for s in r['samples'] if t <= s['t'] <= e]; out.append(dict(n=n, name=d.get('name', 'stage %d' % n), pace=r.get('pace', {}).get(n) or d.get('pace', 'battle'), t0=t, t1=e, clock=e - t, start_min=p0 / 60, min=p / 60, planned=d.get('planned_min'), tol=d.get('tol', 0.4),
                   share=c / (e - t) if e > t else 0, comp_s=c, ms=ms(bl), peak=max((sum(s['own'] + s['foe']) for s in sm), default=None), hull0=sm[0]['hull'][0] if sm else None, hull1=sm[-1]['hull'][0] if sm else None, waves=[w for w in r['waves'] if t <= w[2] < e or (i + 1 == len(S) and w[2] >= t)],
                   lost=[sum(1 for x in r['lost'] if x[0] == k and t <= x[3] < e + 0.01) for k in ('own', 'foe')], ended=i + 1 < len(S) or bool(r['end']))); p0 += p
    return out


def judge(r, D, mode, r2=None):
    bad, note = [], []; D = D or {}
    if not r['have']: return ['R2 no engine.log in %s' % r['dir']], note, []
    r['pace'] = {int(a): b for b, a in re.findall(r'\bMK %s pace (battle|quiet) stage (\d+)' % re.escape(r['id'] or '?'), rd(r['dir'] + '/engine.log') + rd(r['dir'] + '/guest64.log'))}; tb = table(r, D); N = r['n']
    for x in (r, r2) if r2 else (r,):
        w = 'after the load: ' if x is r2 else ''
        if x['errors']: bad.append('R1 %s%d Lua / MK errors, first: %s' % (w, len(x['errors']), x['errors'][0]))
        if x['post']: note.append('%d error lines after the end line (debriefing)' % x['post'])
        if not x['n']: bad.append('R2 %sno "MK .. init" line' % w)
        if x['fault']: bad.append('R2 %s%s' % (w, x['fault']))
        if x['quit']: note.append('%sa fault while the process closed, after the test had ended it: %s' % (w, x['quit']))
        if D.get('holds'):
            q = x.get('holds')
            if not q or q[0] == 'none' or q[1] != q[2]: bad.append('R14 %sthe player holds %s when play begins' % (w, 'an unknown unit (no line "OKT holds")' if not q else 'no unit' if q[0] == 'none' else '%s of side %s, he plays side %s' % q))
        if x['hang']: bad.append('R2 %sthe log stood still for 240 s (HANG)' % w)
    ends = r.get('ends', []); want = {'loss': 'lost'}.get(mode, 'won')
    if mode not in NOWIN and ends != [want]: bad.append('R3 end lines %s, want one "%s" (last clock %.0f s, stage %s)' % (ends or 'none', want, r['last'], r['stages'][-1][0] if r['stages'] else '-'))
    if mode in ('win', 'help', 'noeffect') and [n for n, _ in r['stages']] != list(range(1, N + 1)): bad.append('R4 stages started %s, want 1..%d' % ([n for n, _ in r['stages']], N))
    tot = sum(s['min'] for s in tb)
    if mode == 'win':
        for s in tb:
            if s['planned'] and s['ended'] and abs(s['min'] - s['planned']) > s['tol'] * s['planned']: bad.append('R5 stage %d took %.1f min, planned %.1f +- %.0f %%' % (s['n'], s['min'], s['planned'], 100 * s['tol']))
        if D.get('total_min') and r['end'] and abs(tot - D['total_min']) > D['total_tol'] * D['total_min']: bad.append('R5 the mission took %.1f min, planned %.1f +- %.0f %%' % (tot, D['total_min'], 100 * D['total_tol']))
    if mode != 'win' and r['forced']: note.append('%d deeds were FORCED by the auto-play: no proof that the mission can be won' % len(r['forced']))
    if mode != 'win' and D: note.append('stage times are judged in mode win only')
    if D and any(s['planned'] is None for s in tb): note.append('planned minutes not set in the design: times not judged')
    quiet = [s for s in tb if s['pace'] == 'quiet']; delay = D.get('contact_delay_s', 5)
    if quiet:
        if r['none']: bad.append('R6 this exe has no SetTimeCompression ("timecomp none"): the quiet stages ran at x1')
        else:
            for s in quiet:
                if s['ended'] and s['comp_s'] <= 0 or (mode == 'win' and s['share'] < D.get('min_compressed_share', 0.4)): bad.append('R6 quiet stage %d compressed for %.0f %% of its clock, want %.0f %%' % (s['n'], 100 * s['share'], 100 * D.get('min_compressed_share', 0.4)))
    for s in tb:
        if s['pace'] == 'battle' and s['comp_s'] > 1: bad.append('R6 battle stage %d ran compressed for %.0f s' % (s['n'], s['comp_s']))
    if r['comp'] and r['end'] and r['comp'][-1][1] > 1: bad.append('R6 the compression was still on at the end')
    rate = lambda bl: sum(b['t1'] - b['t0'] for b in bl) / (sum(b['s'] for b in bl) or 1) if bl else None
    full = [b for b in r['blocks'] if player(r, b['t0'], b['t1'])[1] >= 0.99 * (b['t1'] - b['t0'])]; plain = [b for b in r['blocks'] if player(r, b['t0'], b['t1'])[1] == 0]; r['rate'] = (rate(full), rate(plain))
    if full and plain and rate(full) < D.get('min_rate_gain', 1.5) * rate(plain): bad.append('R6 the clock ran %.1f s per real second compressed, %.1f without: the native has no effect' % r['rate'])
    r['delays'] = []
    for what, t in [('contact ' + c[1], c[0]) for c in r['contacts']] + [('near ' + n[1], n[0]) for n in r['near']]:
        if factor(r, t - 0.6) <= 1: continue
        off = next((x[0] for x in r['comp'] if x[1] <= 1 and x[0] >= t - 0.6), None); dl = max(0, off - t) if off is not None else None; r['delays'].append((what, t, dl))
        if dl is None or dl > delay: bad.append('R7 %s at %.0f s: back to x1 %s' % (what, t, 'never' if dl is None else 'only after %.0f s' % dl))
    saved = {c[0]: c for c in r['ck'] if c[1] == 'saved'}
    if mode in ('win', 'help', 'noeffect'):
        for c, s in (D.get('checkpoints') or {}).items():
            if int(c) not in saved: bad.append('R8 checkpoint %s never saved' % c)
            elif saved[int(c)][2] != s: bad.append('R8 checkpoint %s saved in stage %d, want %d' % (c, saved[int(c)][2], s))
    if mode == 'ckpt':
        a = r['ck'] and [c for c in r['ck'] if c[1] == 'saved'][-1:] or None; b = r2 and [c for c in r2['ck'] if c[1] == 'loaded'] or None
        if not a: bad.append('R8 the first start saved no checkpoint')
        elif not b: bad.append('R8 the second start loaded no checkpoint')
        else:
            a, b = a[0], b[0]
            if a[0] != b[0] or a[2] != b[2]: bad.append('R8 saved checkpoint %d of stage %d, loaded %d of stage %d' % (a[0], a[2], b[0], b[2]))
            if abs(a[3] - b[3]) > 5: bad.append('R8 saved at %.0f s, the clock after the load says %.0f s' % (a[3], b[3]))
            st = [n for n, t in r2['stages']]
            if not st or st[0] != b[2]: bad.append('R8 after the load the mission went on in stage %s, want %d' % (st[0] if st else 'none', b[2]))
            if r2['last'] - b[3] < 120 and not r2['end']: bad.append('R8 after the load the mission ran only %.0f s' % (r2['last'] - b[3]))
            if r2.get('notback'): bad.append('R8 %d ships could not be put back by the load' % r2['notback'])
            f1 = {f[0]: f[1:3] for f in r['fx'] if f[4] <= a[3] + 1}; f2 = {}
            for f in r2['fx']: f2.setdefault(f[0], f[1:3])
            for k, v in f1.items():
                if f2.get(k) != v: bad.append('R8 effect %s was %d/%d at the save, %s after the load' % ((k,) + v + ('%d/%d' % f2[k] if k in f2 else 'not applied',)))
    fx = {f[0] for f in r['fx']}
    if mode in ('win', 'help'): bad += ['R9 effect %s never applied' % x for x in D.get('effects') or [] if x not in fx]
    if mode == 'noeffect' and fx: bad.append('R9 effects %s were applied in a flight without them' % sorted(fx))
    if mode == 'win' and r['forced']: bad.append('R10 %d forced deeds in fair play, first: %s' % (len(r['forced']), r['forced'][0][0]))
    for c in D.get('courses') or []:
        ex, ez = c['end']; s = next((s for s in tb if s['n'] == c['stage']), None)
        if not s: continue
        way = [(t, math.hypot(x - ex, z - ez)) for t, n, x, z, k in r['pos'] if n == c['leader'] and k == 'moveonpath' and s['t0'] <= t <= s['t1']]; best = None
        for t, m in way:
            if best is None or m < best: best = m
            if best > c['slack_m'] and m > best + c['slack_m']: bad.append('R13 %s in stage %d: %.0f m from the end of its course at %.0f s, it was %.0f m before' % (c['leader'], c['stage'], m, t, best)); break
    if r['samples']:
        pk = max(r['samples'], key=lambda s: sum(s['own'] + s['foe'])); near = [b for b in r['blocks'] if b['t1'] >= pk['t'] - 60 and b['t0'] <= pk['t'] + 60]; r['peak'] = dict(t=pk['t'], own=pk['own'], foe=pk['foe'], n=sum(pk['own'] + pk['foe']), ms=ms(near), worst10=worst10(near) or worst10([b for b in r['blocks'] if b['t1'] >= pk['t'] - 200 and b['t0'] <= pk['t'] + 200]))
        for k, q in (('ms', 'ms_mean_max'), ('worst10', 'ms_worst10_max')):
            v = r['peak'][k]
            if D.get(q) and r['speed'] == 1 and v and v > D[q]: bad.append('R11 %s near the peak of %d units: %.1f ms, limit %.1f' % ('mean' if k == 'ms' else 'worst 10 s', r['peak']['n'], v, D[q]))
        if r['speed'] != 1: note.append('frame times at test speed %g: not judged' % r['speed'])
    return bad, note, tb


def scene(d): return ['R12 ' + l.strip() for l in rd(d + '/stage.txt').split('\n') if l.startswith('SCENE PARTY')]


def level(d):
    m = re.search(r'(?m)^DIFF=([012])\s*$', rd(d + '/flight.conf'))
    if not m: return []
    out = []
    for s in ('run', 'run2') if os.path.isdir(d + '/run2') else ('run',):
        got = re.findall(r'\w+ start difficulty (\w+)', rd(d + '/' + s + '/engine.log')) or re.findall(r'\w+ start difficulty (\w+)', rd(d + '/' + s + '/guest64.log'))
        if not got or set(got) != {m[1]}: out.append('R15 %s: the mission started on level %s, asked for %s' % (s, ' '.join(got) or '-', m[1]))
    return out


def show(r, tb, r2=None):
    f = lambda x, p='%.1f': '-' if x is None else p % x
    print('stage                     pace    from s    clock s  player min  planned  compressed  units  ms/frame  own hull %   lost own/foe  waves')
    for s in tb: print('%d %-23s %-7s %6.0f  %8.0f  %9.1f%s %8s  %8.0f %%  %5s  %8s  %4s -> %-4s  %5d / %-4d  %s' % (s['n'], s['name'][:23], s['pace'], s['t0'], s['clock'], s['min'], ' ' if s['ended'] else '+', f(s['planned']), 100 * s['share'], f(s['peak'], '%d'), f(s['ms']), f(s['hull0'], '%.0f'), f(s['hull1'], '%.0f'), s['lost'][0], s['lost'][1], ' '.join('%s:%d@%.0f' % w for w in s['waves'])))
    print('total: clock %.0f s, player %.1f min, test speed %g; end: %s' % (r['last'], sum(s['min'] for s in tb), r['speed'], '%s at %.0f s' % r['end'] if r['end'] else 'none'))
    for c in r['comp']: print('timecomp x%g %s at %.0f s' % (c[1], c[2], c[0]))
    for a in r.get('delays', []): print('delay %s at %.0f s -> x1 after %s s of clock' % (a[0], a[1], f(a[2])))
    if r.get('rate') and r['rate'][0]: print('clock per real second: compressed %.1f, plain %s' % (r['rate'][0], f(r['rate'][1])))
    for x, w in ((r, ''), (r2, 'after the load: ')):
        for c in (x or {}).get('ck', []): print('%scheckpoint %d %s stage %d at %.0f s' % (w, c[0], c[1], c[2], c[3]))
        for e in (x or {}).get('fx', []): print('%seffect %s %d/%d at %.0f s: %s' % (w, e[0], e[1], e[2], e[4], e[3]))
    for q, t in r['forced'][:12]: print('FORCED %s at %.0f s' % (q, t))
    if len(r['forced']) > 12: print('FORCED .. and %d more' % (len(r['forced']) - 12))
    p = r.get('peak')
    if p: print('peak: %d units (own ships %d subs %d planes %d bases %d, enemy %d %d %d %d) at %.0f s: %s ms per frame, worst 10 s %s ms%s' % ((p['n'],) + tuple(p['own']) + tuple(p['foe']) + (p['t'], f(p['ms']), f(p['worst10']), '' if r['clamped'] is None else '; frames over 50 ms in the whole flight: %.1f %%' % r['clamped'])))


def svg(r, tb, p):
    """two bars (planned, measured) of the stages over the player's minutes, below them the living enemy units over the same axis"""
    plan = [s for s in tb if s['planned']]; tot = max(sum(s['min'] for s in tb), sum(s['planned'] for s in plan), 1); W, X, R = 960, 90, 24; k = (W - X - R) / tot; esc = lambda s: s.replace('&', '&amp;').replace('<', '&lt;')
    step = next(s for s in (1, 2, 5, 10, 20, 30, 60, 120) if tot / s <= 10); o = []; H = 330; y0, y1 = 170, 280
    o.append('<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 %d %d" width="%d" height="%d" role="img" aria-label="Pacing curve"><style>.s{fill:#fff}.a{fill:#191919;font:600 15px system-ui,sans-serif}.b{fill:#666;font:12px system-ui,sans-serif}.g{stroke:#e4e4e4}.q{fill:#257de0}.f{fill:#f47230}.l{fill:none;stroke:#191919;stroke-width:2;stroke-linejoin:round}@media (prefers-color-scheme:dark){.s{fill:#191919}.a{fill:#efefef}.b{fill:#9c9c9c}.g{stroke:#383838}.q{fill:#338ced}.f{fill:#e76624}.l{stroke:#efefef}}</style><rect class="s" width="%d" height="%d"/>' % (W, H, W, H, W, H))
    o.append('<text class="a" x="16" y="24">Pacing curve %s</text><rect class="f" x="16" y="36" width="10" height="10" rx="2"/><text class="b" x="31" y="45">battle</text><rect class="q" x="80" y="36" width="10" height="10" rx="2"/><text class="b" x="95" y="45">quiet (%s)</text>' % (esc(str(r['id'])), 'clock compressed' if any(c[1] > 1 for c in r['comp']) else 'clock never compressed'))
    for m in range(0, int(tot) + 1, step): o.append('<line class="g" x1="%.1f" x2="%.1f" y1="60" y2="%d"/><text class="b" x="%.1f" y="%d" text-anchor="middle">%d</text>' % (X + m * k, X + m * k, y1, X + m * k, y1 + 16, m))
    o.append('<text class="b" x="%d" y="%d" text-anchor="end">player\'s minutes</text>' % (W - R, y1 + 34))
    for row, (lab, key, y) in enumerate((('planned', 'planned', 68), ('measured', 'min', 112))):
        o.append('<text class="b" x="%d" y="%d" text-anchor="end">%s</text>' % (X - 10, y + 16, lab)); x = 0
        if key == 'planned' and not plan: o.append('<text class="b" x="%d" y="%d">not set in the design file</text>' % (X + 6, y + 16)); continue
        for s in tb:
            v = s[key] or 0; w = v * k
            if w > 2: o.append('<rect class="%s" x="%.1f" y="%d" width="%.1f" height="24" rx="3"><title>%s: %.1f min</title></rect>' % ('q' if s['pace'] == 'quiet' else 'f', X + x * k, y, w - 2, esc(s['name']), v))
            t = '%d: %.1f' % (s['n'], v)
            if w > 8 * len(t): o.append('<text class="b" x="%.1f" y="%d">%s</text>' % (X + x * k + 1, y + 37, t))
            x += v
    S = r['samples'][::max(1, len(r['samples']) // 400)]
    if S:
        top = max(max(sum(s['foe']) for s in S), 1); o.append('<text class="b" x="%d" y="%d" text-anchor="end">enemy</text><text class="b" x="%d" y="%d" text-anchor="end">units</text><text class="b" x="%d" y="%d" text-anchor="end">%d</text><line class="g" x1="%d" x2="%d" y1="%d" y2="%d"/>' % (X - 10, y0 + 42, X - 10, y0 + 57, X - 10, y0 + 8, top, X, W - R, y1, y1))
        t0 = r['stages'][0][1] if r['stages'] else 0; o.append('<path class="l" d="%s"><title>living enemy units, most %d</title></path>' % (' '.join('%s%.1f %.1f' % ('M' if i == 0 else 'L', X + player(r, t0, max(t0, s['t']))[0] / 60 * k, y1 - (y1 - y0) * sum(s['foe']) / top) for i, s in enumerate(S)), top))
    o.append('</svg>'); open(p, 'w', encoding='utf-8').write('\n'.join(o))


def sub(d, n): return d + '/' + n if os.path.isdir(d + '/' + n) else (d if n == 'run' else None)


def compare(a, b):
    A, B = [parse(sub(x, 'run')) for x in (a, b)]; wa, wb = [{w[0]: w for w in x['waves']} for x in (A, B)]
    print('%-26s %14s %14s' % ('wave', 'with effects', 'without')); 
    for k in list(dict.fromkeys(list(wa) + list(wb))): print('%-26s %14s %14s' % (k, '%d units @%.0f' % wa[k][1:] if k in wa else 'none', '%d units @%.0f' % wb[k][1:] if k in wb else 'none'))
    TA, TB = table(A, None), table(B, None); print('%-26s %14s %14s   (own hull lost, points per minute of clock; own ships lost)' % ('stage', 'with', 'without'))
    c = lambda s: '%.1f / %d' % ((s['hull0'] - s['hull1']) / max(s['clock'] / 60, 0.1), s['lost'][0]) if s and s['hull0'] is not None else '-'
    for n in sorted({s['n'] for s in TA + TB}): print('%-26s %14s %14s' % ('stage %d' % n, c(next((s for s in TA if s['n'] == n), None)), c(next((s for s in TB if s['n'] == n), None))))
    print('total units in waves: %d with, %d without' % (sum(w[1] for w in A['waves']), sum(w[1] for w in B['waves']))); return 0


# ---------------------------------------------------------------- plants
def fake(speed=1, comp=True):
    """a clean flight of five stages: engine.log and guest64.log line lists; the clock runs x4 in the calm of stages 2 and 4"""
    id_ = 'ww2_okinawa'; E, G = [], []; real = 0.0; st = {1: 0, 2: 480, 3: 1080, 4: 1680, 5: 2400}; pace = {1: 'battle', 2: 'quiet', 3: 'battle', 4: 'quiet', 5: 'battle'}; fr = 0; END = 3000
    on = [(495, 900), (930, 1080), (1695, 2300)] if comp else []; f = lambda t: 4 if any(a <= t < b for a, b in on) else 1
    ev = {0: ['MK %s init 5 stages' % id_, 'OKT start %s mode win own 10 foe 20 targets 1 1 1 1 1 t 0' % id_]}; add = lambda t, s: ev.setdefault(t, []).append(s)
    for n, t in st.items():
        if n > 1: add(t, 'MK %s stage %d done' % (id_, n - 1)); add(t, 'MK %s checkpoint %d saved stage %d t %d' % (id_, n - 1, n, t))
        add(t, 'MK %s stage %d start' % (id_, n)); add(t, 'MK %s pace %s stage %d t %d' % (id_, pace[n], n, t))
    if comp:
        for a, b, why in ((495, 900, 'contact'), (930, 1080, 'stage'), (1695, 2300, 'contact')): add(a, 'MK %s timecomp x4 on calm t %d' % (id_, a)); add(b, 'MK %s timecomp x1 off %s t %d' % (id_, why, b))
        add(900, 'MK %s contact I-Boat 1 sub 8700 t 900' % id_); add(2300, 'MK %s contact Yamato ship 8900 t 2300' % id_); add(898, 'OKT near Fletcher I-Boat 1 8990 x4 t 898')
    for k, t in (('aa', 300), ('air', 1300), ('fuel', 1500)): add(t, 'MK %s effect %s 4/4 skill 2 -> 1 t %d' % (id_, k, t))
    add(500, 'MK %s wave Subs 2 units' % id_); add(2410, 'MK %s wave Yamato 6 units' % id_); add(END, 'MK %s won' % id_)
    base = time.mktime((2026, 12, 24, 12, 0, 0, 0, 0, -1)); G.append('[ 1.0 t1] autostart: frame time wrapped at 004C6E30 (speed %.2f, fixed 0): ok' % speed)
    for t in range(0, END + 1):
        w = base + real; stamp = time.strftime('%Y-%m-%d %H:%M:%S', time.localtime(w)) + ',%03d INFO [lua] ' % (w % 1 * 1000); n = max([k for k, x in st.items() if x <= t])
        if t % 10 == 0:
            E.append(stamp + 'OKT t %d game %.1f stage %d own 10 0 6 1 foe %d 2 %d 5 known 3 left 2 hull 95 60 sel Fletcher ticks 20' % (t, t + 0.6, n, 20 - n, 12 if n == 5 else 0)); G.append('[ %.1f t1] MISSION played %.1f s game time, %d frames, %.1f s real, 60.0 frames/s' % (real, t, fr, real))
        E += [stamp + s for s in ev.get(t, [])]; real += 1 / f(t) / speed; fr = int(real * 60)
    return E, G


def plants():
    D = json.load(open(os.path.join(HERE, 'okin_pace.json'), encoding='utf-8')); D = json.loads(json.dumps(D)); bad = 0
    for s, m in zip(D['stages'], (8, 5.5, 10, 4.5, 10)): s['planned_min'] = m
    D.update(total_min=38, total_tol=0.3, ms_mean_max=20, ms_worst10_max=30)
    def sub_(a, b, n=0): return lambda E, G: ([re.sub(a, b, l, count=n) for l in E], G)
    def drop(a): return lambda E, G: ([l for l in E if not re.search(a, l)], G)
    def put(a, *s): return lambda E, G: ([y for l in E for y in ([l] + [l[:l.index('] ') + 2] + x for x in s] if re.search(a, l) else [l])], G)
    def slow(E, G):                                                     # near the peak every frame takes twice as long
        out, extra, last = [], 0.0, 0.0
        for l in G:
            m = re.search(r'played ([\d.]+) s game time, (\d+) frames, ([\d.]+) s real', l)
            if m and float(m[1]) >= 2380: r_ = float(m[3]); extra += r_ - last; last = r_; l = l.replace('%s s real' % m[3], '%.1f s real' % (r_ + extra))
            elif m: last = float(m[3])
            out.append(l)
        return E, out
    def flat(E, G):                                                      # the lines say x4, the clock does not run faster
        return E, [re.sub(r'played ([\d.]+) s game time, (\d+) frames, ([\d.]+) s real', lambda m: 'played %s s game time, %d frames, %s s real' % (m[1], float(m[1]) * 60, m[1]), l) for l in G]
    def fast(E, G): return fake(speed=1, comp=False)
    same = lambda E, G: (E, G)
    id_ = 'MK ww2_okinawa '
    cases = [('clean flight', 'win', same, None), ('clean flight, mode help with a forced deed', 'help', put('t 700 game', 'OKT FORCED kill Fort1 (stage 3)'), None),
             ('Lua error after the end', 'win', put('won', 'attempt to index a nil value'), None),
             ('Lua error in play', 'win', put('t 700 game', '[string "x.lua"]:9: attempt to index a nil value'), 'R1'), ('MK ERROR', 'win', put('t 700 game', id_ + 'ERROR tick: x'), 'R1'), ('no init line', 'win', drop('init 5'), 'R2 R3 R8 R9'),
             ('crash', 'win', lambda E, G: ([l for l in E if 'won' not in l], G + ['[ 1 t1] STOP: UnhandledExceptionFilter: code C0000005']), 'R2 R3'),
             ('a STOP after the test ended the process', 'soak', lambda E, G: (E, G + ['[ 9 t1] QUIT: code 98, asked from outside (SIGTERM)', '[ 9 t2] STOP: host code touched 0x5ee540010 at 0x70a78b4d']), None),
             ('a STOP before the test ended the process', 'soak', lambda E, G: ([l for l in E if ' won' not in l], G + ['[ 9 t2] STOP: host code touched 0x5ee540010 at 0x70a78b4d', '[ 9 t1] QUIT: code 98, asked from outside (SIGTERM)']), 'R2'),
             ('never won', 'win', drop(' won'), 'R3'), ('lost in a win flight', 'win', sub_(' won$', ' lost'), 'R3'), ('won in a loss flight', 'loss', same, 'R3'), ('a stage left out', 'win', drop('stage 3 start'), 'R4 R5'),
             ('a stage far too long', 'win', 'long', 'R5'), ('no native', 'win', lambda E, G: put('stage 2 start', id_ + 'timecomp none t 480')(*fake(comp=False)), 'R5 R6'),
             ('quiet stage never compressed', 'win', fast, 'R5 R6'), ('compressed in battle', 'win', lambda E, G: put('t 1200 game', id_ + 'timecomp x4 on calm t 1200')(E, G), 'R5 R6'), ('native without effect', 'win', flat, 'R6'),
             ('contact without x1', 'win', lambda E, G: sub_('timecomp x1 off contact t 900', 'timecomp x1 off contact t 925')(E, G), 'R7'), ('the runtime sees the enemy late', 'win', put('t 850 game', 'OKT near Fletcher I-Boat 1 8000 x4 t 851'), 'R7'),
             ('checkpoint missing', 'win', drop('checkpoint 3 saved'), 'R8'), ('checkpoint in the wrong stage', 'win', sub_('checkpoint 2 saved stage 3', 'checkpoint 2 saved stage 2'), 'R8'), ('effect missing', 'win', drop('effect fuel'), 'R9'), ('effect in a flight without', 'noeffect', same, 'R9'),
             ('forced in fair play', 'win', put('t 700 game', 'OKT FORCED kill Fort1 (stage 3)'), 'R10'), ('slow frames at the peak', 'win', slow, 'R11'),
             ('a fleet goes round in a circle', 'win', lambda E, G: put('t 700 game', 'OKT pos Tennessee -8980 -7752 2.0m/s of 4.6/10.8 moveonpath t 700')(*put('t 900 game', 'OKT pos Hornet 1 2 0.0m/s of 0/16.8 stop Tennessee -11511 -8346 8.4m/s of 8.4/10.8 moveonpath t 900')(E, G)), 'R13'),
             ('a fleet on its way', 'win', lambda E, G: put('t 700 game', 'OKT pos Tennessee -11500 -8300 8.4m/s of 8.4/10.8 moveonpath t 700')(*put('t 900 game', 'OKT pos Tennessee -8700 -4600 5.4m/s of 5.4/10.8 moveonpath t 900')(E, G)), None)]
    sys.stdout.flush()
    def write(d, E, G): os.makedirs(d); open(d + '/engine.log', 'w', encoding='latin-1').write('\n'.join(E) + '\n'); open(d + '/guest64.log', 'w', encoding='latin-1').write('\n'.join(G) + '\n')
    def say(n, got, want, txt): 
        ok = got == (want.split() if want else []); print('%s %-46s -> %s%s' % ('ok  ' if ok else 'FAIL', n, ' '.join(got) or 'PASS', '' if ok else '  (want %s) %s' % (want or 'PASS', txt))); return not ok
    for n, mode, f, want in cases:
        with tempfile.TemporaryDirectory() as d:
            DD = D
            if f == 'long': DD = json.loads(json.dumps(D)); DD['stages'][2]['planned_min'] = 5; DD['total_min'] = None; f = same
            write(d + '/run', *f(*fake())); r = parse(d + '/run'); b, _, tb = judge(r, DD, mode); got = sorted({x.split()[0] for x in b}); svg(r, tb, d + '/p.svg'); bad += say(n, got, want, b)
    with tempfile.TemporaryDirectory() as d:                              # the same flights as Linux writes them: the scripts' lines in guest64.log
        for n, f, want in (('clean flight, Linux log', same, None), ('losses while the world is taken down, Linux log', put('won', 'MISSION RESULT WW2OKIN: x', 'OKT lost own Bush Destroyer t 3000'), 'none lost'), ('Lua error in play, Linux log', put('t 700 game', 'attempt to index a nil value'), 'R1'), ('Lua error in engine.log only, Linux log', same, 'R1 ')):
            E, G = f(*fake()); q = d + '/' + (want or 'ok').replace(' ', '_'); t0 = lines(E[0])[0][0]; X = [(float(re.match(r'\[\s*([\d.]+)', l)[1]), l) for l in G] + [(w - t0, '[%10.3f t7] lua: %s' % (w - t0, s)) for w, s in lines('\n'.join(E))]
            write(q, ['2026-12-24 12:00:00,000 INFO [engine] Loading scene x'] + (['2026-12-24 12:05:00,000 INFO [lua] stack traceback:'] if want == 'R1 ' else []), [l for _, l in sorted(X, key=lambda x: x[0])]); b, _, tb = judge(parse(q), D, 'win')
            if want == 'none lost': want = None; b += ['LOST %s' % s['lost'] for s in tb if s['lost'][0]]
            bad += say(n, sorted({x.split()[0] for x in b}), want, b)
    A, G = fake(); cut = next(i for i, l in enumerate(A) if 't 1100 game' in l); A = A[:cut]; B0, G2 = fake(); i = next(i for i, l in enumerate(B0) if 'checkpoint 2 saved' in l); st = B0[i][:B0[i].index('] ') + 2]
    B = [st + 'MK ww2_okinawa init 5 stages', st + 'MK ww2_okinawa checkpoint 2 loaded stage 3 t 1080', st + 'MK ww2_okinawa effect aa 4/4 skill 1 t 1080'] + B0[i + 1:]
    for n, g, want in (('checkpoint loaded, goes on', lambda B: B, None), ('second start did not load', lambda B: [l for l in B if ' loaded ' not in l], 'R8'), ('goes on in stage 1', lambda B: [l.replace('stage 3 start', 'stage 1 start') for l in B], 'R8'),
                       ('clock starts again', lambda B: [l.replace('loaded stage 3 t 1080', 'loaded stage 3 t 3') for l in B], 'R8'), ('effect lost by the load', lambda B: [l for l in B if 'effect aa' not in l], 'R8'), ('a ship not put back', lambda B: B[:3] + [st + 'MK ww2_okinawa restored 9 ships, 0 removed, 1 not possible, 0 buildings t 1080'] + B[3:], 'R8'), ('stops after the load', lambda B: B[:12], 'R8'),
                       ('Lua error after the load', lambda B: B[:40] + [st + 'attempt to call a nil value'] + B[40:], 'R1')):
        with tempfile.TemporaryDirectory() as d:
            write(d + '/run', A, G); write(d + '/run2', g(B), G2); b, _, _ = judge(parse(d + '/run'), D, 'ckpt', parse(d + '/run2')); bad += say('ckpt: ' + n, sorted({x.split()[0] for x in b}), want, b)
    sys.path.insert(0, os.path.join(HERE, 'fly')); import stage_tar
    HOLD = 'OKT holds %s party %s player 0 t 0'
    for n, s, want in (('the player holds his ship at the start', HOLD % ('Icarus', 0), None), ('the player holds nothing at the start', HOLD % ('none', '-'), 'R14'), ('the player holds a ship of the enemy', HOLD % ('S-Boot 1', 1), 'R14'), ('no line says what he holds', None, 'R14')):
        with tempfile.TemporaryDirectory() as d:
            E, G = fake(); write(d + '/run', *(put('OKT start', s)(E, G) if s else (E, G))); b, _, _ = judge(parse(d + '/run'), dict(D, holds=True), 'win'); bad += say(n, sorted({x.split()[0] for x in b}), want, b)
    for n, side, want in (('scene: Player1 Allied', 'Allied', None), ('scene: Player1 Japanese, Allied mission', 'Japanese', 'R12')):
        with tempfile.TemporaryDirectory() as d:
            w = stage_tar.player1('"Players" {\r\n "Player1" {\r\n Party = E Party : %s ;' % side); open(d + '/stage.txt', 'w').write('x\n' + ('' if w == 'Allied' else 'SCENE PARTY %s\n' % w)); b = scene(d); bad += say(n, [x.split()[0] for x in b], want, b)
    for n, conf, a, b, want in (('level: hard asked, hard flown', 'DIFF=2', 'OKIN start difficulty 2 checkpoint nil', None, None), ('level: none asked', 'DIFF=', 'OKIN start difficulty 1 checkpoint nil', None, None), ('level: hard asked, normal flown', 'DIFF=2', 'OKIN start difficulty 1 checkpoint nil', None, 'R15'),
                                ('level: no line of it', 'DIFF=0', 'x', None, 'R15'), ('level: another one after the load', 'DIFF=2', 'OKIN start difficulty 2 checkpoint nil', 'OKIN start difficulty 0 checkpoint 1', 'R15')):
        with tempfile.TemporaryDirectory() as d:
            open(d + '/flight.conf', 'w').write('ID=X\n%s\n' % conf)
            for s, t in (('run', a), ('run2', b)):
                if t: write(d + '/' + s, [t], [])
            x = level(d); bad += say(n, [y.split()[0] for y in x], want, x)
    print('JUDGE PLANTS %s' % ('FAIL %d' % bad if bad else 'PASS (%d cases)' % (len(cases) + 23))); return 1 if bad else 0


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter); ap.add_argument('dir', nargs='?'); ap.add_argument('--mode', default='win'); ap.add_argument('--design', default=os.path.join(HERE, 'okin_pace.json')); ap.add_argument('--log-id')
    ap.add_argument('--no-svg', action='store_true'); ap.add_argument('--plant', action='store_true'); ap.add_argument('--compare', nargs=2); a = ap.parse_args()
    if a.plant: return plants()
    if a.compare: return compare(*a.compare)
    if not a.dir: ap.print_help(); return 2
    if a.mode.startswith('kit:'): a.mode = {'win': 'help', 'loss': 'loss', 'soak': 'soak', 'careful': 'win', 'average': 'none', 'careless': 'none'}[a.mode[4:]]     # the kit's win removes what is left over; the bots play fair: only the careful one must win
    style = a.mode if a.mode in STYLES else ''; a.mode = STYLES.get(a.mode, a.mode)   # the players of a mission with its own tail (dunkirk)
    if style: print('player: %s, judged as mode %s' % (style, a.mode))
    d = a.dir.rstrip('/\\'); r = parse(sub(d, 'run'), a.log_id); D = json.load(open(a.design, encoding='utf-8'))
    if r['id'] != D.get('log_id'):                                                    # another mission: its own design file beside this one, if there is one
        D = next((x for x in (json.load(open(p, encoding='utf-8')) for p in sorted(glob.glob(os.path.join(HERE, '*_pace.json')))) if x.get('log_id') == r['id']), None)
    r2 = parse(d + '/run2', r['id']) if a.mode == 'ckpt' and os.path.isdir(d + '/run2') else None
    bad, note, tb = judge(r, D, a.mode, r2); bad += scene(d) + level(d); show(r, tb, r2)
    if D is None: note.append('no design file for %s: times, checkpoints and effects not judged' % r['id'])
    if not a.no_svg and tb: svg(r, tb, d + '/pace.svg')
    json.dump(dict(id=r['id'], mode=a.mode, stages=tb, peak=r.get('peak'), comp=r['comp'], checkpoints=r['ck'], effects=r['fx'], forced=r['forced'], end=r['end'], bad=bad, note=note), open(d + '/pace.json', 'w'), indent=1)
    print('PACE %s %s %s | %s%s' % (r['id'], a.mode, 'FAIL' if bad else 'PASS', '; '.join(bad) or 'no rule broken', ' | notes: ' + '; '.join(dict.fromkeys(note)) if note else '')); return 1 if bad else 0


if __name__ == '__main__': sys.exit(main())
