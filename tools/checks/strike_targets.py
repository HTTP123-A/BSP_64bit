"""strike_targets.py - the bombers of the Japanese airfields in "Retaking the Fijis" (us_fiji.lua) must be sent at the carrier group.
Owner's report: enemy bombers (G4M) that start near the islands fly away instead of turning to their real target, the carriers. The mission gave
the airfields the troop ships as the only target list. The check runs the mission's own luaCheckObjectives and the game's luaAirfieldManager in
the game's Lua VM, on the places of the scene of the given data, 40 seeds a case.
  python -B tools/checks/strike_targets.py DATA [LIBS]     DATA = an overlay (scripts + universe); LIBS = where commandhelpers.lua is (default DATA)
  python -B tools/checks/strike_targets.py DATA --selftest [LIBS]   also the plants: every one must be caught
Exit 0 ok, 1 fault, 2 no Lua VM / no file. Lua VM: BSP_LUA, D:/BSP_work/missionkit/lua/lua_vm64.exe, lua5.1 or luajit on the PATH."""
import os, re, shutil, subprocess, sys, tempfile
HERE = os.path.dirname(os.path.abspath(__file__))
LUA = 'scripts/missions/COTP-USN/us_fiji.lua'; SCENE = 'universe/scenes/missions/COTP-USN/us_fiji.scn'
FIELDS = ('Airfield1', 'Airfield2', 'AirField 01'); CARRIERS = ('Reprisal', 'ShangriLa', 'Intrepid', 'Independence'); TROOPS = ('Troop1', 'Troop2', 'Troop3', 'Troop4')
CALL = 'luaAirfieldManager(unit, fighters, bombers, luaFijiStrikeTargets(unit))'

# name: (old text, new text, text the failing run must print)
PLANTS = {
    'the troop list again (the fault)': (CALL, 'luaAirfieldManager(unit, fighters, bombers, luaRemoveDeadsFromTable(Mission.Troops))', 'carriers afloat: Airfield1 bombers sent at a Cargo'),
    'no strike radius': ('<= AirStrikeRadius', '<= 1e9', 'out of the strike radius'),
    'no way back to the troops': ('return luaRemoveDeadsFromTable(Mission.Troops)\r\n\r\nend', 'return {}\r\n\r\nend', 'all carriers sunk: a bomber without a target'),
    'sunk carriers stay in the list': ('in pairs(luaRemoveDeadsFromTable(Mission.USCV)) do\r\n\r\n\t\tif luaGet', 'in pairs(Mission.USCV) do\r\n\r\n\t\tif luaGet', 'at a wreck'),
}


def vm():
    for p in (os.environ.get('BSP_LUA') or '', 'D:/BSP_work/missionkit/lua/lua_vm64.exe'):
        if p and os.path.isfile(p): return p
    return shutil.which('lua5.1') or shutil.which('luajit')


def places(scene):
    got = {}
    for m in re.finditer(r'\n\s*entity "([^"]+)" \(\w+\) \{\s*localframe ([^;]+);', open(scene, encoding='latin-1', newline='').read()):
        f = [float(v) for v in m[2].split()]; got.setdefault(m[1], (f[12], f[14]))
    return got


def run(data, libs, text):
    at = places(os.path.join(data, SCENE)); rows = []
    for names, kind, side in ((FIELDS, 'AirField', 1), (CARRIERS, 'MotherShip', 0), (TROOPS, 'Cargo', 0)):
        for n in names:
            if n not in at: return 2, 'no "%s" in the scene' % n
            rows.append('{"%s",%r,%r,"%s",%d}' % (n, *at[n], kind, side))
    lst = lambda t: '{' + ','.join('"%s"' % n for n in t) + '}'
    with tempfile.TemporaryDirectory(prefix='strike_') as d:
        d = d.replace('\\', '/'); open(d + '/m.lua', 'w', encoding='latin-1', newline='').write(text)
        open(d + '/run.lua', 'w', encoding='latin-1').write('T = {libs="%s",script="%s/m.lua",units={%s},airfields=%s,carriers=%s,troops=%s}\nassert(loadfile("%s"))()\n' % (
            libs.replace('\\', '/'), d, ','.join(rows), lst(FIELDS), lst(CARRIERS), lst(TROOPS), HERE.replace('\\', '/') + '/strike_targets.lua'))
        r = subprocess.run([vm(), d + '/run.lua'], capture_output=True, text=True, encoding='latin-1', timeout=120)
    return r.returncode, r.stdout + r.stderr


def check(data, libs=None, selftest=False):
    libs = libs or data
    if not vm(): print('strike_targets: no Lua VM'); return 2
    text = open(os.path.join(data, LUA), encoding='latin-1', newline='').read()
    c, o = run(data, libs, text); print(o.rstrip())
    if c or not selftest: return c
    missed = 0
    for name, (old, new, want) in PLANTS.items():
        if text.count(old) != 1: print('plant %-36s text not found once' % name); missed += 1; continue
        c, o = run(data, libs, text.replace(old, new)); ok = c == 1 and want in o; missed += not ok
        print('plant %-36s %s' % (name, 'caught' if ok else 'NOT CAUGHT (exit %d) %s' % (c, o[-400:])))
    return 1 if missed else 0


if __name__ == '__main__':
    a = [x for x in sys.argv[1:] if x != '--selftest']
    if not a: sys.exit(__doc__)
    sys.exit(check(a[0], a[1] if len(a) > 1 else None, '--selftest' in sys.argv))
