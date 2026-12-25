"""night_scripts.py - the mission functions that the layer nightbal changed, run in the game's Lua VM (night_scripts.lua): the battle group of ALT01 is
reported at 600 s and once only, the PT boats of IJN37 and the destroyers of IJN11 come in waves, the targets of JM10's timed objectives are known.
  python -B tools/checks/night_scripts.py DATA [--plant]      DATA = an overlay that holds the changed scripts
Exit 0 ok, 1 fault, 2 no Lua VM / no file. Lua VM as strike_targets.py."""
import os, re, subprocess, sys, tempfile
HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
import night_gates, strike_targets
CASES = {'alt_coral': 'ijn/alt_coral', 'shogo_two': 'cotp-ijn/shogo_two', 'ijn_11': 'ijn/ijn_11_operation_to', 'ijn_16': 'ijn/ijn_16_aleutians', 'jm10': 'cotp-ijn/prcpijn/jm10'}
# case: (name, text, other text, what the failing run must say)
PLANTS = [('alt_coral', 'no report', 'luaDelay(luaBattleGrpReported, 600)', '', 'objective 2 at'), ('alt_coral', 'reported twice', 'and not Mission.BattleGrpKnown then', 'then', 'twice'),
          ('alt_coral', 'eyes only', '["newLevel"] = {1,2}', '["newLevel"] = {2}', 'radar contact'), ('shogo_two', 'all at once', 'if idx <= 25 then', 'if idx <= 50 then', 'first wave'),
          ('shogo_two', 'the rest stays', 'luaDelay(luaPTSecondWave, 90)', '', 'second wave'), ('shogo_two', 'orders at wrecks', 'luaPickRnd(luaRemoveDeadsFromTable(Mission.SouthernForce))', 'Mission.SouthernForce[3]', 'wreck'),
          ('ijn_11', 'all together', 'luaDelay(luaFarragutAttack, 90)', 'luaFarragutAttack()', 'at the start'), ('ijn_11', 'the wrong squadron', 'luaSquadAttack(Mission.KiddSquad)', 'luaSquadAttack(Mission.FarragutSquad)', 'who comes third'),
          ('ijn_16', 'eyes only', '["newLevel"] = {1,2}', '["newLevel"] = {2}', 'hears radar'), ('jm10', 'berths unknown', 'luaDelay(luaCruisersKnown, 20)', '', 'cruiser 1'),
          ('jm10', 'cargo unknown', 'luaCargosKnown() --', '--', 'cargo ship 1')]


def run(case, text):
    vm = strike_targets.vm()
    if not vm: return 2, 'no Lua VM'
    with tempfile.TemporaryDirectory(prefix='night_scripts_') as d:
        d = d.replace('\\', '/'); open(d + '/m.lua', 'w', encoding='latin-1', newline='').write(text)
        open(d + '/run.lua', 'w', encoding='latin-1').write('T = {script="%s/m.lua",case="%s"}\nassert(loadfile("%s"))()\n' % (d, case, HERE.replace('\\', '/') + '/night_scripts.lua'))
        r = subprocess.run([vm, d + '/run.lua'], capture_output=True, text=True, encoding='latin-1', timeout=60)
    return r.returncode, r.stdout + r.stderr


def check(texts):
    """texts: {scripts/missions/..lua: text}; the faults"""
    bad = []
    for case, rel in CASES.items():
        c, o = run(case, texts['scripts/missions/' + rel + '.lua'])
        if c: bad += [l[5:] for l in o.splitlines() if l.startswith('FAIL ')] or ['%s: %s' % (case, o.strip()[-300:])]
    return bad


def plants(texts):
    rc = 0
    for case, what, old, new, want in PLANTS:
        t = texts['scripts/missions/' + CASES[case] + '.lua']; c, o = run(case, t.replace(old, new, 1)) if old in t else (0, 'the text is not there')
        ok = c == 1 and want in o; rc |= not ok; print('plant %-10s %-20s %s' % (case, what, 'caught' if ok else 'MISSED (exit %d) %s' % (c, o[-300:])))
    return rc


def main(a):
    dirs = [x for x in a if not x.startswith('--')]
    if not dirs: print(__doc__); return 2
    paths = {('scripts/missions/' + r + '.lua'): night_gates.find('scripts/missions/' + r + '.lua', dirs) for r in CASES.values()}
    if None in paths.values() or not strike_targets.vm(): print('night_scripts: no file or no Lua VM: %s' % paths); return 2
    texts = {k: open(p, encoding='latin-1', newline='').read() for k, p in paths.items()}; bad = check(texts)
    for b in bad: print('FAIL ' + b)
    print('night_scripts: ' + ('FAIL' if bad else 'PASS, %d missions' % len(CASES)))
    return (1 if bad else 0) or ('--plant' in a and plants(texts))


if __name__ == '__main__': sys.exit(main(sys.argv[1:]))
