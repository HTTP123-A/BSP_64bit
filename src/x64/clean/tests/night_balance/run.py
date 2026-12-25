# run.py - the night missions on a plotting table: who sees, lights up and fires first, by day (as before B20.12's day clock) and by night.
#   python -B src/x64/clean/tests/night_balance/run.py [--stage DIR] [--runs 40] [--only ALT01,JM08] [--also-us] [--hour H] [--cut C] [--compare-radar] [--idle]     table (Markdown) on stdout
#   python -B src/x64/clean/tests/night_balance/run.py --test [--plant]  the table's own sums: known pairs with the ranges of the rule (no data needed)
# --compare-radar: every night twice, with the radar of the class table and with that of the day of the battle ([realism] radar_date, own/ships/radar_date.h)
# --idle: nobody commands the player's side: its groups keep the heading and the StartSpeed of the scene, as in a hidden flight. Compare THIS with a flight's log;
#         without it the player goes where the mission sends them (24.12: IJN37 820 s here, 1035 s flown: the Elco's old top speed and this)
# DIR = a data stage (overlay/ inside; default D:/BSP_work/b2011/data_B2011); game tables from BSP_GAME. Rules: balance_sim.cpp links the game's own.
# Not in it: damage, land, planes' attacks, torpedoes, the player's decisions. So it says who may fire when, never who wins.
import math, os, re, statistics, subprocess, sys, tempfile
sys.stdout.reconfigure(encoding='utf-8')
HERE = os.path.dirname(os.path.abspath(__file__)); C = os.path.dirname(os.path.dirname(HERE)); REPO = os.path.dirname(os.path.dirname(os.path.dirname(C)))
SEA = 310.0                                                                 # machine metres of a real km
SHARE = {0: 0.8, 1: 0.75, 2: 0.75, 3: 0.7}                                  # ShipGlobals.RealismOpenFire
# mission: scene, script cut, seconds, groups (id, side J/A, order, a, b, start s, units by name), marked group, extra units
S = {
 'ALT01': ('ijn/alt_coral', 1, 5400, [
    (1, 'J', 'hold', 0, 0, 0, 'Shoho|Senjo|Mogami|Takao|Kuma|Fubu[1-4]|Agano|Aki[1-4]|Maru[1-3]'), (2, 'A', 'chase', 1, 0, 0, 'Nevada|Wyoming|Arkansas|North[12]|Clem[1-4]')], 2, []),
 'ALT01 + scouts': ('ijn/alt_coral', 1, 5400, [
    (1, 'J', 'hold', 0, 0, 0, 'Shoho|Senjo|Mogami|Takao|Kuma|Fubu[1-4]|Agano|Aki[1-4]|Maru[1-3]'), (2, 'A', 'chase', 1, 0, 0, 'Nevada|Wyoming|Arkansas|North[12]|Clem[1-4]')], 2,
    [(10, 40, 160, 90, 'JapSub1'), (11, 40, 130, 90, 'JapSub2'), (12, 35, 160, 240, 'Shoho'), (13, 35, 160, 300, 'Shoho'), (14, 35, 160, 400, 'Shoho')]),
 'IJN37': ('cotp-ijn/shogo_two', 1, 4000, [
    (1, 'J', 'go', 0, 9000, 0, 'Amagi|Hizen|Yoshino|Tone|Chikuma|Hayate\\d|Mitsumine|Senjo|Hiruzen|Kita\\d'), (2, 'A', 'near', 0, 0, 0, 'Elco\\d+'), (3, 'A', 'hold', 0, 0, 0, 'BB\\d|CA\\d'),
    (4, 'A', 'near', 0, 0, 500, 'Ben\\d+')], 3, []),
 'IJN11': ('ijn/ijn_11_operation_to', 1, 5400, [
    (1, 'J', 'go', 2000, 1500, 0, 'Zao|Karasawa|Sakawa|Noshiro|Kita\\d|Yugu\\d'), (2, 'A', 'near', 0, 0, 0, 'Farra\\d'), (3, 'A', 'near', 0, 0, 0, 'Kidd\\d'), (4, 'A', 'near', 0, 0, 0, 'Gear[1-5]'), (5, 'A', 'near', 0, 0, 0, 'PT\\d')], -1, []),
 'IJN11 cargo': ('ijn/ijn_11_operation_to', 1, 3600, [
    (1, 'J', 'hold', 0, 0, 0, 'Zao|Karasawa|Sakawa|Noshiro|Kita\\d|Yugu\\d', (-1200, -1500)), (2, 'A', 'chase', 1, 0, 0, 'NC|LexBB\\d|Balt|Gear([6-9]|10)')], 2, []),
 'JM08': ('COTP-IJN/PRCPIJN/prcpijn_08_defend_guadalcanal', 1, 3600, [
    (1, 'J', 'hold', 0, 0, 0, 'Headquarter 01|Japanese AA truck .*|Shipyard 01|Japanese Patrolboat 01'), (2, 'A', 'go', 0, 0, 0, 'Missouri|Helena|Auilick|Stephen Potter|Bristol|Gleaves|Grayson|Macomb|LS[TM] \\d+|USTroopTransport \\d+'),
    (3, 'A', 'near', 0, 0, 100, 'Nevada|San Francisco')], 2, []),
 'JM08 Hosho': ('COTP-IJN/PRCPIJN/prcpijn_08_defend_guadalcanal', 1, 5400, [
    (1, 'J', 'hold', 0, 0, 0, 'Hosho|Isokaze|Fubuki'), (2, 'A', 'chase', 1, 0, 90, 'Hawaii|Pringle|Erben')], 2, []),
 'IJN16 landing': ('ijn/ijn_16_aleutians', 1, 3600, [
    (1, 'J', 'hold', 0, 0, 0, 'Arashima|Myoko|Yoshino|Fubu\\d+|Senjo|Ibu\\d|Aki\\d|Maru\\d'), (2, 'A', 'near', 0, 0, 0, 'Ben[1-7]'), (3, 'A', 'near', 0, 0, 0, 'Pepsi\\d|Brook[1-3]|Fletch[1-9]|Atlanta1'), (4, 'A', 'hold', 0, 0, 0, 'PT\\d')], 2, []),
 'IJN16 relief': ('ijn/ijn_16_aleutians', 1, 3600, [
    (1, 'J', 'near', 0, 0, 0, 'Arashima|Myoko|Yoshino|Fubu\\d+'), (2, 'A', 'near', 0, 0, 0, 'NO\\d|Brook[45]|TroopTrans\\d|Fletch1[0-5]'), (3, 'A', 'near', 0, 0, 0, 'SD1|NC1|Balt[12]|Gear\\d')], 3, []),
 'ESMP04': ('ijn/esmp/04_solomon_sea', 0.5, 3000, [
    (1, 'J', 'near', 0, 0, 0, 'Ayanami|Sendai|Shikinami|Uranami|Nagara|Asagumo|Hatsuyuki|Shirayuki|Teruzuki', 'forced'), (2, 'A', 'near', 0, 0, 0, 'Walke|Benham|Preston|Gwin'), (3, 'A', 'near', 0, 0, 0, 'South Dakota')], 2, []),
 'ESMP07': ('ijn/esmp/07_surigao', 0.8, 4000, [
    (1, 'J', 'go', 0, 0, 0, 'Fuso|Yamashiro|Mogami|Michishio|Yamagumo|Asagumo|Shigure', 'forced'),
    (2, 'A', 'hold', 0, 0, 0, 'Pennsylvania|California|Tennessee|Mississippi|Maryland|West Virginia|Shropshire|Boise|Phoenix|Columbia|Denver|Minneapolis|Portland|Louisville'),
    (3, 'A', 'near', 0, 0, 0, 'Newcomb|Richard P\\. Leary|Albert W\\. Grant|Hutchins|Daly|Bache|Arunta|Killen|Beale')], 2, []),
 'JM04': ('COTP-IJN/PRCPIJN/prcpijn_04_coral_sea', 0.75, 4000, 'auto', -1, []),
 'JM10': ('COTP-IJN/PRCPIJN/ijn_10_sydney', 0.5, 4000, 'auto', -1, []),
 'IJN23': ('ijn/ijn_23_def_fiji', 1, 5400, [
    (1, 'J', 'hold', 0, 0, 0, 'Kongo|Haruna|Myogi|Tosa|Ishizuchi|Tajima|Ishikari|Norikura|Mutsuki\\d'), (2, 'A', 'near', 0, 0, 0, 'Monty\\d|SD\\d|Allen\\d', 'forced')], 2, []),
}
# the scripts after the layer nightbal: what changes on the table (groups that start later); a gate also opens by itself after so many seconds
PT = [(2, 'A', 'near', 0, 0, 0, 'Elco([1-9]|1\\d|2[0-5])'), (5, 'A', 'near', 0, 0, 90, 'Elco(2[6-9]|[34]\\d|50)')]
FIXED = {
 'IJN37': lambda g: [g[0]] + PT + g[2:],
 'IJN11': lambda g: [x if x[0] not in (2, 3) else x[:5] + ({2: 90, 3: 180}[x[0]],) + x[6:] for x in g],
}
GATE = {'ALT01': 600, 'ALT01 + scouts': 600}
LAST = {'IJN37': (5, 1200)}                                                 # the last wave is the one that counts
US = {'USN08': ('usn/usn_8_cape', 1, 0), 'USN10': ('cotp-usn/prcpus/usn_05_guadalcanal_1st_battle', 1, 1.8), 'USN12': ('usn/usn_12_augusta', 1, 0), 'BSM05': ('bsm/bsm_05_raid_on_balikpapan', 1, 3.25),
      'CRIJNE': ('chg/ac_escape', 1, 0), 'USDA': ('cotp-usn/def_aleutians', 1, 0), 'USNFJ': ('cotp-usn/us_fiji', 1, 0),
      'WW2SAVO': ('newmis/ww2_savo_island', 1, 1), 'WW2TASS': ('newmis/ww2_tassafaronga', 1, 23)}
# a group whose approach counts: metres = the end of the run (torpedoes of a boat 1200, guns of the landing force on the HQ 3300)
WATCH = {'IJN37': (2, 1200), 'IJN11': (3, 2000), 'JM08': (2, 2000), 'IJN16 landing': (2, 2000)}
TYPE = {'Destroyer': 0, 'Cruiser': 1, 'BattleShip': 3}


def tool(out):
    """balance_sim with the game's own detection.cpp"""
    src = [HERE + '/balance_sim.cpp', C + '/own/ships/detection.cpp', C + '/own/ships/radar_date.cpp']; exe = os.path.join(out, 'balance_sim.exe'); os.makedirs(out, exist_ok=True)
    if os.name == 'nt':
        sys.path.insert(0, os.path.join(REPO, 'tools', 'build')); import toolchain
        r = subprocess.run([toolchain.tool('cl.exe'), '/nologo', '/std:c++20', '/EHsc', '/O2', '/W3', '/D_CRT_SECURE_NO_WARNINGS', '/DNOMINMAX', '/I' + C, '/Fo' + out + '\\', '/Fe' + exe] + src, env=toolchain.env(), capture_output=True, cwd=out)
    else: r = subprocess.run(['g++', '-std=c++20', '-O2', '-Wall', '-Wno-unknown-pragmas', '-I' + C, '-pthread', '-o', exe] + src, capture_output=True)
    if r.returncode: sys.exit('balance_sim does not build:\n' + (r.stdout + r.stderr).decode('utf-8', 'replace')[-3000:])
    return exe


def speeds(lua):
    """{class id: MaxSpeed} of zz_realism_speeds.lua: what the game sails at (mklib reads vehicleclasses.lua only: an Elco made 25.7 m/s here and 21.1 in the game)"""
    return {int(i): float(v) for i, v in re.findall(r'^V\((\d+), "MaxSpeed", ([\d.]+)\)', lua, re.M)}


class Data:
    """scene + tables of one stage"""
    def __init__(s, stage):
        os.environ['MK_STAGE'] = stage; sys.path.insert(0, os.path.join(REPO, 'tools', 'missionkit')); import mklib as M
        s.M = M; s.C = M.Classes(); auto = 'scripts/datatables/autoload/'
        lua = M.read_text(M.game_path(auto + 'zz_realism_x_recon.lua')); y = M.read_text(M.game_path(auto + 'zz_realism_y_detection.lua'))
        s.rc = {int(a): (float(b), float(d)) for a, b, d in re.findall(r'^RcShip\((\d+), ([\d.]+), [\d.]+, ([\d.]+)', lua, re.M)}
        s.of = {int(a): (int(b), float(c) if c else 1) for a, b, c in re.findall(r'^RcSet\((\d+), (\d+)(?:, ([\d.]+))?', lua, re.M)}
        s.speed = speeds(M.read_text(M.game_path(auto + 'zz_realism_speeds.lua')))
        b = re.search(r'RealismNightLookout = \{(.*?)\n\}', y, re.S); s.look = {int(i): float(v) for i, v in re.findall(r'\[(\d+)\] = ([\d.]+)', b[1])} if b else {}

    def units(s, scene):
        """[(name, side, class id, x, z, hidden, heading in degrees, StartSpeed)]"""
        M = s.M; out = []
        for e in M.parse_scene(M.game_path('universe/scenes/missions/' + scene + '.scn'))['ents']:
            if e.world is None: continue
            t = M.val(e, 'Type'); i = s.C.by_enum.get(('ShipClasses', t)) if e.kind in M.SHIPKINDS else s.C.by_enum.get(('LandFortClasses', t)) if e.kind == 'CommandBuilding' or 'coastal' in str(t) else None
            if i is None: continue
            out.append((e.name, M.side_of(e) or 'Allied', i, *e.pos, M.val(e, 'Hidden') is True, e.hdg(), float(M.val(e, 'StartSpeed') or 0)))
        return out

    def line(s, group, u, forced=False, at=None):
        c = s.C.by_id[str(u[2])]; rc, size = s.of.get(u[2], (None, 1.0)); eye, radar = s.rc.get(rc, (c['sight'] or 6000.0, 0.0))   # without a row: the class's own
        x, z = at or (u[3], u[4])
        return 'unit %d %d %.1f %.1f %.2f %.1f %.1f %.3f %.1f %d %d %s' % (group, u[2], x, z, 0 if c['kind'] == 'fort' else s.speed.get(u[2]) or c['speed'] or 14.0, eye, radar, size, c['gun'], TYPE.get(c['type'], 4), forced, u[0])


def scenario(d, key, hour, cut=None, fixed=False, dated=True, idle=False):
    scene, own_cut, end, groups, mark, scouts = S[key]; us = d.units(scene); watch = (LAST.get(key) if fixed else None) or WATCH.get(key)
    if fixed and key in FIXED: groups = FIXED[key](groups)
    out = ['clock %g %g 1' % (hour, own_cut if cut is None else cut), 'end %d' % end, 'mark %d' % mark] + ['look %d %g' % i for i in d.look.items()] + ['share %d %g' % i for i in SHARE.items()] + (['watch %d %d' % watch] if watch else []) + ['scene missions/' + scene.lower()] * dated
    if groups == 'auto': groups = clusters(us)
    for g in groups:
        ident, side, order, a, b, start, names = g[:7]; more = g[7] if len(g) > 7 else None
        mine = [u for u in us if (names(u) if callable(names) else re.fullmatch(names, u[0]) and u[1] == {'J': 'Japanese', 'A': 'Allied'}[side])]
        if not mine: continue
        if idle and (side == 'A') == (key in US): order, a, b, start = 'steady', mine[0][6], mine[0][7], 0
        elif idle and S[key][3] == 'auto' and not mine[0][7]: order = 'hold'     # no plan here and no StartSpeed: it waits at its place (USN12: three destroyers, flown 24.12)
        out.append('group %d %d %s %s %s %s' % (ident, side == 'J', order, a, b, start)); shift = (0, 0)
        if isinstance(more, tuple): shift = (more[0] - mine[0][3], more[1] - mine[0][4])
        out += [d.line(ident, u, more == 'forced', (u[3] + shift[0], u[4] + shift[1])) for u in mine]
    for ident, spread, bearing, start, base in scouts:                      # a scout plane: eye 12000 (Jake) / 9000, 60 m/s
        u = next(u for u in us if u[0] == base); jake = base.startswith('JapSub')
        out += ['group %d 1 scout %g %g %g' % (ident, spread, bearing, start), 'unit %d 0 %.1f %.1f %g %g 0 1 0 4 0' % (ident, u[3], u[4], 60, 12000 if jake else 9000)]
    return out


def clusters(us):
    """a scene without a plan here: the visible ships of a side within 1.5 km of each other are a group that steams at the nearest enemy"""
    out, left = [], [u for u in us if not u[5]]
    while left:
        g = [left.pop(0)]; grown = True
        while grown:
            new = [u for u in left if u[1] == g[0][1] and any(math.hypot(u[3] - v[3], u[4] - v[4]) < 1500 for v in g)]; grown = bool(new); g += new; left = [u for u in left if u not in new]
        if g[0][1] in ('Japanese', 'Allied'): out.append((len(out) + 1, g[0][1][0], 'near', 0, 0, 0, (lambda k: lambda u: u in k)(g)))
    return out


KEYS = ('Jsees', 'Asees', 'Aradar', 'Jradar', 'Jfires', 'Afires', 'mark', 'markRadar', 'watch', 'near')
def simulate(exe, lines, runs, tmp):
    p = os.path.join(tmp, 's.txt'); open(p, 'w').write('\n'.join(lines) + '\n'); r = subprocess.run([exe, p, str(runs)], capture_output=True, text=True)
    if r.returncode: sys.exit('balance_sim: ' + r.stderr)
    rows = [[float(v) for v in l.split()] for l in r.stdout.splitlines()]; out = {}
    for i, k in enumerate(KEYS):
        got = [(x[2 * i], x[2 * i + 1]) for x in rows if x[2 * i] >= 0]
        out[k] = (statistics.median(g[0] for g in got), statistics.median(g[1] for g in got), len(got) / len(rows)) if got else None
    out['gun'] = tuple(statistics.mean(x[-3 + j] for x in rows) / 60 for j in (0, 1, 2)); return out


def cell(m): return '-' if m is None else '%d s @ %.1f km%s' % (m[0], m[1] / SEA, '' if m[2] > .99 else ' (%d %%)' % round(m[2] * 100))
HEAD = '| màn | giờ | N nhận dạng ĐM | ĐM nhận dạng N | ra-đa ĐM bắt N | N bắn được | ĐM bắn được | nhóm chính bị N nhận dạng | phút-tàu bắn 5 phút đầu N / ĐM | nhóm áp sát: N thấy → tới nơi (N bắn trước đó, phút-tàu) |\n|---|---|---|---|---|---|---|---|---|---|'
def row(key, hour, r): return '| %s | %s | %s | %s | %s | %s | %s | %s | %.0f / %.0f | %s |' % (key, hour, *(cell(r[k]) for k in ('Jsees', 'Asees', 'Aradar', 'Jfires', 'Afires', 'mark')), *r['gun'][:2], '-' if key not in WATCH else '%s → %s (%.0f)' % (cell(r['watch']), cell(r['near']), r['gun'][2]))


def sails_as_in_the_game(exe, tmp, plant=''):
    """[what is wrong]: a unit has the top speed of the realism table, and a side nobody commands keeps the scene's course and StartSpeed (24.12: contact 200 s too early here)"""
    d = Data.__new__(Data); d.rc, d.of = {}, {}; d.speed = {} if plant == 'class speed' else speeds('V(27, "MaxSpeed", 21.09)   -- Elco PT 80\'\n-- V(20, "MaxSpeed", 1)\n')
    d.C = type('Classes', (), {'by_id': {'27': dict(sight=6000.0, kind='ship', speed=25.72, gun=0, type='TorpedoBoat')}}); bad = []
    v = float(d.line(1, ('Elco1', 'Allied', 27, 0, 0, False)).split()[5])
    if v != 21.09: bad.append('an Elco makes %.2f m/s, the game gives it 21.09' % v)
    course = 'chase 2 0' if plant == 'idle side' else 'steady 90 10'
    got = simulate(exe, ['clock 12 1 1', 'end 3000', 'mark 2', 'group 1 1 %s 0' % course, 'group 2 0 hold 0 0 0', 'unit 1 300 0 0 15 10000 0 1 0 4 0', 'unit 2 20 20000 0 15 9000 0 1 0 4 0'], 20, tmp)['Jsees']
    if got is None or abs(got[0] - 1000) > 45: bad.append('a ship on its course at 10 m/s has 20000 m to an enemy it sees at 10000: %s, wanted 1000 s' % (got,))
    return bad


def test(exe, tmp, plants):
    """two ships closing on each other: the ranges the rule promises"""
    base = ['share 3 0.7', 'share 1 0.75', 'share 0 0.8', 'look 300 1.25', 'end 3000', 'mark 2', 'group 1 1 near 0 0 0', 'group 2 0 near 0 0 0']
    def pair(radar, hour=0, cut=1, forced=0): return ['clock %g %g 1' % (hour, cut)] + base + ['unit 1 300 0 0 15 10000 0 1 9000 1 %d' % forced, 'unit 2 20 0 20000 15 10000 %d 1 9000 1 0' % radar]
    bad = []
    def near(what, got, want, off=70):
        if got is None or abs(got[1] - want) > off: bad.append('%s: %s, wanted %d m' % (what, got, want))
    r = simulate(exe, pair(0, 12), 20, tmp); near('day, eyes of J', r['Jsees'], 10000); near('day, eyes of A', r['Asees'], 10000); near('day, J fires', r['Jfires'], 6750)
    r = simulate(exe, pair(0), 20, tmp); near('night, J with lookouts', r['Jsees'], 3750); near('night, A sees the flash', r['Asees'], 3700, 120)
    r = simulate(exe, pair(0, 6), 20, tmp); near('dawn, no lookout bonus', r['Jsees'], 6500)
    r = simulate(exe, pair(9000), 20, tmp); near('radar', r['Aradar'], 9000); near('a star shell shows J first', r['Asees'], 4300, 130)
    r = simulate(exe, pair(9000, 0, .5), 20, tmp); near('script cut: radar', r['Aradar'], 4500); r = simulate(exe, pair(0, 0, .5), 20, tmp); near('script cut: the eye keeps the stronger one', r['Jsees'], 3750)
    r = simulate(exe, pair(0, 0, 1, 1), 20, tmp); near('forced: A fires at its own range', r['Afires'], 6750); near('the flash is seen from afar', r['Jsees'], 6700, 200)
    bad += sails_as_in_the_game(exe, tmp)
    for p in ('class speed', 'idle side') if plants else ():
        caught = sails_as_in_the_game(exe, tmp, p); print('PLANT %s: %s' % (p, 'caught: ' + caught[0] if caught else 'NOT CAUGHT')); bad += [] if caught else ['plant %s not caught' % p]
    print('balance_sim: ' + ('ok (12 ranges of the rule, 2 of the way ships sail)' if not bad else 'FAIL\n  ' + '\n  '.join(bad))); return 1 if bad else 0


def main(a):
    get = lambda k, v: a[a.index(k) + 1] if k in a else v
    cut = float(get('--cut', '0')) or None
    with tempfile.TemporaryDirectory(prefix='night_balance_') as tmp:
        exe = os.environ.get('BALANCE_SIM') or tool(tmp)
        if '--test' in a: return test(exe, tmp, '--plant' in a)
        for k, (scene, c, _) in US.items() if '--also-us' in a else (): S[k] = (scene, c, 3000, 'auto', -1, [])
        d = Data(get('--stage', 'D:/BSP_work/b2011/data_B2011')); runs = int(get('--runs', '40')); only = get('--only', ''); print(HEAD)
        for key in S:
            if only and not any(key.startswith(o) for o in only.split(',')): continue
            night = US[key][2] if key in US else 0
            cases = [(12, 'trưa (trước)', False), (night, 'đêm (sau)', False)] + [(night, 'đêm + nightbal', True)] * (key in FIXED or key in GATE)
            if '--hour' in a: cases.append((float(get('--hour', '0')), 'giờ ' + get('--hour', ''), False))
            if '--compare-radar' in a: cases = [(h, n + t, f, day) for h, n, f in cases[1:] for t, day in ((', ra-đa bảng lớp', False), (', ra-đa theo ngày', True))]
            for hour, name, fixed, dated in [(*c, True)[:4] for c in cases]:
                got = simulate(exe, scenario(d, key, hour, cut if hour != 12 else None, fixed, dated, '--idle' in a), runs, tmp)
                if fixed and key in GATE: got['mark'] = min([m for m in (got['mark'], got['markRadar'], (GATE[key], 0, 1)) if m], key=lambda m: m[0])
                print(row(key, name, got), flush=True)
    return 0


if __name__ == '__main__': sys.exit(main(sys.argv[1:]))
