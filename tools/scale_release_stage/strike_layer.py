"""strike_layer.py - layer "strike" of scale_release_stage (24.12): in "Retaking the Fijis" the bombers of the Japanese airfields go for the carriers.
STAGED only: no install.
Owner's report: enemy bombers (G4M) that start near the islands fly away instead of turning to their real target, the carrier group. Cause: phase 2
of us_fiji.lua gave the three airfields the four troop ships as the only target list; the carriers were nobody's target but the Japanese carriers'.
Edit: a function in the mission script picks the list for each airfield: the living carriers within AirStrikeRadius of it (commandhelpers.lua, layer 7
of B20.4), and only when there is none the troop ships as before. The rest of the script is not touched.
Run in STEPS of build_release.py after every step that writes us_fiji.lua, or alone:
  python -B strike_layer.py stage OVERLAY OUT            the changed script goes into OUT (a separate data layer over OVERLAY)
  BSP_STAGE_OUT=<dir> python -B strike_layer.py [--check] [--plant]
Checks: S1 tools/checks/strike_targets.py (the mission's Lua in the game's Lua VM); S2 only the call and the new function differ from the input;
S3 files.tsv lists the layer. Plants: not_applied, more_changed, not_listed + the four of strike_targets.py."""
import os, sys

HERE = os.path.dirname(os.path.abspath(__file__))
STAGE = os.environ.get('BSP_STAGE_OUT') or HERE
OUT = os.path.join(STAGE, 'overlay'); INPUT = os.path.join(STAGE, 'strike_input')
LAYER = 'strike'


def repo():
    for r in (os.environ.get('BSP_STRIKE_REPO'), os.path.dirname(os.path.dirname(HERE)), os.environ.get('BSP_REPO'), r'C:\BSP\w\g4mtarget'):
        if r and os.path.isfile(os.path.join(r, 'tools', 'checks', 'strike_targets.py')): return r
    sys.exit('strike_layer: no tools/checks/strike_targets.py')
sys.path.insert(0, os.path.join(repo(), 'tools', 'checks'))
import strike_targets as S

REL = S.LUA
OLD = 'luaAirfieldManager(unit, fighters, bombers, luaRemoveDeadsFromTable(Mission.Troops))'
HEAD = '---- SUPPPORT FUNCTIONS ----\r\n'
FUNC = '''-- strike layer (24.12): the bombers of an airfield go for the carriers in reach (AirStrikeRadius, commandhelpers.lua), else for the troop ships
function luaFijiStrikeTargets(airfield)

	local carriers = {}

	for idx,unit in pairs(luaRemoveDeadsFromTable(Mission.USCV)) do

		if luaGetDistance(airfield, unit) <= AirStrikeRadius then

			table.insert(carriers, unit)

		end

	end

	if next(carriers) then

		return carriers

	end

	return luaRemoveDeadsFromTable(Mission.Troops)

end

'''.replace('\n', '\r\n')


def rd(p): return open(p, 'rb').read().decode('latin-1')
def wr(p, t):
    os.makedirs(os.path.dirname(p), exist_ok=True); open(p, 'wb').write(t.encode('latin-1'))


def fix(t):
    for s in (OLD, HEAD):
        if t.count(s) != 1: sys.exit('strike_layer: %r stands %d times in %s, wanted once' % (s.strip(), t.count(s), REL))
    return t.replace(OLD, S.CALL).replace(HEAD, HEAD + '\r\n' + FUNC.rstrip('\r\n') + '\r\n')


def rows(): return open(os.path.join(STAGE, 'files.tsv'), encoding='utf-8').read().rstrip('\n').split('\n')
def layers(lines): return next((l.split('\t')[1].split('+') for l in lines[1:] if l.split('\t')[0].lower() == REL.lower()), [])


def stage(over, out):
    wr(os.path.join(out, REL), fix(rd(os.path.join(over, REL))))
    c, o = S.run(over, over, rd(os.path.join(out, REL))); print(o.rstrip()); return c


def apply():
    lines = rows()
    if LAYER in layers(lines): sys.exit('strike_layer: the overlay already has this layer')
    if not layers(lines): sys.exit('strike_layer: %s is not in files.tsv' % REL)
    src = rd(os.path.join(OUT, REL)); wr(os.path.join(INPUT, REL), src); wr(os.path.join(OUT, REL), fix(src))
    for i, l in enumerate(lines):
        c = l.split('\t')
        if i and c[0].lower() == REL.lower(): c[1] += '+' + LAYER; lines[i] = '\t'.join(c)
    open(os.path.join(STAGE, 'files.tsv'), 'w', encoding='utf-8').write('\n'.join(lines) + '\n'); print('layer strike: ' + REL)


def checks(src, out, lines):
    bad = []
    if S.run(OUT, OUT, out)[0]: bad.append('S1 the airfields\' bombers are not sent at the carriers')
    if out != fix(src): bad.append('S2 more than the call and the function changed')
    if LAYER not in layers(lines): bad.append('S3 files.tsv: %s not listed' % REL)
    return bad


def run_checks(plant):
    src, out, lines = rd(os.path.join(INPUT, REL)), rd(os.path.join(OUT, REL)), rows(); bad = checks(src, out, lines)
    for b in bad: print('FAIL', b)
    if bad: return 1
    print('checks: strike S1 targets of the airfields, S2 only the call and the function, S3 files.tsv: PASS')
    if not plant: return 0
    plants = {'not_applied': (src, src, lines), 'more_changed': (src, out.replace('[1] = 167', '[1] = 168', 1), lines), 'not_listed': (src, out, [l.replace('+' + LAYER, '') for l in lines])}
    missed = [n for n, p in plants.items() if not checks(*p)]
    for n in plants: print('  plant %-12s %s' % (n, 'NOT CAUGHT' if n in missed else 'caught'))
    return 1 if missed or S.check(OUT, None, True) else 0


if __name__ == '__main__':
    if len(sys.argv) == 4 and sys.argv[1] == 'stage': sys.exit(stage(*sys.argv[2:]))
    if '--check' not in sys.argv: apply()
    sys.exit(run_checks('--plant' in sys.argv))
