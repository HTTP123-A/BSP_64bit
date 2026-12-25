"""mk_mock.py - runs a compiled mission script offline (tests/mock_engine.lua) in the game's own Lua VM: stages, waves, objectives, win and loss.

  python -B mk.py mock <mission.json> --stage DIR [--scenario win,loss,...] [--difficulty 0,1,2] [--seeds N] [--log DIR] [--plants] [--tmax S]
DIR = what `mk.py compile --out DIR` wrote. Scenarios: win (bases captured one by one, the destroy targets die), loss (the protect targets die),
loss_fleet (all bases taken, then the whole fleet is lost), idle (nobody does anything: the stages must go on by their timers), random (ships
die at random; --seeds runs), and the mission's own `mk.mock.scenarios` (hits on named ships, courses; FORMAT.md). `mk.mock.random` = "damage": the random run
hits instead of sinking at one blow (a duel of a few ships). Checks per run: M1 no Lua error, no unknown function, no call with a nil / dead unit where the game needs one;
M2 the end is the wanted one (`mk.mock` of the JSON may change the table), exactly once, and MK says the same as the engine; M3 win: every stage
started and finished in order and every wave due at this difficulty spawned exactly once; M4 the objectives' final states fit the end; M5 no group waits for its escort for ever;
M6 (missions with pace / checkpoint / effects): the clock runs faster in calm quiet phases and is back within a second of real time after a contact, each checkpoint is saved and a
fresh start from it has the saved world and goes on in its stage to the wanted end, effects applied once per count;
M7 the player holds a living unit: never none for more than 2 s of real time while there is one he may take, and with none left the mission ends within 5 s. Watched in every
run, and by three scenarios every mission gets: second_loss (his unit is sunk, 30 s later the next one he holds; also from every checkpoint), units_lost (each unit he holds is sunk
until the mission is lost), map_open (the map is opened five times: that is no loss);
M8 no wave of a stage that is over comes in a quiet stage (call_off, after_end: FORMAT.md); M9 no stretch of more than 240 s of real time without a stage, wave, contact, text or
objective: a warning, with `mk.mock.idle_max_s` a fault in every run but the random and the M7 ones.
Not checked here: guns, damage, AI, balance (that needs flights). Lua VM: MK_LUA, D:/BSP_work/missionkit/lua/lua_vm64.exe, the vm64 build in
MOD/migrate/lua, else lua5.1 on the PATH.
"""
import argparse, functools, json, os, re, shutil, subprocess, sys, tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
if HERE not in sys.path: sys.path.insert(0, HERE)
import mklib as M

VMS = [os.environ.get('MK_LUA') or '', 'D:/BSP_work/missionkit/lua/lua_vm64.exe',
       'C:/BSP/Battlestation Pacifics/MOD/migrate/lua/vm64/out/lua_vm64.exe']
REPO = os.path.dirname(os.path.dirname(HERE))
WANT = {'win': 'won', 'loss': 'lost', 'loss_fleet': 'lost', 'idle': 'none', 'random': None, 'second_loss': None, 'units_lost': 'lost', 'map_open': None}
IDLE = 240                                                                       # M9: seconds of real time without anything new that are worth a warning
HOLD = ('second_loss', 'units_lost', 'map_open')                                 # M7, for every mission: short runs, also from every checkpoint


def mock_of(m): return m['mk'].get('mock') or {}
def extra(m): return mock_of(m).get('scenarios') or {}                          # the mission's own scenarios (hits on named ships, courses)


def lua_vm():
    for p in VMS:
        if p and os.path.isfile(p): return p
    return shutil.which('lua5.1') or shutil.which('lua51') or shutil.which('luajit')


def syntax(path, vm=None):
    """'' or the VM's syntax error; None without a VM"""
    vm = vm or lua_vm()
    if not vm: return None
    r = subprocess.run([vm, '-e', 'local f, e = loadfile(arg and arg[1] or %s); if not f then print(e); os.exit(1) end' % q(str(path))], capture_output=True, text=True)
    return '' if r.returncode == 0 else (r.stdout + r.stderr).strip()[:300] or 'loadfile failed'


def q(s): return '"' + s.replace('\\', '/').replace('"', '\\"').replace('\n', '\\n') + '"'


class Raw(str): pass                                                             # a Lua literal as it is


def lv(v):
    if isinstance(v, Raw): return str(v)
    if isinstance(v, bool): return 'true' if v else 'false'
    if v is None: return 'nil'
    if isinstance(v, (int, float)): return repr(v)
    if isinstance(v, str): return q(v)
    if isinstance(v, (list, tuple)): return '{' + ','.join(lv(x) for x in v) + '}'
    return '{' + ','.join('[%s]=%s' % (lv(k), lv(x)) for k, x in v.items() if x is not None) + '}'


@functools.lru_cache(maxsize=1)
def natives():
    """the names the exe registers for Lua: from its own error texts ("luaMW_<name> failed:") and the binding rows of the tree"""
    own = os.path.join(REPO, 'src', 'x64', 'clean', 'own'); n = []
    for p in (os.path.join(own, 'script', 'binding_text.inc'), os.path.join(own, 'script', 'lua_handles_twin_rows.inc'), os.path.join(own, 'exe', 'addresses.h')):
        t = open(p, encoding='utf-8').read()
        n += re.findall(r'luaMW_(\w+) failed:', t) + re.findall(r'\b(?:BSP_)?Lua(?:Binding|Native)_(\w+)', t)
    n += [l.split('#')[0].strip() for l in open(os.path.join(HERE, 'data', 'natives_extra.txt')) if l.split('#')[0].strip()]    # neither text nor row
    return sorted(set(n))


@functools.lru_cache(maxsize=1)
def class_table(): return M.Classes()


@functools.lru_cache(maxsize=None)
def ai_only(scn):
    """names of the units the scene gives to the computer (OwnerPlayer "AI control"): the player cannot take them until the script says so. A unit without the line may be taken.
    None: that scene is not in the stage or the game"""
    p = M.game_path(scn) if scn else None
    if not p: return None
    out, name = set(), None
    for l in M.read_text(p).splitlines():
        e = re.match(r'\s*entity\s+"([^"]+)"', l)
        if e: name = e.group(1)
        elif 'OwnerPlayer' in l and 'AI control' in l and name: out.add(name)
    return frozenset(out)


def mock_table(m, stage, scenario, diff, seed, tmax):
    C = class_table()
    pid = {'Allied': 0, 'Japanese': 1, 'Neutral': 2}
    P = m['player_party']
    units, cls = [], {}
    ai = ai_only((m.get('source') or {}).get('scn'))
    if ai is None: ai = {u['name'] for u in m['units'] if u.get('cat') == 'ship' and not u.get('designated') and not u.get('upgradeable')}
    def addc(i):
        c = C.get(i) or {}
        cls[i] = {'ID': i, 'HP': 100000, 'Type': c.get('type') or 'Destroyer', 'Name': c.get('name') or '?', 'MaxSpeed': c.get('speed') or 10.0, 'Length': c.get('length') or 150.0, 'Width': c.get('width') or 20.0, 'Height': 30.0}
        return cls[i]
    for i in C.by_id: addc(int(i))                                 # every class of the game: an id outside it is a fault of the script
    for u in m['units']:
        if u.get('removed'): continue
        c = addc(u['class_id']) if u.get('class_id') is not None else {}
        units.append({'name': u['name'], 'class': u.get('class_id'), 'type': u.get('type'), 'party': pid.get(u['side'], 2), 'x': u['x'], 'z': u['z'], 'hdg': u.get('hdg') or 0, 'hidden': bool(u.get('hidden')), 'hull': u.get('mock_hull'),
                      'speed': c.get('MaxSpeed') or 10.0, 'plane': u.get('cat') == 'plane', 'wing': u.get('wing'), 'equip': u.get('equip'), 'role': 8 if u['name'] in ai else 9})
        if u.get('kind') == 'LandConvoy': units[-1].update(convoy=u.get('members') or 4, road=u.get('path'), gap=u.get('gap') or 25)
    bases = [{'name': b['name'], 'type': b['type'], 'party': pid.get(b['side'], 2), 'x': b['x'], 'z': b['z'], 'class': -1, 'hidden': bool(b.get('hidden')) or None} for b in m.get('bases', [])]
    return {'border': [m['map']['border_x'] / 2, m['map']['border_y'] / 2], 'units': units, 'bases': bases, 'points': [{'name': p['name'], 'x': p['x'], 'z': p['z']} for p in m.get('points', [])], 'paths': [{'name': p['name'], 'points': p['points']} for p in m.get('paths', [])], 'natives': natives(), 'classes': cls,
            'objectives': [{'kind': o['kind'], 'level': o['level'], 'targets': o.get('targets') or []} for o in m.get('objectives', [])], 'player': pid[P],
            'scenario': scenario, 'seed': seed, 'difficulty': diff, 'tmax': tmax, 'script': str(script_of(m, stage) if stage else '').replace('\\', '/'), 'libs': str(M.GAME).replace('\\', '/'),
            'capture_from': mock_of(m).get('capture_from'), 'random_damage': mock_of(m).get('random') == 'damage', 'data': extra(m).get(scenario), 'landing': mock_of(m).get('landing')}


def script_of(m, stage):
    import mk_compile
    p = mk_compile.find(os.path.join(stage, 'overlay'), m['source']['lua'])         # never another stage's or the game's script
    if not p: raise SystemExit('mk_mock: %s not in %s/overlay (compile first)' % (m['source']['lua'], stage))
    return p


def pace_of(m):
    """what the mock needs of the new fields, None for a mission without them (its world is then exactly the old one)"""
    import mk_compile
    if not (mk_compile.uses_pace(m) or mk_compile.uses_checkpoints(m) or m.get('effects')): return None
    return {'stages': [{'quiet': s['quiet'] if s.get('pace') == 'quiet' else False} for s in m['stages']], 'recon': dict({'ship': 10000, 'plane': 12000, 'sub': 1500}, **(mock_of(m).get('recon') or {}))}


def run(m, stage, scenario, diff=1, seed=1, tmax=5400, script_text=None, native=True, resume=None):
    vm = lua_vm()
    if not vm: raise SystemExit('mk_mock: no Lua 5.1 (MK_LUA)')
    t = mock_table(m, stage, scenario, diff, seed, tmax)
    t['pace'] = pace_of(m); t['timecomp'] = bool(native)                         # native = False: an exe without SetTimeCompression
    t['resume'] = Raw(resume) if resume else None                                # what an earlier run printed at SaveCheckpoint: this one is the fresh start after it
    with tempfile.TemporaryDirectory(prefix='mkmock_') as d:
        if script_text is not None:
            t['script'] = os.path.join(d, 'planted.lua').replace('\\', '/'); open(t['script'], 'wb').write(script_text.encode('latin-1'))
        f = os.path.join(d, 'run.lua')
        eng = os.path.join(HERE, 'tests', 'mock_engine.lua').replace('\\', '/')
        open(f, 'w', encoding='latin-1', errors='replace').write('MOCK = %s\nassert(loadfile(%s))()\n' % (lv(t), q(eng)))
        for go in (1, 2):                                                        # the Lua program itself broke off (a signal, not a fault of the script): said aloud, and run once more
            try: r = subprocess.run([vm, f], capture_output=True, text=True, encoding='latin-1', timeout=1200)
            except subprocess.TimeoutExpired as x: return (x.stdout or b'').decode('latin-1')[-3000:] + '\nMOCK TIMEOUT: the run did not end within 1200 s'
            if r.returncode >= 0 and 'MOCK END' in r.stdout or 'MOCK SYNTAX' in r.stdout: break
            print('mk_mock: BROKE OFF (run %d, exit %s) %s %s: %s' % (go, r.returncode, m['id'], scenario, (r.stderr.strip() or r.stdout.strip())[-120:]), file=sys.stderr, flush=True)
    return r.stdout + (('\nSTDERR ' + r.stderr) if r.stderr.strip() else '')


def own_bot(m):
    """the mission's own flight bot (flights/bot_<name>.lua: careful, average, careless), or None"""
    p = os.path.join(HERE, 'flights', 'bot_%s.lua' % m['id'].split('/')[-1]); return p if os.path.isfile(p) else None


BOTS = ('careful', 'average', 'careless')


def flight_text(m, stage, mode):
    """the script with the flight tail (flights/mk_tail.lua, or the mission's own bot) as MISSIONKIT.sh flies it"""
    import mk_compile
    with tempfile.TemporaryDirectory(prefix='mkhead_') as d:
        p = os.path.join(d, 'head.lua'); mk_compile.write_flight_head(m, p); head = open(p, encoding='latin-1').read()
    return open(script_of(m, stage), encoding='latin-1').read() + '\n' + head + 'MKT.mode = "%s"\n' % mode + open(own_bot(m) if mode in BOTS else os.path.join(HERE, 'flights', 'mk_tail.lua'), encoding='latin-1').read()


def flight(m, stage, mode, tmax):
    """the log of that script"""
    if mode in BOTS:                                                              # the hits come from the first own won scenario; Enter is pressed by the flight bot, not by the mock
        m = json.loads(json.dumps(m)); sc = next(k for k, x in extra(m).items() if x['want'] == 'won'); (extra(m)[sc].get('bot') or {}).pop('enter', None)
    t = flight_text(m, stage, mode)
    if mode in BOTS: return run(m, stage, sc, 1, 1, tmax, t)
    # no bases: the tail plays fair, and the mock has no guns; the world of the mission's first own won scenario gives the hits
    sc = next((k for k, x in extra(m).items() if x['want'] == 'won'), 'idle') if mode == 'win' and not any(b.get('capturable') for b in m.get('bases', [])) else 'idle'
    return run(m, stage, sc, 1, 1, tmax, t)


def saves(log):
    """{checkpoint number: the Lua literal of what was saved and of the world at that moment}"""
    return {int(n): s for n, s in re.findall(r'(?m)^ *[\d.]+ CPSAVE (\d+) (.*)$', log)}


def judge_new(m, log, resumed=None):
    """M6 the new fields: quiet phases (the mock engine watches the clock against its own list of enemies: MOCK ERROR pace), checkpoints, effects"""
    import mk_compile
    bad = []; id_ = re.escape(m['mk']['log_id'])
    st = {s['n']: s for s in m['stages']}
    started = [int(n) for n in re.findall(r'MK %s stage (\d+) start' % id_, log)]
    if mk_compile.uses_pace(m):
        have = [(p, int(n)) for p, n in re.findall(r'MK %s pace (\w+) stage (\d+) t \d+' % id_, log)]
        if have != [(st[n].get('pace') or 'battle', n) for n in started]: bad.append('M6 pace lines %s for the stages %s' % (have, started))
        sw = re.findall(r'MK %s timecomp x[\d.]+ (on|off) \w+ t' % id_, log)
        if any(a == b == 'on' for a, b in zip(sw, sw[1:])): bad.append('M6 timecomp on twice without an off: %s' % sw[:8])
        if sw and sw[-1] == 'on' and re.search(r'MK %s (?:won|lost)\b' % id_, log): bad.append('M6 the mission ended with the clock still running faster')
    want = [s['checkpoint'] for s in m['stages'] if s.get('checkpoint') and s['n'] in started and s['n'] != (resumed or {}).get('stage')]
    got = [int(n) for n in re.findall(r'MK %s checkpoint (\d+) saved stage' % id_, log)]
    if got != want: bad.append('M6 checkpoints saved %s, want %s' % (got, want))
    ld = re.findall(r'MK %s checkpoint (\d+) loaded stage (\d+)' % id_, log)
    if resumed is None and ld: bad.append('M6 a fresh start loaded checkpoint %s' % ld)
    if resumed is not None:
        if ld != [(str(resumed['num']), str(resumed['stage']))]: bad.append('M6 loaded %s, want checkpoint %d in stage %d' % (ld, resumed['num'], resumed['stage']))
        c = re.search(r'CPCHECK (ok|DIFF) ?(.*)', log)
        if not c: bad.append('M6 the world after the load was not compared')
        elif c.group(1) != 'ok': bad.append('M6 the world after the load is not the saved one: ' + c.group(2)[:200])
    for e in m.get('effects') or []:
        n = [int(x) for x in re.findall(r'MK %s effect %s (\d+)/\d+' % (id_, re.escape(e['id'])), log)]
        was = ((resumed or {}).get('effects') or {}).get(e['id'])
        if was and not re.search(r'(?s)checkpoint \d+ loaded.*?MK %s effect %s %d/.*?MK %s stage %d start' % (id_, re.escape(e['id']), was, id_, resumed['stage']), log):
            bad.append('M6 effect %s (count %d in the save) was not applied between the load and the start of its stage' % (e['id'], was))
        if any(b <= a for a, b in zip(n, n[1:])): bad.append('M6 effect %s was applied for the counts %s (each must be larger than the one before)' % (e['id'], n))
    return bad


def late_waves(m, log):
    """M8: a wave of a stage that is over came while a quiet stage ran. Meant so: "after_end": true at the wave; not wanted: "call_off": true at its stage"""
    of = {w['group']: (s['n'], w) for s in m['stages'] for w in s.get('waves', [])}; quiet = {s['n'] for s in m['stages'] if s.get('pace') == 'quiet'}
    run_, bad = set(), []
    for t, st, what, g in re.findall(r'(?m)^ *([\d.]+) MK %s (?:stage (\d+) (start|done)|wave (\S+) \d+ units)' % re.escape(m['mk']['log_id']), log):
        if st: (run_.add if what == 'start' else run_.discard)(int(st)); continue
        n, w = of.get(g, (None, {})); q = [k for k in run_ if k in quiet]
        if n is not None and n not in run_ and q and not w.get('after_end'): bad.append('M8 wave %s of stage %d came in the quiet stage %d (%s s)' % (g, n, q[0], t))
    return bad


NEWS = r'stage \d+ (?:start|done)|wave \S+ \d+ units|contact .+ t \d+'


def idle_stretches(m, log):
    """M9: [(seconds of REAL time, from, to on the game's clock, stage)] in which nothing new came: no start or end of a stage, wave, contact, text or objective. Longest first. What
    the player fights or how far he sails is not in the log: a long stretch is a question to the plan of the mission, a fault only with mk.mock.idle_max_s"""
    out = []; f = 1.0; real = 0.0; last = t0 = None; stage = 0; id_ = re.escape(m['mk']['log_id'])
    for l in log.splitlines():
        x = re.match(r' *([\d.]+) (.*)', l)
        if not x: continue
        t, s = float(x.group(1)), x.group(2)
        if last is not None: real += (t - last) / f
        c = re.match(r'TIMECOMP x([\d.]+)', s); new = re.match(r'(?:MK %s (?:%s)|DIALOG|NARRATIVE|OBJ )' % (id_, NEWS), s); end = re.match(r'MK %s (?:won|lost)\b|MOCK END' % id_, s)
        if last is None and not new: continue
        if new or end:
            if t0 is not None: out.append((real, t0, t, stage))
            real, t0 = 0.0, t
            y = re.match(r'MK %s stage (\d+) start' % id_, s)
            if y: stage = int(y.group(1))
        if c: f = float(c.group(1))
        last = t
        if end: break
    return sorted(out, reverse=True)


def judge(m, log, scenario, diff, want=None, resumed=None):
    bad = []
    id_ = re.escape(m['mk']['log_id'])
    e = re.search(r'MOCK END result (\w+) errors (\d+)', log)
    if not e: return ['M1 the run did not end: ' + log.strip()[-300:]]
    for l in [l for l in log.splitlines() if 'MOCK ERROR' in l or re.search(r'MK %s ERROR' % id_, l)][:6]: bad.append(('M7 ' if 'MOCK ERROR M7' in l else 'M1 ') + l.strip()[:220])
    if scenario in ('second_loss', 'units_lost') and "LOST the player's unit" not in log: bad.append("M7 the player held no unit that could be lost: the run tests nothing")
    res = e.group(1)
    if want is None: want = extra(m)[scenario]['want'] if scenario in extra(m) else (mock_of(m).get('want') or {}).get(scenario, WANT[scenario])
    if want and res != want: bad.append('M2 result %s, want %s' % (res, want))
    mk = re.findall(r'MK %s (won|lost)\b' % id_, log)
    if scenario == 'random' and mock_of(m).get('random') == 'damage':
        if len(re.findall(r'HIT .*\(random\)', log)) < 5: bad.append('M1 the random run hit %d times: it tests nothing' % len(re.findall(r'HIT .*\(random\)', log)))
    elif scenario == 'random' and len(re.findall(r'KILL .*\(random\)', log)) < min(10, float((re.findall(r'(?m)^ *([\d.]+) MOCK END', log) or [900])[0]) / 90): bad.append('M1 the random run sank %d ships: it tests nothing' % len(re.findall(r'KILL .*\(random\)', log)))
    if res != 'none' and mk != [res]: bad.append('M2 MK end lines %s, engine %s' % (mk, res))
    if len(re.findall(r'ENGINE mission', log)) > 1: bad.append('M2 the mission ended more than once')
    waves = re.findall(r'MK %s wave (\S+) (\d+) units' % id_, log)
    for g in {g for g, _ in waves}:
        n = [x for x in waves if x[0] == g]
        G = next((x for x in m['groups'] if x['id'] == g), None)
        if len(n) != 1: bad.append('M3 wave %s spawned %d times' % (g, len(n)))
        elif G and int(n[0][1]) != len(G['units']) and not ((m['mk'].get('hooks') or {}).get('units') and int(n[0][1]) < len(G['units'])): bad.append('M3 wave %s: %s of %d units' % (g, n[0][1], len(G['units'])))
    ad = bool(m['mk'].get('adapter'))                            # the mission ends by its own rules, maybe before the last stage: the idle run shows them all
    if (res == 'won' and not ad) or (ad and scenario == 'idle'):
        seq = re.findall(r'MK %s stage (\d+) (start|done)' % id_, log)
        ns = [s['n'] for s in m['stages'] if not resumed or s['n'] >= resumed['stage']]
        if [int(n) for n, w in seq if w == 'start'] != ns: bad.append('M3 stages started: %s, want %s' % ([n for n, w in seq if w == 'start'], ns))
        due = {w['group'] for s in m['stages'] for w in s.get('waves', []) if not w.get('difficulty') or diff in w['difficulty']}
        have = {g for g, _ in waves} | set(re.findall(r'MK %s wave (\S+) skipped \((?:units hook|stage over)\)' % id_, log)) | set((resumed or {}).get('waves') or [])
        if (scenario == 'win' or ad) and due - have: bad.append('M3 waves never came: %s' % sorted(due - have))
    st = dict(re.findall(r'OBJSTATE (\S+) (\w+)', log))
    prim = [o['id'] for o in m['objectives'] if o['level'] == 'primary']
    if res == 'won' and any(st.get(i) != 'completed' for i in prim): bad.append('M4 won with primaries %s' % {i: st.get(i) for i in prim})
    if res == 'lost' and not any(st.get(i) == 'failed' for i in prim): bad.append('M4 lost without a failed primary: %s' % {i: st.get(i) for i in prim})
    ev = re.findall(r'([\d.]+) MK %s (hold|resume|open) (\w+)' % id_, log); tend = min([float(re.search(r'([\d.]+) MOCK END', log).group(1))] + [float(x) for x in re.findall(r'([\d.]+) MK %s (?:won|lost)' % id_, log)])
    for g in {g for _, _, g in ev}:
        t, w = [(float(t), w) for t, w, x in ev if x == g][-1]
        if w == 'hold' and tend - t > 1000: bad.append('M5 %s is held from %.0f s to the end (%.0f s)' % (g, t, tend))
    if pace_of(m): bad += judge_new(m, log, resumed)
    bad += late_waves(m, log)
    top = mock_of(m).get('idle_max_s')
    if top and scenario not in HOLD + ('random',):
        bad += ['M9 %.0f s of real time with nothing new (stage %s, %.0f to %.0f s), idle_max_s is %g' % (x[0], x[3], x[1], x[2], top) for x in idle_stretches(m, log) if x[0] > top][:3]
    if res != 'none' and 'active' in st.values(): bad.append('M4 objectives still active after the end: %s' % [k for k, v in st.items() if v == 'active'])
    return bad


def main(argv):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('mission'); ap.add_argument('--stage', required=True)
    ap.add_argument('--scenario'); ap.add_argument('--difficulty', default='0,1,2'); ap.add_argument('--seeds', type=int, default=10)
    ap.add_argument('--log'); ap.add_argument('--tmax', type=int, default=5400); ap.add_argument('--plants', action='store_true')
    ap.add_argument('--flight', metavar='DIR', help='run the flight tail (win, loss, soak) in the mock: DIR/<mode>.log for flights/MISSIONKIT.sh with JUDGE=')
    a = ap.parse_args(argv)
    m = json.load(open(a.mission, encoding='utf-8'))
    err = syntax(script_of(m, a.stage))
    print('syntax (%s): %s' % (os.path.basename(lua_vm() or 'none'), err or 'OK'))
    if err: return 1
    if a.flight:
        os.makedirs(a.flight, exist_ok=True)
        for md, tm in ([(b, 4800) for b in BOTS] if own_bot(m) else [('win', 4800)]) + [('loss', 720), ('soak', 700)]:
            log = flight(m, a.stage, md, tm); open(os.path.join(a.flight, md + '.log'), 'w', encoding='latin-1', errors='replace').write(log)
            print('flight tail %-8s %s' % (md, (re.findall(r'MOCK END.*', log) or ['did not end'])[-1]), '| ' + ' | '.join(re.findall(r'(?:MOCK ERROR|MKT ERROR|BOT ERROR|MKT FORCED).*', log)[:4]))
        return 0
    skip = mock_of(m).get('skip') or []; idle = []
    sc = a.scenario.split(',') if a.scenario else [s for s in WANT if s not in skip and s not in ('random',) + HOLD] + list(extra(m)) + [s for s in ('random',) if s not in skip] + ['hold']
    rc = 0
    for s in sc:
        if s == 'hold': rc |= hold(m, a.stage, a.tmax, a.log); continue
        for seed in range(1, a.seeds + 1) if s == 'random' else [1]:
            for d in [int(x) for x in a.difficulty.split(',')] if s != 'random' else [seed % 3]:
                log = run(m, a.stage, s, d, seed, a.tmax)
                bad = judge(m, log, s, d)
                e = re.search(r'([\d.]+) MOCK END result (\w+)', log)
                mk = re.findall(r'([\d.]+) MK %s (?:stage (\d) start|(won|lost))' % re.escape(m['mk']['log_id']), log)
                print('%-14s diff %d seed %-2d %s  %s' % (s, d, seed, 'PASS' if not bad else 'FAIL', ' '.join('%s@%s' % ('s' + n if n else w, t.split('.')[0]) for t, n, w in mk) + (' end %s' % e.group(2) if e else '')))
                for b in bad[:8]: print('     ', b)
                rc |= bool(bad)
                if s != 'random': idle += [(x, s, d) for x in idle_stretches(m, log)[:3]]
                if d == 1 and s != 'random':                                       # every checkpoint of the run: a fresh start that loads it and plays on
                    for num, lit in sorted(saves(log).items()):
                        rs = resumed_of(m, log, num); l2 = run(m, a.stage, s, d, seed, a.tmax, resume=lit); b2 = judge(m, l2, s, d, resumed=rs)
                        print('%-14s from checkpoint %d (stage %d)  %s' % (s, num, rs['stage'], 'PASS' if not b2 else 'FAIL'))
                        for b in b2[:8]: print('     ', b)
                        rc |= bool(b2)
                        if a.log:
                            os.makedirs(a.log, exist_ok=True); open(os.path.join(a.log, '%s_cp%d.log' % (s, num)), 'w', encoding='latin-1', errors='replace').write(l2)
                if a.log:
                    os.makedirs(a.log, exist_ok=True); open(os.path.join(a.log, '%s_%d_%d.log' % (s, d, seed)), 'w', encoding='latin-1', errors='replace').write(log)
    top = mock_of(m).get('idle_max_s'); seen = set()
    for x, s, d in sorted(idle, reverse=True):
        if x[0] > (top or IDLE) and x[3] not in seen:
            seen.add(x[3]); print('M9 %s: stage %s, %.0f s of real time with nothing new, %.0f to %.0f s (%s, diff %d)' % ('fault' if top else 'warning', x[3], x[0], x[1], x[2], s, d))
    if a.plants: rc |= plants(m, a.stage, a.tmax)
    return rc


def resumed_of(m, log, num):
    """stage of the checkpoint and the waves that had come before it"""
    id_ = re.escape(m['mk']['log_id'])
    x = re.search(r'MK %s checkpoint %d saved stage (\d+)' % (id_, num), log)
    ef = dict(re.findall(r'MK %s effect (\w+) (\d+)/' % id_, log[:x.start()]))
    return {'effects': {k: int(v) for k, v in ef.items()}, 'num': num, 'stage': int(x.group(1)), 'waves': re.findall(r'MK %s wave (\S+) (?:\d+ units|skipped)' % id_, log[:x.start()])}


def saves_run(m): return next((k for k, x in extra(m).items() if x['want'] == 'won'), 'idle')      # the run that gets furthest


def hold_runs(m, stage, tmax, text=None):
    """M7 in the three runs every mission gets, second_loss also from every checkpoint: [(name, faults, log)]"""
    out = []
    for s in HOLD:
        log = run(m, stage, s, 1, 1, tmax, text); out.append((s, judge(m, log, s, 1), log))
    if pace_of(m) and any(s.get('checkpoint') for s in m['stages']):
        base = run(m, stage, saves_run(m), 1, 1, tmax)
        for num, lit in sorted(saves(base).items()):
            rs = resumed_of(m, base, num); log = run(m, stage, 'second_loss', 1, 1, tmax, text, resume=lit)
            out.append(('second_loss from checkpoint %d (stage %d)' % (num, rs['stage']), judge(m, log, 'second_loss', 1, resumed=rs), log))
    return out


def hold(m, stage, tmax, logdir=None):
    rc = 0
    for name, bad, log in hold_runs(m, stage, tmax):
        print('%-46s %s  lost %s' % (name, 'PASS' if not bad else 'FAIL', ', '.join(re.findall(r"LOST the player's unit (\S+)", log)[:12]) or '-'))
        for b in bad[:6]: print('     ', b)
        rc |= bool(bad)
        if logdir:
            os.makedirs(logdir, exist_ok=True); open(os.path.join(logdir, re.sub(r'\W+', '_', name) + '.log'), 'w', encoding='latin-1', errors='replace').write(log)
    return rc


# wrong missions, each made by a few lines in front of the sound script: (name, run, lines, must be found when the first loss does not end the mission)
HOLD_PLANTS = [
    ('nobody_takes_over', 'second_loss', 'do local real, n = SetSelectedUnit, 0; function SetSelectedUnit(u) if n == 0 then real(u); if GetSelectedUnit() then n = 1 end end end end\n'),
    ('taken_over_late', 'second_loss', 'do local real, t = SetSelectedUnit, nil; function SetSelectedUnit(u) if GameTime() > 30 and not GetSelectedUnit() then t = t or GameTime(); if GameTime() - t < 10 then return end; t = nil end; real(u) end end\n'),
    ('role_not_given', 'second_loss', 'do local real = SetRoleAvailable; function SetRoleAvailable(u, what, who) real(u, what, GameTime() > 30 and PLAYER_AI or who) end end\n'),
    ('no_end_without_units', 'units_lost', 'function MK_NoEnd() end\n'),
    ('map_takes_the_unit', 'map_open', 'do local real = IsGUIActive; local function other() for _, x in pairs(recon and recon[Mission.Party or 0] and recon[Mission.Party or 0].own or {}) do for _, u in pairs(x) do if u ~= GetSelectedUnit() and IsUnitSelectable(u) then return u end end end end\n'
     'local time = GameTime; function GameTime() if real("GUI_map") and Mission then local u = other(); if u then SetSelectedUnit(u) end end return time() end end\n')]


def hold_plants(m, stage, tmax, t):
    """the M7 plants; -> (missed, tried). One that cannot show in this mission (one ship only) is said, not counted"""
    missed = tried = 0; runs = {s: run(m, stage, s, 1, 1, tmax) for s in HOLD}
    for name, sc, head in HOLD_PLANTS:
        x = head + t
        if name == 'no_end_without_units': x = re.sub(r'(?m)^(\s+)(MK_End\(false\)|luaMissionFailedNew\()', lambda k: k.group(1) + ('' if 'MK_End' in k.group(2) else 'MK_NoEnd('), t); x = head + x
        if sc == 'second_loss' and len(re.findall("LOST the player's unit", runs[sc])) < 2: print('  plant %-20s not for this mission: the first loss ends it' % name); continue
        if judge(m, runs[sc], sc, 1): print('  plant %-20s NOT PROVEN: the sound script fails in %s too' % (name, sc)); missed += 1; tried += 1; continue
        log = run(m, stage, sc, 1, 1, tmax, x); bad = [b for b in judge(m, log, sc, 1) if b.startswith('M7')]; tried += 1
        if name == 'role_not_given' and not bad and 'has no effect' not in log and not re.search(r'SetRoleAvailable\([^\n]*PLAYER_ANY', t): print('  plant %-20s not for this mission: every ship is the player\'s from the start' % name); tried -= 1; continue
        if name == 'map_takes_the_unit' and not bad and 'SELECT' not in log.split('MAP open', 1)[-1]: print('  plant %-20s not for this mission: there is no second unit' % name); tried -= 1; continue
        print('  plant %-20s %s' % (name, 'caught: ' + bad[0][:120] if bad else 'MISSED')); missed += not bad
    return missed, tried


def rules_text(t): return 'MK.rules' in t


def new_plants(m):
    """faults of the runtime's new part, for a mission that has the fields: (name, scenario, change, resume)"""
    P = []; sc = next(iter(extra(m)), 'win')
    if any(s.get('pace') == 'quiet' for s in m['stages']):
        P += [('never_compressed', sc, lambda s: s.replace('if not tc.on then MKR.tcOn(q.factor or 4, now); return end', 'if not tc.on then return end', 1), False),
              ('contact_not_seen', sc, lambda s: s.replace('local name, kind, dist = MKR.contact(q)', 'local name, kind, dist = nil, nil, nil', 1), False)]
    if any(s.get('checkpoint') for s in m['stages']):
        P += [('load_forgets_dead', sc, lambda s: s.replace('for _, u in ipairs(gone) do', 'for _, u in ipairs({}) do', 1), True),
              ('load_not_put_back', sc, lambda s: s.replace('MKR.putBack, u, r)', 'type, u, r)', 1), True),
              ('load_wrong_stage', sc, lambda s: s.replace('	MKR.startStage(i, now)\nend\n', '	MKR.startStage(1, now)\nend\n', 1), True)]
        if m.get('effects'): P.append(('effect_lost_on_load', sc, lambda s: s.replace('for _, e in ipairs(cp.effects) do MKR.effects[e.id] = e.n end', '', 1).replace('for _, n in ipairs(cp.dead) do MKR.dead[n] = true end', '', 1), True))
    q = next((s for s, n in zip(m['stages'][1:], m['stages']) if s.get('pace') == 'quiet' and n.get('waves')), None)
    if q:                                                                        # the last wave of the stage before a quiet one, much too late: as if nobody had called it off
        i = q['n'] - 1; g = m['stages'][i - 1]['waves'][-1]['group']
        P.append(('wave_in_the_quiet_stage', sc, lambda s: s.replace('MKR.tick()\n\treturn MKR.loadedStage', 'local st = MK.stages[%d]; st.call_off = nil; for _, w in ipairs(st.waves) do if w.group == "%s" then w.at = { after = %d, delay = 60 }; w.after_end = nil end end\n\tMKR.tick()\n\treturn MKR.loadedStage' % (i, g, i), 1), False))
    if m.get('effects'): P.append(('effect_every_tick', sc, lambda s: s.replace('if n > (MKR.effects[e.id] or 0) then', 'if n > 0 then', 1), False))
    return P


def plants(m, stage, tmax):
    t = open(script_of(m, stage), encoding='latin-1').read().replace('\r', '')
    think = m['mk'].get('tick') or m['mk']['think']
    st = m.get('stages', [])
    P = [('unknown_function', 'win', lambda s: s.replace('MK_Tick()\n', 'MK_Tick()\n luaNoSuchFunctionPlant()\n', 1) if s.count('MK_Tick()\n') == 1 else s.replace('\tMK_Tick()', '\tMK_Tick() luaNoSuchFunctionPlant()', 1)),
         ('no_tick', 'win', lambda s: re.sub(r'(?m)^(\s+)MK_Tick\(\)', r'\1', s)),
         ('no_loss', 'loss', lambda s: re.sub(r'(?m)^(\s+)MK_End\(false\)', r'\1', s)),
         ('wave_twice', 'win', lambda s: s.replace('st.spawned = true', 'st.n = (st.n or 0) + 1; st.spawned = st.n > 1', 1)),
         ('hold_for_ever', 'idle', lambda s: s.replace('de <= g.margin + 1000 or (g.held and now - g.t >= g.max)', 'false', 1)),
         ('win_never', 'win', lambda s: re.sub(r'(?m)^(\s+)luaMissionCompletedNew\(', r'\1luaMissionFailedNew(', s))]
    if not any(s.get('waves') for s in st): P = [p for p in P if p[0] != 'wave_twice']                          # nothing to spawn twice
    if not any(o.get('wait_for') for s in st for o in s.get('orders', [])): P = [p for p in P if p[0] != 'hold_for_ever']
    at = mock_of(m).get('plants') or {}
    P.append(('stage_never_ends', 'win', lambda s: s.replace('MKR.endStage(i, now) end', 'local _ = i end', 1)))
    if extra(m) and rules_text(t):                                                       # the hull rules: read wrongly, a mission with damage scenarios ends otherwise
        P.append(('hits_ignored', next(iter(extra(m))), lambda s: re.sub(r'(?m)^MK = \{', 'function GetHpPercentage() return 1 end\nMK = {', s, count=1)))
    P = [p for p in P if at.get(p[0]) is not False]                                      # "<plant>": false = nothing in this mission can show it
    missed = 0; sound = {}                             # "plants": {"win": "<own scenario>", "<plant>": ..}: where a plant is tried, for a mission the ready-made scenarios do not win
    def where(name, sc): return at.get(name) or at.get(sc) or sc
    def proven(name, sc):                                                              # a scenario the sound script fails too catches every plant and proves none
        if sc not in sound: sound[sc] = judge(m, run(m, stage, sc, 1, 1, tmax, t), sc, 1)
        if sound[sc]: print('  plant %-17s NOT PROVEN: the sound script fails in %s too: %s' % (name, sc, sound[sc][0][:90]))
        return not sound[sc]
    for name, sc, f in P:
        x = f(t); sc = where(name, sc)
        if x == t: print('  plant %-17s NOT PLACED' % name); missed += 1; continue
        if not proven(name, sc): missed += 1; continue
        bad = judge(m, run(m, stage, sc, 1, 1, tmax, x), sc, 1)
        print('  plant %-17s %s' % (name, ('caught: ' + bad[0][:130]) if bad else 'MISSED')); missed += not bad
    N = [p for p in new_plants(m) if at.get(p[0]) is not False]; base = {}
    for name, sc, f, resume in N:
        x = f(t); num = None; sc = where(name, sc)
        if x == t: print('  plant %-17s NOT PLACED' % name); missed += 1; continue
        if resume:                                                                # saved by the sound script, loaded by the planted one: the last checkpoint
            if sc not in base: base[sc] = run(m, stage, sc, 1, 1, tmax, t)
            sv = saves(base[sc]); num = max(sv, default=None)
            if num is None: print('  plant %-17s NOT PLACED (no checkpoint saved in %s)' % (name, sc)); missed += 1; continue
            rs = resumed_of(m, base[sc], num); bad = judge(m, run(m, stage, sc, 1, 1, tmax, x, resume=sv[num]), sc, 1, resumed=rs)
        else: bad = judge(m, run(m, stage, sc, 1, 1, tmax, x), sc, 1)
        print('  plant %-17s %s' % (name, ('caught: ' + (next((b for b in bad if 'M6' in b or 'M8' in b or 'pace' in b), bad[0]))[:130]) if bad else 'MISSED')); missed += not bad
    hm, ht = hold_plants(m, stage, tmax, t); missed += hm
    print('mock plants: %d of %d caught' % (len(P) + len(N) + ht - missed, len(P) + len(N) + ht))
    return bool(missed)


if __name__ == '__main__': sys.exit(main(sys.argv[1:]))
