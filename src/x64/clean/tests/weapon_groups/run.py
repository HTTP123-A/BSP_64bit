# run.py - builds and runs the offline test of the weapon groups (own/weapons/parts/weapon_groups.h, the code weapon_groups.cpp puts in the game).
#   python -B src/x64/clean/tests/weapon_groups/run.py [path of bsp_hybrid.exe]      no game, no install
# The old side is the 32-bit weapon module of vendor/bsp_src (its ports of 9542B0, 545B30, 548300; ref_groups.inc) and the transcriptions in the test.
import os, re, subprocess, sys
HERE = os.path.dirname(os.path.abspath(__file__)); C = os.path.dirname(os.path.dirname(HERE)); REPO = os.path.dirname(os.path.dirname(os.path.dirname(C)))
sys.path.insert(0, os.path.join(REPO, 'tools', 'build')); import toolchain
import stage_bsp_src; V = os.path.join(REPO, 'out', 'bsp_src_stage'); stage_bsp_src.stage(V)   # one tree 18/12: the old vendor layout, made from src/game
EXTERNAL = ['modules/weapon/src', 'modules/weapon/include', 'modules/guns/include', 'modules/guns/src', 'dll/features', 'shared', 'shared/ipc', 'modules/x32common/include',
            'modules/argchk', 'shared/n3']
ASSETS = os.environ.get('BSP_ASSETS', os.path.join(REPO, 'assets') if os.path.exists(os.path.join(REPO, 'assets', 'tables')) else r'C:\BSP\BSP_Source\assets')
def asset_missiles(to):
    """asset_missiles.inc: every DeviceClass whose bullet is a DummyKamikazePlane (KamikazePlaneClass), with its Function and the vehicle's name"""
    def table(f):
        t = open(os.path.join(ASSETS, 'tables', 'classtables', 'arcade', f), encoding='latin1').read()
        for e in re.split(r'\n(?=ArcadeTable\[\s*\d+\s*\])', t):
            m = re.match(r'ArcadeTable\[\s*(\d+)\s*\]', e)
            if m: yield int(m[1]), e
    kam = {i: int(k[1]) for i, e in table('bulletclasses.lua') for k in [re.search(r'"KamikazePlaneClass"\]\s*=\s*(\d+)', e)] if k}
    vc = open(os.path.join(ASSETS, 'tables', 'autoload', 'vehicleclasses.lua'), encoding='latin1').read()
    names = dict((int(a), b.strip()) for a, b in re.findall(r'VehicleClass\[(\d+)\] = --([^\n(,]*)', vc))
    types = {}
    for part in re.split(r'\n(?=VehicleClass\[\d+\])', vc):
        m = re.match(r'VehicleClass\[(\d+)\]', part); t = re.search(r'\n\t\["Type"\] = "(\w+)"', part)
        if m and t: types[int(m[1])] = t[1]
    rows = []
    for i, e in table('deviceclasses.lua'):
        for b in sorted(set(int(x) for x in re.findall(r'"Bullet"\]\s*=\s*(\d+)', e)) & set(kam)):
            f = re.search(r'"Function"\]\s*=\s*"?(\w+)', e)
            rows.append('    {%d, %d, %d, "%s", "%s", "%s"},\n' % (i, b, kam[b], f[1] if f else '', names.get(kam[b], '?').replace('"', "'"), types.get(kam[b], '?')))
    assert rows, 'no DummyKamikazePlane device in ' + ASSETS
    open(to, 'w').write('// made by run.py from %s\\tables: do not edit\nstruct AssetMissile { int device, bullet, vehicle; const char* function; const char* name; const char* vehicleType; };\n'
                        'constexpr AssetMissile kAssetMissiles[] = {\n%s};\n' % (ASSETS, ''.join(rows)))
    return len(rows)
def rocket_threads_without_lua():
    """80A000 Rocket_AirStep and gun fire reach the Missile code only through missile_inbox.cpp (launched, afterAirStep), which must build without
    the game's Lua header: the fault sim compiles every file with g++ for its x64 judge, and a file that does not build there turns the row into
    a "file that does not build" abort (B10.39 gate: 80A000 crash 7 of 7, 'divides by zero near 4142E0'). Includes are followed inside own/."""
    own = os.path.join(C, 'own'); seen = set()
    def includes(path):
        if path in seen or not os.path.exists(path): return
        seen.add(path)
        for inc in re.findall(r'^#include "([^"]+)"', open(path, encoding='utf-8').read(), re.M):
            if 'lua51.h' in inc: raise AssertionError('%s includes %s' % (os.path.relpath(path, C), inc))
            includes(os.path.normpath(os.path.join(os.path.dirname(path), inc)))
    m = os.path.join(own, 'weapons', 'missiles')
    for f in ('missile_inbox.cpp', 'rocket_step.cpp'): includes(os.path.join(m, f))
    defs = [f for f in sorted(os.listdir(m)) if f.endswith('.cpp') and re.search(r'^void (launched|afterAirStep)\(', open(os.path.join(m, f), encoding='utf-8').read(), re.M)]
    assert defs == ['missile_inbox.cpp'], 'launched / afterAirStep defined in %s' % defs
    return len(seen)
def main():
    out = os.path.join(C, 'obj', 't', 'weapon_groups'); os.makedirs(out, exist_ok=True)
    try: print('rocket threads: %d files followed, no Lua header, entry points in missile_inbox.cpp' % rocket_threads_without_lua())
    except AssertionError as e: print('FAIL rocket threads: %s' % e); return 1
    print('assets: %d missile devices' % asset_missiles(os.path.join(out, 'asset_missiles.inc')))
    exe = os.path.join(out, 'weapon_groups_test.exe')
    flags = ['/nologo', '/std:c++20', '/EHsc', '/O1', '/W4', '/WX', '/external:anglebrackets', '/external:W0'] + ['/external:I' + os.path.join(V, d) for d in EXTERNAL]
    r = subprocess.run([toolchain.tool('cl.exe')] + flags + ['/I' + HERE, '/I' + out, '/Fo' + out + '\\', '/Fe' + exe, os.path.join(HERE, 'weapon_groups_test.cpp')],
                       env=toolchain.env(), capture_output=True)
    if r.returncode: print(r.stdout.decode('mbcs', 'replace')[-3000:]); return 1
    game = sys.argv[1] if len(sys.argv) > 1 else os.environ.get('BSP_GAME_EXE', os.path.join(REPO, 'assets', 'ref', 'bsp_hybrid.exe'))
    if not os.path.exists(game): game = r'C:\BSP\BSP_Source\assets\ref\bsp_hybrid.exe'
    r = subprocess.run([exe, game], capture_output=True, text=True); print(r.stdout.strip()); return r.returncode
if __name__ == '__main__':
    sys.exit(main())
