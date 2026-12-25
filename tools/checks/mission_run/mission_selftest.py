"""mission_selftest.py - mission_run.py --selftest: a small made-up mission through the VM, the stub world and the judge, no game data. The right script gives no fault; one plant for each rule gives that rule."""
import os, sys, tempfile, types
import mission_run as X, mission_judge as J, save_globals as G, script_slips as S, mission_waits as W

SCRIPT = '''
function luaStageInit() CreateScript("Start") end
function Start(this)
	Mission = {}
	Mission.Foes = { FindEntity("Foe 1"), FindEntity("Foe 2") }
	Mission.Own = FindEntity("Own 1")
	Mission.Objectives = { primary = { { Active = true, Text = "sink them", Target = Mission.Foes } } }
	SetThink(this, "Think")
end
function Think(this)
	if Mission.EndMission then return end
	--EACH--
	local left = 0
	for _, u in pairs(Mission.Foes) do if not u.Dead then left = left + 1 end end
	if left == 0 then Won() elseif Mission.Own.Dead then Lost() end
end
function Won()
	Mission.EndMission = true
	Mission.Objectives.primary[1].Success = true
	Scoring_SetMissionCompleted(true)
end
function Lost()
	Mission.EndMission = true
	Scoring_SetMissionCompleted(false)
end
'''
EACH = '--EACH--'
PLANTS = [                                                                                      # rule, old, new, save
    ('R0 harness', 'function Won()', 'function Won((', ()),
    ('R1 error', EACH, 'GetPosition(FindEntity("Nobody"))', ()),
    ('R1 error', EACH, 'if Mission.Foes[3].Dead then return end', ()),
    ('R2 no_end', 'if left == 0 then Won() elseif', 'if', ()),
    ('R2 no_end', 'elseif Mission.Own.Dead then Lost() end', 'end', ()),
    ('R3 two_ends', '\tMission.EndMission = true\n\tMission.Objectives', '\tMission.Objectives', ()),
    ('R4 open_goal', '\tMission.Objectives.primary[1].Success = true\n', '', ()),
    ('R5 no_unit', EACH, 'if not Mission.Come then Mission.Come = true; GenerateObject("Nobody") end', ()),
    ('R5 no_unit', EACH, 'if not Mission.Come then Mission.Come = true; Blackout(true, "Nobody", 1) end', ()),
    ('R6 save', 'Mission.Own = FindEntity("Own 1")', 'Mission.Own = FindEntity("Own 1"); Mission.Count = function() end', (30,)),
    ('R6 save', 'Mission.Own', 'Own', (30,)),
    ('R7 left', EACH, 'if not Mission.Gone then Mission.Gone = true; NavigatorMoveToPos(Mission.Foes[1], { x = 90000, y = 0, z = 0 }) end', ()),
    ('R8 flood', EACH, 'GenerateObject("Foe 1"); GetPosition(FindEntity("Nobody"))', ()),
]
PLANS = (('PASS', 'P.last(function() P.check(true, "yes") end) return function() end'), ('FAIL', 'P.last(function() P.check(false, "no") end) return function() end'),
         ('BROKEN', 'P.last(function() P.check(true, "yes"); P.nobody() end) return function() end'), ('BROKEN', 'P.last(function() P.check(true, "yes") end) return function() P.nobody() end'),
         ('FAIL', 'P.last(function() P.check(true, "yes") end) return function() Mission.Foes = nil; Think() end'), ('NOTHING', 'return function() end'))
SLIPS = '''function luaStageInit() CreateScript("A") end
function A()
	Mission.Foe = 1
	SetInvincible(Mission.Ship, 0.2)
	%s
end
'''
WRONG = {'S1': 'Kill(Mission.Fo)', 'S2': 'if not Mission.Foe == 2 then B() end', 'S3': 'if not luaObj_Completed("primary", 3) then B() end', 'S4': 'Mission.Cost = 0,5', 'S5': 'if GetHpPercentage(Mission.Ship) < 0.2 then B() end', 'S7': 'AddListener("hit", "h", { ["callback"] = "A", ["target"] = {}, ["attackType"] = {"PLANEGUN"} })', 'S6': 'table.insert(Mission.Foe, FindEntity("A1")) table.insert(Mission.Foe, FindEntity("A1"))'.replace(') table', ')\n\ttable')}
FINE = ('AddListener("hit", "h", { ["callback"] = "A", ["target"] = {}, ["attackType"] = {"BOMB", "HEAVYARTILLERY"} })', 'Kill(Mission.Foe)', 'Mission.Go, Mission.Stay = 1, 2\n\tKill(Mission.Stay)', 'if Mission.Fo then B() end', '-- Kill(Mission.Fo)', 'if Mission.Foe ~= 2 then B() end', 'luaObj_Completed("primary", 3)', 'local a, b = 0,5', 'if GetHpPercentage(Mission.Ship) < 0.3 then B() end', 'table.insert(Mission.Foe, FindEntity("A1"))\n\ttable.insert(Mission.Foe, FindEntity("A2"))')
KEPT, GONE = 'function A() Mission.Foe = 1 end\nfunction B() local x = Mission.Foe; C = 2; print(C) end\n', 'function A() Foe = 1 end\nfunction B() print(Foe) end\n'


# mission_waits.py: the first target cannot sink before a bomb hit it (USN01 in small); the player has one squadron. What a run that stands still must be called: the kinds found
WAIT = SCRIPT.replace('\tSetThink(this, "Think")', '''	SetInvincible(Mission.Foes[1], 0.5)
	AddListener("hit", "first", { ["callback"] = "Struck", ["target"] = { Mission.Foes[1] }, ["attacker"] = {}, ["attackType"] = {"BOMB"}, ["attackerPlayerIndex"] = {} })
	SetSelectedUnit(Mission.Own)
	SetThink(this, "Think")''') + '''
function Struck() if Mission.Go then return end Mission.Go = true; RemoveListener("hit", "first"); SetInvincible(Mission.Foes[1], false) end
'''
EMPTY = 'if not Mission.Go and (Mission.Own.Dead or GetProperty(Mission.Own, "ammoType") == 0) then Struck() end'
OVER = ('elseif Mission.Own.Dead', 'elseif Mission.Own.Dead or GetProperty(Mission.Own, "ammoType") == 0')
LED = [('Mission.Own = FindEntity("Own 1")', 'Mission.Own = FindEntity("Own 1"); Mission.Led = FindEntity("Own 2"); SetRoleAvailable(Mission.Led, EROLF_ALL, PLAYER_AI)'), ('elseif Mission.Own.Dead then', 'elseif Mission.Own.Dead and Mission.Led.Dead then')]
SCUTTLE = [('if left == 0 then', 'if left == 0 and not Mission.Wreck then Scuttle() elseif left == 0 and Mission.Down then'), ('function Struck()', '''function Scuttle()
	Mission.MissionPhase = 2; Mission.Wreck = FindEntity("Own 2")
	AddListener("hit", "wreck", { ["callback"] = "Down", ["target"] = { Mission.Wreck }, ["attacker"] = {}, ["attackType"] = {"TORPEDO"}, ["attackerPlayerIndex"] = {} })
end
function Down() RemoveListener("hit", "wreck"); Mission.Down = true end
function Struck()''')]
WAITS = [                                                                                       # what the script does, what must be found
    ('a floor until a bomb hits, nothing else', [], {'guns', 'spent'}),
    ('goes on when the planes are empty', [(EACH, EMPTY)], {'spent'}),
    ('goes on when they are empty, lost when they are', [(EACH, EMPTY), OVER], set()),
    ('a ship of his own that only a torpedo can scuttle', [(EACH, EMPTY)] + SCUTTLE, {'guns', 'spent'}),
    ('the same, given up when the torpedoes are gone', [(EACH, EMPTY + ' if Mission.Wreck and not Mission.Down and GetProperty(Mission.Own, "ammoType") == 0 then Down() end')] + SCUTTLE, {'spent'}),
    ('nobody asks whether the squadron still flies', [('elseif Mission.Own.Dead then Lost() end', 'end')], {'guns', 'spent', 'dead'}),
    ('marks a ship by its name before the end is given', [(EACH, EMPTY), OVER, ('\tMission.EndMission = true\n\tMission.Obj', '\tMission.EndMission = true\n\tSetSelectedUnit(FindEntity("Own 2"))\n\tMission.Obj')], {'one W1'}),
    ('marks a ship by its name after it', [(EACH, EMPTY), OVER, ('\tScoring_SetMissionCompleted(true)\n', '\tScoring_SetMissionCompleted(true)\n\tSetSelectedUnit(FindEntity("Own 2"))\n')], {'one W2'}),
    ('marks after a film what was marked before it', [(EACH, EMPTY), OVER, ('\tMission.EndMission = true\n\tMission.Obj', '\tMission.EndMission = true\n\tSetSelectedUnit(GetSelectedUnit())\n\tMission.Obj')], {'none'}),
    ('marks a unit itself first', [(EACH, EMPTY), OVER, ('\tMission.EndMission = true\n\tMission.Obj', '\tMission.EndMission = true\n\tForceSelectUnit()\n\tSetSelectedUnit(GetSelectedUnit())\n\tMission.Obj')], set()),
    ('waits for half the health of a ship', [(EACH, EMPTY + ' if not Mission.Half and not Mission.Foes[2].Dead and GetHpPercentage(Mission.Foes[2]) < 0.5 then Mission.Half = true end'), OVER, ('if left == 0 then', 'if left == 0 and Mission.Half then')], {'blow'}),
    ('takes a sunk one for one below half', [(EACH, EMPTY + ' if not Mission.Half and (Mission.Foes[2].Dead or GetHpPercentage(Mission.Foes[2]) < 0.5) then Mission.Half = true end'), OVER, ('if left == 0 then', 'if left == 0 and Mission.Half then')], set()),
    ('a ship the computer leads is left, nobody asks for the squadron', [(EACH, EMPTY)] + LED, {'hands', 'spent'}),
    ('the same, lost with the squadron', [(EACH, EMPTY + ' if Mission.Own.Dead or GetProperty(Mission.Own, "ammoType") == 0 then Lost() return end')] + LED, set()),
    ('marks it only when it lives', [(EACH, EMPTY), OVER, ('\tScoring_SetMissionCompleted(true)\n', '\tif FindEntity("Own 2") then SetSelectedUnit(FindEntity("Own 2")) end\n\tScoring_SetMissionCompleted(true)\n')], set()),
]


def world(folder):
    """a map 20 km wide, two enemy destroyers, one of the player's; the classes, natives and rules of the engine as for a real mission"""
    unit = lambda name, x, party: {'name': name, 'x': x, 'y': 0, 'z': 0, 'hidden': False, 'party': party, 'kind': 'unit', 'class': 1, 'type': 'Destroyer', 'generate': True, 'slots': 4}
    ship = {'ID': 1, 'Type': 'Destroyer', 'Name': 'Destroyer', 'MaxSpeed': 18, 'HP': 1000, 'Length': 100, 'Width': 10, 'Height': 20, 'ReconClass': 1, 'Race': 1}
    shared = os.path.join(folder, 'shared.lua').replace('\\', '/'); scene = os.path.join(folder, 'scene.lua').replace('\\', '/')
    lua = lambda v: X.lv(v).encode('latin-1')
    none = os.path.join(folder, 'none.lua').replace('\\', '/'); open(none, 'w').write('ReconClasses = {}\n')
    natives = sorted(set(X.mk_mock.natives()) | set(X.EXE)); open(shared, 'wb').write(b'return {classes={[1]=' + lua(ship) + b'},natives=' + lua(natives) + b',takes_unit=' + lua(X.takes_unit()) + b',files=' + lua({'scripts/datatables/autoload/reconclasses.lua': none}) + b',scripts={}}')
    return shared, scene, [unit('Foe 1', 3000, 1), unit('Foe 2', 3500, 1), unit('Own 1', -3000, 0)]


def mission(folder, name, text, base):
    shared, scene, units = base; m = X.Mission.__new__(X.Mission); path = os.path.join(folder, name + '.lua').replace('\\', '/'); open(path, 'w', encoding='latin-1', newline='\n').write(text)
    m.info = {'id': name, 'side': 'allied', 'name': name}; m.text = text; m.folder = folder; m.shared = shared; m.key = name; m.world = os.path.join(folder, name + '_scene.lua').replace('\\', '/')
    open(m.world, 'w', encoding='latin-1').write('return {units=%s,points={},paths={},border={x=20000,z=20000},functions=%s,script=%s}' % (X.lv(units), X.lv(sorted(set(X.FUNCTION.findall(text)))), X.lv(path)))
    return m


def rules(folder, name, text, save, base, plan=None):
    m = mission(folder, name, text, base)
    if plan: return None, (None, m.run('plan', play=plan))
    if save: base_runs = [m.run('win', save=save)]
    else: base_runs = [m.run('win'), m.run('loss')]
    return {rule for rule, _, _ in J.judge(base_runs)}, base_runs


def waits():
    """mission_waits.py --selftest"""
    bad = []; X.vm()
    with tempfile.TemporaryDirectory() as folder:
        shared, scene, units = world(folder); units[2].update(kind='unit', type='DiveBomber'); units[2]['class'] = 2; second = dict(units[2], name='Own 2', z=500)
        text = open(shared, encoding='latin-1').read(); one = X.lv({'ID': 1}); assert text.startswith('return {classes={[1]=')
        plane = {'ID': 2, 'Type': 'DiveBomber', 'Name': 'DiveBomber', 'MaxSpeed': 80, 'HP': 100, 'Length': 10, 'Width': 10, 'Height': 3, 'ReconClass': 1, 'Race': 1}
        open(shared, 'w', encoding='latin-1').write('return {classes={[2]=' + X.lv(plane) + ',' + text[len('return {classes={'):])
        for i, (name, change, want) in enumerate(WAITS):
            script = WAIT
            for old, new in change:
                if old not in script: bad.append('waits %d: the text is not there' % i)
                script = script.replace(old, new)
            m = mission(folder, 'waits%d' % i, script, (shared, scene, units + ([second] if 'Own 2' in script else []))); found, n, note = W.play(m); got = {f['kind'] + (' ' + f['rule'] if f['kind'] == 'one' else '') for f in found}
            if note or got != want: bad.append('waits "%s": found %s, not %s %s' % (name, sorted(got), sorted(want), note))
        f = {'id': 'USN99', 'kind': 'guns', 'at': '1 primary1?'}
        if [bool(W.reason(f, [r])) for r in (('USN99', 'guns', '1 *', 'why'), ('USN9*', '*', '*', 'why'), ('USN99', 'dead', '*', 'why'), ('USN98', 'guns', '*', 'why'), ('USN99', 'guns', '2 *', 'why'))] != [True, True, False, False, False]: bad.append('known_waits.tsv is read wrong')
    for b in bad: print('FAIL ' + b)
    print('mission_waits selftest: %s (%d plants)' % ('FAIL' if bad else 'PASS', len(WAITS) + 5)); return 1 if bad else 0


def main():
    bad = []; X.vm()
    with tempfile.TemporaryDirectory() as folder:
        base = world(folder)
        for save in ((), (30,)):
            got, runs = rules(folder, 'right%d' % len(save), SCRIPT, save, base)
            if got or not runs[0].ends == ['won']: bad.append('the right script%s: %s, ends %s %s' % (' with a save' if save else '', sorted(got), runs[0].ends, runs[0].out[-400:] if not runs[0].ends else ''))
        for i, (rule, old, new, save) in enumerate(PLANTS):
            if SCRIPT.count(old) < 1: bad.append('plant %d %s: the text is not there' % (i, rule)); continue
            got, _ = rules(folder, 'plant%d' % i, SCRIPT.replace(old, new), save, base)
            if rule not in got: bad.append('plant %d %s not found: %s' % (i, rule, sorted(got)))
        for word, text in PLANS:
            file = os.path.join(folder, 'plan.lua'); open(file, 'w').write(text); _, (_, run) = rules(folder, 'planned', SCRIPT, (), base, file); got = J.verdict(run.out.splitlines(), file)
            if got.split(' ')[0] != word: bad.append('the plan %r is %s, not %s' % (text, got, word))
        for name, text in (('kept.lua', KEPT), ('gone.lua', GONE)): open(os.path.join(folder, name), 'w').write(text)
        rows = G.places(['kept.lua', 'gone.lua'], types.SimpleNamespace(path=lambda r: os.path.join(folder, r)))
        if G.lost(rows['kept.lua']): bad.append('save_globals: a global of one function counted as lost')
        if list(G.lost(rows['gone.lua'])) != ['Foe']: bad.append('save_globals: the global Foe not found')
    for rule, line in WRONG.items():
        if {x[0] for x in S.slips(SLIPS % line, {'Ship'})} != {rule}: bad.append('script_slips: %s not found alone in %s: %s' % (rule, line, S.slips(SLIPS % line, {'Ship'})))
    for line in FINE:
        if S.slips(SLIPS % line, {'Ship'}): bad.append('script_slips: %s taken for a slip' % line)
    if S.slips(SLIPS % '' + 'function Dead()\n\tKill(Mission.Fo)\nend\n', {'Ship'}): bad.append('script_slips: a function nobody calls was read')
    off = {'UniqueMultiSettings': {2: {4: {'MenuDIS': True}}, 3: {3: {'MenuDIS': True}}}}
    if [X.Game.barred(off, m) for m in ('Duel', 'Siege', 'IslandCapture4v4', 'IslandCapture1v1')] != [True, False, True, False]: bad.append('barred: the switches of the lobby are read wrong')
    if X.template_type('USA\\AIR\\F4F Wildcat', {'wildcat': 1}) != 'Wildcat': bad.append('template_type')
    for b in bad: print('FAIL ' + b)
    print('mission_run selftest: %s (%d plants)' % ('FAIL' if bad else 'PASS', len(PLANTS) + len(WRONG) + len(PLANS) + 1)); return 1 if bad else 0
