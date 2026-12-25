"""test_normandy.py - every offline check of WW2NORM "Normandy: Omaha Beach" (eight stages, landing, change of role), with their plants.

  python -B tests/test_normandy.py STAGE WORKDIR [--quick]     STAGE = a data stage with layer newmis that has WW2NORM (r4_norm.py)
validate, compile C1-C7, both with plants; mock: idle, random and the own scenarios (careful, average, careless player; craft lost, craft that never get a place, craft stuck on the sand, transports
lost, columns through, the player's unit lost seven times) on three difficulties with a fresh start from every checkpoint; mock plants; then the promises of the design,
each read from the logs and each with a planted fault: see PROMISES; the player holds a unit of his side from the first second and after every load (HOLD). Jobs run three at a time. The scene's own checks (N1-N9) are newmis/layer.py --check --plant.
No game runs here: guns, damage, AI, driving columns, light and frame time are not tested."""
import concurrent.futures as cf, glob, json, os, re, subprocess, sys

HERE = os.path.dirname(os.path.abspath(__file__)); KIT = os.path.dirname(HERE)
if len(sys.argv) < 3: raise SystemExit(__doc__)
sys.path.insert(0, KIT)
import mk_mock
STAGE, WORK = os.path.abspath(sys.argv[1]), os.path.abspath(sys.argv[2]); QUICK = '--quick' in sys.argv
JS = 'missions/ww2_normandy.json'; OUT, LOG = os.path.join(WORK, 'c'), os.path.join(WORK, 'mock')
MK = [sys.executable, '-B', os.path.join(KIT, 'mk.py'), '--from', STAGE]
fails = []


def note(name, ok, text=''):
    print('%-52s %s%s' % (name, 'PASS' if ok else 'FAIL', '  | ' + text[:260] if text else ''), flush=True)
    if not ok: fails.append(name)


def run(a):
    name, cmd, has = a
    r = subprocess.run(cmd, capture_output=True, text=True, encoding='utf-8', errors='replace', cwd=KIT, env=dict(os.environ, NEWMIS_ONLY3='WW2NORM', OPENBLAS_NUM_THREADS='1', PYTHONIOENCODING='utf-8'))
    t = r.stdout + r.stderr
    with open(os.path.join(WORK, re.sub(r'\W+', '_', name) + '.txt'), 'w', encoding='utf-8') as f: f.write(t)
    ok = r.returncode == 0 and (has is None or re.search(has, t) is not None)
    last = [l.strip() for l in t.splitlines() if l.strip()]; bad = [l for l in last if 'FAIL' in l or 'MISSED' in l or 'NOT ' in l]
    return name, ok, (re.search(has, t).group(0) if ok and has else '%d runs' % len(re.findall(r'(?m)^\w+ .*\bPASS\b', t)) if ok else (['crashed: signal %d (run it again)' % -r.returncode] if r.returncode < 0 else bad or last or ['no output'])[0])


# ---- the promises of the design. logs: {'<scenario>_<difficulty>_<seed>': text}, m: the mission JSON -> list of faults
def end(t): return re.search(r'NORM end (\w+) (\w+) t (\d+) ashore (\d+) men (\d+) transports (\d+) columns (\d+) posts (\d+)', t)
def stage_len(t, n):
    a, b = (re.search(r'(?m)^ *([\d.]+) MK \S+ stage %d %s' % (n, w), t) for w in ('start', 'done')); return float(b[1]) - float(a[1]) if a and b else 9999
def ashore(logs, bot): return [int(end(t).group(4)) for n, t in logs.items() if n.startswith(bot) and end(t)]


def numbers(logs, m):
    """the numbers in the texts are the numbers of the rules, in every language"""
    R, S, p, bad = m['rules'], m['strings'], m['mk']['key_prefix'], []
    need = {'obj_p1': (R['craft_needed'], R['craft_total'], R['men_needed']), 'score_main': (R['craft_needed'], R['men_needed']), 'obj_s2': (R['posts_wanted'], 18)}
    for k, ns in need.items():
        for lang, x in S[p + k].items():
            have = [int(i) for i in re.findall(r'\d+', re.sub(r'#[^#]*#', '', x))]
            if not set(ns) <= set(have): bad.append('%s %s says %s, the rules %s' % (k, lang, have, ns))
    for d, (few, all_) in enumerate(zip(R['raiders_shot_for_less'], R['raiders'])):
        if not few <= all_: bad.append('difficulty %d: %d groups to shoot down, %d come' % (d, few, all_))
    return bad


def posts_matter(logs, m):
    """a strongpoint left standing costs landing craft: the careful player's craft fare better than the careless one's, and none is lost to guns that are out"""
    a, b = ashore(logs, 'win_careful'), ashore(logs, 'loss_careless')
    return [] if a and b and sum(a) / len(a) > sum(b) / len(b) and min(a + b) < 48 else ['craft ashore: careful %s, careless %s' % (a, b)]


def morning_matters(logs, m):
    """planes shot down in the morning are missing in the counter-attack; casemates out weaken the guns in the lane"""
    n = lambda name: len(re.findall(r'MK \S+ wave Counter\d \d+ units', logs.get(name, '')))
    bad = [] if n('win_careful_1_1') == n('loss_columns_1_1') < n('win_unit_lost_1_1') + 1 and n('win_careful_1_1') < 3 else ['counter waves with all raiders shot: %d of 3' % n('win_careful_1_1')]
    if not re.search(r'effect hoc 6/6 fire of the lane guns 0\.\d+ -> 0\.40', logs.get('win_careful_1_1', '')): bad.append('no effect of the six casemates')
    return bad


def roles(logs, m):
    """bomber, ship, plane, ship, plane: one key takes the player on, and without the key he is left where he is"""
    t = logs.get('win_careful_1_1', ''); seq = re.findall(r'NORM role (\S+) left', t); kind = ''.join('p' if re.match(r'P38|Scout|Strike', x) else 's' for x in seq)
    bad = [] if kind.startswith('spsp') and len(seq) >= 8 else ['roles %s' % seq]
    if re.search(r'NORM role', logs.get('idle_1_1', '')): bad.append('a role was forced on a player who pressed nothing')
    return bad


def unit_lost(logs, m):
    """the player's unit is lost: two seconds later he has another one"""
    t = logs.get('win_unit_lost_1_1', ''); bad = []
    lost = [float(x) for x in re.findall(r'(?m)^ *([\d.]+) LOST the player', t)]; sel = [float(x) for x in re.findall(r'(?m)^ *([\d.]+) SELECT', t)]
    if len(lost) < 6: bad.append('only %d units lost: it tests nothing' % len(lost))
    for x in lost:
        if not any(x <= s <= x + 2 for s in sel): bad.append('lost at %.0f s, no unit within 2 s' % x)
    return bad


def goes_on(logs, m):
    """a destroyer the player has left goes on with the way of the plan"""
    n = sum(len(re.findall(r'NORM (\S+) goes on with stage', t)) for t in logs.values())
    return [] if n >= 3 else ['only %d destroyers went on' % n]


def late_waves(logs, m):
    """no wave of a stage comes after that stage: nothing turns up that was sent home before it came"""
    of = {w['group']: s['n'] for s in m['stages'] for w in s.get('waves', [])}; bad = set()
    for n, t in logs.items():
        for x in re.finditer(r'MK \S+ wave (\S+) \d+ units', t):
            done = re.findall(r'MK \S+ stage (\d) done', t[:x.start()])
            if x[1] in of and str(of[x[1]]) in done: bad.add('%s: %s of stage %d after its end' % (n, x[1], of[x[1]]))
    return sorted(bad)


def in_time(logs, m):
    """what is sent gets there: at the speed the game gives the class, every attacker reaches the ships and every craft the sand before its stage is over"""
    C = mk_mock.class_table(); P = {x['name']: x for k in ('units', 'bases', 'points') for x in m[k]}; bad = []; st = {s['n']: s for s in m['stages']}; R = m['rules']
    far = lambda a, b: ((a['x'] - b['x']) ** 2 + (a['z'] - b['z']) ** 2) ** 0.5
    lim = lambda n: max(c['t'] for c in st[n]['end']['any'] if 't' in c); soon = lambda n: min([c['t'] for x in st[n]['end']['any'] for c in x.get('all', []) if 't' in c] or [lim(n)])
    groups = {g['id']: g['units'] for g in m['groups']}
    line = [dict(x=x, z=z) for x, z in [p['points'][-1] for p in m['paths'] if re.match(r'NORM_(Mc|Ca|Do|Fr|Sa|Ta)', p['name'])]]; anchor = [P[n] for n in groups['Transports']]
    # who, whose place, how near is near enough, how many seconds there are after the start of the wave's stage
    for kind, to, near, have in (('Raider', [P[n] for n in P if P[n].get('group', '').startswith('DD_')], 2500, soon(2) + soon(3)), ('Counter', line + anchor, 2500, 290 + min(R['column_s'])), ('Night', anchor, 2500, lim(8)), ('Boats', anchor, 2500, lim(8)), ('UBoat', anchor, 2000, lim(8))):
        for s in m['stages']:
            for w in s.get('waves', []):
                if not w['group'].startswith(kind): continue
                u = P[groups[w['group']][0]]; v = C.get(u['class_id'])['speed'] * (0.85 if u.get('cat') == 'plane' else 1); t = w['at']['t'] + max(0, min(far(u, q) for q in to) - near) / v
                if t > have - 20: bad.append('%s is there after %.0f s, the time is %.0f s' % (w['group'], t, have))
    sand = [dict(x=p['points'][0][0], z=p['points'][0][1]) for p in m['paths'] if re.match(r'LP_\w+_Way', p['name'])]; last = 0
    for w in st[4]['waves']:
        if w['group'].startswith('LCVP'):
            last = max(last, w['at']['t']); t = max(min(far(P[n], q) for q in sand) / C.get(P[n]['class_id'])['speed'] for n in groups[w['group']])
            if t * 1.25 > R['craft_limit_s']: bad.append('%s needs %.0f s to the sand, the limit is %d s' % (w['group'], t, R['craft_limit_s']))
    if last + R['craft_limit_s'] > lim(4): bad.append('stage 4 ends before the last craft may arrive')
    return bad


def few_ships(logs, m):
    """three destroyers left: the screen is three, and it is a success"""
    t = logs.get('win_few_ships_1_1', '')
    return [] if re.search(r'NORM the screen of 3 has waited|NORM ready with 3', t) and re.search(r'OBJSTATE NormScreen completed', t) else ['screen: %s' % re.findall(r'NORM the screen[^\n]*|OBJSTATE NormScreen \w+', t)]


def nothing_to_do(logs, m):
    """never more than four minutes of real time without anything to do: landing with every strongpoint out, search, screen"""
    bad = []; t = logs.get('win_all_out_1_1', ''); d = stage_len(t, 4)
    if not re.search(r'NORM \d+ craft land unhindered', t): bad.append('no landing without strongpoints: it tests nothing')
    if d > 240: bad.append('landing with every strongpoint out: %.0f s' % d)
    for n, x in logs.items():
        if 'stage 5 done' in x and stage_len(x, 5) < 9999 and stage_len(x, 5) > 246: bad.append('%s: search %.0f s' % (n, stage_len(x, 5)))
        if 'stage 7 done' not in x or stage_len(x, 7) == 9999: continue
        a, b = (float(re.search(r'(?m)^ *([\d.]+) MK \S+ stage 7 %s' % w, x)[1]) for w in ('start', 'done')); at, k, real = a, 1.0, 0.0     # the clock of the player: x4 while it is calm
        for y in re.finditer(r'(?m)^ *([\d.]+) MK \S+ timecomp x([\d.]+) (on|off)', x):
            u = float(y[1])
            if a <= u <= b: real += (u - at) / k; at = u
            if u <= b: k = float(y[2]) if y[3] == 'on' else 1.0
        real += (b - at) / k
        if real > 240: bad.append('%s: dusk %.0f s of the player' % (n, real))
    return bad


def one_key(logs, m):
    """the key of the change of role is heard in play and does nothing else there: an action of IG_ALWAYS without Space"""
    inp = open(os.path.join(str(mk_mock.M.GAME), 'scripts', 'datatables', 'Inputs.lua'), encoding='latin-1').read(); bad = []
    own = open(os.path.join(KIT, m['mk']['script']), encoding='utf-8').read(); i = re.search(r'Mission\.Key, Mission\.KeyName = (IC_\w+), "Enter"', own)
    if not i: return ['no key in the script']
    b = re.search(r'(?s)\[%s\] =\s*\{.*?\n\t\},' % i[1], inp)
    if not b or 'IG_ALWAYS' not in b[0]: bad.append('%s is not heard in play' % i[1])
    if not b or 'KC_RETURN' not in b[0] or 'KC_SPACE' in b[0]: bad.append('%s: %s' % (i[1], re.findall(r'KC_\w+', b[0] if b else '')))
    if re.search(r'"inputID"\] = \{ (?!Mission\.Key \})', own): bad.append('a listener for another key')
    if 'HackPressInput(' in open(os.path.join(KIT, 'flights', 'bot_ww2_normandy.lua'), encoding='utf-8').read().replace('-- Enter. HackPressInput', ''): bad.append('the bot presses with HackPressInput, no listener hears that')
    return bad


def time(logs, m):
    """a won mission lasts 25 to 40 minutes, and no stage outlasts its limit (nothing waits for one event)"""
    bad = []
    lim = {s['n']: max(c['t'] for c in s['end']['any'] if 't' in c) for s in m['stages']}
    for n, t in logs.items():
        st = {int(a): float(x) for x, a in re.findall(r'(?m)^ *([\d.]+) MK \S+ stage (\d) start', t)}; dn = {int(a): float(x) for x, a in re.findall(r'(?m)^ *([\d.]+) MK \S+ stage (\d) done', t)}
        for i, x in dn.items():
            if i in st and x - st[i] > lim[i] + 2: bad.append('%s: stage %d lasted %.0f s, limit %d' % (n, i, x - st[i], lim[i]))
        e = end(t)
        if e and e.group(1) == 'won' and not n.startswith('random') and not 25 <= int(e.group(3)) / 60 <= 40: bad.append('%s won after %.0f min' % (n, int(e.group(3)) / 60))
        if not e and 'cp' not in n: bad.append('%s has no end' % n)
    return bad


def losses(logs, m):
    """each of the five ways to lose is reached and says why; no single loss ends the mission"""
    why = {end(t).group(2) for n, t in logs.items() if end(t) and end(t).group(1) == 'lost'}; miss = {'craft', 'men', 'transports', 'columns', 'fleet'} - why
    one = [n for n, t in logs.items() if end(t) and end(t).group(1) == 'won' and (int(end(t).group(6)) < 5 or int(end(t).group(7)) == 1)]
    return (['never lost by %s' % sorted(miss)] if miss else []) + ([] if one else ['no won run with a transport lost or a column through'])


def columns_arrive(logs, m):
    """a column that comes through stands at the sand: its head has not gone past the end of the road, which is a ring, and starts again inland"""
    t = '\n'.join(logs.values()); at = [float(x) for x in re.findall(r'reached the beach t \d+\n[^\n]*CONVOY \S+ stops, its head (-?\d+) m before', t)]
    return ['row past the end of the road'] * bool(re.search(r'CONVOY .* starts again inland', t)) + ([] if at and max(at) < 60 else ['columns stop %s m before the end of the road' % at])


def lanes_apart(logs, m):
    """one look from the middle does not solve the search: a plane over one lane is out of the range of the next"""
    p = {n['name']: n for n in m['points'] if re.match(r'Lane_[ABC]$', n['name'])} if 'points' in m else {}
    d = [((a['x'] - b['x']) ** 2 + (a['z'] - b['z']) ** 2) ** 0.5 for i, a in p.items() for j, b in p.items() if i < j]
    r = max(m['rules']['found_range'], m['rules']['empty_range'])
    return [] if len(d) == 3 and r < min(d) else ['lanes %s m apart, range %d' % ([round(x) for x in d], r)]


def screen(logs, m):
    """stage 7: Enter ends the wait only when the screen stands, and in stage 8 every destroyer left alone turns on the boats"""
    bad, some = [], 0
    for n, t in logs.items():
        for x in re.findall(r'NORM ready with (\d) destroyers', t):
            some += 1
            if int(x) < m['rules']['screen_wanted'] and 'lost' not in n: bad.append('%s: ready with %s' % (n, x))
    if not some: bad.append('Enter never ended the wait')
    k = len(set(re.findall(r'NORM (\S+) against (?:SBoot|UBoot)', logs.get('win_average_1_1', ''))))
    return bad + ([] if k >= 3 else ['only %d destroyers turned on the boats' % k])


def next_strike(logs, m):
    """the end of a column does not take the fighter-bombers for the next one out of the player's hands"""
    bad = []
    for n in ('win_careful_1_1', 'win_average_1_1'):
        t = logs.get(n, '')
        for a in re.finditer(r'NORM column (\d) (destroyed|reached the beach) t', t):
            i, rest = int(a.group(1)), t[a.end():].split('NORM column')[0]
            here = i < 3 and re.search(r'wave Strike%d 1 units' % (i + 1), t[:a.start()]); o = re.search(r'NORM (offer|role) (\S+)', rest)
            if here and o and not o.group(2).startswith('Strike'): bad.append('%s: after column %d %s' % (n, i, o.group(2)))
    return bad


def peak(logs, m):
    """units alive at the largest moment stay far below the template battle"""
    v = [sum(map(int, x)) for t in logs.values() for x in re.findall(r'units own (\d+)\+(\d+) foe (\d+)\+(\d+)', t)]
    return [] if v and max(v) < 90 else ['%s units' % (max(v) if v else 'no')]


sub = lambda a, b: lambda logs, m: ({n: t.replace(a, b) for n, t in logs.items()}, m)
def swap(logs, m): return {n.replace('win_careful', 'x').replace('loss_careless', 'win_careful').replace('x', 'loss_careless'): t for n, t in logs.items()}, m
def text_plant(logs, m): m = json.loads(json.dumps(m)); m['rules']['men_needed'] = 500; return logs, m
def late_plant(logs, m): return {n: t + '\n 1 MK x wave Raider5 1 units' for n, t in logs.items()}, m
def time_plant(logs, m): m = json.loads(json.dumps(m)); [w['at'].update(t=310) for w in m['stages'][1]['waves']]; return logs, m
def key_plant(logs, m): m = json.loads(json.dumps(m)); m['mk']['script'] = os.path.join(WORK, 'key.lua'); open(m['mk']['script'], 'w', encoding='utf-8').write(open(os.path.join(KIT, M_['mk']['script']), encoding='utf-8').read().replace('Mission.KeyName = IC_MENU_SELECT', 'Mission.KeyName = IC_ENDMOVIEPLAY')); return logs, m
def lane_plant(logs, m): m = json.loads(json.dumps(m)); m['rules']['found_range'] = 900; return logs, m
def next_plant(logs, m): return {n: re.sub(r'(NORM column 1 [^\n]*)', r'NORM wave Strike2 1 units\n\1\nNORM offer Frankford t 1', t) for n, t in logs.items()}, m
PROMISES = [(numbers, text_plant), (posts_matter, swap), (morning_matters, sub('wave Counter3 skipped (units hook)', 'wave Counter3 1 units')), (roles, sub('NORM role P38_1', 'NORM role Texas')),
            (unit_lost, sub('SELECT', 'NOTHING')), (time, sub('stage 5 done', 'stage 4 done')), (losses, sub('lost transports', 'lost men')), (goes_on, sub(' goes on with ', ' stays, not ')), (one_key, key_plant), (late_waves, late_plant), (few_ships, sub('NormScreen completed', 'NormScreen failed')), (nothing_to_do, sub('stage 4 done', 'stage 9 done')), (in_time, time_plant), (peak, sub('units own 1', 'units own 11')),
            (columns_arrive, sub('stops, its head ', 'stops, its head 1')), (lanes_apart, lane_plant), (screen, sub(' against ', ' looks at ')), (next_strike, next_plant)]
SCRIPT_PLANTS = [('double speed in the fight with the guns in the lane', 'win_careful', 'return n == 5 and Mission.Found', 'return false and Mission.Found', lambda t: not re.search(r'contact mission busy|timecomp x1 off busy', t)),
                 ('nothing to do while the last craft land', 'win_all_out', 'if t - Mission.FreeFrom >= MK.rules.free_run_s then', 'if false then', lambda t: stage_len(t, 4) > 240),
                 ('a screen of four with three ships', 'win_few_ships', 'math.min(MK.rules.screen_wanted, luaNormCount(NORM.destroyers))', '4', lambda t: 'OBJSTATE NormScreen completed' not in t),
                 ('the orders of a destroyer under a wrong name', 'win_careful', 'MKR.orders["DD_" .. s.Name]', 'MKR.orders[s.Name]', lambda t: ' goes on with stage' not in t),
                 ('no loss when every ship and plane is gone', 'loss_fleet_gone', 'elseif not luaNormSelected() and not luaNormAnyUsable() then', 'elseif false then', lambda t: 'NORM end lost fleet' not in t),
                 ('craft are waited for for ever', 'loss_stuck', 'elseif t - c.t >= MK.rules.craft_limit_s then', 'elseif false then', lambda t: not re.search(r'NORM end lost craft', t) or stage_len(t, 4) > 525),
                 ('no new unit when the old one is lost', 'win_unit_lost', '	luaNormHolds(t)\n', '', lambda t: bool(unit_lost({'win_unit_lost_1_1': t}, None))),
                 ('the strongpoints never fire', 'loss_craft', 'luaNormPostsFire(true)', 'luaNormPostsFire(false)', lambda t: 'NORM end lost craft' not in t),
                 ('a column that comes through costs nothing', 'loss_columns', 'Mission.ColReached = Mission.ColReached + 1', '', lambda t: 'NORM end lost columns' not in t),
                 ('the column drives past the end of its road', 'loss_columns', '(MK.rules.column_road_m[d[3]] - MK.rules.column_length_m)', 'MK.rules.column_road_m[d[3]]', lambda t: 'starts again inland' in t),
                 ('two functions wait for one dark screen', 'win_careful', 'Blackout(true, "luaNormDark", 0.7)', 'Blackout(true, "luaNormDark", 0.7); Blackout(true, "luaNormFadeIn", 0.7)', lambda t: 'luaNormDark is never called' in t),
                 ('ready before the screen stands', 'win_careful', 'Mission.ScreenGoal == 0 or Mission.Screen < Mission.ScreenGoal then return end', 'false then return end', lambda t: bool(screen({'win_careful_1_1': t, 'win_average_1_1': ''}, M_)[:-1])),
                 ('the destroyers keep the targets of the day', 'win_average', 's.Aim = nil; SetFireTarget(s, nil)', 's.Aim = s.Aim or luaNormNearest(s, luaNormLiving(luaNormPosts()))', lambda t: len(set(re.findall(r'NORM (\S+) against (?:SBoot|UBoot)', t))) < 3),
                 ('a ruin at 0 % hull stands for ever', 'win_wade', 'print(string.format("NORM ruin %s t %.0f", tostring(u.Name), MK_Time())); Kill(u, true)', '', lambda t: int((end(t) or [0] * 9)[8] if end(t) else 18) >= 18),
                 ('Enter is not listened to', 'win_careful', 'luaNormKeyOn("luaNormTake")', '', lambda t: bool(roles({'win_careful_1_1': t}, None)))]


# ---- what no log of the own scenarios shows: a few lines behind the script look at the calls. (name, scenario, seconds, lines, sound(log), old, new): the sound script and the one with the fault
SPY = """
SPY = { party = {}, pick = {} }
local function wrap(n, f) local real = _G[n]; _G[n] = function(...) f(unpack(arg)); return real(unpack(arg)) end end
wrap("SetFireTarget", function(s, t) if s and t then print("SPY fire " .. s.Name .. " " .. tostring(t.Name)) end end)
wrap("PilotSetTarget", function(s, t) if s and t then print("SPY fly " .. s.Name .. " " .. tostring(t.Name)) end end)
wrap("AddListener", function(k, n) if k == "ammoType" then SPY[n] = true end end)
wrap("RemoveListener", function(k, n) SPY[n] = nil end)
wrap("SetBorderZoneParty", function(p, side) table.insert(SPY.party, { p, side }) end)
wrap("luaNormStage", function(n, what) if n == 3 and what == "start" then local k = 0; for i, _ in pairs(SPY) do if string.find(i, "NormDrop") then k = k + 1 end end; print("SPY listeners left " .. k) end end)
local think = luaNorm_think
function luaNorm_think(this, msg)
	local t = GameTime()
	for _, x in ipairs(SPY.pick) do if not x.done and MK_Stage() == x.stage and Mission.StageT0 and MK_Time() - Mission.StageT0 >= x.at then x.done = true; print("SPY pick " .. x.name); SetSelectedUnit(MK_Unit(x.name)) end end
	return think(this, msg)
end
"""
def pick(*a): return SPY + ''.join('table.insert(SPY.pick, { stage = %d, at = %s, name = "%s" })\n' % x for x in a)
def way_home(t):
    """where PilotRetreat takes them: the nearest zone of their side, as the engine reads it"""
    z = [(int(p), float(x), float(y)) for x, y, p in re.findall(r'SPY zone (\S+) (\S+) (\d)', t)]
    def near(p, x, y): return min(((a - x) ** 2 + (b - y) ** 2, a - x, b - y) for q, a, b in z if q == p)[1:]
    if len(z) != 12: return False
    a, g = near(0, 17000, 12000), near(1, 17000, 12000); sea = lambda v: v[0] * 0.61 + v[1] * 0.79                    # the sea lies in heading 37.6
    return sea(a) > 0 > sea(g)
LOOKS = [('fighters strafe the open posts', 'loss_careless', 640, SPY, lambda t: len(set(re.findall(r'SPY fly P47_\d (MG\w+)', t))) >= 2, 'local mg = luaNormLiving(', 'local mg = {} or luaNormLiving('),
         ('a battleship left goes on at Pointe du Hoc', 'loss_careless', 330, pick((2, 60, 'Texas'), (2, 100, 'Arkansas')), lambda t: bool(re.search(r'SPY fire Texas Hoc_', t.split('SPY pick Arkansas')[-1])), 'table.insert(s.Mine and left or rest, s)', 'table.insert(rest, s)'),
         ('left after one second, the ship goes on', 'loss_careless', 640, pick((3, 20.5, 'McCook'), (3, 21.5, 'Doyle')), lambda t: 'NORM McCook goes on with stage 3' in t, 'sel.Mine, sel.Aim, sel.Wait = true, nil, nil', ''),
         ('no listener of a squadron that is gone', 'win_unit_lost', 640, SPY, lambda t: 'SPY listeners left 0' in t, 'for _, b in ipairs(NORM.bombers) do luaNormDropOff(b) end', ''),
         ('raiders that fly off are not shot down', 'loss_transports', 900, 'function PilotRetreat(u) if string.find(u.Name, "Raider") then u.KillReason = "exitzone"; for _, x in pairs({ u }) do Kill(x, true) end; print("SPY left " .. u.Name) end end\nfunction luaNormEnd() end\n' +
          'local st = luaNormStage; function luaNormStage(n, w) st(n, w); if n == 3 and w == "start" then luaNormSendHome(NORM.raiders) end end\n', lambda t: t.count('SPY left Raider') >= 3 and 'shot down' not in t, ' and u.KillReason ~= "exitzone"', ''),
         ('planes leave to their own side', 'idle', 5, SPY + 'wrap2 = SetBorderZoneParty; function SetBorderZoneParty(p, s) print(string.format("SPY zone %.0f %.0f %d", p.x, p.z, s)); return wrap2(p, s) end\n', way_home, 'luaNormZones()\n	luaNormPostsFire', 'local A, B = PARTY_ALLIED, PARTY_JAPANESE; PARTY_ALLIED, PARTY_JAPANESE = B, A; luaNormZones(); PARTY_ALLIED, PARTY_JAPANESE = A, B\n	luaNormPostsFire'),
         ('a bomber left on the map flies home', 'idle', 300, pick((2, 5, 'Texas')), lambda t: 'RETREAT Baker1' in t.split('SPY pick Texas')[-1], 'if Mission.Home[u.Name] and luaNormIsPlane(u) then PilotRetreat(u) end', ''),
         ('no word of craft after the last text of them', 'win_all_out', 900, '', lambda t: 'dlg_free' in t and not re.search(r'DIALOG \S*dlg_(half|enough)\b', t.split('_dlg_free\n')[-1]), 'Mission.Once[NMT.dlg_half], Mission.Once[NMT.dlg_enough] = true, true', ''),
         ('no word of strongpoints when all are out', 'win_all_out', 900, '', lambda t: 'stage 4 start' in t and not re.search(r'DIALOG \S*dlg_s4b', t), 'if luaNormCount(luaNormPosts()) > 0 then luaNormSay(NMT.dlg_s4b) end', 'luaNormSay(NMT.dlg_s4b)'),
         ('raiders do not hold the quiet search', 'idle', 1700, '', lambda t: 'stage 5 start' in t and not re.search(r'contact Raider', t.split('stage 5 start')[-1]), 'if t - Mission.LastWave >= MK.rules.raiders_home_s then', 'if false then'),
         ('a raider that stays slows the clock', 'idle', 1700, 'MK.rules.raiders_home_s = 1e9\n', lambda t: 'stage 5 start' in t and 'MOCK ERROR pace' not in t, 'local name, kind, dist = MKR.contact(q)', 'local name, kind, dist = nil, nil, nil'),      # the kit's plant contact_not_seen: no enemy is near in the quiet stages any more
         ('what the script takes away is no hit', 'win_careful', 2100, '', lambda t: 'KILL Rocket_' in t and not re.search(r'contact Rocket_\d hit', t), 'if MKR.tc.hull then MKR.tc.hull[u.ID] = nil end', ''),
         ('guns of the lane stay silent after a load at night', 'win_careful', 2100, 'local th = luaNorm_think\nfunction luaNorm_think(this, msg) if MK_Stage() == 8 and not SPYg then SPYg = true; local a, g, l = ArtilleryEnable, luaNormLaneGuns, Mission.LoadStage\n'
          'ArtilleryEnable = function(u, on) print("SPY artillery " .. u.Name .. " " .. tostring(on)) end; luaNormLaneGuns = function() return { "Texas" } end; Mission.LoadStage = 8; luaNormReveal(); print("SPY revealed"); ArtilleryEnable, luaNormLaneGuns, Mission.LoadStage = a, g, l end return th(this, msg) end\n',
          lambda t: 'SPY revealed' in t and 'SPY artillery Texas true' not in t, 'if Mission.LoadStage == 6 then ArtilleryEnable(u, true) end', 'if (Mission.LoadStage or 0) >= 6 then ArtilleryEnable(u, true) end'),
         ('a column stuck inland does no harm', 'loss_columns', 2300, '', lambda t: len(re.findall(r'NORM column \d is stuck inland', t)) == 3 and 'NORM end lost columns' not in t, 'elseif left <= 0 and not luaNormAtBeach(c, m) then', 'elseif false then')]


def look(a):
    name, sc, tmax, more, sound, old, new = a; t = open(mk_mock.script_of(M_, OUT), encoding='latin-1').read()
    if name.startswith('a column stuck'): t = t.replace('	LandConvoyStart(u)\n', '\n', 1)
    if old not in t: return name, False, 'NOT PLACED'
    a, b = mk_mock.run(M_, OUT, sc, 1, 1, tmax, t + '\n' + more), mk_mock.run(M_, OUT, sc, 1, 1, tmax, t.replace(old, new) + '\n' + more)
    err = re.findall(r'MOCK ERROR[^\n]*', a)
    return name + ', and its plant', sound(a) and not err and not sound(b), '%s / plant %s %s' % (sound(a), 'caught' if not sound(b) else 'MISSED', err[:1] or '')


def script_plant(a):
    name, sc, old, new, caught = a; t = open(mk_mock.script_of(M_, OUT), encoding='latin-1').read()
    if old not in t: return '  plant: ' + name, False, 'NOT PLACED'
    return '  plant: ' + name, caught(mk_mock.run(M_, OUT, sc, 1, 1, 4000, t.replace(old, new))), ''


# ---- the player holds a unit from the first second (25.12.2026: four missions gave him none and the judge passed them). The side in the scene header is N2 of newmis and
# R12 of the flight, what the game itself does is R14 of the flight; here: what the script does on a fresh start and on a start from every checkpoint, as the flight's bot reports it
SELECT, KEEP = 'if sel then luaNormGive(sel); this.My = sel end', '	luaNormHolds(t)\n'      # KEEP = the look of every tick would give him one a moment later
FIRST = {None: 'Baker', 2: 'Texas|Arkansas', 3: 'Texas|Arkansas'}                     # stage of the load -> who; later stages: a destroyer
LATER = 'Frankford|McCook|Carmick|Doyle|Satterlee|Talybont'


def held(log, stage):
    q = re.search(r'OKT holds (.+) party (\S+) player (\S+) t', log)
    if not q: return 'an unknown unit: no line "OKT holds"'
    return '' if re.match(FIRST.get(stage, LATER), q[1]) and q[2] == q[3] else q[0][10:]


def starts(text, saved):
    """[(stage of the load or None, log)]: the first seconds of a fresh start and of a start from every checkpoint, with the bot behind the script"""
    out = [(None, mk_mock.run(M_, OUT, 'idle', 1, 1, 20, text))]
    for n in sorted(saved):
        l = mk_mock.run(M_, OUT, 'idle', 1, 1, 20, text, resume=saved[n]); q = re.search(r'NORM start difficulty \d checkpoint (\d+)', l); out.append((int(q[1]) if q else 0, l))
    return out


def hold(careful):
    """notes for the fresh start and every checkpoint, two faults planted in the script, and both judged by MISSIONKIT.sh too (the flight on Windows)"""
    text = mk_mock.flight_text(M_, OUT, 'average'); saved = mk_mock.saves(careful); want = [s['checkpoint'] for s in M_['stages'] if s.get('checkpoint')]
    good = starts(text, saved); bad = ['stage %s: the player holds %s' % (s, held(l, s)) for s, l in good if held(l, s)]
    note('the player holds a unit from the first second', not bad and len(saved) == len(want) == 7, '; '.join(bad) or 'fresh start and %d checkpoints' % len(saved))
    none = starts(text.replace(SELECT, '', 1).replace(KEEP, ''), saved); foe = starts(text.replace(SELECT, 'if sel then sel.Party = PARTY_JAPANESE; SetSelectedUnit(sel) end', 1).replace(KEEP, ''), saved)
    for n, runs, rx in (('no unit for the player', none, r'OKT holds none '), ('a unit of the other side', foe, r'SELECT \S+ has no effect')):        # the game, and the simulator with it, gives nobody a unit of the other side
        k = sum(bool(held(l, s) and re.search(rx, l)) for s, l in runs); note('  plant: ' + n, SELECT in text and KEEP in text and k == len(runs), 'caught on %d of %d starts' % (k, len(runs)))
    def says(log):
        p = os.path.join(WORK, 'holds.log'); open(p, 'w', encoding='latin-1').write(log)
        r = subprocess.run(['bash', os.path.join(KIT, 'flights', 'MISSIONKIT.sh'), '-', '-', 'WW2NORM', 'average'], capture_output=True, text=True, env=dict(os.environ, JUDGE=p)).stdout
        return None if 'MISSIONKIT WW2NORM average' not in r else 'the player holds no unit of his side' in r
    got = [says(good[0][1]), says(none[0][1]), says(foe[0][1])]; note('  the same three in MISSIONKIT.sh', got == [False, True, True], str(got))


def cache_at_once(own):
    """eight runs that write one cache file at once: none fails and the file is whole. own False = the plant: one temporary name for all"""
    import pathlib, tempfile
    import mklib
    keep = mklib.own_tmp
    if not own: mklib.own_tmp = lambda cp: cp.with_suffix('.tmp')
    try:
        with tempfile.TemporaryDirectory() as d:
            cp = pathlib.Path(d) / 'c.json'; data = list(range(20000))
            with cf.ThreadPoolExecutor(8) as ex: fs = [ex.submit(mklib.save_cache, cp, data) for _ in range(80)]
            return not any(f.exception() for f in fs) and json.load(open(cp)) == data
    except (OSError, ValueError): return False
    finally: mklib.own_tmp = keep


def main():
    global M_
    os.makedirs(LOG, exist_ok=True); M_ = m = json.load(open(os.path.join(KIT, JS), encoding='utf-8')); mockcmd = MK + ['mock', JS, '--stage', OUT, '--log', LOG, '--tmax', '4000']
    ok = run(('compile', MK + ['compile', JS, '--src', STAGE, '--out', OUT], r'C7 PASS')); note(*ok)
    if not ok[1]: return 1
    scene = open(glob.glob(os.path.join(STAGE, 'overlay', '**', 'ww2_normandy.scn'), recursive=True)[0], encoding='latin-1').read(); two = lambda x: re.findall(r'(?m)^\s*(\w+ = [A-Z]\d? [A-Z]\d? -?[\d.]+)', x)
    note('scene: one type letter for each value', 'LinFogDistEnd = F 9000' in scene and not two(scene), '; '.join(two(scene)[:3])); note('  plant', bool(two(scene.replace('LinFogDistEnd = F ', 'LinFogDistEnd = F F ', 1))))   # the game reads no number after two letters: no fog, no view distance
    note('one cache file, eight writers', cache_at_once(True)); note('  plant', not cache_at_once(False))
    for f in glob.glob(os.path.join(LOG, '*.log')): os.remove(f)                 # an old log is no result
    sc = ['idle'] + list(m['mk']['mock']['scenarios'])
    jobs = [('validate', MK + ['validate', JS], None)] + [('mock %s, difficulty %s' % (s, d), mockcmd + ['--scenario', s, '--difficulty', d], None) for s in sc for d in (('1',) if QUICK else ('1', '0,2'))]
    jobs += [('the player holds a living unit (M7), from every start', mockcmd + ['--scenario', 'hold', '--log', os.path.join(WORK, 'hold')], None)]
    jobs += [('guns reach their targets (terrain)', [sys.executable, '-B', os.path.join(HERE, 'guns_normandy.py'), '--plant'], r'guns_normandy: PASS')]
    if not QUICK: jobs += [('validate, plants', MK + ['validate', JS, '--plants'], r'\d+ plants, 0 NOT caught'), ('compile C1-C7, plants', [sys.executable, '-B', os.path.join(KIT, 'mk_compile.py'), JS, '--src', STAGE, '--check'], r'plants: (\d+) of \1'),
                           ('mock random, 6 seeds', mockcmd + ['--scenario', 'random', '--seeds', '6'], None), ('mock, plants', mockcmd + ['--scenario', 'idle', '--difficulty', '1', '--plants'], r'mock plants: (\d+) of \1 caught')]
    with cf.ThreadPoolExecutor(3) as ex:
        for r in ex.map(run, jobs): note(*r)
        logs = {os.path.basename(p)[:-4]: open(p, encoding='latin-1').read() for p in glob.glob(os.path.join(LOG, '*.log'))}
        for f, plant in PROMISES:
            bad = f(logs, m); note(f.__name__ + ': ' + f.__doc__.split(':')[0].split(';')[0][:38], not bad, '; '.join(bad)); note('  plant', bool(f(*plant(logs, m))))
        for r in ex.map(script_plant, SCRIPT_PLANTS): note(*r)
        for r in ex.map(look, LOOKS): note(*r)
    hold(logs.get('win_careful_1_1', ''))
    print('test_normandy: %s' % ('PASS' if not fails else 'FAIL ' + ', '.join(fails)))
    return bool(fails)


if __name__ == '__main__':
    import mk_stage
    with mk_stage.earlier(STAGE): rc = main()
    sys.exit(rc)
