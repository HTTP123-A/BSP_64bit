"""msl_judge.py guest64.log [engine.log (Windows)] [--game DIR] [--expect orders|crew|arm|deck|none]   |   msl_judge.py --plants
Reads what the player's missiles did and says for each rule PASS, FAULT or NOT MEASURED (never a pass).
  TARGET  the missile after the player's press flies at the ordered target and ends on it; a target it cannot hit gets no missile and a line for the player
  HIT     each missile he fired at a target it can hit bursts ON that target (HIT_M of its middle); counted, "hits N of M"
  HELD    while weapon 5 or 6 is chosen on his ship no missile leaves it without his press (the crew's shots)
  SAM     no SAM is launched at, or flown at, a ship / boat / submarine
  ARM     the direction the missile leaves in = the direction of the launcher's arm, within ARM_DEG (needs the line "MSL arm sID: yaw Y pitch P", see below)
  RATE    from a shot of the turning launcher to its next one: SM-1 10 s, Harpoon 22 s, at most 1.5 s less
  GROUND  no place of a missile's path lies under the ground (needs "MSLX pos" lines and the game's height map)
Lines read: "weapon groups: fire group G type V launcher .. target ..", "MSL shot sID: ..", "MSL <name> sID end: ..", "AUTO <ship> plan ..", "INPUT mark MSLX fire <stage>",
and MSLX lines of msl_tail.lua. The arm line is what the NEW program has to write at the launch of a missile from a turning launcher:
  MSL arm sID: yaw Y pitch P        degrees from the ship's bow, clockwise, and above the deck, of the rail as it is DRAWN at that moment
exit 0 all measured and passed, 1 a fault, 3 no fault but something the --expect needs (or everything) is not measured."""
import math, os, re, sys
SAM = {973}; ANTISHIP = {970, 972}; SURFACE = {'ship', 'sub'}
ARM_DEG = 6.0; UNDER = 5.0; NEAR = 25.0; HIT_M = dict(ship=130.0, sub=130.0, plane=80.0); JOIN = (0.4, 2.5); ARM_JOIN = 7.0; CYCLE = {973: 10.0, 970: 22.0}
F = r'(-?[\d.]+)'


class Log:
    def __init__(self, lines):
        self.kind, self.name, self.squad = {}, {}, {}
        self.orders, self.fires, self.marks, self.shots, self.arm, self.pos, self.errors, self.held, self.told, self.chosen, self.hp = [], [], [], {}, {}, {}, [], 0, [], [], {}
        self.player = None; self.has = {}; self.rail = {}
        for n, l in enumerate(lines, 1):
            m = re.match(r'\[\s*([\d.]+) t\d+\] ?(.*)', l); s, x = (float(m[1]), m[2]) if m else (0.0, l)
            if 'MSLX' in x: self.mslx(n, s, x[x.index('MSLX') + 5:].strip(), 'INPUT mark' in x); continue
            m = re.match(r'weapon groups: fire group (\d+) type (\d+) launcher (\w+) target (\w+)', x)
            if m: self.fires.append(dict(line=n, s=s, group=int(m[1]), cls=int(m[2]), addr=m[4], shot=None)); continue
            m = re.match(r'weapon groups: fire group (\d+) type (\d+) target (\w+) refused: (.*)', x)
            if m: self.told.append((s, m[4], n)); continue
            if re.search('no cell loaded, (held for the player|the press waits)', x): self.held += 1; continue
            m = re.match(r'weapon groups: (?:key \d+|G) -> (?:into )?group (\d+)', x)
            if m: self.chosen.append((s, int(m[1]) in (6, 7))); continue
            if "the missiles are the crew's again" in x: self.chosen.append((s, False)); continue
            m = re.match(r'MSL shot (s\d+): vehicle (\d+) owner (\d+) gun target (\d+) target (\d+)(?: at [\d.]+ m, ([\d.]+) s after)?', x)
            if m:
                self.shots[m[1]] = dict(id=m[1], line=n, s=s, cls=int(m[2]), owner=int(m[3]), gun=int(m[4]), tgt=int(m[5]), left=s - float(m[6] or 0.85), end=None, player=False)
                continue
            m = re.match(r'MSL \S+ (s\d+) end: (\w+) at t=([\d.]+) after ([\d.]+) s \(vehicle \d+ owner \d+ target (\d+), (-?\d+) m\)', x)
            if m:
                if m[1] in self.shots: self.shots[m[1]]['end'] = dict(why=m[2], t=float(m[3]), age=float(m[4]), tgt=int(m[5]), high=int(m[6]))
                continue
            m = re.match(r'MSL arm (s\d+): yaw %s pitch %s' % (F, F), x)
            if m:
                self.arm[m[1]] = (float(m[2]), float(m[3])); m2 = re.search(r' at %s %s %s$' % (F, F, F), x)
                if m2: self.rail[m[1]] = tuple(float(v) for v in m2.groups())
                continue
            m = re.match(r'AUTO \S+ plan (.+) id (\d+) \((\w+) hp', x)
            if m: self.kind.setdefault(int(m[2]), 'ship'); self.name[int(m[2])] = m[1]; continue
            if re.search(r'MSL (told|refused)|OUT OF RANGE|CANNOT (HIT|REACH)|NO LAUNCH', x): self.told.append((s, x, n))
        # a press belongs to the next missile of its class that shows up 0.85 s after it
        for f in self.fires:
            far = lambda z: ARM_JOIN if z['id'] in self.arm else JOIN[1]   # an arm turns first: the press is up to 5 s before the launch
            c = [z for z in self.shots.values() if z['cls'] == f['cls'] and not z['player'] and JOIN[0] <= z['s'] - f['s'] <= far(z)]
            if c: z = min(c, key=lambda z: abs(z['s'] - f['s'] - 0.85)); z['player'] = True; f['shot'] = z
        for q, w in self.squad.items(): self.kind[q] = 'plane'

    def mslx(self, n, s, x, mark):
        if mark:
            m = re.match(r'fire (\S+)', x)
            if m: self.marks.append((n, s, m[1]))
            return
        m = re.match(r'unit (\d+) (\w+) (\d+) (.*)', x)
        if m: self.kind[int(m[1])] = m[2]; self.name[int(m[1])] = m[4]; return
        m = re.match(r'member (\d+) of (\d+)', x)
        if m: self.squad[int(m[1])] = int(m[2]); return
        m = re.match(r'order (\S+) id (\d+) kind (\w+) bearing %s dist %s name (.*)' % (F, F), x)
        if m: self.orders.append(dict(line=n, s=s, stage=m[1], id=int(m[2]), kind=m[3], bearing=float(m[4]), dist=float(m[5]), name=m[6])); return
        m = re.match(r'has (\S+) t \S+ id (\w+)', x)
        if m: self.has[(m[1], len(self.orders))] = m[2]; return
        m = re.match(r'hp (\d+) t %s %s' % (F, F), x)
        if m: self.hp.setdefault(int(m[1]), []).append((float(m[2]), float(m[3]))); return
        m = re.match(r'player (\d+)', x)
        if m: self.player = int(m[1]); return
        m = re.match(r'pos (s\d+) t %s tgt (\d+) d %s ship %s heading %s' % (' '.join([F] * 4), F, ' '.join([F] * 3), F), x)
        if m: v = [float(m[i]) for i in (2, 3, 4, 5, 8, 9, 10, 11, 7)]; self.pos.setdefault(m[1], []).append((v[0], tuple(v[1:4]), int(m[6]), tuple(v[4:7]), v[7], v[8])); return
        if x.startswith('ERROR'): self.errors.append(x)

    def same(self, a, b): return a == b or self.squad.get(a, a) == self.squad.get(b, b)
    def k(self, i): return self.kind.get(i, 'unknown')
    def who(self, i): return '%d (%s, %s)' % (i, self.name.get(i, self.name.get(self.squad.get(i), 'no name')), self.k(i)) if i else 'nothing'


def join(guest, engine):
    """Windows: the script's lines are in engine.log (wall clock), the engine's in guest64.log (seconds since the start). Both run in real time; what lies between
    them comes from the missiles' end lines, whose mission clock is looked up among the script's lines."""
    wall, said = [], []
    for l in engine:
        m = re.match(r'\d+-\d+-\d+ (\d+):(\d+):(\d+),(\d+) .*?(MSLX .*)', l)
        if not m: continue
        w = int(m[1]) * 3600 + int(m[2]) * 60 + int(m[3]) + int(m[4]) / 1000; w += 86400 if said and w < said[-1][0] - 43200 else 0; said.append((w, m[5]))
        c = re.search(r' t ([\d.]+)', m[5]); c and wall.append((float(c[1]), w))
    gap = []
    for l in guest:
        m = re.match(r'\[\s*([\d.]+) t\d+\] MSL .* end: \w+ at t=([\d.]+)', l)
        if m and wall: c, w = min(wall, key=lambda q: abs(q[0] - float(m[2]))); gap.append(w + float(m[2]) - c - float(m[1]))
    if not gap: print('no common clock: %d script lines in engine.log, no missile end in guest64.log' % len(said)); return guest
    d = sorted(gap)[len(gap) // 2]; at, s = [], 0.0
    for l in guest: m = re.match(r'\[\s*([\d.]+) t', l); s = float(m[1]) if m else s; at.append((s, l))
    return [l for _, l in sorted(at + [(w - d, '[ %.3f t0] lua: %s' % (w - d, x)) for w, x in said], key=lambda q: q[0])]


def angle(a): return (a + 540) % 360 - 180


def left(log, i):
    """direction the missile leaves in: degrees from the bow and above the horizon, over the first places of its path that are 10 m or more apart"""
    p = log.pos.get(i) or []
    if i in log.rail and p:   # from the place on the rail to the first place of the path (0.5 s at most): later ones may already be guided (0.8 s after the launch)
        d = [p[0][1][k] - log.rail[i][k] for k in range(3)]; n = math.hypot(*d)
        if n >= 4: return angle(math.degrees(math.atan2(d[0], d[2])) - p[0][4]), math.degrees(math.asin(d[1] / n))
        if len(p) > 1: d = [p[1][1][k] - log.rail[i][k] for k in range(3)]; n = math.hypot(*d); return angle(math.degrees(math.atan2(d[0], d[2])) - p[1][4]), math.degrees(math.asin(d[1] / n))
    for q in p[1:]:
        d = [q[1][k] - p[0][1][k] for k in range(3)]; n = math.dist(q[1], p[0][1])
        if n >= 10 and q[0] - p[0][0] <= 1.0: return angle(math.degrees(math.atan2(d[0], d[2])) - p[0][4]), math.degrees(math.asin(d[1] / n))
    return None


def short(log, z):
    """metres to its target at the end of the missile: the last measured distance less the way it can still have gone ("end: hit" may be a hill)"""
    p = log.pos.get(z['id']) or []
    if len(p) < 2 or p[-1][5] < 0: return 0
    return p[-1][5] - math.dist(p[-1][1], p[-2][1]) * (z['end']['t'] - p[-1][0] + 0.15) / max(p[-1][0] - p[-2][0], 0.05)


def off(a, b):
    v = [(math.cos(math.radians(p)) * math.sin(math.radians(y)), math.sin(math.radians(p)), math.cos(math.radians(p)) * math.cos(math.radians(y))) for y, p in (a, b)]
    return math.degrees(math.acos(max(-1, min(1, sum(x * y for x, y in zip(*v))))))


def judge(log, ground=None):
    out = {k: dict(fault=[], ok=[], note=[]) for k in ('TARGET', 'HIT', 'HELD', 'SAM', 'ARM', 'RATE', 'GROUND')}
    T = out['TARGET']
    marks = log.marks or [(o['line'], o['s'], o['stage']) for o in log.orders if o['stage'][0] == 'S']   # Windows writes no line for a press: from the order on
    for j, (n, s, stage) in enumerate(marks):   # up to the next press: a press on an empty launcher is held for 10 s
        stop = marks[j + 1][0] if j + 1 < len(marks) else 1 << 60
        o = [o for o in log.orders if o['line'] <= n]
        if not o: T['note'].append('fire %s without an order' % stage); continue
        o = o[-1]; f = [f for f in log.fires if n < f['line'] < stop and f['s'] - s < (12 if log.marks else 20)]; z = f[0]['shot'] if f else None
        want = 'ship' if (f[0]['cls'] in ANTISHIP if f else stage[:2] in ('S1', 'S2', 'S5')) else 'plane'
        what = '%s ordered %s' % (stage, log.who(o['id']) if o['id'] in log.name else '%d (%s, %s)' % (o['id'], o['name'], o['kind']))
        can = (o['kind'] in SURFACE) == (want == 'ship')
        if z is None:
            told = [r for _, r, q in log.told if n < q < stop]; fits = 'LAND IN THE WAY|REACH' if can else 'HITS ONLY|CANNOT HIT'   # the reason must be the right one
            if can and stage != 'S4': T['fault'].append(what + ': no missile left (%s)' % ('player told: ' + told[0] if told else 'no press in the log' if not f else 'press seen'))
            elif any(re.search(fits, r) for r in told): T['ok'].append(what + ': no missile, the player was told: ' + told[0])
            else: T['fault'].append(what + ': no missile and %s' % ('a wrong reason: ' + told[0] if told else 'no line for the player'))
            continue
        if can: hit(log, z, o, what, out['HIT'])
        e = z['end']; path = [t for _, _, t, *_ in log.pos.get(z['id'], []) if t]; flown = [z['gun'], z['tgt']] + path + ([e['tgt']] if e else [])
        wrong = [t for t in flown if t and not log.same(t, o['id'])]
        if not can: T['fault'].append(what + ': %s left at %s, a kind of target it cannot hit' % (z['id'], log.who(z['tgt'])))
        elif wrong: T['fault'].append(what + ': %s flew at %s' % (z['id'], log.who(wrong[0])))
        elif not z['tgt']: T['fault'].append(what + ': %s left without a target' % z['id'])
        elif not e: T['note'].append(what + ': %s has no end line' % z['id'])
        elif short(log, z) > 300: T['fault'].append(what + ': %s ended (%s) %.0f s after its launch, about %.0f m before its target' % (z['id'], e['why'], e['age'], short(log, z)))
        elif e['why'] == 'lost': T['fault'].append(what + ': %s kept its target and was lost after %.0f s, %d m up' % (z['id'], e['age'], e['high']))
        else: T['ok'].append(what + ': %s %s after %.0f s, %d m up' % (z['id'], e['why'], e['age'], e['high']))
    for z in log.shots.values():   # every missile, the crew's too: the target the launcher was given against the missile's own
        if not (z['player'] and marks):
            if z['gun'] and z['tgt'] and not log.same(z['gun'], z['tgt']): T['fault'].append('%s (%s) gun target %s, missile target %s' % (z['id'], 'after a press' if z['player'] else 'no press', log.who(z['gun']), log.who(z['tgt'])))
            elif z['end'] and z['tgt'] and z['end']['tgt'] and not log.same(z['end']['tgt'], z['tgt']): T['fault'].append('%s left at %s, ended at %s' % (z['id'], log.who(z['tgt']), log.who(z['end']['tgt'])))
    H = out['HELD']; mine = [z for z in log.shots.values() if z['owner'] == log.player]
    for z in mine:
        c = [c for c in log.chosen if c[0] < z['left'] - 0.05]
        if not c or not c[-1][1]: continue
        H['ok' if z['player'] else 'fault'].append('%s (vehicle %d) at %s left %s' % (z['id'], z['cls'], log.who(z['tgt']), 'after his press' if z['player'] else 'WITHOUT his press, %.0f s after he chose the missiles' % (z['left'] - c[-1][0])))
    if not log.chosen or log.player is None: H['note'].append('no choice of a missile group, or the player\'s ship is not named')
    if not marks: T['note'].append('no named orders in this log')
    y = {i for z in log.shots.values() if z['cls'] in ANTISHIP for i in (z['gun'], z['tgt'])} - {0}
    for z in log.shots.values():
        if z['cls'] not in SAM: continue
        t = [t for t in [z['gun'], z['tgt']] + [q[2] for q in log.pos.get(z['id'], [])] + ([z['end']['tgt']] if z['end'] else []) if t]
        bad = [i for i in t if log.k(i) in SURFACE]
        if bad: out['SAM']['fault'].append('%s (%s) at %s' % (z['id'], 'after a press' if z['player'] else 'no press', log.who(bad[0])))
        elif t and all(log.k(i) == 'plane' for i in t): out['SAM']['ok'].append('%s at %s' % (z['id'], log.who(t[0])))
        else: out['SAM']['note'].append('%s at %s%s' % (z['id'], log.who(t[0]) if t else 'nothing', ', also a target of a Harpoon here (likely a ship)' if any(i in y for i in t) else ''))
    for i in log.shots:
        d = left(log, i); a = log.arm.get(i)
        if d and a:
            w = off(d, a); out['ARM']['fault' if w > ARM_DEG else 'ok'].append('%s left at %.0f / %.0f up, arm %.0f / %.0f up, %.1f deg apart' % (i, *d, *a, w))
        elif d: out['ARM']['note'].append('%s left at %.0f / %.0f up, no arm line' % (i, *d))
        else: out['ARM']['note'].append('%s: %s' % (i, 'arm line but no path' if a else 'no arm line, no path'))
    a = sorted((log.pos[i][0][0], log.shots[i]['cls'], i) for i in log.shots if i in log.arm and log.pos.get(i))   # RATE: how long after a shot of the arm the next one comes
    for (t, c, i), (u, _, j) in zip(a, a[1:]): out['RATE']['fault' if u - t < CYCLE.get(c, 0) - 1.5 else 'ok'].append('%s (vehicle %d) -> %s: %.1f s' % (i, c, j, u - t))
    for i, p in log.pos.items():
        if ground is None: out['GROUND']['note'].append(i + ': no height map'); continue
        deep = (0.0, None); e = log.shots.get(i, {}).get('end')
        if e and len(p) > 1 and 0 < e['t'] - p[-1][0] <= 1.5:   # from its last place straight on to its end; that far from its target it met the ground
            a, b = p[-2:]; k = (e['t'] - b[0] + 0.15) / max(b[0] - a[0], 0.05); q = None   # 0.15 s: the end's clock has one decimal, and the missile still gains speed
            for s in range(41):
                x, y, z = (b[1][j] + (b[1][j] - a[1][j]) * k * s / 40 for j in range(3)); h = ground(x, z)
                if h is not None and h - y > -NEAR: q = (x, y, z, h); break
            if q and b[5] - math.dist(q[:3], b[1]) > 300:
                out['GROUND']['fault'].append('%s ended (%s, %d m up) %.0f s after its launch on the ground at x %.0f z %.0f (ground %.0f m), %.0f m before its target' % (
                    i, e['why'], e['high'], e['age'], q[0], q[2], q[3], b[5] - math.dist(q[:3], b[1]))); continue
        for a, b in zip(p, p[1:]):
            n = max(1, int(math.dist(a[1], b[1]) / 20))
            for k in range(n + 1):
                x, y, z = (a[1][j] + (b[1][j] - a[1][j]) * k / n for j in range(3)); h = ground(x, z)
                if h is not None and h - y > deep[0]: deep = (h - y, (round(x), round(z), round(y), round(h)))
        out['GROUND']['fault' if deep[0] > UNDER else 'ok'].append('%s %s' % (i, 'under the ground by %.0f m at x %d z %d (path %d m, ground %d m)' % (deep[0], *deep[1]) if deep[0] > UNDER else 'clear, %d places' % len(p)))
    if not log.pos: out['GROUND']['note'].append('no path in this log')
    return out


def hit(log, z, o, what, H):
    """did this missile burst on the ordered target? its end line names the target, its path says how far it still was; the target's own loss is told beside it"""
    e = z['end']
    if not e: H['note'].append('%s: %s has no end line' % (what, z['id'])); return
    p = log.pos.get(z['id']) or []; d = short(log, z); far = HIT_M[want_kind(o['kind'])]
    if len(p) < 2: H['note'].append('%s: %s has no path' % (what, z['id'])); return
    q = log.hp.get(o['id'], []); a = [v for t, v in q if t <= e['t'] - 0.3]; b = [v for t, v in q if e['t'] - 0.3 < t <= e['t'] + 3]
    loss = ', health %.2f -> %.2f' % (a[-1], min(b)) if a and b else ''
    good = e['why'] in ('fuze', 'hit') and log.same(e['tgt'], o['id']) and p[-1][5] >= 0 and d <= far
    H['ok' if good else 'fault'].append('%s: %s %s, %s%s' % (what, z['id'], e['why'], 'about %.0f m from its middle' % max(d, 0) if p[-1][5] >= 0 else 'its target was gone', loss))


def want_kind(k): return k if k in HIT_M else 'plane'


def state(r): return 'FAULT' if r['fault'] else 'PASS' if r['ok'] else 'NOT MEASURED'


def report(log, out, expect):
    print('missiles %d (after a press %d) | presses that fired %d, without a missile line %d, held for an empty launcher %d%s | named orders %d, marks %d | tail errors %d' % (
        len(log.shots), sum(z['player'] for z in log.shots.values()), len(log.fires), sum(f['shot'] is None for f in log.fires), log.held, ' or more (the program writes 64 such lines at most)' if log.held == 64 else '', len(log.orders), len(log.marks), len(log.errors)))
    for e in log.errors[:8]: print('  tail', e)
    for (st, n), h in log.has.items():
        o = log.orders[n - 1]   # the order this line answers: a stage can be ordered twice, at another aircraft the second time
        if h != str(o['id']): print('  order %s: the ship took target %s, not %d' % (st, h, o['id']))
    for k, r in out.items():
        print('%-7s %-12s ok %d, faults %d, open %d' % (k, state(r), len(r['ok']), len(r['fault']), len(r['note'])))
        for w in ('fault', 'ok', 'note'):
            for x in r[w][:20]: print('    %-5s %s' % (w, x))
            if len(r[w]) > 20: print('    %-5s .. %d more' % (w, len(r[w]) - 20))
    print('hits %d of %d at the ordered target' % (len(out['HIT']['ok']), sum(len(v) for v in out['HIT'].values())))
    need = dict(orders=tuple(out), crew=('SAM', 'GROUND'), arm=('ARM', 'RATE'), armh=('ARM', 'RATE'), deck=(), none=())[expect]; st = {k: state(r) for k, r in out.items()}
    rc = 1 if 'FAULT' in st.values() else 3 if any(st[k] != 'PASS' for k in need) or 'PASS' not in st.values() or log.errors else 0   # nothing measured is no pass
    print('MSL_JUDGE', {0: 'PASS', 1: 'FAIL', 3: 'NOT MEASURED'}[rc], ' '.join('%s=%s' % (k, v.replace(' ', '_')) for k, v in st.items())); return rc


def made(ship_to=18, sam_to=40, out_deg=40, low=False, crash=False, miss=False, crew=False, fast=False):
    """a made-up log: a Harpoon at Hayo Maru (18), an SM-1 at a flying boat (41 of squadron 40) behind a 300 m hill at z 2000..3000"""
    L = ['[ 1.0 t1] lua: MSLX player 14 class 985'] + ['[ 1.0 t1] lua: MSLX unit %d %s %d %s' % u for u in ((18, 'ship', 300, 'Hayo Maru'), (16, 'ship', 77, 'Gyoraitei No. 113'), (40, 'plane', 170, 'H6K Mavis'))]
    L.append('[ 1.0 t1] lua: MSLX member 41 of 40')
    def shot(s, i, cls, grp, stage, oid, kind, name, tgt, path, arm):
        L.extend(['[ %.1f t1] lua: MSLX order %s id %d kind %s bearing 40 dist 6000 name %s' % (s - 5, stage, oid, kind, name), '[ %.1f t1] INPUT mark MSLX fire %s' % (s - .1, stage),
            '[ %.1f t1] weapon groups: fire group %d type %d launcher 4F73A3B0 target 1DF99530' % (s, grp, cls), '[ %.1f t1] MSL arm s%d: yaw %d pitch %d' % (s, i, *arm)])
        L.extend('[ %.1f t1] lua: MSLX pos s%d t %.2f %.1f %.1f %.1f tgt %d d %d ship 0.0 0.0 0.0 heading 0.0' % (s + t, i, s + t, *p, tgt, math.dist(p, path[-1][1])) for t, p in path[:1])
        L.append('[ %.2f t1] MSL shot s%d: vehicle %d owner 14 gun target %d target %d at 30.0 m, 0.85 s after launch, guided 1' % (s + .85, i, cls, tgt, tgt))
        L.extend('[ %.1f t1] lua: MSLX pos s%d t %.2f %.1f %.1f %.1f tgt %d d %d ship 0.0 0.0 0.0 heading 0.0' % (s + t, i, s + t, *p, tgt, math.dist(p, path[-1][1])) for t, p in path[1:])
        L.append('[ %.1f t1] MSL X s%d end: hit at t=%.1f after 9.0 s (vehicle %d owner 14 target %d, 5 m)' % (s + 9, i, s + 9, cls, tgt))
    r = lambda y, p, d: (math.cos(math.radians(p)) * math.sin(math.radians(y)) * d, 9 + math.sin(math.radians(p)) * d, math.cos(math.radians(p)) * math.cos(math.radians(y)) * d)
    shot(38, 10000000, 970, 6, 'S1', 18, 'ship', 'Hayo Maru', ship_to, [(.1, r(out_deg, 35, 5)), (.6, r(out_deg, 35, 60)), (4, (900, 20, -900))], (40, 35))
    L.insert(0, '[ 0.5 t1] weapon groups: key 275 -> group 6, type 970')
    if miss: L = [l.replace('tgt 18 d 0 ', 'tgt 18 d 290 ').replace('s10000000 end: hit at t=47.0', 's10000000 end: hit at t=42.1') for l in L]
    if crew: L.append('[ 55.0 t1] MSL shot s10000009: vehicle 970 owner 14 gun target 18 target 18 at 30.0 m, 0.85 s after launch, guided 1')
    top = 150 if low else 450
    shot(50 if fast else 60, 10000001, 973, 7, 'S4', 40, 'plane', 'H6K Mavis', 41 if sam_to == 40 else sam_to, [(.1, r(0, 60, 5)), (.6, r(0, 60, 60)), (3, (0, top, 1800)), (5, (0, top, 3200)), (7, (0, 300, 4000))], (0, 60))
    if crash: L = [l for l in L if not ('MSLX pos s10000001' in l and float(l.split(' t ')[1].split()[0]) > 64)]; L[-1] = '[ 64.9 t1] MSL X s10000001 end: hit at t=64.3 after 4.3 s (vehicle 973 owner 14 target 41, 290 m)'
    return L


def refused(why):
    """a Harpoon ordered at a flying boat, not fired"""
    return made() + ['[ 80.0 t1] lua: MSLX order S2 id 40 kind plane bearing 20 dist 4000 name H6K Mavis', '[ 83.0 t1] INPUT mark MSLX fire S2'] + (
        ['[ 83.1 t1] weapon groups: fire group 6 type 970 target 1DF99530 refused: ' + why] if why else [])


def plants():
    hill = lambda x, z: 300.0 if 2000 <= z <= 3000 else None
    cases = [('good', {}, ()), ('missile leaves its ordered target', dict(ship_to=16), ('TARGET', 'HIT')), ('SM-1 at a ship', dict(sam_to=16), ('SAM', 'TARGET', 'HIT')),
             ('missile leaves beside the arm', dict(out_deg=60), ('ARM',)), ('path through the hill', dict(low=True), ('GROUND',)),
             ('missile ends on the hill', dict(low=True, crash=True), ('GROUND', 'TARGET', 'HIT')), ('missile bursts 200 m from its target', dict(miss=True), ('HIT',)),
             ('the crew fires while he holds them', dict(crew=True), ('HELD',)), ('the arm fires again after 12 s', dict(fast=True), ('RATE',))]
    bad = 0
    for name, a, want in cases:
        st = {k: state(r) for k, r in judge(Log(made(**a)), hill).items()}; got = tuple(k for k in st if st[k] == 'FAULT')
        ok = set(got) == set(want) and all(v != 'NOT MEASURED' for v in st.values()); bad += not ok
        print('%-4s %-36s faults found: %s' % ('OK' if ok else 'BAD', name, ', '.join(got) or 'none'))
    for name, why, want in (('refused, the player is told', 'NOT FIRED: THIS MISSILE HITS ONLY SHIPS', 'PASS'), ('refused without a line', '', 'FAULT'), ('refused with a wrong reason', 'NOT FIRED: NO TARGET', 'FAULT')):
        st = state(judge(Log(refused(why)), hill)['TARGET']); bad += st != want; print('%-4s %-36s TARGET %s' % ('OK' if st == want else 'BAD', name, st))
    base = 5 * 3600 + 100.25; g, e = [], []   # the same good log as Windows writes it, in two files
    for l in made():
        s = float(l[2:].split()[0])
        if 'MSLX' not in l: g.append(l)
        elif 'INPUT' not in l: w = base + s; e.append('2026-12-25 %02d:%02d:%06.3f INFO [lua] ' .__mod__((w // 3600, w % 3600 // 60, w % 60)).replace('.', ',') + l[l.index('MSLX'):])
    st = {k: state(r) for k, r in judge(Log(join(g, e)), hill).items()}; ok = set(st.values()) == {'PASS'}; bad += not ok; print('%-4s %-36s %s' % ('OK' if ok else 'BAD', 'good, as two Windows logs', st))
    cut = [l for l in made() if 'MSL arm' not in l and 'MSLX pos' not in l]; st = {k: state(r) for k, r in judge(Log(cut), hill).items()}
    ok = st['ARM'] == st['GROUND'] == 'NOT MEASURED'; bad += not ok; print('%-4s %-36s ARM %s, GROUND %s' % ('OK' if ok else 'BAD', 'no arm line and no path', st['ARM'], st['GROUND']))
    import contextlib, io
    with contextlib.redirect_stdout(io.StringIO()): e = Log([]); rc = report(e, judge(e), 'deck')
    bad += rc != 3; print('%-4s %-36s exit %d (3 = not measured)' % ('OK' if rc == 3 else 'BAD', 'an empty log is no pass', rc))
    print('PLANTS', 'PASS' if not bad else 'FAIL'); return 1 if bad else 0


def main(a):
    if '--plants' in a: return plants()
    opt = {k: a[a.index(k) + 1] if k in a else None for k in ('--game', '--expect')}; files = [x for i, x in enumerate(a) if not x.startswith('--') and (i == 0 or a[i - 1] not in opt)]
    g = None
    if opt['--game']:
        sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); from ground import Ground; g = Ground(opt['--game']).at
    lines = [open(f, encoding='latin-1').read().splitlines() for f in files]; lines = join(*lines) if len(lines) == 2 else lines[0]
    log = Log(lines); return report(log, judge(log, g), opt['--expect'] or 'none')


if __name__ == '__main__': sys.exit(main(sys.argv[1:]))
