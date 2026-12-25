"""nightbal_layer.py - layer "nightbal" of scale_release_stage (24.12, Ultra F8): missions that became night stay winnable. STAGED only: no install.
The day clock turned 24 missions to night: eyes reach 0.3 of their day range. Measured on the plotting table with the game's own rules
(src/x64/clean/tests/night_balance/run.py). Only the mission scripts below change; no table, no scene, no new text on the screen.
  ALT01 alt_coral.lua         the US battle group counts as found by radar too, and at the latest 600 s after the start (by day the scouts of the subs
                              and the Shoho found it at about 680 s); before, the main objective waited for eyes alone
  IJN37 shogo_two.lua         the 50 PT boats come in two waves, the second 90 s later (at Surigao they attacked section after section): at night they are
                              seen at 15 km, not 22 km, and the fire before their torpedoes fell from 27 to 10 ship minutes
  IJN11 ijn_11_operation_to   the destroyer squadrons start one after the other (Gearing at once, Farragut 90 s, Kidd 180 s later) for the same reason
  IJN16 ijn_16_aleutians.lua  the PT boats and the damaged battleship count as found by radar too (secondary objectives)
  JM10  jm10.lua              the two main objectives with a time limit know their targets: the cruisers 20 s after the start (when they came in sight by
                              day; Ito's float plane had looked into the harbour the night before, and it was lit), the cargo ships at anchor in phase 3
Run after every layer that writes a mission script (build_release.py STEPS, before loctext), or alone:
  python -B nightbal_layer.py stage OUT OVERLAY .. GAME   only the changed files go into OUT (a separate data layer over the overlays; the first wins)
  .. stage OUT --alt01-hour 12 OVERLAY .. GAME            the option for the owner: ALT01 alone, with its clock at that hour (the picture stays dark)
  BSP_STAGE_OUT=<dir> python -B nightbal_layer.py [--check] [--plant]
Checks: B1 tools/checks/night_gates.py: no main objective of any night mission waits for eyes alone; B2 tools/checks/night_scripts.py: the changed
functions run in the game's Lua VM; B3 only our edits differ from the input; B4 files.tsv lists the files. Plants: input_back, other_line, not_listed +
those of the two checks."""
import csv, os, re, sys

HERE = os.path.dirname(os.path.abspath(__file__))
STAGE = os.environ.get('BSP_STAGE_OUT') or HERE
GAME = os.environ.get('BSP_GAME') or r'C:\BSP\BSP_Source\out\game'
OUT, BEFORE, INPUT = (os.path.join(STAGE, d) for d in ('overlay', 'before', 'nightbal_input'))
LAYER = 'nightbal'; TSV = 'nightbal_changes.tsv'
ALT01, IJN37, IJN11, IJN16, JM10 = ('scripts/missions/' + n + '.lua' for n in ('ijn/alt_coral', 'cotp-ijn/shogo_two', 'ijn/ijn_11_operation_to', 'ijn/ijn_16_aleutians', 'cotp-ijn/prcpijn/jm10'))
# file -> [(lines that stand there once, the lines that take their place)]; blank lines and indents between the lines do not matter
EDITS = {
    ALT01: [('''luaNeoshoListener()
luaDelay(luaAttackWaveMovie, 40)''', '''	luaNeoshoListener()
	luaDelay(luaBattleGrpReported, 600) -- nightbal: night, eyes alone may never find them
	luaDelay(luaAttackWaveMovie, 40)'''),
            ('''["entity"] = Mission.BattleGrp,
["oldLevel"] = {0,1},
["newLevel"] = {2},''', '''		["entity"] = Mission.BattleGrp,
		["oldLevel"] = {0,1},
		["newLevel"] = {1,2}, -- nightbal: a radar contact counts too'''),
            ('''["entity"] = Mission.NeoshoTable,
["oldLevel"] = {0,1},
["newLevel"] = {2},''', '''		["entity"] = Mission.NeoshoTable,
		["oldLevel"] = {0,1},
		["newLevel"] = {1,2}, -- nightbal: a radar contact counts too'''),
            ('''function luaBattleGrpSighted()
RemoveListener("recon", "BattleGrpListener")''', '''-- nightbal: the report of a search plane, when nobody has found the battle group by then
function luaBattleGrpReported()
	if not Mission.EndMission and not Mission.BattleGrpKnown then
		luaBattleGrpSighted()
	end
end

function luaBattleGrpSighted()
	Mission.BattleGrpKnown = true
	RemoveListener("recon", "BattleGrpListener")''')],
    IJN37: [('''local trg = luaPickRnd(Mission.SouthernForce)
NavigatorAttackMove(unit, trg)
luaSetScriptTarget(unit, trg)
end
end''', '''		if idx <= 25 then
			luaPTOrder(unit)
		end
	end
	luaDelay(luaPTSecondWave, 90) -- nightbal: section after section, not all 50 at once
end

function luaPTOrder(unit)
	local trg = luaPickRnd(luaRemoveDeadsFromTable(Mission.SouthernForce))
	if trg then
		NavigatorAttackMove(unit, trg)
		luaSetScriptTarget(unit, trg)
	end
end

function luaPTSecondWave()
	if Mission.EndMission then
		return
	end
	for idx,unit in pairs(Mission.ElcoGang) do
		if idx > 25 and not unit.Dead then
			luaPTOrder(unit)
		end
	end
end''')],
    IJN11: [('NavigatorAttackMove(Mission.FarragutSquad[1], luaPickRnd(Mission.Cruza))', '	luaDelay(luaFarragutAttack, 90) -- nightbal: the squadrons come one after the other'),
            ('NavigatorAttackMove(Mission.KiddSquad[1], luaPickRnd(Mission.Cruza))', '	luaDelay(luaKiddAttack, 180) -- nightbal'),
            ('function luaHenryTargetting()', '''-- nightbal: a squadron starts for one of the cruisers
function luaSquadAttack(squad)
	local ships = luaRemoveDeadsFromTable(squad)
	local trg = luaPickRnd(luaRemoveDeadsFromTable(Mission.Cruza))
	if not Mission.EndMission and ships[1] and trg then
		NavigatorAttackMove(ships[1], trg)
	end
end

function luaFarragutAttack()
	luaSquadAttack(Mission.FarragutSquad)
end

function luaKiddAttack()
	luaSquadAttack(Mission.KiddSquad)
end

function luaHenryTargetting()''')],
    IJN16: [('''["entity"] = Mission.%s,
["oldLevel"] = {0,1},
["newLevel"] = {2},''' % n, '''		["entity"] = Mission.%s,
		["oldLevel"] = {0,1},
		["newLevel"] = {1,2}, -- nightbal: a radar contact counts too''' % n) for n in ('PTGang', 'DamBBTable')],
    JM10: [('''luaAddUSShipsHitListener()
luaAddLSMListener()
luaAddCruiserListener()''', '''	luaAddUSShipsHitListener()
	luaAddLSMListener()
	luaAddCruiserListener()
	luaDelay(luaCruisersKnown, 20) -- nightbal: a time limit on ships nobody sees at night'''),
           ('function luaInitPortTraffic()', '''-- nightbal: the float plane of the night before has marked the berths, and the harbour is lit
function luaCruisersKnown()
	for idx,unit in pairs(luaRemoveDeadsFromTable(Mission.Cruisers)) do
		SetForcedReconLevel(unit, 2, PARTY_JAPANESE)
	end
end

function luaCargosKnown()
	for idx,unit in pairs(luaRemoveDeadsFromTable(Mission.Cargos)) do
		SetForcedReconLevel(unit, 2, PARTY_JAPANESE)
	end
end

function luaInitPortTraffic()'''),
           ('luaObj_Add("primary", 3, luaRemoveDeadsFromTable(Mission.Cargos))', '	luaCargosKnown() -- nightbal\n	luaObj_Add("primary", 3, luaRemoveDeadsFromTable(Mission.Cargos))')],
}
WHAT = {ALT01: 'battle group found by radar or after 600 s', IJN37: 'PT boats in two waves, 90 s apart', IJN11: 'destroyer squadrons start 0 / 90 / 180 s', IJN16: 'radar contact opens the secondary objectives',
        JM10: 'targets of the timed main objectives are known'}


def rd(p): return open(p, 'rb').read().decode('latin-1')
def wr(p, t):
    os.makedirs(os.path.dirname(p), exist_ok=True); open(p, 'wb').write(t.encode('latin-1'))
def anchor(old): return re.compile(r'[ \t]*' + r'[ \t]*(?:\r?\n[ \t]*)+'.join(re.escape(l) for l in old.split('\n')) + r'(?=[ \t]*(?:--[^\n]*)?\r?\n)')


def edit(rel, t):
    """the script with our edits; an anchor that does not stand there once stops the build"""
    nl = '\r\n' if '\r\n' in t else '\n'
    for old, new in EDITS[rel]:
        hits = anchor(old).findall(t)
        if len(hits) != 1: raise ValueError('nightbal_layer: %s: "%s" stands %d times, wanted once' % (rel, old.split('\n')[0], len(hits)))
        t = anchor(old).sub(lambda m: new.replace('\n', nl), t)
    return t


def at_hour(t, hour):
    """an option for the owner, not in the build: ALT01 at another hour (the battle was fought by day, the scene is drawn dark)"""
    line = 'this.Name = "ALT01"'
    if t.count(line) != 1: raise ValueError('nightbal_layer: ALT01 has no line %s' % line)
    return t.replace(line, line + '\r\n\tSetDayTime(%g)' % hour)


def tools():
    for r in (os.environ.get('BSP_NIGHTBAL_REPO'), os.path.dirname(os.path.dirname(HERE)), os.environ.get('BSP_REPO'), r'D:\BSP_work\w_ultra\nightbal'):
        if r and os.path.isfile(os.path.join(r, 'tools', 'checks', 'night_gates.py')):
            sys.path.insert(0, os.path.join(r, 'tools', 'checks')); import night_gates, night_scripts; return night_gates, night_scripts
    sys.exit('nightbal_layer: no tools/checks/night_gates.py')


def rows_of(): return list(csv.DictReader(open(os.path.join(STAGE, 'files.tsv'), encoding='utf-8'), delimiter='\t'))
def listed(): return {r['file'].lower() for r in rows_of() if LAYER in (list(r.values())[1] or '').split('+')}


def apply():
    find = tools()[0].find
    if listed(): sys.exit('nightbal_layer: the overlay already has this layer')
    made = {rel: edit(rel, rd(find(rel, (OUT, GAME)))) for rel in EDITS}      # all or nothing
    p = os.path.join(STAGE, 'files.tsv'); lines = open(p, encoding='utf-8', newline='').read().split('\n')
    for rel, new in made.items():
        src = find(rel, (OUT, GAME)); own = find(rel, (OUT,)); at = os.path.relpath(src, OUT if own else GAME).replace('\\', '/')
        wr(os.path.join(INPUT, rel), rd(src))
        if not own: wr(os.path.join(BEFORE, at), rd(src))
        wr(os.path.join(OUT, at), new)
        for i, l in enumerate(lines):
            c = l.rstrip('\r').split('\t')
            if c[0].lower() == rel: c[1] += '+' + LAYER; lines[i] = '\t'.join(c) + ('\r' if l.endswith('\r') else ''); break
        else: lines.insert(len(lines) - 1 if lines[-1] == '' else len(lines), '\t'.join((at, LAYER, 'True')))
        print('layer nightbal: %s: %s' % (at, WHAT[rel]))
    open(p, 'w', encoding='utf-8', newline='').write('\n'.join(lines))
    wr(os.path.join(STAGE, TSV), 'file\tchange\n' + ''.join('%s\t%s\n' % x for x in WHAT.items()))


def problems(now, inputs, names):
    gates, runs = tools(); out = ['B1 ' + b for b in gates.check([OUT, GAME], {k[len('scripts/missions/'):-4]: v for k, v in now.items()})[1]] + ['B2 ' + b for b in runs.check(now)]
    for rel in EDITS:
        if now[rel] != edit(rel, inputs[rel]): out.append('B3 %s: not the input with our edits' % rel)
        if rel not in names: out.append('B4 %s is not in files.tsv as %s' % (rel, LAYER))
    return out


def run_checks(plant):
    find = tools()[0].find; now = {r: rd(find(r, (OUT, GAME))) for r in EDITS}; inputs = {r: rd(os.path.join(INPUT, r)) for r in EDITS}; names = listed()
    bad = problems(now, inputs, names); rc = 1 if bad else 0
    for b in bad: print('FAIL ' + b)
    print('nightbal layer: %s (%d scripts: B1 no main objective waits for eyes alone, B2 the functions run, B3 only our edits, B4 files.tsv)' % ('FAIL' if bad else 'PASS', len(EDITS)))
    if plant and not rc:
        cases = {'input_back': ({ALT01: inputs[ALT01]}, names), 'other_line': ({IJN11: now[IJN11].replace('SetShipMaxSpeed(Mission.Cargo, 15.5)', 'SetShipMaxSpeed(Mission.Cargo, 25.5)')}, names), 'not_listed': ({}, names - {JM10})}
        for name, (over, n) in cases.items():
            got = problems({**now, **over}, inputs, n); print('plant nightbal %s: %s' % (name, 'caught: ' + got[0][:110] if got else 'MISSED')); rc |= not got
        rc |= tools()[1].plants(now)
    return rc


if __name__ == '__main__':
    if sys.argv[1:2] == ['stage']:
        hour = float(sys.argv[sys.argv.index('--alt01-hour') + 1]) if '--alt01-hour' in sys.argv else 0
        dst, dirs = sys.argv[2], [d for i, d in enumerate(sys.argv[3:], 3) if '--alt01-hour' not in (d, sys.argv[i - 1])]; find = tools()[0].find
        for rel in EDITS:
            if hour and rel != ALT01: continue
            src = find(rel, dirs); at = next(os.path.relpath(src, d) for d in dirs if os.path.abspath(src).lower().startswith(os.path.abspath(d).lower() + os.sep))
            new = edit(rel, rd(src)); wr(os.path.join(dst, at), at_hour(new, hour) if hour else new); print('written %s' % at.replace('\\', '/'))
        sys.exit(0)
    if '--check' not in sys.argv: apply()
    sys.exit(run_checks('--plant' in sys.argv))
