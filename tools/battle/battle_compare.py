"""battle_compare.py - battle flights before / after (battle_lx.sh): is a difference real, or only the spread of the repeats?
  battle_compare.py table DIR TAG                 one build: the numbers of every flight, mean and spread per mission, the smallest difference that would count
  battle_compare.py compare DIR TAG_BEFORE TAG_AFTER [TAG_COUNTER]     both builds, a verdict per mission and one for all
                                                  TAG_COUNTER = twin of "before" (same game, right counter): its flights are more repeats of "before";
                                                  groundings, land contacts and collisions come only from them (one flight is enough)
  battle_compare.py --selftest                    planted cases, each must get its verdict
Run folders: DIR/bt_<TAG>_<MISSION>_r<N>/ with guest64.log, out.txt, cpu.tsv.

A difference of a number counts only when all three hold: the repeats of the two builds do not overlap, the means differ by at least the number's own least step
(KEYS), and by 4 times its standard error (ONE). 3 to 4 times in the bad direction is SUSPECT: no proof and no pass, fly more repeats of that mission. Two or three repeats of one mission say little about its scatter, so the scatter used is never below the usual one of that
number over ALL missions of both builds (scatter(): variance / mean for counts, relative for time and processor time). Else it is "no difference shown" (which is not "the same"); from where on a
difference would be seen is printed by "table".
Worse:  won in every repeat before and in none after, lost earlier than before (time to the loss), more flights that stopped with a fault, more groundings / land contacts / ship collisions,
        more ships lost by the player's side, more processor time. Better: the other way round.
Only told, no verdict: battle time, planes, the enemy's losses (both sides have the same computer: what one gains the other loses).
ALL MISSIONS adds the missions up: small differences of the same sign in every mission are seen there (sum of the differences against its own scatter, 3.5 sigma = SUM).
Old counter: builds linked before 25.12 04:23 (OLD) counted groundings and collisions with hulls twice too long and every keel at 6 m. Their figures are shown by
"table" but never compared with those of another build: "watch" is held against its twin "watch2" (the same game, right counter).
Exit 0 = no mission worse, 1 = at least one worse, 2 = data missing (a flight without its BT END line and without a fault, too few repeats), 3 = suspect. Only 0 is a pass."""
import glob, math, os, re, statistics as st, sys

SIDE = re.compile(r'BT SIDE (\d+) ([JA]) alive (\S+) seen (\S+) lost (\S+) planes_up (\d+) planes_seen (\d+) planes_lost (\d+) squads_lost (\d+) land_lost (\d+) gone (\d+)')
END = re.compile(r'BT END (\d+) result (won|lost|time) ?(\S*)')
START = re.compile(r't(\d+)\] lua: BT START mission (.*?)(?: party ([JA]))? run ')   # a mission's name may have blanks
STAT = re.compile(r'HELM STAT t (\d+) ships (\d+) groundings (\d+) land (\d+) bowdown (\d+)([^\n]*)')
FAULT = re.compile(r'STOP: [^\n]{0,120}|guest fault [^\n]{0,120}')
PLAYED = re.compile(r'\[ *([\d.]+) t\d+\] MISSION played ([\d.]+) s game time, (\d+) frames')
# key, title, +1 = more is worse / 0 = only told, least step that counts
KEYS = [('own_lost', "player's ships lost", 1, 1.0), ('foe_lost', 'enemy ships lost', 0, 1.0), ('own_planes', "player's planes lost", 0, 5.0), ('foe_planes', 'enemy planes lost', 0, 5.0),
        ('time', 'battle time s', 0, 60.0), ('ground', 'groundings', 1, 1.0), ('land', 'land contacts', 1, 1.0), ('hits', 'ship collisions', 1, 1.0),
        ('cpu', 'main thread ms a step', 1, 0.10)]
LEAST = {k: l for k, _, _, l in KEYS}


OLD = ('base', 'watch', 'fix', 'fix2')
COUNTED = ('ground', 'land', 'hits')
ALIKE = 1.5              # processor time a step is judged only when the mean server load of both sides differs by less than this factor
ONE, SUM = 4.0, 3.5      # by dice alone (2 repeats, 6 missions, counts that scatter twice as much as pure chance) a set is then called worse in about 1 of 20 cases


def text(p):
    try: return open(p, encoding='latin-1').read()
    except OSError: return ''


def classes(s): return {k: int(n) for k, n in re.findall(r'([A-Z]{2})(\d+)', s)}


def cpu(d, log, tid, t_end):
    """main thread: processor ms for one 0.05 s step of the battle and for one picture, from 60 s to 600 s of the battle: there the fleets of both builds are still
    much alike; later the cost follows who is still afloat"""
    S = []
    for l in text(d + '/cpu.tsv').splitlines():
        for x in l.split('\t')[2:]:
            if x.split(':')[0] == tid: S.append((float(l.split('\t')[0]), float(x.rsplit(':', 1)[1])))
    P = [(float(a), float(g), int(f)) for a, g, f in PLAYED.findall(log)]
    P = [p for p in P if 60 <= p[1] <= min(600, t_end) and S and S[0][0] <= p[0] <= S[-1][0]]      # the log's clock starts with the process, as the sampler's
    if len(P) < 2: return None, None

    def at(x):
        for (a, u), (b, v) in zip(S, S[1:]):
            if a <= x <= b: return u + (v - u) * (x - a) / (b - a)
    used, game, frames = at(P[-1][0]) - at(P[0][0]), P[-1][1] - P[0][1], P[-1][2] - P[0][2]
    return (1000 * used / (game / 0.05), 1000 * used / frames) if game > 100 and frames else (None, None)


def read(d):
    """one flight -> dict; state: ok | fault | noend"""
    log = text(d + '/guest64.log'); r = {'dir': os.path.basename(d.rstrip('/\\')), 'why': ''}
    end, start = END.search(log), START.search(log); fault = FAULT.search(log[:end.start()] if end else log + text(d + '/out.txt'))
    r['party'] = start[3] if start else None; r['luaerr'] = log.count('lua: BT ERROR')
    if fault: r['state'], r['why'] = 'fault', fault[0]; return r
    r['state'] = 'noend'
    if not start: r['why'] = 'no BT START line'; return r
    if not end: r['why'] = 'no BT END line'; return r
    last = {m[2]: m for m in SIDE.finditer(log)}; stat = [m for m in STAT.finditer(log) if int(m[1]) <= int(end[1]) + 90]
    if set(last) != {'J', 'A'}: r['why'] = 'no BT SIDE lines of both sides'; return r
    if not stat: r['why'] = 'no HELM STAT line ([helm] stat=1 missing)'; return r
    r['state'] = 'ok'; r['time'] = int(end[1]); r['result'] = end[2]; r['text'] = end[3]
    for s, m in last.items():
        k = 'own' if s == (r['party'] or 'J') else 'foe'; r[k + '_cls'] = classes(m[5]); r[k + '_seen'] = classes(m[4]); r[k + '_lost'] = sum(r[k + '_cls'].values()); r[k + '_planes'] = int(m[8])
    r['ground'], r['land'] = int(stat[-1][3]), int(stat[-1][4]); h = re.search(r' hits (\d+)', stat[-1][6]); r['hits'] = int(h[1]) if h else None
    r['cpu'], r['frame'] = cpu(d, log, start[1], r['time'])
    x = [float(l.split('\t')[1]) for l in text(d + '/load.tsv').splitlines() if l.count('\t')]; r['load'] = st.mean(x) if x else None
    b = re.search(r'^build (\w+)', text(d + '/what.txt'), re.M); r['build'] = b[1] if b else None
    return r


def runs(root, tag):
    out = {}
    for d in sorted(glob.glob(os.path.join(root, 'bt_%s_*_r*' % tag))):
        m = re.fullmatch(r'bt_%s_([A-Z0-9]+)_r(\d+)' % re.escape(tag), os.path.basename(d))
        if m: out.setdefault(m[1], []).append(read(d))
    return out


def vals(R, k): return [r[k] for r in R if r['state'] == 'ok' and r.get(k) is not None]
def spread(v): return max(v) - min(v)
def num(x, k): return ('%.2f' if k == 'cpu' else '%.0f' if k == 'time' else '%.1f') % x
def cell(v, k): return '-' if not v else '%s (%s)' % (num(st.mean(v), k), ' '.join(num(x, k) if k == 'cpu' else '%g' % x for x in v))


def scatter(*sets):
    """per number: the usual variance over all missions given: variance / mean for counts (at least 0.25), / mean squared for time and processor time (at least 1 %)"""
    out = {}
    for k, _, _, _ in KEYS:
        rel = k in ('time', 'cpu'); v = m = 0.0
        for T in sets:
            for R in T.values():
                x = vals(R, k)
                if len(x) > 1: v += st.variance(x) * (len(x) - 1); m += st.mean(x) ** (2 if rel else 1) * (len(x) - 1)
        out[k] = max(v / m if m else 0.0, 0.0001 if rel else 0.25)
    return out


def error(a, b, k, usual):
    """standard error of the difference of the means of a and b"""
    mean = st.mean(a + b); own = (sum((x - st.mean(a)) ** 2 for x in a) + sum((x - st.mean(b)) ** 2 for x in b)) / max(1, len(a) + len(b) - 2)
    return math.sqrt(max(own, usual[k] * (mean ** 2 if k in ('time', 'cpu') else mean), (LEAST[k] / 4) ** 2) * (1 / len(a) + 1 / len(b)))


def comparable(a, b, k): return len(b) > 1 and (len(a) > 1 or k in COUNTED and len(a) == 1)   # one flight with the right counter is enough before, never after


def differs(a, b, k, usual):
    """how many standard errors apart, 0 = the repeats overlap or the step is too small"""
    d = abs(st.mean(a) - st.mean(b)) if comparable(a, b, k) else 0.0
    return d / error(a, b, k, usual) if d >= LEAST[k] and (min(a) > max(b) or min(b) > max(a)) else 0.0


def lost_text(R, side):
    ok = [r for r in R if r['state'] == 'ok']; t = {}
    for r in ok:
        for c, x in r[side + '_cls'].items(): t[c] = t.get(c, 0) + x
    return ' '.join('%s %.1f' % (c, x / len(ok)) for c, x in t.items()) or '-'


def judge(A, B, usual):
    """-> verdict, worse, maybe worse, better, told, missing, lines"""
    worse, maybe, better, told, miss, lines = [], [], [], [], [], []
    for name, R in (('before', A), ('after', B)):
        for r in R:
            if r['state'] == 'noend': miss.append('%s: %s' % (r['dir'], r['why']))
            if r['luaerr']: miss.append('%s: the counting script had an error' % r['dir'])
        if sum(r['state'] != 'noend' for r in R) < 2: miss.append('%s: fewer than 2 flights' % name)
    F = [[r['why'] for r in R if r['state'] == 'fault'] for R in (A, B)]
    said = 'stopped with a fault: %d of %d flights before, %d of %d after' % (len(F[0]), len(A), len(F[1]), len(B))
    if len(F[1]) / len(B) > len(F[0]) / len(A): worse.append(said + ': ' + F[1][0])
    elif len(F[1]) / len(B) < len(F[0]) / len(A): better.append(said)
    ra, rb = [[r['result'] for r in R if r['state'] == 'ok'] for R in (A, B)]
    if len(ra) > 1 and len(rb) > 1:
        if set(ra) == {'won'} and 'won' not in rb: worse.append('won before, now %s' % '/'.join(rb))
        elif set(rb) == {'won'} and 'won' not in ra: better.append('now won, before %s' % '/'.join(ra))
        elif set(ra) != set(rb): told.append('results %s -> %s' % ('/'.join(ra), '/'.join(rb)))
        ta, tb = [sorted({r['text'] for r in R if r['state'] == 'ok'}) for R in (A, B)]
        if ta != tb: told.append('other ending: %s -> %s' % ('/'.join(ta), '/'.join(tb)))
    lost = ra + rb and 'won' not in ra + rb and 'lost' in rb                  # both lose: a loss that comes earlier is worse, and fewer ships lost by then is no gain
    ends_early = lost and differs(vals(A, 'time'), vals(B, 'time'), 'time', usual) >= 3 and st.mean(vals(B, 'time')) < st.mean(vals(A, 'time'))
    la, lb = vals(A, 'load'), vals(B, 'load'); far = bool(la and lb) and max(st.mean(la), st.mean(lb)) > ALIKE * min(st.mean(la), st.mean(lb))
    for k, title, sign, _ in KEYS:
        a, b = vals(A, k), vals(B, k)
        if k == 'cpu' and a and b and far: lines.append('  %-24s %-32s %-32s not judged: server load %.0f against %.0f' % (title, cell(a, k), cell(b, k), st.mean(la), st.mean(lb))); continue
        if k in ('hits', 'cpu') and bool(a) != bool(b) and not (k == 'hits' and any(r.get('old') for r in A + B)): miss.append('%s: only one of the two builds has numbers' % title)
        if k in COUNTED and not (a and b) and any(r.get('old') for r in A + B): lines.append('  %-24s not compared: old counter' % title); continue
        if not a and not b: lines.append('  %-24s no data in both' % title); continue
        w = 'no difference shown'
        z = differs(a, b, k, usual)
        if 3 <= z < ONE:
            up = st.mean(b) > st.mean(a); w = 'maybe %s (%.1f sigma)' % ('more' if up else 'less', z); (maybe if sign and up or k == 'time' and ends_early else told).append('%s %s -> %s, %s' % (title, num(st.mean(a), k), num(st.mean(b), k), w))
        if z >= ONE:
            up = st.mean(b) > st.mean(a); s = '%s %s -> %s' % (title, num(st.mean(a), k), num(st.mean(b), k)); w = ('worse' if up else 'better') if sign else 'more' if up else 'less'
            if k == 'time' and ends_early: w = 'worse: lost earlier'; worse.append('lost earlier, %s' % s)
            elif k == 'own_lost' and ends_early and not up: w = 'less, but the battle was shorter'; told.append('%s, but the battle was shorter' % s)
            else: (told if not sign else worse if up else better).append(s)
        lines.append('  %-24s %-32s %-32s %s' % (title, cell(a, k), cell(b, k), w))
    return 'WORSE' if worse else 'NO DATA' if miss else 'SUSPECT' if maybe else 'BETTER' if better else 'NO DIFFERENCE SHOWN', worse, maybe, better, told, miss, lines


def pooled(BE, AF, usual):
    """all missions together: sum of the differences of the means against its standard error; needs SUM"""
    out = []
    for k, title, sign, _ in KEYS:
        if k == 'time': continue
        d = var = base = 0.0; n = 0
        for m in sorted(set(BE) & set(AF)):
            a, b = vals(BE[m], k), vals(AF[m], k)
            la, lb = vals(BE[m], 'load'), vals(AF[m], 'load')
            if not comparable(a, b, k) or k == 'cpu' and la and lb and max(st.mean(la), st.mean(lb)) > ALIKE * min(st.mean(la), st.mean(lb)): continue
            d += st.mean(b) - st.mean(a); base += st.mean(a); n += 1
            var += error(a, b, k, usual) ** 2
        if n > 1: out.append((title, sign, k, base, base + d, d / math.sqrt(var), n))
    return out


def recount(A, tag, C):
    """old counter: its three figures out. C = the flights of the twin build (the same game, right counter): they are repeats of "before" like any other"""
    for m, R in A.items():
        if tag in OLD:
            for r in R:
                r['old'] = True
                for k in COUNTED: r.pop(k, None)
        R += C.get(m, [])


def compare(root, ta, tb, tc=None):
    A, B = runs(root, ta), runs(root, tb); count = {}
    if tc in OLD: print('NO DATA: %s has the old counter itself' % tc); return 2
    recount(A, ta, runs(root, tc) if tc else {}); recount(B, tb, {}); usual = scatter(A, B)
    print('BATTLES %s -> %s: mean (every repeat)%s' % (ta, tb, '; before with the flights of its twin %s, groundings, land contacts and collisions only from those' % tc if tc else ''))
    for m in sorted(set(A) | set(B)):
        if m not in A or m not in B: print('%s: NO DATA, flown only with %s' % (m, ta if m in A else tb)); count['NO DATA'] = count.get('NO DATA', 0) + 1; continue
        v, worse, maybe, better, told, miss, lines = judge(A[m], B[m], usual); count[v] = count.get(v, 0) + 1
        print('%s: %s%s' % (m, v, ''.join(' | %s: %s' % (w, '; '.join(l)) for w, l in (('worse', worse), ('suspect', maybe), ('better', better), ('also', told), ('MISSING', miss)) if l)))
        res = lambda R: ' '.join('%s@%s' % (r.get('result', r['state']), r.get('time', '-')) for r in R)
        if any(r.get('build') or r.get('load') for r in A[m] + B[m]):
            for t, f in (('build', lambda r: r.get('build') or '-'), ('server load', lambda r: '%.0f' % r['load'] if r.get('load') else '-')): lines.append('  %-24s %-32s %-32s' % (t, ' '.join(map(f, A[m])), ' '.join(map(f, B[m]))))
        print('  %-24s %-32s %-32s' % ('result', res(A[m]), res(B[m]))); print('\n'.join(lines))
        for s, t in (('own', "player's lost by class"), ('foe', 'enemy lost by class')): print('  %-24s %-32s %-32s' % (t, lost_text(A[m], s), lost_text(B[m], s)))
    blind = [m for m in sorted(set(A) & set(B)) if not (vals(A[m], 'ground') and vals(B[m], 'ground'))]
    if blind: print('Groundings, land contacts and collisions NOT JUDGED in: %s' % ' '.join(blind))
    bad = []; doubt = []
    for title, sign, k, a, b, z, n in pooled(A, B, usual):
        w = 'no difference shown' if abs(z) < SUM else 'changed' if not sign else 'worse' if z > 0 else 'better'
        if w == 'worse': bad.append(title)
        elif sign and z >= 3: doubt.append(title); w = 'suspect'
        print('ALL MISSIONS (%d) %-24s %8s -> %8s  %+5.1f sigma: %s' % (n, title, num(a, k), num(b, k), z, w))
    code = 1 if count.get('WORSE') or bad else 2 if count.get('NO DATA') or not count else 3 if count.get('SUSPECT') or doubt else 0
    print('BATTLE %s: %s%s' % ({0: 'PASS', 1: 'FAIL', 2: 'NO DATA', 3: 'SUSPECT, fly more repeats'}[code], ', '.join('%d %s' % (n, v) for v, n in sorted(count.items())) or 'no flights', '; all missions together worse: ' + ', '.join(bad) if bad else '; all missions together suspect: ' + ', '.join(doubt) if doubt else ''))
    return code


def table(root, tag):
    T = runs(root, tag); bad = 0; usual = scatter(T)
    if not T: print('no runs bt_%s_* in %s' % (tag, root)); return 2
    sides = lambda r, s: '%d of %d (%s) planes %d' % (r[s + '_lost'], sum(r[s + '_seen'].values()), ' '.join(k + str(n) for k, n in r[s + '_cls'].items()) or '-', r[s + '_planes'])
    for m, R in sorted(T.items()):
        if tag in OLD and m == sorted(T)[0]: print('OLD COUNTER: groundings, land contacts and collisions of this build are too high, never compared')
        print('%s (player %s)' % (m, next((('Japanese' if r['party'] == 'J' else 'Allied') for r in R if r['party']), '?')))
        for r in R:
            if r['state'] != 'ok': print('  %s %s: %s' % (r['dir'], r['state'].upper(), r['why'])); bad += 1; continue
            print('  r%s %s at %d s | own lost %s | enemy lost %s | groundings %d land %d collisions %s | main thread %s ms a step, %s ms a picture%s' % (r['dir'].rsplit('_r', 1)[1], r['result'], r['time'], sides(r, 'own'), sides(r, 'foe'), r['ground'], r['land'],
                  '-' if r['hits'] is None else r['hits'], '-' if r['cpu'] is None else '%.2f' % r['cpu'], '-' if r['frame'] is None else '%.1f' % r['frame'], ' | %d ERRORS of the script' % r['luaerr'] if r['luaerr'] else ''))
        for k, title, _, _ in KEYS:
            v = vals(R, k)
            if len(v) > 1: print('    %-24s mean %8s  spread %7s  a change is seen from %s' % (title, num(st.mean(v), k), num(spread(v), k), num(max(ONE * error(v, v, k, usual), LEAST[k]), k)))
    return 2 if bad else 0


# ---- planted cases: written as real run folders, so the reader is tested too
def plant(root, tag, m, n, t=900, res='won', own=2, foe=4, planes=(6, 9), ground=1, land=0, hits=2, ms=7.0, end=True, fault='', stat=True, party='J', sides=True, load=None):
    d = os.path.join(root, 'bt_%s_%s_r%d' % (tag, m, n)); os.makedirs(d); other = 'A' if party == 'J' else 'J'
    side = lambda t, s, lost, pl: '[   10.000 t77] lua: BT SIDE %d %s alive DD5 seen DD9 lost %s planes_up 0 planes_seen 20 planes_lost %d squads_lost 1 land_lost 0 gone 0' % (t, s, 'DD%d' % lost if lost else '-', pl)
    L = ['[    9.000 t77] lua: BT START mission %s party %s run %d play 3600' % (m, party, n)] + ([side(0, party, 0, 0), side(0, other, 0, 0)] if sides else [])
    L += ['[%9.3f t77] MISSION played %.1f s game time, %d frames, 1 s real, 60.0 frames/s' % (10 + g / 12, g, g * 5) for g in range(10, t, 10)]
    if stat: L.append('[   10.000 t80] HELM STAT t %d ships 9 groundings %d land %d bowdown 0 guard turns 0 stops 0 law 0 otherside 0%s' % (t - 10, ground, land, '' if hits is None else ' hits %d' % hits))
    if fault: L.append('[   20.000 t77] ' + fault)
    if end: L += ([side(t, party, own, planes[0]), side(t, other, foe, planes[1])] if sides else []) + ['[   90.000 t77] lua: BT END %d result %s -' % (t, res)]
    with open(d + '/guest64.log', 'w') as f: f.write('\n'.join(L) + '\n')
    with open(d + '/cpu.tsv', 'w') as f: f.write(''.join('%.1f\t%.2f\t77:main:%.3f\t78:x:1.0\n' % (a, a, a * 240 * ms / 1000) for a in range(0, 200, 10)))   # 12 battle seconds a real second = 240 steps
    if load:
        with open(d + '/load.tsv', 'w') as f: f.write(''.join('%d\t%.1f\n' % (a, load) for a in range(0, 200, 10)))


def selftest():
    import contextlib, io, tempfile
    noise = [dict(own=2, foe=4, ground=1, hits=2, ms=7.0), dict(own=3, foe=5, ground=0, hits=3, ms=7.1, t=960), dict(own=2, foe=4, ground=1, hits=2, ms=6.95, t=870)]
    other = [dict(own=3, foe=4, ground=1, hits=3, ms=7.05), dict(own=2, foe=5, ground=1, hits=2, ms=7.0, t=930), dict(own=2, foe=5, ground=0, hits=3, ms=7.1, t=880)]
    each = lambda **k: [dict(n, **k) for n in other]
    one = lambda **k: other[:2] + [dict(other[2], **k)]
    C = [('same battles, other dice', other, 0, 'NO DIFFERENCE SHOWN'), ('losses of the player 2.3 -> 4.7', [dict(n, own=2 * n['own']) for n in other], 3, "suspect: player's ships lost"), ('a crash in one flight', one(fault='STOP: guest fault at 00401000', end=False), 1, 'worse: stopped with a fault'),
         ('no end line in one flight', one(end=False), 2, 'no BT END line'), ('groundings +4 in every flight', each(ground=5), 1, 'worse: groundings'), ('collisions 2-3 -> 9', each(hits=9), 1, 'worse: ship collisions'),
         ('land contacts 0 -> 2', each(land=2), 1, 'worse: land contacts'), ('won -> lost', each(res='lost'), 1, 'won before'), ('main thread +20 %', each(ms=8.5), 1, 'worse: main thread'), ('one bad flight is no proof', one(ground=4), 0, 'NO DIFFERENCE SHOWN'),
         ('no HELM STAT line', one(stat=False), 2, 'HELM STAT'), ('no SIDE lines', one(sides=False), 2, 'BT SIDE'), ('after build does not count collisions', each(hits=None), 2, 'only one of the two builds'), ('only one flight after', other[:1], 2, 'fewer than 2'),
         ('no flights after', [], 2, 'flown only with'), ('groundings gone', [dict(n, ground=0) for n in other], 0, 'BETTER'), ('Allied player: his losses doubled', [dict(n, own=9, party='A') for n in other], 1, "worse: player's ships lost")]
    bad = 0

    def case(name, before, after, want, word, missions=1, tags=('b', 'a'), counter=None):
        with tempfile.TemporaryDirectory() as t:
            for q in range(missions):
                for tag, R in zip(tags + ('watch2',), (before, after, counter or [])):
                    for i, n in enumerate(R): plant(t, tag, 'M%d' % q, i + 1, **n)
            o = io.StringIO()
            with contextlib.redirect_stdout(o): code = compare(t, *tags, *(['watch2'] if counter else []))
        ok = code == want and word in o.getvalue(); print('%s %-40s exit %d (want %d)%s' % ('ok  ' if ok else 'FAIL', name, code, want, '' if ok else '\n' + o.getvalue())); return not ok
    for name, after, want, word in C:
        p = after[0].get('party', 'J') if after else 'J'; b = [dict(n, party=p) for n in noise]
        if name == 'groundings gone': b = [dict(n, ground=4) for n in noise]
        bad += case(name, b, after, want, word)
    # one ship more lost in every one of six missions: no single mission shows it, the sum does; other dice in six missions: nothing
    bad += case('a little worse in all six missions', noise, [dict(n, own=n['own'] + 1) for n in noise], 1, "all missions together worse: player's ships lost", 6)
    bad += case('losses of the player 10 -> 20', [dict(n, own=8 + n['own']) for n in noise], [dict(n, own=16 + 2 * n['own']) for n in other], 1, "worse: player's ships lost")
    bad += case('two repeats, other dice', noise[:2], other[:2], 0, 'NO DIFFERENCE SHOWN', 6)
    bad += case('two repeats, losses 10 -> 20', [dict(n, own=8 + n['own']) for n in noise[:2]], [dict(n, own=16 + 2 * n['own']) for n in other[:2]], 1, "worse: player's ships lost", 6)
    bad += case('six missions, other dice', noise, other, 0, 'BATTLE PASS', 6)
    # WW2SAVO on bin_m1: lost at 1508 s with 2 ships instead of at 2403 s with 4: that is no gain
    late = [dict(n, res='lost', t=2403, own=4) for n in noise[:2]]
    bad += case('lost earlier with fewer ships lost', late, [dict(n, res='lost', t=1508, own=1) for n in noise[:2]], 1, 'worse: lost earlier')
    # the old counter: 40 collisions before, 3 after is no gain; the twin build's flight (2) is what counts, and against it 30 after is worse
    old = [dict(n, hits=40, ground=30) for n in noise[:2]]
    bad += case('old counter is no gain', old, other[:2], 0, 'not compared: old counter', 1, ('watch', 'm1'))
    bad += case('old counter, twin build: the same', old, other[:2], 0, 'NO DIFFERENCE SHOWN', 1, ('watch', 'm1'), noise[:1])
    bad += case('old counter, twin build: collisions 2 -> 30', old, [dict(n, hits=30) for n in other[:2]], 1, 'worse: ship collisions', 1, ('watch', 'm1'), noise[:1])
    bad += case('one flight after is no verdict on collisions', old, [dict(n, hits=30) for n in other[:1]], 2, 'fewer than 2 flights', 1, ('watch', 'm1'), noise[:2])
    slow = lambda x: [dict(n, ms=8.5, load=x) for n in other]
    bad += case('main thread +20 %, load 100 and 700', [dict(n, load=100) for n in noise], slow(700), 0, 'not judged: server load', 6)
    bad += case('main thread +20 %, load 100 and 120', [dict(n, load=100) for n in noise], slow(120), 1, 'worse: main thread')
    print('SELFTEST %s' % ('PASS' if not bad else 'FAIL %d' % bad)); return 1 if bad else 0


def main(a):
    if a == ['--selftest']: return selftest()
    if len(a) == 3 and a[0] == 'table': return table(a[1], a[2])
    if len(a) in (4, 5) and a[0] == 'compare': return compare(*a[1:])
    print(__doc__); return 2


if __name__ == '__main__': sys.exit(main(sys.argv[1:]))
