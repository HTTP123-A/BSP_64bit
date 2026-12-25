"""test_truk.py - every offline check of WW2TRUK "Truk: Operation Hailstone" (seven stages, targets by choice, a search at sea, rafts, a night), with their plants.

  python -B tests/test_truk.py STAGE WORKDIR [--quick] [--part kit|mock|faults|hold] [--jobs 3]     STAGE = a data stage with layer newmis that has WW2TRUK (r4_truk.py)
validate, compile C1-C7, both with plants; mock: idle, random and the own scenarios (five ways to win, four to lose) with a fresh start from every checkpoint; the flight bot in three styles with the
rough fight of fight_truk.lua; mock plants; then the promises of the design, each read from the logs and each with a planted fault: PROMISES; faults planted in the script: SCRIPT_PLANTS, LOOKS; the
player holds a unit of his side from the first second and after every load (HOLD). Jobs run three at a time. The parts do not depend on each other (each in its own WORKDIR); without --part all run in turn. A program that dies of a signal is named and started once more. The scene's own checks (N1-N9) are newmis/layer.py --check --plant.
No game runs here: guns, bombs, damage, AI, light and frame time are not tested; the hits of the bot runs are assumptions."""
import concurrent.futures as cf, glob, json, os, re, subprocess, sys

HERE = os.path.dirname(os.path.abspath(__file__)); KIT = os.path.dirname(HERE)
if len(sys.argv) < 3: raise SystemExit(__doc__)
sys.path[:0] = [KIT, HERE]
import mk_mock, estimate_truk as E
STAGE, WORK = os.path.abspath(sys.argv[1]), os.path.abspath(sys.argv[2]); QUICK = '--quick' in sys.argv
opt = lambda n, d: sys.argv[sys.argv.index(n) + 1] if n in sys.argv else d
PART, JOBS = opt('--part', None), int(opt('--jobs', 3))
if PART not in (None, 'kit', 'mock', 'faults', 'hold'): raise SystemExit(__doc__)
JS = 'missions/ww2_truk.json'; OUT, LOG = os.path.join(WORK, 'c'), os.path.join(WORK, 'mock')
MK = [sys.executable, '-B', os.path.join(KIT, 'mk.py'), '--from', STAGE]
SHIPS = ('AikokuMaru FujikawaMaru RioDeJaneiroMaru SanFranciscoMaru NippoMaru HeianMaru ShinkokuMaru HokiMaru KiyosumiMaru YamagiriMaru Fumizuki Tachikaze UnkaiMaru HanakawaMaru ShotanMaru FujisanMaru '
         'MomokawaMaru Katori Maikaze Nowaki AkagiMaru ShonanMaru Agano Oite').split()
PLANE = r'(?:Sweep|Dive|Bomb|Torp|Cover|Night|Dawn)_\d'
fails = []


def note(name, ok, text=''):
    print('%-56s %s%s' % (name, 'PASS' if ok else 'FAIL', '  | ' + text[:260] if text else ''), flush=True)
    if not ok: fails.append(name)


def run(a):
    name, cmd, has = a
    for once in (True, False):
        r = subprocess.run(cmd, capture_output=True, text=True, encoding='utf-8', errors='replace', cwd=KIT, env=dict(os.environ, NEWMIS_ONLY3='WW2TRUK', OPENBLAS_NUM_THREADS='1', PYTHONIOENCODING='utf-8'))
        if r.returncode >= 0 or not once: break
        print('  %s: died of signal %d, started once more' % (name, -r.returncode), flush=True)
    t = r.stdout + r.stderr
    with open(os.path.join(WORK, re.sub(r'\W+', '_', name) + '.txt'), 'w', encoding='utf-8') as f: f.write(t)
    ok = r.returncode == 0 and (has is None or re.search(has, t) is not None)
    last = [l.strip() for l in t.splitlines() if l.strip()]; bad = [l for l in last if 'FAIL' in l or 'MISSED' in l or 'NOT ' in l]
    return name, ok, (re.search(has, t).group(0) if ok and has else '%d runs' % len(re.findall(r'(?m)^\w+ .*\bPASS\b', t)) if ok else (['crashed twice: signal %d' % -r.returncode] if r.returncode < 0 else bad or last or ['no output'])[0])


# ---- the promises of the design. logs: {'<scenario>_<difficulty>_<seed>': text, 'bot_<style>_<difficulty>_<seed>': text}, m: the mission JSON -> list of faults
def end(t):
    q = re.search(r'TRUK end (\w+) (\w+) t (\d+) sunk (\d+) escaped (\d+) fields (\d+) tanks (\d+) base (\w+) carriers (\d+) saved (\d+) hit (\w+)', t)
    return q and dict(res=q[1], why=q[2], t=int(q[3]), sunk=int(q[4]), esc=int(q[5]), fields=int(q[6]), tanks=int(q[7]), base=q[8] == 'true', cv=int(q[9]), saved=int(q[10]), hit=q[11] == 'true')
def starts_of(t): return {int(a): float(x) for x, a in re.findall(r'(?m)^ *([\d.]+) MK \S+ stage (\d) start', t)}
def dones_of(t): return {int(a): float(x) for x, a in re.findall(r'(?m)^ *([\d.]+) MK \S+ stage (\d) done', t)}
def whole(logs): return {n: t for n, t in logs.items() if '_cp' not in n}
def bots(logs): return {n: t for n, t in logs.items() if n.startswith('bot_')}


def numbers(logs, m):
    """the numbers in the texts are the numbers of the rules, in every language"""
    R, S, p, bad = m['rules'], m['strings'], m['mk']['key_prefix'], []
    need = {'obj_p1': (R['ships_needed'], 24), 'score_main': (R['ships_needed'], R['fields_needed'], 4), 'score_chase': (5,), 'score_rafts': (R['rafts_wanted'],), 'score_fuel': (4,)}
    for k, ns in need.items():
        for lang, x in S[p + k].items():
            have = [int(i) for i in re.findall(r'\d+', re.sub(r'#[^#]*#', '', x))]
            if not set(ns) <= set(have): bad.append('%s %s says %s, the rules %s' % (k, lang, have, ns))
    if (R['ships_needed'], R['fields_needed'], R['carriers_min'], R['rafts_wanted']) != (12, 2, 3, 3): bad.append('the words of the objectives and of dlg_goal say 12 ships, two airfields, three carriers, three crews')
    esc = len(m['groups'][[g['id'] for g in m['groups']].index('Runners')]['units']) + 7                    # who can escape at all: the runners, the Katori group, Agano and Oite
    if 24 - esc < R['ships_needed']: bad.append('%d ships can escape: the goal could be out of reach' % esc)
    return bad


def choice(logs, m):
    """what falls first decides what comes later: fields - fewer night groups; tanks - slower ships, fewer get away; base - no submarines"""
    n = lambda k, rx: len(re.findall(rx, logs.get(k, ''))); bad = []
    raids = [n(k, r'wave Raid\d 1 units') for k in ('win_careful_1_1', 'win_fuel_first_1_1', 'win_ships_first_1_1')]
    if not raids[0] < raids[1] < raids[2]: bad.append('night groups with 3, 2, 0 airfields out: %s' % raids)
    run_ = [n(k, r'TRUK escaped (?:Unkai|Hanakawa|Shotan|Fujisan|Momokawa)Maru') for k in ('loss_ships_1_1', 'loss_fields_1_1')]
    if not run_[0] < run_[1]: bad.append('runners away with the tanks burnt %d, with fuel %d' % tuple(run_))
    if n('win_careful_1_1', r'wave IBoats \d') or not n('win_ships_first_1_1', r'wave IBoats [12] units'): bad.append('submarines and the base do not go together')
    return bad


def losses(logs, m):
    """each of the three ways to lose is reached and says why"""
    why = {end(t)['why'] for t in logs.values() if end(t) and end(t)['res'] == 'lost'}; miss = {'carriers', 'battleships', 'base'} - why
    return ['never lost by %s' % sorted(miss)] if miss else []


def unlucky(logs, m):
    """one carrier, one battleship, a destroyer and Skate lost, Intrepid hit: it can still be won"""
    t = logs.get('win_unlucky_1_1', ''); e = end(t)
    return [] if e and e['res'] == 'won' and e['cv'] == 3 and e['hit'] and all('KILL %s ' % n in t for n in ('Skate', 'NewJersey', 'Owen', 'Enterprise')) else ['%s' % e]


def no_hands(logs, m):
    """without a player and without a hit the mission is lost on every difficulty"""
    k = [n for n in logs if re.match(r'idle_\d_1$', n)]
    return ['%s: %s' % (n, end(logs[n])) for n in k if (end(logs[n]) or {}).get('res') != 'lost'] + ([] if k else ['no idle run'])


def counted(logs, m):
    """every ship of the 24 that is sunk is counted, and none twice"""
    bad = []
    for n, t in whole(logs).items():
        e = end(t); k = len({x for x in re.findall(r'KILL (\w+) \((?!script)', t[:t.find('TRUK end')]) if x in SHIPS} | {x for x in re.findall(r'FIGHT kills (\w+) by', t) if x in SHIPS})
        if e and not n.startswith('random') and e['sunk'] != k: bad.append('%s: %d sunk, %d counted' % (n, k, e['sunk']))
    return bad


def roles(logs, m):
    """submarine, fighter, bomber, battleship, destroyer, bomber: one key takes the player on; without the key he is left where he is"""
    t = logs.get('bot_careful_1_1', ''); seq = ' '.join(re.findall(r'TRUK role (\S+) left', t)); bad = []
    if not re.search(r'Sweep_\d.*(?:Dive|Bomb|Torp)_\d.*(?:NewJersey|Iowa).*(?:Owen|Stembel|TheSullivans|StephenPotter|Hickox).*(?:Night|Dawn)_\d', seq): bad.append('roles %s' % seq)
    return bad + ['a role was forced on a player who pressed nothing'] * bool([1 for r in re.findall(r'TRUK role \S+ left (\S+)', logs.get('idle_1_1', '')) if r != 'nil'])


def key_text(logs, m):
    """what the texts say Enter does is what it does: first the offer, then the main target, and an offer does not keep the key"""
    bad = []
    for n, t in whole(logs).items():
        for s in (3, 7):
            q = t.split('stage %d start' % s)
            if len(q) < 2: continue
            a, o = re.search(r'NARRATIVE \S+_aim_(?!done)', q[1]), re.search(r'TRUK offer', q[1]); d = re.search(r'stage %d done' % s, q[1])
            if a and o and a.start() < o.start() < (d.start() if d else 1e9): bad.append('%s: main target named before the offer of stage %d' % (n, s))
        for x in re.finditer(r'(?m)^ *([\d.]+) TRUK offer (?:Dive_1|Night_1)\b', t):
            rest = t[x.end():]; at = float(x[1])
            free = re.search(r'(?m)^ *([\d.]+) (?:NARRATIVE \S+_aim_|TRUK role|TRUK offer|MK \S+ stage \d done|TRUK end)', rest)          # another offer takes its place: that one has its own time
            if free and float(free[1]) - at > m['rules']['offer_s'] + 12: bad.append('%s: the offer kept the key for %.0f s' % (n, float(free[1]) - at))
    return sorted(set(bad))


def unit_lost(logs, m):
    """the player's unit is lost: two seconds later he has another one, and while squadrons fly he goes on flying"""
    t = logs.get('win_unit_lost_1_1', ''); bad = []; ev = re.findall(r'(?m)^ *([\d.]+) (LOST the player\'s unit|SELECT) (\S+)', t)
    lost = [(i, float(x), u) for i, (x, w, u) in enumerate(ev) if w != 'SELECT']
    st, dn = starts_of(t), dones_of(t); flies = lambda x: any(st.get(s, 1e9) <= x < dn.get(s, 1e9) for s in (2, 3, 7))          # later he sails: a ship is right
    if len(lost) < 5: bad.append('only %d units lost: it tests nothing' % len(lost))
    for i, x, u in lost:
        nxt = next(((float(y), v) for y, w, v in ev[i + 1:] if w == 'SELECT'), None)
        if not nxt or nxt[0] > x + 2: bad.append('%s lost at %.0f s, no unit within 2 s' % (u, x))
        elif flies(x) and re.match(PLANE, u) and not re.match(PLANE, nxt[1]): bad.append('%s lost at %.0f s: he sits in %s' % (u, x, nxt[1]))
    if not any(re.match(PLANE, u) and flies(x) for _, x, u in lost): bad.append('no squadron lost: it tests nothing')
    return bad


def time(logs, m):
    """a won mission lasts 25 to 45 minutes of the player, and no stage outlasts its limit (nothing waits for one event)"""
    bad = []; lim = {s['n']: max(c['t'] for c in s['end']['any'] if 't' in c) for s in m['stages']}
    for n, t in whole(logs).items():
        st, dn = starts_of(t), dones_of(t)
        bad += ['%s: stage %d lasted %.0f s, limit %d' % (n, i, x - st[i], lim[i]) for i, x in dn.items() if i in st and x - st[i] > lim[i] + 2]
        e = end(t)
        if not e: bad.append('%s has no end' % n); continue
        if n.startswith('bot_') and e['res'] == 'won' and not 25 <= sum(E.minutes(t).values()) <= 45: bad.append('%s won after %.0f min' % (n, sum(E.minutes(t).values())))
    return bad


def search(logs, m):
    """the quiet parts are quiet: the clock runs faster on the way to the pass, the Katori group is not found at once, and it is found"""
    bad = []; k = 0
    for n, t in list(bots(logs).items()) + [('idle', logs.get('idle_1_1', ''))]:
        st = starts_of(t); q = re.search(r'(?m)^ *([\d.]+) MK \S+ timecomp x2 on', t)
        if not q or float(q[1]) > st.get(2, 0): bad.append('%s: stage 1 never runs faster' % n)
        q = re.search(r'TRUK sighted \S+ t (\d+)', t)
        if 5 not in st: continue
        if not q: bad.append('%s: never sighted' % n); continue
        k += 1
        if int(q[1]) - st[4] < 120: bad.append('%s: sighted after %.0f s' % (n, int(q[1]) - st[4]))
    return bad if k else bad + ['no search']


def in_time(logs, m):
    """what is sent gets there: at the speed the game gives the class the raids, the scout, Agano, the runners and the submarines arrive before their time is over"""
    C = mk_mock.class_table(); U = {u['name']: u for u in m['units']}; P = {p['name']: p['points'] for p in m['paths']}; R = m['rules']; bad = []; lim = {s['n']: max(c['t'] for c in s['end']['any'] if 't' in c) for s in m['stages']}
    v = lambda n: C.get(U[n]['class_id'])['speed'] * (0.85 if U[n].get('cat') == 'plane' else 1); far = lambda a, b: ((a[0] - b[0]) ** 2 + (a[1] - b[1]) ** 2) ** 0.5; at = lambda n: (U[n]['x'], U[n]['z'])
    def way(n, path, z):                                                          # metres along the way to the line z
        pts = [at(n)] + [tuple(p) for p in P[path]]; s = 0
        for a, b in zip(pts, pts[1:]):
            if b[1] >= z > a[1]: return s + far(a, b) * (z - a[1]) / (b[1] - a[1])
            s += far(a, b)
        return s
    fleet = [(23800 + 1800 * x, 1000 + 1800 * z) for x in (-1, 1) for z in (-1, 1)]
    for i in range(1, 6):
        t = max(far(at('Kate_%d' % i), f) for f in fleet) / v('Kate_%d' % i)
        if t > R['raid_s'] - 20: bad.append('Kate_%d needs %.0f s, it has %d' % (i, t, R['raid_s']))
    if (max(far(at('Snooper'), f) for f in fleet) - R['sight_range']) / v('Snooper') > min(R['scout_s']): bad.append('the scout reports before it can see them')
    t = way('Agano', 'TRUK_Agano', R['agano_gone_z']) / R['agano_speed']
    if t + 20 > lim[1]: bad.append('Agano needs %.0f s, stage 1 has %d' % (t, lim[1]))
    left = lim[3] - R['run_s'] + lim[4]                                           # with fuel they get out of the pass, with four tanks burnt they are slower than the shortest of these ways
    for i, n in enumerate([g for g in m['groups'] if g['id'] == 'Runners'][0]['units']):
        d = way(n, 'TRUK_Run%d' % (1 if i < 3 else 2), R['away_z']); s = C.get(U[n]['class_id'])['speed']
        if d / s > left: bad.append('%s cannot get out: %.0f s of %.0f' % (n, d / s, left))
        if d / s / (1 - 4 * R['slow_per_tank']) < left: bad.append('%s gets out without fuel: %.0f s of %.0f' % (n, d / s / (1 - 4 * R['slow_per_tank']), left))
    for b in ('IBoat_1', 'IBoat_2'):
        q = min(far(at(b), p) for p in [at('Intrepid')] + [tuple(p) for p in P['TRUK_Home']])
        if q > 6000: bad.append('%s lies %.0f m beside the way of Intrepid' % (b, q))
    return bad


def one_key(logs, m):
    """the key is heard in play and does nothing else there: an action of IG_ALWAYS without Space"""
    inp = open(os.path.join(str(mk_mock.M.GAME), 'scripts', 'datatables', 'Inputs.lua'), encoding='latin-1').read(); bad = []
    own = open(os.path.join(KIT, m['mk']['script']), encoding='utf-8').read(); i = re.search(r'Mission\.Key, Mission\.KeyName = (IC_\w+), "Enter"', own)
    if not i: return ['no key in the script']
    b = re.search(r'(?s)\[%s\] =\s*\{.*?\n\t\},' % i[1], inp)
    if not b or 'IG_ALWAYS' not in b[0]: bad.append('%s is not heard in play' % i[1])
    if not b or 'KC_RETURN' not in b[0] or 'KC_SPACE' in b[0]: bad.append('%s: %s' % (i[1], re.findall(r'KC_\w+', b[0] if b else '')))
    if re.search(r'"inputID"\] = \{ (?!Mission\.Key \})', own): bad.append('a listener for another key')
    return bad


def one_word(logs, m):
    """the words of a stage come at its start: no row of older texts before them"""
    bad = []; k = 0
    for n, t in whole(logs).items():
        for s, x in starts_of(t).items():
            q = re.search(r'(?m)^ *([\d.]+) DIALOG \S+_dlg_s%d\b' % s, t); f = 3 if s in (4, 5) else 2 if s == 1 else 1
            if q: k += 1; bad += ['%s: words of stage %d after %.0f s' % (n, s, float(q[1]) - x)] * (float(q[1]) - x > 20 * f)
    return bad if k else ['no stage has words']


def peak(logs, m):
    """units alive at the largest moment stay far below the template battle"""
    v = [sum(map(int, x)) for t in logs.values() for x in re.findall(r'units own (\d+)\+(\d+) foe (\d+)\+(\d+)', t)]
    return [] if v and max(v) < 75 else ['%s units' % (max(v) if v else 'no')]


def errors(logs, m):
    """no run of the bot breaks a rule of the simulator or of the runtime"""
    return ['%s: %s' % (n, x) for n, t in bots(logs).items() for x in re.findall(r'(?:MOCK ERROR|BOT ERROR|MK \S+ ERROR|STDERR)[^\n]*', t)[:1]] + ([] if bots(logs) else ['no run of the bot'])


sub = lambda a, b: lambda logs, m: ({n: re.sub(a, b, t) for n, t in logs.items()}, m)
def rules_plant(**kw):
    def f(logs, m): m = json.loads(json.dumps(m)); m['rules'].update(kw); return logs, m
    return f
def key_plant(logs, m):
    m = json.loads(json.dumps(m)); p = os.path.join(WORK, 'key.lua'); open(p, 'w', encoding='utf-8').write(open(os.path.join(KIT, M_['mk']['script']), encoding='utf-8').read().replace('Mission.KeyName = IC_MENU_SELECT', 'Mission.KeyName = IC_ENDMOVIEPLAY')); m['mk']['script'] = p; return logs, m
PROMISES = [(numbers, rules_plant(ships_needed=13)), (numbers, rules_plant(fields_needed=3)), (choice, sub(r'wave Raid[45] 1 units|wave Raid3 1 units', 'x')), (choice, sub('TRUK escaped', 'x')), (choice, sub('wave IBoats 2', 'wave IBoats 0')), (losses, sub('lost battleships', 'lost base')),
            (unlucky, sub('end won', 'end lost')), (no_hands, sub('end lost', 'end won')), (counted, sub(r'TRUK end won all t (\d+) sunk 1', r'TRUK end won all t \1 sunk 2')), (roles, sub('TRUK role NewJersey', 'TRUK role Owen')), (key_text, sub(r'(MK \S+ stage 3 start)', r'\1\n 1 NARRATIVE x_aim_fields')),
            (unit_lost, sub('SELECT', 'NOTHING')), (time, sub('stage 5 done', 'stage 4 done')), (search, sub(r'TRUK sighted (\S+) t \d+', r'TRUK sighted \1 t 1')), (search, sub('timecomp x2 on', 'x')), (in_time, rules_plant(raid_s=235)), (in_time, rules_plant(away_z=12000)), (in_time, rules_plant(agano_speed=5)), (one_key, key_plant),
            (one_word, sub(r'DIALOG (\S+)_dlg_s5', r'x\n9999 DIALOG \1_dlg_s5')), (peak, sub('units own 1', 'units own 11')), (errors, sub('TRUK end', 'BOT ERROR x\nTRUK end'))]
# (what is broken, scenario[@checkpoint], old, new, how it shows)
SCRIPT_PLANTS = [('a sunk ship is asked for by her name', 'win_careful', 'Mission.Ship[n] or MK_Unit(n)', 'MK_Unit(n)', lambda t: bool(counted({'x': t}, None))),
                 ('after a load the airfields are not counted', 'win_careful@6', 'luaTrukCountOut()\t', '\t', lambda t: re.findall(r'TRUK main target (\w+)', t.split('stage 7 start')[-1])[:1] != ['ships']),
                 ('the main target is named before the offer', 'win_careful', ' or not MK_Spawned(MK_Stage() == 3 and "Strike1" or "NightStrike")', '', lambda t: any('named before' in x for x in key_text({'x': t}, M_))),
                 ('an offer keeps the key', 'win_careful', 'MK_Time() + MK.rules.offer_s or nil', 'MK_Time() + 9999 or nil', lambda t: any('kept the key' in x for x in key_text({'x': t}, M_))),
                 ('five texts for five ships', 'win_ships_first', 'luaTrukEscape(u, true)', 'luaTrukEscape(u)', lambda t: bool(one_word({'x': t}, None))),
                 ('shot down, he sits in a destroyer', 'win_unit_lost', 'if n == 2 or n == 3 or n == 7 then', 'if false then', lambda t: any('he sits in' in x for x in unit_lost({'win_unit_lost_1_1': t}, None))),
                 ('no new unit when the old one is lost', 'win_unit_lost', '	luaTrukHolds(t)\n', '', lambda t: any('no unit within' in x for x in unit_lost({'win_unit_lost_1_1': t}, None))),
                 ('no loss when two carriers are gone', 'loss_carriers', 'Mission.CvLeft < MK.rules.carriers_min', 'false', lambda t: 'TRUK end lost carriers' not in t),
                 ('no loss when both battleships are gone', 'loss_battleships', 'luaTrukCount(TRUK.hunters) == 0', 'false', lambda t: 'TRUK end lost battleships' not in t),
                 ('airfields out send planes', 'win_careful', '3 - Mission.FieldsOut + luaTrukBy', '3 + luaTrukBy', lambda t: len(re.findall(r'wave Raid\d 1 units', t)) > 1),
                 ('burnt tanks slow nobody', 'loss_ships', 'SetShipMaxSpeed(u, v * Mission.Speed)', 'SetShipMaxSpeed(u, v)', lambda t: len(re.findall(r'TRUK escaped (?:Unkai|Hanakawa|Shotan|Fujisan|Momokawa)Maru', t)) == 5),
                 ('the base is out and submarines come', 'win_careful', 'n = Mission.BaseOut and 0 or', 'n = false and 0 or', lambda t: 'wave IBoats 2 units' in t),
                 ('two functions wait for one dark screen', 'win_careful', 'Blackout(true, "luaTrukDark", 0.7)', 'Blackout(true, "luaTrukDark", 0.7); Blackout(true, "luaTrukFadeIn", 0.7)', lambda t: 'luaTrukDark is never called' in t),
                 ('marks stay on the map after the end', 'win_careful@5', 'if luaObj_IsActive("marker2", 1) then luaObj_Completed', 'if Mission.MarksUp then luaObj_Completed', lambda t: bool(re.search(r'OBJSTATE TrukMarks active', t))),
                 ('the search plane goes silent in the chase', 'idle', 'if group[1] and big and t >= (Mission.NextReport or 0) then', 'if group[1] and big and not Mission.Sighted and t >= (Mission.NextReport or 0) then',
                  lambda t: 'TRUK sighted' in t and 'TRUK report' not in t.split('TRUK sighted')[1].split('stage 4 done')[0]),
                 ('no word of the rafts', 'loss_ships', 'if me and not luaTrukIsPlane(me) and left > 0', 'if false and left > 0', lambda t: 'stage 5 done' in t and 'TRUK report' not in t.split('stage 5 start')[1].split('stage 5 done')[0])]


def script_plant(a):
    name, sc, old, new, caught = a; sc, _, cp = sc.partition('@'); t = open(mk_mock.script_of(M_, OUT), encoding='latin-1').read()
    if old not in t: return '  plant: ' + name, False, 'NOT PLACED'
    if cp: cp = mk_mock.saves(open(os.path.join(LOG, sc + '_1_1.log'), encoding='latin-1').read())[int(cp)]           # from this checkpoint of the sound run
    play = lambda x: mk_mock.run(M_, OUT, sc, 1, 1, 4500, x, resume=cp or None)
    if caught(play(t)): return '  plant: ' + name, False, 'NOT PROVEN: the sound script is caught too'
    return '  plant: ' + name, caught(play(t.replace(old, new))), ''


# ---- what no log of the scenarios shows: a few lines behind the script. (name, scenario, seconds, lines, sound(log), old, new): the sound script and the one with the fault
PICK = """
SPY = {}
local think = luaTruk_think
function luaTruk_think(this, msg)
	for _, x in ipairs(SPY) do if not x.done and MKR.started and MK_Stage() == x.stage and Mission.StageT0 and MK_Time() - Mission.StageT0 >= x.at then x.done = true; x.f() end end
	return think(this, msg)
end
"""
def at(stage, t, code): return 'table.insert(SPY, { stage = %d, at = %s, f = function() %s end })\n' % (stage, t, code)
def pick(stage, t, name): return at(stage, t, 'print("SPY pick %s"); SetSelectedUnit(MK_Unit("%s"))' % (name, name))
LOOKS = [('a flagship left goes on with her way', 'idle', 900, PICK + pick(3, 60, 'Enterprise') + pick(3, 90, 'Owen'), lambda t: 'TRUK Enterprise goes back to the way' in t, '	luaTrukBack()\nend', 'end'),
         ('a cruiser of the hunt left goes back', 'idle', 1500, PICK + pick(4, 40, 'Iowa') + pick(4, 60, 'NewJersey'), lambda t: 'TRUK Iowa goes back to Hunters' in t, '	luaTrukBack()\nend', 'end'),
         ('the destroyer of an empty raft comes back', 'idle', 2300, PICK + at(5, 100, 'Mission.Rafts[1].s = "x"; Mission.Rafts[2].s = "x"; Mission.Rafts[3].s = "x"; Mission.Rafts[4].s = "x"'),
          lambda t: (lambda g: bool(g) and all('TRUK %s goes back to TF58' % n in t for n in g))(re.findall(r'TRUK (\w+) goes for raft', t)), 'if left == 0 then luaTrukRaftsDone() end', ''),
         ('Agano sunk after she got away counts', 'idle', 560, PICK + at(1, 511, 'print("SPY " .. tostring(Mission.Escaped["Agano"])); Kill(MK_Unit("Agano"))'), lambda t: 'SPY true' in t and 'TRUK sunk Agano' in t and 'OBJ completed TrukAgano' in t, 'not Mission.SunkNames[n] and not Mission.Removed[n] then', 'not Mission.SunkNames[n] and not Mission.Removed[n] and not Mission.Escaped[n] then'),
         ('nobody hunts a ship that got away', 'idle', 2100, PICK + at(4, 600, 'local n = luaTrukLiving({ "Izard" })[1]; print("SPY aim " .. tostring(n.Aim and n.Aim.Name)); Mission.Escaped[n.Aim.Name] = true; Mission.NextOrders = 0') + at(4, 603, 'local n = luaTrukLiving({ "Izard" })[1]; print("SPY now " .. tostring(n.Aim.Name))'),
          lambda t: (lambda a, b: bool(a and b) and a[1] != b[1])(re.search(r'SPY aim (\w+Maru|Katori|Maikaze|Nowaki)', t), re.search(r'SPY now (\w+)', t)), 'not s.Aim.Dead and not Mission.Escaped[s.Aim.Name] end', 'not s.Aim.Dead end'),
         ('normal speed while the cruisers fire at the pass', 'idle', 1900, 'MK.rules.sight_range = 0\n', lambda t: bool(re.search(r'contact mission busy', t.split('stage 4 start')[-1])), 'or luaTrukRunnerNear())', 'or false)'),
         ('Zeros left over do not hold the quiet clock', 'idle', 1500, '', lambda t: 'stage 4 start' in t and 'RETREAT Zero_' in t.split('stage 4 start')[-1], 'for _, z in ipairs(luaTrukZeros()) do luaTrukSendHome({ z.Name }) end', ''),
         ('the place of a sunk ship is not asked for', 'idle', 2000, PICK + at(4, 600, 'print("SPY " .. tostring(Mission.Sighted)); Kill(MK_Unit("Maikaze"))'), lambda t: 'SPY true' in t and 'MOCK ERROR' not in t, 'local m = luaTrukLiving({ "Maikaze" })[1]', 'local m = MKR.spawned["Maikaze"]'),
         ('the end waits for a dark screen that is on its way', 'loss_carriers', 1000, 'local o = luaTrukObjectives\nfunction luaTrukObjectives(t, n) if Mission.CvLeft < MK.rules.carriers_min and not CUT1 then CUT1 = true; luaTrukCut() end; return o(t, n) end\n',
          lambda t: 'TRUK end lost carriers' in t and 'is never called' not in t, '	if Mission.Cut then return end	', '	'),
         ('a scout that reports always brings a group more', 'idle', 3000, 'MK.rules.raids_more = { 2, 2, 2 }\n', lambda t: 'the scout reports' in t and len(re.findall(r'wave Raid\d 1 units', t)) == 5, '+ (Mission.Told and 1 or 0) end', 'end'),
         ('torpedo planes that have attacked go home', 'idle', 3200, '', lambda t: 'stage 6 done' in t and dones_of(t)[6] - starts_of(t)[6] < 330, 'or k.NearT and t - k.NearT >= MK.rules.raid_stay_s then', 'then'),
         ('no word of submarines when Intrepid is lost', 'idle', 3100, PICK + at(6, 200, 'Kill(MK_Unit("Intrepid"))'), lambda t: 'wave IBoats' in t and 'dlg_iboat' not in t, 'units[1] and luaTrukCount({ "Intrepid" }) > 0 then', 'units[1] then')]


def look(a):
    name, sc, tmax, more, sound, old, new = a; t = open(mk_mock.script_of(M_, OUT), encoding='latin-1').read()
    if old not in t: return name, False, 'NOT PLACED'
    a, b = mk_mock.run(M_, OUT, sc, 1, 1, tmax, t + '\n' + more), mk_mock.run(M_, OUT, sc, 1, 1, tmax, t.replace(old, new) + '\n' + more); err = re.findall(r'MOCK ERROR[^\n]*', a)
    return name + ', and its plant', sound(a) and not err and not sound(b), '%s / plant %s %s' % (bool(sound(a)), 'caught' if not sound(b) else 'MISSED', err[:1] or '')


# ---- the player holds a unit from the first second, on a fresh start and on a start from every checkpoint, as the flight's bot reports it
SELECT, KEEP = 'if sel then luaTrukGive(sel); this.My = sel end', '	luaTrukHolds(t)\n'      # KEEP = the look of every tick would give him one a moment later
def held(log, stage):
    q = re.search(r'OKT holds (.+) party (\S+) player (\S+) t', log)
    if not q: return 'an unknown unit: no line "OKT holds"'
    return '' if re.match({None: 'Skate$', 4: 'Enterprise|Essex|Intrepid|Cabot'}.get(stage, 'Owen|Stembel|TheSullivans|StephenPotter|Hickox'), q[1]) and q[2] == q[3] else q[0][10:]


def starts(text, saved):
    def one(n):
        l = mk_mock.run(M_, OUT, 'idle', 1, 1, 20, text, resume=saved[n] if n else None); q = re.search(r'TRUK start difficulty \d checkpoint (\d+)', l); return (int(q[1]) if q else 0) if n else None, l
    with cf.ThreadPoolExecutor(3) as ex: return list(ex.map(one, [None] + sorted(saved)))


def hold(careful):
    """notes for the fresh start and every checkpoint, two faults planted in the script, and both judged by MISSIONKIT.sh too (the flight on Windows)"""
    text = mk_mock.flight_text(M_, OUT, 'average'); saved = mk_mock.saves(careful); want = [s['checkpoint'] for s in M_['stages'] if s.get('checkpoint')]
    good = starts(text, saved); bad = ['stage %s: the player holds %s' % (s, held(l, s)) for s, l in good if held(l, s)]
    note('the player holds a unit from the first second', not bad and len(saved) == len(want) == 6, '; '.join(bad) or 'fresh start and %d checkpoints' % len(saved))
    none = starts(text.replace(SELECT, '', 1).replace(KEEP, ''), saved); foe = starts(text.replace(SELECT, 'if sel then sel.Party = PARTY_JAPANESE; SetSelectedUnit(sel) end', 1).replace(KEEP, ''), saved)
    for n, runs, rx in (('no unit for the player', none, r'OKT holds none '), ('a unit of the other side', foe, r'SELECT \S+ has no effect')):
        k = sum(bool(held(l, s) and re.search(rx, l)) for s, l in runs); note('  plant: ' + n, SELECT in text and KEEP in text and k == len(runs), 'caught on %d of %d starts' % (k, len(runs)))
    def says(log):
        p = os.path.join(WORK, 'holds.log'); open(p, 'w', encoding='latin-1').write(log)
        r = subprocess.run(['bash', os.path.join(KIT, 'flights', 'MISSIONKIT.sh'), '-', '-', 'WW2TRUK', 'average'], capture_output=True, text=True, env=dict(os.environ, JUDGE=p)).stdout
        return None if 'MISSIONKIT WW2TRUK average' not in r else 'the player holds no unit of his side' in r
    got = [says(good[0][1]), says(none[0][1]), says(foe[0][1])]; note('  the same three in MISSIONKIT.sh', got == [False, True, True], str(got))


def saved_run():
    """the log of the careful win, from this run or made here: its checkpoints are where the other tests start"""
    p = os.path.join(LOG, 'win_careful_1_1.log')
    if not os.path.exists(p): open(p, 'w', encoding='latin-1', errors='replace').write(mk_mock.run(M_, OUT, 'win_careful', 1, 1, 4500))
    return open(p, encoding='latin-1').read()


def part_kit(m, mockcmd):
    jobs = [('mock, plants', mockcmd + ['--scenario', 'idle', '--difficulty', '1', '--plants'], r'mock plants: (\d+) of \1 caught'), ('mock random, 6 seeds', mockcmd + ['--scenario', 'random', '--seeds', '6'], None),
            ('compile C1-C7, plants', [sys.executable, '-B', os.path.join(KIT, 'mk_compile.py'), JS, '--src', STAGE, '--check'], r'plants: (\d+) of \1'), ('validate, plants', MK + ['validate', JS, '--plants'], r'\d+ plants, 0 NOT caught')] * (not QUICK)
    jobs += [('the player holds a living unit (M7), from every start', mockcmd + ['--scenario', 'hold', '--log', os.path.join(WORK, 'hold')], None), ('validate', MK + ['validate', JS], None)]
    with cf.ThreadPoolExecutor(JOBS) as ex:
        for r in ex.map(run, jobs): note(*r)


def part_mock(m, mockcmd):
    jobs = [('mock %s, difficulty %s' % (s, d), mockcmd + ['--scenario', s, '--difficulty', d], None) for s in ['idle'] + list(m['mk']['mock']['scenarios']) for d in (('1',) if QUICK else ('1', '0', '2'))]
    with cf.ThreadPoolExecutor(JOBS) as ex:
        for r in ex.map(run, jobs): note(*r)
    bot = os.path.join(WORK, 'bot'); os.makedirs(bot, exist_ok=True)
    R = E.runs(m, OUT, ('careful', 'average', 'careless'), (1,) if QUICK else (0, 1, 2), range(1, 2 if QUICK else 4), JOBS)
    logs = {os.path.basename(p)[:-4]: open(p, encoding='latin-1').read() for p in glob.glob(os.path.join(LOG, '*.log'))}; logs.update({'bot_%s_%d_%d' % (r['style'], r['diff'], r['seed']): r['log'] for r in R})
    for n, t in bots(logs).items(): open(os.path.join(bot, n + '.log'), 'w', encoding='latin-1', errors='replace').write(t)
    won = lambda s, d: sum(r['end'] == 'won' for r in R if r['style'] == s and r['diff'] == d); n = len([1 for r in R if r['style'] == 'careful' and r['diff'] == 1])
    note('the bot: careful wins at medium, careless not always' if not QUICK else 'the bot: careful wins at medium', won('careful', 1) == n and (QUICK or won('careless', 1) + won('careless', 2) < 2 * n), ', '.join('%s %d/%d' % (s, sum(won(s, d) for d in (0, 1, 2)), len([1 for r in R if r['style'] == s])) for s in ('careful', 'average', 'careless')))
    seen = set()
    for f, plant in PROMISES:
        if f not in seen: seen.add(f); bad = f(logs, m); note(f.__name__ + ': ' + f.__doc__.split(':')[0].split(';')[0][:44], not bad, '; '.join(bad))
        note('  plant', bool(f(*plant(logs, m))))


def part_faults(m, mockcmd):
    saved_run()
    with cf.ThreadPoolExecutor(JOBS) as ex:
        for r in ex.map(script_plant, SCRIPT_PLANTS): note(*r)
        for r in ex.map(look, LOOKS): note(*r)


def part_hold(m, mockcmd): hold(saved_run())


def main():
    global M_
    os.makedirs(LOG, exist_ok=True); M_ = m = json.load(open(os.path.join(KIT, JS), encoding='utf-8')); mockcmd = MK + ['mock', JS, '--stage', OUT, '--log', LOG, '--tmax', '4500']
    ok = run(('compile', MK + ['compile', JS, '--src', STAGE, '--out', OUT], r'C7 PASS')); note(*ok)
    if not ok[1]: return 1
    for f in glob.glob(os.path.join(LOG, '*.log')): os.remove(f)                 # an old log is no result
    parts = dict(kit=part_kit, mock=part_mock, faults=part_faults, hold=part_hold)
    for p in [PART] if PART else parts: parts[p](m, mockcmd)
    print('test_truk %s: %s' % (PART or 'all', 'PASS' if not fails else 'FAIL ' + ', '.join(fails)))
    return bool(fails)


if __name__ == '__main__':
    import mk_stage
    with mk_stage.earlier(STAGE): rc = main()
    sys.exit(rc)
