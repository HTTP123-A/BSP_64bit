"""test_pace.py - pace (quiet phases), checkpoints and effects, from JSON to the running script, offline.

  python -B tests/test_pace.py WORKDIR [--stage STAGE]
Part 1 (always, no stage needed): a small mission of this file (open sea, 5 stages: battle, quiet, battle, quiet, battle; 4 checkpoints; 3 effects) is compiled in
memory, checked (C3, validate V3) with a planted fault for every new rule, and run in the game's own Lua VM: a quiet phase that compresses, contacts of each
kind that stop it, an unseen submarine that does not give herself away, every checkpoint loaded by a fresh start that has the saved world and plays on to
the win, a save of another version, an exe without the native, an engine that sets the clock back; then the mock's own plants.
Part 2 (--stage, a data stage with the newmis layer): River Plate compiled as it is has none of the new keys; a temporary copy with quiet stage, checkpoint
and effect passes compile --check with all plants.   No game runs here: what SaveCheckpoint, PutTo and SetTimeCompression do in the engine is NOT tested."""
import copy, json, os, re, subprocess, sys, time

HERE = os.path.dirname(os.path.abspath(__file__)); KIT = os.path.dirname(HERE); sys.path.insert(0, KIT)
import mk_compile as C, mk_mock as K, mk_validate as V
fails = []
os.environ.setdefault('OPENBLAS_NUM_THREADS', '1')                             # numpy takes memory for each thread, nothing here needs them


def say(name, bad, note=''):
    print('%-66s %s  %s' % (name, 'PASS' if not bad else 'FAIL', bad if bad else note), flush=True)
    if bad: fails.append(name)


def unit(name, side, cls, typ, x, z, hdg=0, hidden=False, cat='ship'):
    return {'name': name, 'side': side, 'class': typ, 'class_id': cls, 'type': typ, 'x': x, 'z': z, 'hdg': hdg, 'hidden': hidden, 'cat': cat, 'designated': side == 'Allied'}


def mission():
    A, J = 'Allied', 'Japanese'
    q = lambda **k: dict({'factor': 4, 'contact_range': 6000, 'calm_s': 15}, **k)
    U = [unit('Alpha', A, 17, 'Cruiser', 0, 0, 90), unit('Bravo', A, 25, 'Destroyer', -600, 300, 90), unit('Charlie', A, 25, 'Destroyer', -600, -300, 90),
         unit('Guard', J, 25, 'Destroyer', 14000, 9000, 180), unit('I58', J, 93, 'Submarine', 9000, -14000, 0), unit('Picket', J, 25, 'Destroyer', 9000, 8000, 0),
         unit('Yamato', J, 17, 'BattleShip', 25000, 25000, 200, True), unit('Kagero', J, 25, 'Destroyer', 25500, 25600, 200, True), unit('Isokaze', J, 25, 'Destroyer', 24500, 25600, 200, True),
         unit('Raid1', J, 45, 'Kamikaze', 30000, -25000, 300, True, 'plane'), unit('Raid2', J, 45, 'Kamikaze', 30300, -25000, 300, True, 'plane'),
         unit('Relief', A, 25, 'Destroyer', -9000, -9000, 45, True)]
    U[0]['mock_hull'] = 1.5                                                         # her hull is not the one of her class (OverrideHP): the load must find that out
    G = lambda i, side, us, wave=False, **k: dict({'id': i, 'side': side, 'leader': us[0], 'units': us, 'spawn': 'wave' if wave else 'start'}, **k)
    B = [{'name': n, 'side': J, 'type': t, 'x': x, 'z': 16000, 'capturable': t == 'CommandBuilding'} for n, t, x in
         (('Fort1', 'LandFort', 8000), ('Fort2', 'LandFort', 9000), ('Fort3', 'LandFort', 10000), ('HQ', 'CommandBuilding', 12000))]
    O = lambda n, kind, ts, st: {'level': 'primary', 'n': n, 'id': 'P%d' % n, 'text': 'pace_o%d' % n, 'kind': kind, 'targets': ts, 'stage': st}
    end = lambda w, t: {'any': [{'when': w}, {'t': t}]}
    stages = [
        {'n': 1, 'pace': 'battle', 'start': {'t': 0}, 'end': end('Mission.FortsDone', 600), 'objectives': ['primary/1'], 'texts': {'start': 'pace_s1'},
         'orders': [{'group': 'Fleet', 'path': 'East'}], 'waves': [{'group': 'Reinforce', 'at': {'t': 100}, 'on_spawn': 'luaPaceRelief'}]},
        {'n': 2, 'pace': 'quiet', 'quiet': q(), 'checkpoint': 1, 'start': {'after': 1, 'delay': 5}, 'end': {'t': 700}, 'objectives': ['primary/2'], 'texts': {'start': 'pace_s2'}},
        {'n': 3, 'pace': 'battle', 'checkpoint': 2, 'start': {'after': 2}, 'end': {'t': 200}, 'objectives': ['primary/2'], 'on_start': 'luaPaceAssault',
         'waves': [{'group': 'Raid', 'at': {'t': 20}}]},
        {'n': 4, 'pace': 'quiet', 'quiet': q(factor=8, safety=2000), 'checkpoint': 3, 'start': {'after': 3}, 'end': {'t': 500}, 'objectives': ['primary/3']},
        {'n': 5, 'pace': 'battle', 'checkpoint': 4, 'start': {'after': 4}, 'end': {'when': 'Mission.YamatoSunk'}, 'objectives': ['primary/3'],
         'waves': [{'group': 'YamatoForce', 'at': {'t': 30}, 'text': 'pace_w1'}]}]
    hit = lambda u, a, per=1.0, floor=0: {'unit': u, 'from': a, 'per_min': per, 'floor': floor}
    play = {'want': 'won', 'hits': [hit('Fort1', 60, 6), hit('Fort2', 120, 6), hit('Guard', 150, 6), hit('Charlie', 200, 6), hit('Alpha', 210, 1, 0.6), hit('Fort3', 300, 6), hit('HQ', 620, 1, 0.5),
                                    hit('Bravo', 700, 3, 0.8), hit('I58', 900, 6), hit('Yamato', 1900, 6), hit('Kagero', 1920, 6), hit('Isokaze', 1920, 6)],
            'go': [{'unit': 'I58', 'at': 0, 'to': 'Alpha', 'stop': 300}, {'unit': 'Picket', 'at': 1250, 'to': 'Alpha', 'stop': 3000}]}
    return {'format': 'missionkit/1', 'id': 'test/pace', 'title': 'pace test', 'player_party': A, 'kind': 'free', 'source': {'scn': 's.scn', 'nav': 's.nav', 'lua': 'scripts/missions/test/pace.lua'},
            'map': {'border_x': 100000, 'border_y': 100000}, 'units': U, 'bases': B, 'paths': [{'name': 'East', 'points': [[3000, 0], [6000, 0], [6000, -4000]]}], 'points': [],
            'groups': [G('Fleet', A, ['Alpha', 'Bravo', 'Charlie']), G('Reinforce', A, ['Relief'], True, stage=1), G('Pickets', J, ['Guard', 'Picket']), G('Subs', J, ['I58']),
                       G('Raid', J, ['Raid1', 'Raid2'], True, stage=3), G('YamatoForce', J, ['Yamato', 'Kagero', 'Isokaze'], True, stage=5)],
            'objectives': [O(1, 'destroy', ['Fort1', 'Fort2', 'Fort3'], 1), O(2, 'destroy', ['I58'], 2), O(3, 'destroy', ['Yamato'], 5)], 'stages': stages,
            'effects': [{'id': 'aa', 'what': 'forts dead: the rest shoots worse', 'count_dead': ['Fort1', 'Fort2', 'Fort3'], 'apply': 'luaPaceAA'},
                        {'id': 'fuel', 'what': 'both depots gone: a smaller Yamato force', 'when_dead': ['Fort1', 'Fort2'], 'apply': 'luaPaceFuel'},
                        {'id': 'hq', 'what': 'headquarters taken', 'count_dead': ['HQ'], 'apply': 'luaPaceHQ'}],
            'mk': {'script': 'lua/test_pace.lua', 'runtime': 'runtime/mk_stages.lua', 'key_prefix': 'pace_', 'log_id': 'pace', 'think': 'luaPace_think',
                   'hooks': {'setup': 'luaPaceSetup', 'wave': 'luaPaceWave', 'units': 'luaPaceUnits', 'save': 'luaPaceSave', 'load': 'luaPaceLoad', 'next_unit': 'luaPaceNext'},
                   'mock': {'recon': {'ship': 5000}, 'scenarios': {'play': play}}}}


SCRIPT = r'''-- mission script of tests/test_pace.py
function luaStageInit() CreateScript("luaPaceInit") end
function luaPaceInit(this)
	Mission = this
	this.Name = "Pace"
	this.Party = SetParty(this, PARTY_ALLIED)
	Mission.Skill, Mission.Relief, Mission.Assaults, Mission.FortsDone, Mission.YamatoSunk, Mission.Fuel = 5, 0, 0, false, false, true
	DoFile("scripts/datatables/Scoring.lua")
	this.Objectives = MK_BuildObjectives()
	SetThink(this, "luaPace_think")
end
function luaPaceSetup(u, side, group) SetSkillLevel(u, 1) end
function luaPaceWave(group, units, restored) print("TEST wave " .. group .. " " .. tostring(restored or false)) end
function luaPaceRelief(units, group, restored) if not restored then Mission.Relief = Mission.Relief + 1 end end
function luaPaceAssault() Mission.Assaults = Mission.Assaults + 1 end
function luaPaceUnits(group, names) if group == "YamatoForce" and not Mission.Fuel then return { names[1], names[2] } end return names end
function luaPaceAA(id, dead, total) Mission.Skill = 5 - dead; return "skill " .. Mission.Skill end
function luaPaceFuel(id, dead, total) Mission.Fuel = false; return "no fuel" end
function luaPaceHQ(id, dead, total) return "taken" end
function luaPaceSave() return { relief = Mission.Relief, assaults = Mission.Assaults, forts = Mission.FortsDone } end
function luaPaceLoad(d, stage) Mission.Relief, Mission.Assaults, Mission.FortsDone = d.relief, d.assaults, d.forts end
function luaPaceNext() for _, n in ipairs({ "Bravo", "Charlie", "Relief", "Alpha" }) do local u = MK_Unit(n); if u and not u.Dead then return u end end return nil end	-- the leader last
function luaPaceDead(n) local u = Mission.U[n]; return u == nil or u.Dead end
function luaPace_think(this, msg)
	if this.EndMission then return end
	if not this.Started then
		this.Started = true
		this.Difficulty = GetDifficulty()
		this.U = {}
		for _, n in ipairs({ "Fort1", "Fort2", "Fort3", "Alpha", "Bravo", "Charlie" }) do this.U[n] = FindEntity(n) end
		if MK_HasCheckpoint() == nil then for _, n in ipairs({ "Bravo", "Charlie" }) do JoinFormation(this.U[n], this.U.Alpha) end end
		local stage = MK_Start()
		if luaPaceNext() then SetSelectedUnit(luaPaceNext()) end
		print(string.format("TEST start %s t %.0f skill %d relief %d assaults %d fuel %s", tostring(stage), MK_Time(), this.Skill, this.Relief, this.Assaults, tostring(this.Fuel)))
	end
	MK_Tick()
	if luaPaceDead("Fort1") and luaPaceDead("Fort2") and luaPaceDead("Fort3") and not this.FortsDone then
		this.FortsDone = true
		SetParty(FindEntity("HQ"), PARTY_ALLIED)
		luaObj_Completed("primary", 1)
	end
	if FindEntity("I58") == nil then luaObj_Completed("primary", 2) end
	if MK_Spawned("YamatoForce") and MK_Unit("Yamato").Dead then
		Mission.YamatoSunk = true
		for n = 1, 3 do luaObj_Completed("primary", n) end
		this.EndMission = true
		MK_End(true)
		luaMissionCompletedNew(nil, "x")
	elseif luaPaceNext() == nil then
		luaObj_Failed("primary", 1); luaObj_Failed("primary", 2); luaObj_Failed("primary", 3)
		this.EndMission = true
		MK_End(false)
		luaMissionFailedNew(nil, "x")
	end
end
'''


def compiled(m, script=SCRIPT): return C.compile_lua(m, C.rd(os.path.join(KIT, m['mk']['runtime'])), script, 'test_pace.json')


def play(m, t, sc='play', **k): return K.run(m, None, sc, 1, 1, k.pop('tmax', 3000), t, **k)


def changed(m, **scen):
    x = copy.deepcopy(m); x['mk']['mock']['scenarios'].update(scen); return x


def waves_and_busy(m, t):
    """call_off / after_end and M8, the hook busy, M9, planes that leave the map; each with the fault it is for"""
    d = m['mk']['mock']['scenarios']['play']; id_ = 'MK pace wave Late'
    x = copy.deepcopy(m); x['units'].append(unit('Raid3', 'Japanese', 45, 'Kamikaze', 45000, -45000, 300, True, 'plane')); x['groups'].append({'id': 'Late', 'side': 'Japanese', 'leader': 'Raid3', 'units': ['Raid3'], 'spawn': 'wave', 'stage': 3})
    w = {'group': 'Late', 'at': {'t': 260}}; x['stages'][2]['waves'].append(w)                 # stage 3 ends after 200 s, stage 4 is quiet
    l = play(x, compiled(x)); say('a wave of a battle comes in the quiet stage after it: M8 (plant)', '' if any(b.startswith('M8 wave Late of stage 3') for b in K.judge(x, l, 'play', 1)) else 'MISSED')
    x['stages'][2]['call_off'] = True; tx = compiled(x); l = play(x, tx)
    say('  call_off: it stays away, and says so', K.judge(x, l, 'play', 1) or ('' if id_ + ' skipped (stage over)' in l and id_ + ' 1' not in l else 'no line'))
    rs = K.resumed_of(x, l, 3); l2 = play(x, tx, resume=K.saves(l)[3])
    say('  and after a load of the checkpoint behind it', K.judge(x, l2, 'play', 1, resumed=rs) or ('' if id_ not in l2 else 'it came'))
    w['after_end'] = True; l = play(x, compiled(x)); say('  after_end: this one is meant to come', K.judge(x, l, 'play', 1) or ('' if id_ + ' 1 units' in l else 'it did not come'))
    # busy: 150 s of work in stage 4 the runtime cannot see
    x = copy.deepcopy(m); x['mk']['hooks']['busy'] = 'luaPaceBusy'
    s = SCRIPT + 'function luaPaceBusy(n) local st = MKR.stages[4]; return n == 4 and st.status == "run" and GameTime() - st.t0 > 100 and GameTime() - st.t0 < 250 end\n'
    tb = compiled(x, s); l = play(x, tb); t4 = float(re.search(r'([\d.]+) MK pace stage 4 start', l).group(1))
    on = [(float(a) - t4, b) for a, b in re.findall(r'([\d.]+) MK pace timecomp x\S+ (on|off)', l) if float(a) > t4]
    say('hook busy: normal speed while the script has work', K.judge(x, l, 'play', 1) or ('' if 'contact mission busy 0' in l and [k for k in on if k[1] == 'off' and 99 < k[0] < 110] and not [k for k in on if k[1] == 'on' and 100 < k[0] < 250] else str(on)))
    l = play(x, tb.replace('MK.hooks.busy and MKR.hook', 'MK.hooks.nobody and MKR.hook')); say('  plant: the runtime does not ask it', '' if any('hook busy' in b for b in K.judge(x, l, 'play', 1)) else 'MISSED')
    # M9
    l = play(m, t); top = K.idle_stretches(m, l)[0]; say('M9 longest stretch without anything new', '' if 60 < top[0] < 1500 else str(top), '%.0f s of real time in stage %d, %.0f to %.0f s' % (top[0], top[3], top[1], top[2]))
    q = [z for z in K.idle_stretches(m, l) if z[3] in (2, 4) and z[2] - z[1] > 100]; say('  the faster clock counts: real time is shorter than the mission\'s', '' if any(z[0] < z[2] - z[1] - 200 for z in q) else str(q))
    x = copy.deepcopy(m)
    for lim, bad in ((top[0] + 5, False), (top[0] - 5, True)):
        x['mk']['mock']['idle_max_s'] = lim; b = [y for y in K.judge(x, l, 'play', 1) if y.startswith('M9')]; say('  idle_max_s %.0f: %s' % (lim, 'a fault (plant)' if bad else 'no fault'), '' if bool(b) == bad else str(b))
    # planes that go home are not shot down
    s = SCRIPT.replace('function luaPaceWave(group, units, restored)', 'function luaPaceWave(group, units, restored) if group == "Raid" then Mission.Raid = units[1]; PilotRetreat(units[1]) end').replace('	MK_Tick()\n', '	MK_Tick()\n	if this.Raid and luaGetSquadronPlaneNum(this.Raid) < 3 and not this.Raid.Dead and not this.Fewer then this.Fewer = true; print("TEST raid fewer planes") end\n	if this.Raid and this.Raid.Dead and not this.Told then this.Told = true; print("TEST raid gone " .. tostring(this.Raid.KillReason)) end\n', 1)
    l = play(m, compiled(m, s)); say('planes that fly home leave the map one by one: exitzone, no kill', '' if 'TEST raid gone exitzone' in l and 'TEST raid fewer planes' in l and 'KILL Raid1' not in l else 'no: ' + ' | '.join(re.findall(r'.*(?:TEST raid|LEFT|RETREAT).*', l))[:200])


def part1(work):
    m = mission(); t = compiled(m); vm = K.lua_vm()
    if not vm: raise SystemExit('no Lua 5.1 VM (MK_LUA)')
    open(os.path.join(work, 'pace.lua'), 'w', encoding='latin-1').write(t); say('syntax', K.syntax(os.path.join(work, 'pace.lua'), vm))
    # static checks and their plants
    o = {'m': m, 'lua': t, 'lua_src': SCRIPT, 'changes': [], 'scene': '', 'src_scene': '', 'intended': {}, 'added': []}
    say('C3 of the sound mission', C.c3_mk(o))
    new = {'bad_quiet', 'checkpoint_order', 'no_load_hook', 'no_apply'}
    pl = [p for p in C.plants(o) if p[0] in new]
    say('C3 plants of the new fields: 4 there', sorted(new - {p[0] for p in pl}))
    for name, _, f in pl: b = C.c3_mk(f(copy.copy(o))); say('  C3 plant %s' % name, '' if b else 'MISSED', b[0] if b else '')
    s2 = SCRIPT.replace('local stage = MK_Start()', 'luaCheckSavedCheckpoint()\n\t\tlocal stage = MK_Start()'); b = C.c3_mk(dict(o, lua=compiled(m, s2), lua_src=s2))
    say('  C3 plant script_loads_itself', '' if b else 'MISSED', b[0] if b else '')
    r = V.run(copy.deepcopy(m), only={'V3'})['V3']; say('validate V3 of the sound mission', [x for l, x in r if l == 'FAIL'])
    want = {'quiet_without_range', 'call_off_no_boolean', 'quiet_without_end', 'checkpoint_twice', 'effect_missing_target'}
    for name, f in V.PLANTS['V3']:
        if name in want:
            want.discard(name); b = [x for l, x in V.run(f(copy.deepcopy(m), None), only={'V3'})['V3'] if l == 'FAIL']
            say('  V3 plant %s' % name, '' if b else 'MISSED', b[0][:110] if b else '')
    say('V3 plants of the new fields: all there', sorted(want))
    # mk_mock's own command line, its plants included, side by side with the runs below
    st = os.path.join(work, 'st', 'overlay', os.path.dirname(m['source']['lua'])); os.makedirs(st, exist_ok=True); open(os.path.join(st, 'pace.lua'), 'w', encoding='latin-1', newline='\n').write(t)
    x = copy.deepcopy(m); x['mk']['mock']['skip'] = ['random']; js = os.path.join(work, 'pace.json'); json.dump(x, open(js, 'w', encoding='utf-8'), indent=1)
    cli = subprocess.Popen([sys.executable, '-B', os.path.join(KIT, 'mk_mock.py'), js, '--stage', os.path.join(work, 'st'), '--plants', '--tmax', '3000'], stdout=open(os.path.join(work, 'mk_mock.txt'), 'w'), stderr=subprocess.STDOUT)
    # the runs
    log = play(m, t); open(os.path.join(work, 'play.log'), 'w', encoding='latin-1').write(log)
    say('play: 5 stages, 2 quiet phases, won', K.judge(m, log, 'play', 1))
    tc = re.findall(r'MK pace timecomp x(\S+) (on|off) (\w+) t (\d+)', log); ct = re.findall(r'MK pace contact (.+) (ship|sub|plane|hit) (\d+) t (\d+)', log)
    say('  x4 in stage 2, x8 in stage 4', '' if {f for f, w, _, _ in tc if w == 'on'} == {'4', '8'} else str(tc), '%d on, %d off, contacts %s' % (sum(w == 'on' for _, w, _, _ in tc), sum(w == 'off' for _, w, _, _ in tc), ct))
    say('  contacts: the submarine when found, a hit, the picket', '' if {k for _, k, _, _ in ct} == {'sub', 'hit', 'ship'} else str(ct))
    sub = [int(d) for n, k, d, _ in ct if n == 'I58']
    say('  the submarine counts only once she is detected (1500 m)', '' if sub and max(sub) <= 1500 else str(ct), '%s m, contact_range is 6000' % sub)
    ef = re.findall(r'MK pace effect (\w+) (\d/\d) (.*) t \d+', log)
    say('  effects once per count', '' if ef == [('aa', '1/3', 'skill 4'), ('aa', '2/3', 'skill 3'), ('fuel', '2/2', 'no fuel'), ('aa', '3/3', 'skill 2'), ('hq', '1/1', 'taken')] else str(ef))
    say('  hook units: 2 of 3 ships of the Yamato force', '' if 'MK pace wave YamatoForce 2 units' in log else 'not there')
    sv = K.saves(log); say('  4 checkpoints saved', '' if sorted(sv) == [1, 2, 3, 4] else str(sorted(sv)), 'table and world %d bytes' % max([len(x) for x in sv.values()] or [0]))
    ends = {}
    for n, s in sorted(sv.items()):
        l = play(m, t, resume=s); open(os.path.join(work, 'load%d.log' % n), 'w', encoding='latin-1').write(l)
        rs = K.resumed_of(m, log, n); b = K.judge(m, l, 'play', 1, resumed=rs)
        st = re.search(r'TEST start (.*)', l); w = {1: (0, 1), 2: (0, 1), 3: (1, 1), 4: (1, 1)}[n]                   # assaults before that stage, relief waves
        got = re.search(r'TEST start (\S+) t \d+ skill 2 relief 1 assaults (\d) fuel false', l)
        a = {1: 0, 2: 1, 3: 1, 4: 1}[n]                                             # stage 3's on_start runs again when the load is in stage 3
        if not got or got.group(1) != str(rs['stage']) or int(got.group(2)) != a: b.append('script state: %s' % (st and st.group(1)))
        ends[n] = re.search(r'MK pace won', l)
        say('  fresh start loads checkpoint %d, plays on to the win' % n, b, (re.search(r'CPCHECK.*', l) or [''])[0] + ' | ' + (st.group(1) if st else ''))
        if n == 3: say('  the plane wave that lived comes again, hook wave told so', '' if 'restored wave Raid 2/2 units' in l and 'TEST wave Raid true' in l and 'MK pace wave Raid' not in l else 'no')
        if n == 1:                                                                  # the checkpoints after it are saved again, the same mission clock
            t1 = {x[0]: int(x[1]) for x in re.findall(r'checkpoint (\d) saved stage \d t (\d+)', log)}; t2 = {x[0]: int(x[1]) for x in re.findall(r'checkpoint (\d) saved stage \d t (\d+)', l)}
            say('  and saves 2, 3, 4 at the same mission clock', '' if set(t2) == {'2', '3', '4'} and all(abs(t1[k] - t2[k]) <= 6 for k in t2) else '%s / %s' % (t1, t2), '%s' % t2)
    x = sv[2].replace(C.cp_key(m), '0123456789'); l = play(m, t, resume=x)
    say('a save of another version is left alone, fresh start', [b for b in K.judge(m, l, 'play', 1)] or ('' if 'checkpoint 2 ignored' in l else 'no line'))
    l = play(m, t, native=False)
    # a scout plane 3 km from the picket, the ships 12 km away: with scout_range 1000 no contact, without it one (the plant)
    for sr in (1000, None):
        x = copy.deepcopy(m); x['units'].append(unit('Scout', 'Allied', 101, 'Fighter', 12000, 8000, 0, False, 'plane')); x['groups'].append({'id': 'Air', 'side': 'Allied', 'leader': 'Scout', 'units': ['Scout'], 'spawn': 'start'})
        if sr: x['stages'][1]['quiet']['scout_range'] = sr
        l2 = play(x, compiled(x), tmax=1200); far = re.findall(r'MK pace contact Picket ship (\d+) t', l2)
        say('scout_range %s: the far picket is %s' % (sr, 'no contact' if sr else 'a contact (plant)'), '' if bool(far) == (not sr) and ('timecomp x4 on' in l2) == bool(sr) else 'contacts %s' % far, str(far[:2]))
    say('exe without the native: one line, x1, won', K.judge(m, l, 'play', 1) or ('' if len(re.findall(r'MK pace timecomp', l)) == 1 and 'MK pace timecomp none' in l else 'timecomp lines'))
    d = m['mk']['mock']['scenarios']['play']
    m2 = changed(m, play=dict(d, tc_reset=[500, 520, 1400])); l = play(m2, t)
    say('the engine sets the clock back (movie): seen, on again later', K.judge(m2, l, 'play', 1) or ('' if ' off engine ' in l else 'no such line'))
    m2 = changed(m, play=dict(d, tc_refuse=True)); l = play(m2, t)
    say('the engine refuses (multiplayer): one line a stage, x1, won', K.judge(m2, l, 'play', 1) or ('' if len(re.findall(r'timecomp x1 off engine', l)) == 2 and ' on ' not in ' '.join(re.findall(r'MK pace timecomp.*', l)) else 'timecomp lines'))
    waves_and_busy(m, t)
    # faults of the script and the runtime that only a run shows
    P = [('unit_in_save_hook', t.replace('forts = Mission.FortsDone }', 'forts = Mission.FortsDone, ship = Mission.U.Alpha }'), 'a unit or a table'),
         ('unseen_sub_counts', t.replace('look(q.safety or 2500, true)', 'look(6000, false)'), 'unseen submarine'),
         ('hits_not_seen', t.replace('if hit then return hit, "hit", 0 end', ''), 'MOCK ERROR pace'),
         ('mission_ticks_too_slow', t.replace('\tMK_Tick()\n\tif luaPaceDead', '\tif not this.LT or GameTime() - this.LT >= 20 then this.LT = GameTime(); MK_Tick() end\n\tif luaPaceDead'), 'pace'),
         ('clock_runs_on_after_the_quiet_stage', t.replace('if tc.on then MKR.tcOff("stage", now) end', '').replace('if MKR.tc.on then MKR.tcOff("stage", now) end', ''), 'outside a quiet stage')]
    for name, x, text in P:
        l = play(m, x); b = K.judge(m, l, 'play', 1)
        say('  plant %s' % name, 'NOT PLACED' if x == t else '' if any(text in y for y in b) else 'MISSED %s' % b[:2], next((y for y in b if text in y), '')[:110])
    cli.wait(); out = open(os.path.join(work, 'mk_mock.txt'), encoding='utf-8', errors='replace').read(); print(''.join('    ' + l + '\n' for l in out.splitlines()), end='')
    c = re.search(r'mock plants: (\d+) of (\d+) caught', out); say('mk_mock.py with its plants', '' if c and c.group(1) == c.group(2) and 'FAIL' not in out else out[-500:])


def part2(stage, work):
    js = os.path.join(KIT, 'missions', 'ww2_river_plate.json'); m = json.load(open(js, encoding='utf-8'))
    old = C.mk_table(m, None); say('River Plate as it is: none of the new keys in its MK table', re.findall(r'\b(?:pace|quiet|checkpoint|effects|player|cpkey) = ', old))
    m['stages'][0]['pace'] = 'battle'; m['stages'][1].update(pace='quiet', quiet={'factor': 4, 'contact_range': 9000, 'calm_s': 15}, checkpoint=1)
    e = m['stages'][1].get('end')
    m['stages'][1]['end'] = {'any': [e, {'t': 3000}]}
    m['effects'] = [{'id': 'spee', 'what': 'test', 'count_dead': ['GrafSpee'], 'apply': 'luaTestEffect'}]
    m['mk']['hooks'].update(save='luaTestSave', load='luaTestLoad')
    lua = os.path.join(work, 'rp_pace.lua')
    open(lua, 'w', encoding='latin-1', newline='\n').write(C.rd(os.path.join(KIT, m['mk']['script'])).rstrip('\n') + '\nfunction luaTestEffect() return "x" end\nfunction luaTestSave() return {} end\nfunction luaTestLoad() end\n')
    m['mk']['script'] = lua.replace('\\', '/'); j2 = os.path.join(work, 'rp_pace.json'); json.dump(m, open(j2, 'w', encoding='utf-8'), ensure_ascii=False, indent=1)
    r = subprocess.run([sys.executable, '-B', os.path.join(KIT, 'mk.py'), '--from', stage, 'compile', j2, '--src', stage, '--check'], capture_output=True, text=True, encoding='utf-8', errors='replace')
    open(os.path.join(work, 'rp_compile.txt'), 'w', encoding='utf-8').write(r.stdout + r.stderr)
    pl = re.search(r'plants: (\d+) of (\d+) caught', r.stdout); new = all(re.search(r'plant %s +C3 caught' % x, r.stdout) for x in ('bad_quiet', 'checkpoint_order', 'no_load_hook', 'no_apply'))
    say('copy of River Plate with the new fields: compile --check', '' if r.returncode == 0 and pl and pl.group(1) == pl.group(2) and new else (r.stdout + r.stderr)[-900:], (re.search(r'plants: .*', r.stdout) or [''])[0])


def main():
    if len(sys.argv) < 2: raise SystemExit(__doc__)
    work = os.path.abspath(sys.argv[1]); os.makedirs(work, exist_ok=True); t0 = time.time(); part1(work)
    if '--stage' in sys.argv: part2(os.path.abspath(sys.argv[sys.argv.index('--stage') + 1]), work)
    else: print('part 2 not run (no --stage)')
    print('test_pace: %s (%.0f s)' % ('PASS' if not fails else 'FAIL ' + ', '.join(fails), time.time() - t0)); return bool(fails)


if __name__ == '__main__': sys.exit(main())
