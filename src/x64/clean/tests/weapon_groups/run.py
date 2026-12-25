# run.py - builds and runs the offline test of the weapon groups (own/weapons/parts/weapon_groups.h, the code weapon_groups.cpp puts in the game).
#   python -B src/x64/clean/tests/weapon_groups/run.py [path of bsp_hybrid.exe] [--plant]     no game, no install
# The old side is the 32-bit weapon module of vendor/bsp_src (its ports of 9542B0, 545B30, 548300; ref_groups.inc) and the transcriptions in the test.
import os, re, shutil, subprocess, sys, time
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
# --plant: each fault is written into a copy of the sources and the test must fail on it ((file under own/weapons, text, fault, words of the FAIL line))
PLANTS = [
    ('missiles/target_rule.h', 'if (isSam(vehicle)) return thing == Thing::Air;', 'if (isSam(vehicle)) return thing == Thing::Air || thing == Thing::Ship;', 'SM-1 at a ship'),
    ('missiles/target_rule.h', 'if (has(kAntiShip, vehicle)) return thing == Thing::Ship;', 'if (has(kAntiShip, vehicle)) return true;', 'FAIL plane'),
    ('missiles/missile_host.h', 'if (isOnTheSurface<A>(h, target)) target = 0;', '', 'SAM 973 at a boat'),
    ('parts/weapon_groups.h', 'const u32 leader = e.r32(target + at::squadronLeader);', 'const u32 leader = target & 0u;', 'squadron of planes'),   # flight of 25.12: SM-1 refused at every ordered squadron
    ('missiles/missile_host.h', 'isOnTheSurface<A>(h, launch.target) ? 0 : launch.target;\n    if (!target) target = carrierLockedTarget(h, launch.owner);\n    if (isOnTheSurface<A>(h, target)) target = 0;',
     'launch.target;\n    if (!target) target = carrierLockedTarget(h, launch.owner);', 'SAM 973 at a boat'),
    ('parts/weapon_groups.h', '    if (!e.isPlayersChoice(director)) return 0;\n', '', 'automatic target is not the player'),
    ('parts/weapon_groups.h', 'if (ordered && rule::accepts(type, thingOf(e, ordered))) return', 'if (ordered && !unitUnderCrosshair(e) && rule::accepts(type, thingOf(e, ordered))) return', 'the chosen target, not the ship'),
    ('missiles/missile_host.h', 'launch.ordered || isAir ? launch.target : 0;', 'isAir ? launch.target : 0;', "the player's shot keeps his target"),
    ('../../../../shared/msl_policy.h', '{970, "Harpoon", "none", "climbBurst"}', '{970, "Harpoon", "datalink", "retarget"}', 'target is gone takes no other ship'),
    ('../../../../shared/msl_sam.h', 'if (h.SamTerrainCfgFor(terrain) && SamSteer(', 'if (false && SamSteer(', 'with a hill in the way'),
    ('missiles/target_rule.h', 'if (isSam(vehicle) && !canHit(chosen)) return {T{}, Refusal::OutOfReach};', '', 'the chosen aircraft out of reach'),
    ('missiles/target_rule.h', '|| (isSam(vehicle) && !canHit(pick))) continue;', ') continue;', 'no aircraft in reach: no shot'),
    ('../../../../shared/salvo_plan.h', 'constexpr int kAircraftNeed = 1,', 'constexpr int kAircraftNeed = 4,', 'a second SAM goes at the next aircraft'),
    ('../../../../shared/salvo_plan.h', '(f.life <= 0 || f.age <= f.life)', 'true', 'a SAM out of fuel no longer counts'),
    ('missiles/shot_inbox.h', 'n += launches_[i].sam && launches_[i].side == side && launches_[i].plane == plane ? 1 : 0;', 'n += 0;', 'a second SAM goes at the next aircraft'),
    ('missiles/missile_host.h', 'launch.planeId = h.KeyNum(plane, "ID");', 'launch.planeId = launch.targetId;', 'counts for the one plane it flies at'),
    ('../../../../shared/salvo_plan.h', 'if (gunReaches && isSmall(category)) return 0;', '', 'PT boat and landing craft in gun range'),
    ('../../../../shared/salvo_plan.h', '    ++granted;\n', '', 'the last place goes once'),
    ('missiles/missile_host.h', 'if (wanted == 0) return;', '', 'PT boat and landing craft in gun range'),
    ('missiles/missile_host.h', 'Ent target = launch.ordered || isAir ? launch.target : 0;',
     'Ent target = (launch.ordered && (!launch.target || planEnv().committedOn(static_cast<int32_t>(h.KeyNum(launch.target, "ID")), 0) < 1)) || isAir ? launch.target : 0;', "all five missiles of the player's order"),
    ('parts/weapon_groups.h', '!= at::functionTorpedo) return kNoNumber;', '!= at::functionTorpedo) {}', 'refilled for ever has no number'),
    ('parts/weapon_groups.h', 'if (spare < 0) return kNoNumber;', '', 'a stock without end has no number'),
    ('missiles/target_rule.h', 'return !dead && !dying && number != 0;', 'return !dead;', 'a falling wreck is no plane'),
    ('parts/target_pick.h', ' || !isKnown(holder)) return;', ') return;', 'his side has not found'),
    ('missiles/player_shot.h', '(isSelected(unit, player) || isHeld(unit, vehicle, now))', 'isHeld(unit, vehicle, now)', "the crew's SAM is held as long as"),
    ('missiles/player_shot.h', 's.player.load() != player) return false;', 'false) return false;', 'he steers another unit now'),
    ('missiles/player_shot.h', 'kPressKept = 2.0f;', 'kPressKept = 10.0f;', 'forgotten after 2 s'),
    ('missiles/player_shot.h', 'return allCells <= 1 || loadedCells > 1;', 'return allCells > 0 || loadedCells > 1;', 'leaves one loaded cell'),
    ('parts/weapon_groups.h', 'least = std::min(least, std::max(one, pause));', 'least = std::max(one, pause);\n            if (one < kNeverLoaded) break;', 'ready first'),
]
def plants(flags, out, game):
    missed, only = 0, os.environ.get('PLANT')   # PLANT=<regex>: only the plants whose words match
    top = os.path.join(out, 'planted'); clean = os.path.join(top, 'src', 'x64', 'clean')
    shutil.rmtree(top, ignore_errors=True)
    keep = lambda folder, names: [n for n in names if (os.path.isdir(os.path.join(folder, n)) and n.startswith(('generated_', 'lanec', 'lua64'))) or
                                  (not os.path.isdir(os.path.join(folder, n)) and not n.endswith(('.h', '.inc', '.hpp')))]
    shutil.copytree(os.path.join(C, 'own'), os.path.join(clean, 'own'), ignore=keep)
    shutil.copytree(os.path.join(REPO, 'src', 'shared'), os.path.join(top, 'src', 'shared'), ignore=keep)
    shutil.copytree(HERE, os.path.join(clean, 'tests', 'weapon_groups')); shutil.copy(os.path.join(C, 'tests', 'test_plant.h'), os.path.join(clean, 'tests'))
    for number, (name, text, fault, words) in enumerate(PLANTS):
        if only and not re.search(only, words): continue
        started = time.time()
        f = os.path.normpath(os.path.join(clean, 'own', 'weapons', *name.split('/'))); s = open(f, encoding='utf-8').read()
        if s.count(text) != 1: print('PLANT %d: text not found once in %s' % (number, name)); missed += 1; continue
        open(f, 'w', encoding='utf-8').write(s.replace(text, fault))
        here = os.path.join(clean, 'tests', 'weapon_groups'); exe = os.path.join(top, 'planted.exe')
        r = subprocess.run([toolchain.tool('cl.exe')] + ['/external:I' + os.path.join(top, 'src', 'shared')] + [x if x != '/O1' else '/Od' for x in flags] + ['/wd4100', '/wd4505', '/I' + here, '/I' + out, '/Fo' + top + '\\', '/Fe' + exe, os.path.join(here, 'weapon_groups_test.cpp')],
                           env=toolchain.env(), capture_output=True)
        open(f, 'w', encoding='utf-8').write(s)
        if r.returncode: print('PLANT %d does not compile: %s' % (number, r.stdout.decode('mbcs', 'replace')[-1500:])); missed += 1; continue
        r = subprocess.run([exe, game, 'quick'], capture_output=True, text=True)
        caught = r.returncode != 0 and any(words in l for l in r.stdout.splitlines() if l.startswith('FAIL'))
        print('PLANT %d %s: %s (%s, %.0f s)' % (number, 'CAUGHT' if caught else 'MISSED', words, name, time.time() - started), flush=True); missed += not caught
    shutil.rmtree(top, ignore_errors=True)
    ran = sum(1 for p in PLANTS if not only or re.search(only, p[3]))
    print('PLANTS: %d of %d caught' % (ran - missed, ran))
    return 1 if missed else 0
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
    args = [a for a in sys.argv[1:] if a != '--plant']
    game = args[0] if args else os.environ.get('BSP_GAME_EXE', os.path.join(REPO, 'assets', 'ref', 'bsp_hybrid.exe'))
    if not os.path.exists(game): game = r'C:\BSP\BSP_Source\assets\ref\bsp_hybrid.exe'
    r = subprocess.run([exe, game], capture_output=True, text=True); print(r.stdout.strip(), flush=True)
    if r.returncode or '--plant' not in sys.argv: return r.returncode
    return plants(flags, out, game)
if __name__ == '__main__':
    sys.exit(main())
