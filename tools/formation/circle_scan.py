"""circle_scan.py - finds ships that go round in circles instead of going on, in the position lines of any flight log.
  circle_scan.py LOG|FLIGHT_DIR|@LIST ... [--tsv OUT] [--cover OUT] [--all] [-j N] [--loop SHIP,..]    exit 0 = none found, 1 = found, 2 = no position line in any log
  circle_scan.py --selftest       real tracks (WW2OKIN P1 + R3 must be found, W8 + C9 must not) and plants of every case below; last line 'CIRCLE SELFTEST PASS'
A flight folder: run/guest64.log, guest64.log, run/engine.log or engine.log, the first that has position lines.
Position lines it reads (found on 25.12.2026 in the logs of the A40 and of D:\\BSP_work):
  OKT   "OKT pos Tennessee -16052 -12800 8.1m/s of 9.5/10.8 moveonpath .. t 66"          leaders, order known   (tools/bigmap/fly/okin_tail.lua)
  HELM  "HELM T 208 cls 9 .. hdg -135.0 goal 0 0 at -4000 1500 .. v 10.0 .. follower 0"  every ship while it turns ([helm] trace=1): goal known, order not
  ME    "ME t 45.0 UNIT 1 Balt1 age 0.0 x -22336 z 31269 out -2164 cmd cruise"           order known            (ng2_closerows, map edge flights)
  BAL   "BAL t 61 own 6/6 CA2 [Coghlan -9361,890 v10.0 near 23254]"                      ONE own ship, led by the auto-play tail; order not known
  DBG   "DBG S0 t81 Cummings:100(-6.8,-26.4) .."                                         all ships, 100 m steps, 80 s apart; order not known
  BALSUB, TT S, BW              submarines / tactics bench / bow wave test
The rule. A ship's track is cut into runs of turning the same way; a run ends at a stretch of more than STRAIGHT metres that is straighter than a circle of
WIDE metres radius, at a turn back of more than BACK degrees, at a stop, a jump or a gap. A corner that is passed, a U-turn and a square patrol are such short runs. A run
of TURNED degrees and more that lasts LONG seconds and more is a circle. What kind of circle:
  path      the ship was under a course order (moveonpath moveto cruise retreat ..) for at least PATHPART degrees of it: THE FAULT
  loop      as path, but the script sent this ship round a closed path (PATH_FM_CIRCLE; no log says so, --loop names the ships): look whether it passes the points
  goal      order not known, the goal stood still (moved < 1 km) and the ship was not nearer to it at the end (> 0.7 of the distance): THE FAULT
  combat    under attackmove or a gun / torpedo order, or its goal moved with the enemy, or an enemy nearer than NEAR while the order is not known
  unknown   order not known and no enemy near: to be looked at by hand, never counted as proven
  follower  keeps a station: its leader decides;  stop = ordered to stop;  rudder = the rudder of a damaged ship;  plane = faster than any ship or a plane order
Not seen: a circle with fewer than 3 positions on it (a destroyer in BAL lines with 30 s steps: 4 to 5 on a circle, enough; DBG with 80 s: not enough)."""
import argparse, collections, math, os, re, sys

WIDE, STRAIGHT, BACK, TURNED, PATHPART, LONG, NEAR = 5000.0, 1500.0, 20.0, 200.0, 180.0, 240.0, 15000.0
PATH = {'moveonpath', 'moveto', 'cruise', 'nocommand', 'retreat', 'goto', 'path'}
COMBAT = {'attackmove', 'attack', 'gun', 'torpedo', 'artillery', 'siege', 'hunt', 'dodge', 'closetoship'}
PLANE = {'levelbomb', 'divebomb', 'dogfight', 'strafe', 'rocket', 'kamikaze', 'land', 'circle', 'ram', 'reconnaissance'}
P = collections.namedtuple('P', 't x z v order follower goal hdg near rudder', defaults=(None,) * 7)
OKT = re.compile(r'(\S+) (-?\d+) (-?\d+) (-?[\d.]+)m/s of \S+ (\w+)')
HELM = re.compile(r'HELM T (\d+) cls (-?\d+) side (-?\d+) t ([\d.]+) .*? hdg (-?[\d.]+) goal (-?\d+) (-?\d+) at (-?\d+) (-?\d+) .*? v (-?[\d.]+) .*? lim \S+?/\S+?/(-?[\d.]+)(?:.*? follower (\d))?')
ME = re.compile(r'ME t ([\d.]+) UNIT (\d+) (.*?) age \S+ x (-?\d+) z (-?\d+) .*?cmd (\w+)')
BAL = re.compile(r'BAL t (\d+) own .*?\[(.+?) (-?\d+),(-?\d+) v(-?[\d.]+) near (-?\d+)\]')
SUB = re.compile(r'BALSUB (\d+) (.+?) (-?\d+),(-?\d+) y\S+ v(-?[\d.]+) .*? near .*? (\d+) target')
TT = re.compile(r'TT S t ([\d.]+) case \S+ (\S+) id (\d+) .*? at (-?\d+) (-?\d+) v (-?[\d.]+) tgt (\S+) d (\d+)')
BW = re.compile(r'BW t (\d+) (\S+) at (-?\d+) (-?\d+) (-?[\d.]+) m/s')
DBG = re.compile(r'([^():]+?):\d+\((-?[\d.]+),(-?[\d.]+)\)')
MARK = ('OKT pos', 'HELM T ', 'ME t ', 'BAL t ', 'BALSUB ', 'TT S ', 'BW t ', 'DBG S')


def read(lines):
    """(mission, {(format, ship): [P]}) of the lines of one log"""
    mission, T = '?', collections.defaultdict(list)
    for l in lines:
        if 'MISSION start' in l and mission == '?':
            m = re.search(r'MISSION start (\S+)', l); mission = m[1] if m else '?'
        k = next((k for k in MARK if k in l), None)
        if not k: continue
        if k == 'OKT pos':
            try: t = float(l.rsplit(' t ', 1)[1])
            except (IndexError, ValueError): continue
            for m in OKT.finditer(l.split('OKT pos', 1)[1]): T['OKT', m[1]].append(P(t, float(m[2]), float(m[3]), float(m[4]), m[5]))
        elif k == 'HELM T ':
            m = HELM.search(l)
            if m: T['HELM', '#%s cls %s side %s' % (m[1], m[2], m[3])].append(P(float(m[4]), float(m[8]), float(m[9]), float(m[10]), None, m[12] == '1' if m[12] else None, (float(m[6]), float(m[7])), float(m[5]), None, float(m[11])))
        elif k == 'ME t ':
            m = ME.search(l)
            if m: T['ME', m[3] + ' #' + m[2]].append(P(float(m[1]), float(m[4]), float(m[5]), None, m[6], m[6] == 'follow'))
        elif k == 'BAL t ':
            m = BAL.search(l)
            if m: T['BAL', m[2]].append(P(float(m[1]), float(m[3]), float(m[4]), float(m[5]), near=float(m[6]) if float(m[6]) > 0 else None))
        elif k == 'BALSUB ':
            m = SUB.search(l)
            if m: T['BALSUB', m[2]].append(P(float(m[1]), float(m[3]), float(m[4]), float(m[5]), near=float(m[6])))
        elif k == 'TT S ':
            m = TT.search(l)
            if m: T['TT', m[2] + ' #' + m[3]].append(P(float(m[1]), float(m[4]), float(m[5]), float(m[6]), near=float(m[8])))
        elif k == 'BW t ':
            m = BW.search(l)
            if m: T['BW', m[2]].append(P(float(m[1]), float(m[3]), float(m[4]), float(m[5])))
        else:
            m = re.search(r'DBG S(\d) t(\d+) (.*)', l)
            for s in DBG.finditer(m[3]) if m else (): T['DBG', s[1].strip() + ' side ' + m[1]].append(P(float(m[2]), float(s[2]) * 1000, float(s[3]) * 1000))
    return mission, T


def steps(ps):
    """[(point a, point b, metres, heading at b)] or None at a cut: a gap, a jump, a stop, the clock going back (a new start)"""
    dt = sorted(b.t - a.t for a, b in zip(ps, ps[1:]) if b.t > a.t)
    if not dt: return
    usual = dt[len(dt) // 2]
    for a, b in zip(ps, ps[1:]):
        d, m = b.t - a.t, math.hypot(b.x - a.x, b.z - a.z)
        if d == 0: continue
        if d < 0 or d > max(3.2 * usual, 30.0) or m > d * 60 + 200 or m < d * 0.8 or (a.order == b.order == 'stop' and m < d * 2): yield None; continue
        yield a, b, m, b.hdg if b.hdg is not None else math.degrees(math.atan2(b.x - a.x, b.z - a.z))


def runs(ps):
    """the runs of turning one way: [(first, last, degrees with sign, metres, [(P, degrees of the step)])]"""
    out, run, total, back, plain, way, last = [], [], 0.0, 0.0, 0.0, 0.0, None

    def close():
        nonlocal run, total, back, plain, way
        while run and abs(run[-1][2]) * WIDE < math.degrees(run[-1][3]): way -= run[-1][3]; total -= run[-1][2]; run.pop()       # the straight end does not count
        if run: out.append((run[0][0], run[-1][1], total, way, [(b, d) for _, b, d, _ in run]))
        run, total, back, plain, way = [], 0.0, 0.0, 0.0, 0.0
    for s in steps(ps):
        if s is None: close(); last = None; continue
        a, b, m, h = s
        if last is None: last = a.hdg if a.hdg is not None else h
        d = (h - last + 180) % 360 - 180; last = h
        bent = abs(d) * WIDE >= math.degrees(m)                                 # tighter than a circle of WIDE metres
        if run and bent and d * total < 0:
            back += abs(d)
            if back > BACK: close()
        elif bent: back = 0.0
        if not run and not bent: continue
        plain = 0.0 if bent else plain + m
        run.append((a, b, d, m)); total += d; way += m
        if plain > STRAIGHT: close()
    close()
    return out


def kind(first, last, turned, way, ps):
    known = [(p, d) for p, d in ps if p.order]
    share = lambda names: sum(abs(d) for p, d in known if p.order in names)
    if any(p.order in PLANE for p, _ in known) or way / max(1.0, last.t - first.t) > 35: return 'plane'
    if sum(1 for p, _ in ps if p.follower) * 2 > len(ps): return 'follower'
    r = [p.rudder for p, _ in ps if p.rudder is not None]
    if r and sorted(r)[len(r) // 2] < 0.3: return 'rudder'
    if known:
        one_way = abs(sum(d for p, d in known if p.order in PATH))
        return 'path' if one_way >= PATHPART else 'combat' if share(COMBAT) * 2 >= abs(turned) else 'follower' if share({'follow'}) * 2 >= abs(turned) else 'stop' if share({'stop'}) * 2 >= abs(turned) else 'unknown'
    if first.goal:
        if math.hypot(first.goal[0] - last.goal[0], first.goal[1] - last.goal[1]) > 1000: return 'combat'
        to = lambda p: math.hypot(p.goal[0] - p.x, p.goal[1] - p.z)
        if to(last) <= 0.7 * to(first): return 'arrives'
        return 'goal' if min(to(p) for p, _ in ps) > 500 else 'unknown'
    n = [p.near for p, _ in ps if p.near is not None]
    return 'combat' if n and min(n) < NEAR else 'unknown'


def scan(T):
    out = []
    for (fmt, ship), ps in T.items():
        for first, last, turned, way, part in runs(ps):
            if abs(turned) < TURNED or last.t - first.t < LONG: continue
            net = math.hypot(last.x - first.x, last.z - first.z)
            orders = collections.Counter(p.order for p, _ in part if p.order)
            out.append(dict(format=fmt, ship=ship, kind=kind(first, last, turned, way, part), t0=first.t, t1=last.t, seconds=last.t - first.t, turned=turned, radius=way / math.radians(abs(turned)), way=way, net=net,
                            x=first.x, z=first.z, orders=' '.join('%s:%d' % o for o in orders.most_common()), near=min([p.near for p, _ in part if p.near is not None], default=None), n=len(part)))
    return out


def cover(T):
    """per format: ships, seconds with positions, seconds under way"""
    c = {}
    for (fmt, ship), ps in T.items():
        e = c.setdefault(fmt, [0, 0.0, 0.0, 0]); e[0] += 1; e[1] = max(e[1], ps[-1].t - ps[0].t)
        moving = sum(s[1].t - s[0].t for s in steps(ps) if s); e[2] = max(e[2], moving); e[3] += moving >= 300
    return c


def logs(arg):
    if arg.startswith('@'): return [f for l in open(arg[1:], encoding='utf-8') if l.strip() for f in logs(l.strip())]
    if os.path.isdir(arg): return [arg]
    return [arg]


def one(arg):
    names = [arg] if not os.path.isdir(arg) else [os.path.join(arg, n) for n in ('run/guest64.log', 'guest64.log', 'run/engine.log', 'engine.log')]
    mission, T, used = '?', {}, arg
    for n in names:
        try: h = open(n, encoding='latin-1')
        except OSError: continue
        with h: m, t = read(h)
        if m != '?': mission = m
        if t: T, used = t, n; break
    return used, mission, scan(T), cover(T)


COLS = 'mission ship kind t0 t1 seconds turned radius way net x z orders near n format'.split()


def loops(got, names):
    for _, _, cs, _ in got:
        for c in cs:
            if c['kind'] == 'path' and c['ship'] in names: c['kind'] = 'loop'
    return got


def show(m, c): return [m if k == 'mission' else '%.0f' % c[k] if isinstance(c[k], float) else '-' if c[k] in (None, '') else str(c[k]) for k in COLS]


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('logs', nargs='*'); ap.add_argument('--tsv'); ap.add_argument('--cover'); ap.add_argument('--all', action='store_true', help='print every kind, not only the fault and unknown')
    ap.add_argument('--loop', help='ships that sail a closed path on purpose, by name, with commas'); ap.add_argument('-j', type=int, default=1); ap.add_argument('--selftest', '--plant', action='store_true')
    a = ap.parse_args()
    if a.selftest: return selftest()
    files = [f for x in a.logs for f in logs(x)]
    if not files: ap.print_help(); return 2
    if a.j > 1:
        from concurrent.futures import ProcessPoolExecutor
        with ProcessPoolExecutor(a.j) as ex: got = list(ex.map(one, files, chunksize=4))
    else: got = [one(f) for f in files]
    loops(got, set((a.loop or '').split(',')))
    rows = [(f, show(m, c), c) for f, m, cs, _ in got for c in cs]
    if a.tsv:
        with open(a.tsv, 'w', encoding='utf-8', newline='\n') as o: o.write('\t'.join(COLS + ['file']) + '\n' + ''.join('\t'.join(r + [f]) + '\n' for f, r, _ in rows))
    if a.cover:
        with open(a.cover, 'w', encoding='utf-8', newline='\n') as o:
            o.write('mission\tformat\tships\tseconds\tlongest_way_s\tships_300s\tfile\n' + ''.join('%s\t%s\t%d\t%.0f\t%.0f\t%d\t%s\n' % (m, k, *v, f) for f, m, _, cv in got for k, v in cv.items()))
    for f, r, c in rows:
        if a.all or c['kind'] in ('path', 'goal', 'loop', 'unknown'): print(' '.join('%s=%s' % x for x in zip(COLS, r)), f)
    k = collections.Counter(c['kind'] for _, _, c in rows); have = sum(1 for g in got if g[3])
    print('CIRCLE %d logs, %d with positions; circles: %s' % (len(files), have, ', '.join('%s %d' % x for x in sorted(k.items())) or 'none'))
    return 2 if not have else 1 if k['path'] + k['goal'] else 0


# ---- the self test
# Tennessee, leader of Task Force 54, as flown on 24./25.12.2026: "t x z" ; the order from there on after ':'
REAL = {
    'P1': (
        'moveonpath:3 -16052 -12800;attackmove:66 -15545 -12753;126 -15044 -12670;stop:186 -14630 -12532;246 -14161 -12398;attackmove:309 -13621 -12266;372 '
        '-13006 -12130;435 -12432 -12016;498 -12042 -12027;561 -11600 -12064;624 -11167 -12184;moveonpath:687 -10617 -12263;750 -10115 -12185;813 -9657 '
        '-11968;876 -9268 -11642;939 -8965 -11234;1002 -8756 -10771;1062 -8646 -10300;1122 -8620 -9817;1182 -8675 -9336;1242 -8806 -8870;1302 -9007 -8429;1362 '
        '-9272 -8024;1422 -9598 -7665;1482 -9976 -7362;1542 -10400 -7127;1602 -10860 -6975;1662 -11342 -6923;1723 -11822 -6988;1783 -12169 -7153;1843 -12345 '
        '-7260;1903 -12445 -7327;1963 -12664 -7500'),
    'R3': (
        'moveonpath:3 -19202 -12800;attackmove:66 -18604 -12800;126 -17973 -12800;186 -17329 -12800;246 -16682 -12800;stop:309 -16003 -12800;attackmove:372 '
        '-15559 -12746;stop:435 -15218 -12646;attackmove:498 -14924 -12633;561 -14482 -12530;moveonpath:624 -13867 -12390;687 -13227 -12193;750 -12596 '
        '-11947;813 -11985 -11656;876 -11395 -11321;939 -10833 -10943;1002 -10305 -10518;1062 -9851 -10061;1122 -9488 -9617;1182 -9186 -9476;1242 -8940 '
        '-9268;1302 -8777 -8992;1362 -8707 -8677;1422 -8732 -8356;1482 -8812 -8107;1542 -8919 -7852;1602 -8980 -7752;1662 -9231 -7555;1723 -9530 -7432;1783 '
        '-9847 -7403;1843 -10328 -7467;1903 -10793 -7655;1963 -11197 -7954;2023 -11511 -8346;attackmove:2083 -11698 -8779;2143 -11722 -9103;2203 -11663 '
        '-9420;2263 -11534 -9716;2323 -11349 -9981;2383 -11119 -10209;2443 -10821 -10417;2503 -10426 -10607;2563 -9940 -10757;2623 -9376 -10849;2683 -8769 '
        '-10874;2744 -8180 -10827;2804 -7589 -10708;2864 -6996 -10518;2924 -6420 -10263;2984 -5875 -9949;3044 -5379 -9588;3104 -4976 -9217;3164 -4698 '
        '-8941;3224 -4485 -8702;3284 -4315 -8452;3344 -4325 -8385;3404 -4358 -8331;3464 -4343 -8051;3524 -4379 -7664;3584 -4422 -7324;3644 -4554 -6875;3704 '
        '-4788 -6319;stop:3765 -4922 -5884;3825 -4946 -5721;3885 -4947 -5715;3945 -4947 -5715;attackmove:4005 -4947 -5714;4065 -4989 -5450;4128 -5087 '
        '-4924;4190 -5225 -4309;4253 -5384 -3658;4316 -5557 -3004;4379 -5750 -2354;4441 -5958 -1708;4504 -6180 -1067;4567 -6419 -433;4630 -6677 194;4692 -6951 '
        '814;4755 -7236 1429;4818 -7532 2040;4881 -7836 2646;4943 -8144 3246;moveto:5006 -8392 3830'),
    'W8': (
        'moveonpath:3 -19202 -12800;attackmove:66 -18604 -12800;126 -17972 -12800;186 -17328 -12800;246 -16763 -12782;stop:309 -16465 -12817;attackmove:372 '
        '-16124 -12860;435 -15534 -12901;498 -14872 -12888;561 -14199 -12825;moveonpath:624 -13532 -12708;687 -12890 -12500;750 -12278 -12214;813 -11700 '
        '-11863;876 -11156 -11460;939 -10645 -11016;1002 -10164 -10538;1062 -9733 -10059;1122 -9325 -9560;1182 -8937 -9044;1242 -8569 -8515;1302 -8217 '
        '-7974;1362 -7881 -7423;1422 -7558 -6865;1482 -7247 -6299;1542 -6948 -5727;1602 -6659 -5150;1662 -6380 -4568;1723 -6110 -3982;1783 -5849 -3392;1843 '
        '-5596 -2798;1903 -5352 -2201;attackmove:1963 -5213 -1760;stop:2023 -5180 -1470;attackmove:2083 -5193 -1169;2143 -5285 -746;2203 -5304 -404;2263 -5303 '
        '-23;2323 -5322 530;2383 -5285 1029;stop:2443 -5143 1217;2503 -5113 1246;2563 -5113 1246;2623 -5113 1246;2683 -5113 1246;2744 -5113 1246;2804 -5113 '
        '1246;2864 -5113 1246;2924 -5113 1246;2984 -5113 1246;3044 -5113 1246;3104 -5113 1246;3164 -5113 1246;attackmove:3224 -5084 1275;3284 -4890 1513;3344 '
        '-4713 1821;3404 -4563 2221;3464 -4473 2666;3524 -4424 3211;3584 -4387 3834;3644 -4374 4477;moveto:3704 -4398 5110'),
    'C9': (
        'moveonpath:3 -19202 -12800;attackmove:66 -18604 -12800;126 -17973 -12800;186 -17329 -12800;stop:246 -16690 -12800;attackmove:309 -16289 -12759;372 '
        '-15943 -12609;435 -15398 -12374;498 -14963 -12152;561 -14567 -11887;624 -14286 -11625;moveonpath:687 -13918 -11283;750 -13494 -10854;813 -13036 '
        '-10374;876 -12576 -9878;939 -12122 -9375;1002 -11673 -8868;1062 -11250 -8381;1122 -10832 -7890;1182 -10416 -7397;1242 -10004 -6901;1302 -9594 '
        '-6403;1362 -9186 -5903;1422 -8781 -5401;1482 -8377 -4897;1542 -7975 -4392;1602 -7575 -3886;1662 -7177 -3378;1723 -6779 -2869;1783 -6384 -2359;1843 '
        '-5990 -1848;attackmove:1903 -5621 -1350'),
}


def selftest():
    bad = 0

    def case(name, lines, want):
        nonlocal bad
        got = sorted({c['kind'] for c in scan(read(lines)[1])}); ok = got == sorted(want.split()); bad += not ok
        print('%s %-58s -> %s%s' % ('ok  ' if ok else 'FAIL', name, ' '.join(got) or 'nothing', '' if ok else '   (want %s)' % (want or 'nothing')))

    def real(s):
        out, order = [], '?'
        for w in s.split(';'):
            w = w.strip()
            if ':' in w: order, w = w.split(':')
            t, x, z = w.split(); out.append((float(t), float(x), float(z), order))
        return ['OKT pos Tennessee %d %d %.1fm/s of 8/10.8 %s t %d' % (x, z, 5.0, o, t) for t, x, z, o in out]

    def sail(legs, v=8.0, dt=30.0, x=0.0, z=0.0, h=0.0):
        """legs = [(seconds, degrees per second)] -> (t, x, z, h)"""
        t, out = 0.0, []
        for sec, rate in legs:
            for _ in range(int(sec)):
                if t % dt == 0: out.append((t, x, z, h % 360))
                x += v * math.sin(math.radians(h)); z += v * math.cos(math.radians(h)); h += rate; t += 1
        return out
    okt = lambda tr, order='moveonpath', v=8.0: ['OKT pos A %d %d %.1fm/s of 8/10.8 %s t %d' % (x, z, v, order, t) for t, x, z, h in tr]
    bal = lambda tr, near: ['BAL t %d own 6/6 CA2 DD4 [Coghlan %d,%d v8.0 near %d] air0 | foe 1/1' % (t, x, z, near) for t, x, z, h in tr]

    def helm(tr, goal, follower=0, lim=1.0, moves=0.0):
        return ['HELM T 7 cls 9 side 0 t %.1f mode 3/0 gear 1/1 err -53.2 want 155.5 hdg %.1f goal %d %d at %d %d next 1000 rud 0.13/1.00 lever 0.08 hull 0.00 thr 0.69 lever 0.69 v 8.0 yaw 0.00 lim -1.00/1.00/%.2f plan 0 crowd 0.00 b38 0 human 0 follower %d'
                % (t, (h + 180) % 360 - 180, goal[0] + moves * t, goal[1], x, z, lim, follower) for t, x, z, h in tr]
    dbg = lambda tr: ['DBG S1 t%d Maki:100(%.1f,%.1f) Kiri:100(%.1f,%.1f)' % (t, x / 1000, z / 1000, x / 1000 + 1, z / 1000) for t, x, z, h in tr]
    me = lambda tr, order: ['ME t %.1f UNIT 1 Balt1 age 0.0 x %d z %d out -2164 cmd %s' % (t, x, z, order) for t, x, z, h in tr]
    ring, bend = sail([(300, 0), (1500, 0.3), (300, 0)]), sail([(600, 0), (90, 1.0), (600, 0)])
    for n, w in (('P1', 'path'), ('R3', 'path'), ('W8', ''), ('C9', '')): case('real track WW2OKIN_%s' % n, real(REAL[n]), w)
    case('one corner of 90 degrees, passed', okt(bend), '')
    case('a U-turn at the end of a path, passed', okt(sail([(600, 0), (225, 0.8), (600, 0)])), '')
    case('a square patrol: 8 corners the same way, 4 km legs', okt(sail([(500, 0), (90, 1.0)] * 8)), '')
    case('zigzag', okt(sail([(120, 0.4), (120, -0.4)] * 10)), '')
    case('a circle under moveonpath', okt(ring), 'path')
    case('the same circle to the left', okt(sail([(300, 0), (1500, -0.3), (300, 0)])), 'path')
    case('the same circle, 4 m/s', okt(sail([(300, 0), (1500, 0.3), (300, 0)], v=4.0)), 'path')
    case('a circle under attackmove', okt(ring, 'attackmove'), 'combat')
    case('a ship ordered to stop, drifts round', okt(sail([(1500, 0.3)], v=1.2), 'stop', 1.2), '')
    case('a ship that stands', okt(sail([(1500, 0.3)], v=0.0), 'moveonpath', 0.0), '')
    case('a map edge line: circle under cruise', me(ring, 'cruise'), 'path')
    case('a map edge line: a follower', me(ring, 'follow'), 'follower')
    case('a plane without an attack order (too fast: cut out)', me(sail([(1500, 0.6)], v=90.0, dt=5.0), 'nocommand'), '')
    case('a plane under an attack order', me(sail([(1500, 0.6)], v=50.0, dt=5.0), 'levelbomb'), 'plane')
    case('trace: a circle, the goal 9 km off stands still', helm(sail([(1500, 0.3)], dt=2.0), (9000, 9000)), 'goal')
    case('trace: the goal moves with the enemy', helm(sail([(1500, 0.3)], dt=2.0), (9000, 9000), moves=2.0), 'combat')
    case('trace: a follower', helm(sail([(1500, 0.3)], dt=2.0), (9000, 9000), follower=1), 'follower')
    case('trace: the rudder is damaged', helm(sail([(1500, 0.3)], dt=2.0), (9000, 9000), lim=0.1), 'rudder')
    case('auto-play line: a circle, enemy 40 km off', bal(ring, 40000), 'unknown')
    case('auto-play line: a circle, enemy 6 km off', bal(ring, 6000), 'combat')
    case('ship list with 100 m steps: a circle of 1.5 km', dbg(sail([(1500, 0.3)], dt=80.0)), 'unknown')
    case('ship list with 100 m steps: straight', dbg(sail([(1500, 0)], dt=80.0)), '')
    got = loops([(0, 0, [dict(ship='A', kind='path'), dict(ship='B', kind='path')], 0)], {'A'})[0][2]; ok = [c['kind'] for c in got] == ['loop', 'path']; bad += not ok
    print('%s --loop takes only the named ship out' % ('ok  ' if ok else 'FAIL'))
    print('CIRCLE SELFTEST %s' % ('FAIL %d' % bad if bad else 'PASS')); return 1 if bad else 0


if __name__ == '__main__': sys.exit(main())
