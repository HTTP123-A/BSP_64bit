# run.py - builds and runs the offline test of the per-vehicle HUD readouts (own/menu/hud_readouts.h) and the submarine's O2 store
# (own/ships/sub_oxygen.h); MOD docs/proposals/HUD_PER_VEHICLE_1222.md. No game, no install.
#   python -B src/x64/clean/tests/hud_readouts/run.py            the test (exit 0 = all hold)
#   python -B src/x64/clean/tests/hud_readouts/run.py --plant    the test, then every plant must fail (player.py runs this form)
import ctypes, os, subprocess, sys
if os.name == "nt": ctypes.windll.kernel32.SetErrorMode(3)
HERE = os.path.dirname(os.path.abspath(__file__)); C = os.path.dirname(os.path.dirname(HERE)); REPO = os.path.dirname(os.path.dirname(os.path.dirname(C)))
sys.path.insert(0, os.path.join(REPO, 'tools', 'build')); import toolchain
OWN = 'src/x64/clean/own/'
PLANTS = ['letter', 'wanted', 'floor', 'nosmooth', 'dial', 'stall', 'nm', 'surfaced', 'nolatch', 'forget', 'tickdepth', 'face', 'named', 'split', 'arch', 'lastgun', 'stale']
# the places that run the rules (game code, not in the test: each must still call them)
SITES = [(OWN + 'weapons/parts/weapon_groups.cpp', ['const Kind loaded = loadedIn(&gun, normal, f.normal);', 'shell_kinds::nameOf(next), reloading);']),
         (OWN + 'weapons/shots/impact.cpp', ['shell_visuals::hitEffect(shell_visuals::firedKind(cls))', 'missile::aam::playEffect(id, *place, *along)']),
         (OWN + 'ships/motion.cpp', ['stepOxygen(s, height, seconds);', 's->needsAir = 1;',
                                     'sub_oxygen::underWater(height, s->depths[kPeriscopeDepth]);']),
         (OWN + 'weapons/sight/sight.cpp', ['aimPointOf(unit, gun, eye, pitch, yaw, target, out);', 'hud_aim::publish(unit,',
                                            '{0x957BD0, "weapon_sight", "aimPoint", GAME_REGISTERS(aimPoint)},']),
         (OWN + 'weapons/gun_fire.h', ['if (band == aafire::kCiws) aafire::ciws::spend(gun);']),
         (OWN + 'menu/hud_readouts.cpp', ['ciwsLine(page, unit);', 'write(child(page, "ship_ciws_Text"), line.c_str(),', 'write(child(page, "ship_shell_Text"), shell);', 'const char* shell = shell_visuals::label(kind);', 'weapon_groups::loadedShellKind(unit)', 'depthLine(line, sizeof line, height, levels[wanted]);', 'feed(g_sub.air, air, t, 3.0f);',
                                          'storeLine(line, sizeof line, "", air,', 'writeSplit(page, "sub_depth_Text", line, " >",', 'writeSplit(page, "sub_battery_Text", line, " ",', 'writeSplit(page, "sub_o2_Text", line, " ",', 'setColour(w, colourOf(readoutColour(c)));', 'plate(page, "sub_store_plate", true);', 'seeThrough(child(page, glyph), std::strcmp(glyph, storeGlyph(battery)) != 0);',
                                          'plate(page, "plane_speed_plate", true);', 'plate(page, "ship_info_plate", aimed || shell[0] != 0);', 'setFrame(face, airFrame(battery));', 'ticksOf(levels, damageDepth,', 'sub_oxygen::read(unit, t, boat);', 'turn(arrow, barAngle(boat.o2));',
                                          'dialAngle(ticks.height[i], levels,', 'seeThrough(mark, !ticks.shown[i], kTickColours[i]);', 'feed(g_plane.climb, height, t, 1.0f);', 'stallOf(speed, global<float>(cls + kStallSpeed), height)',
                                          'hud_aim::read(unit, now(), kAimFresh, metres)', 'distanceLine(line, sizeof line, metres,', 'hud_aim::readWay(unit, now(), kAimFresh, seconds);', 'if (isThrown) archLine(line, sizeof line, seconds);', 'write(range, line, markColour(isThrown, way == hud_aim::kWayNone));']),
         ('src/x64/clean/replace.cpp', ['    hud_readouts_install();\n']),
         ('src/x64/clean/modules.json', ['"hud_readouts": {"own": "menu/hud_readouts.cpp"'])]
def sites(read):
    wrong = ['%s: lost "%s"' % (f, w.strip()) for f, want in SITES for w in want if w not in (read(f) or '')]
    m = read(OWN + 'ships/motion.cpp') or ''
    if not wrong and not m.index('stepAirSupply>(s, seconds)') < m.index('stepOxygen(s, height, seconds);'): wrong.append('motion.cpp: O2 before the game air step (needsAir would be cleared)')
    r = read('src/x64/clean/replace.cpp') or ''
    if not wrong and not r.index('    aam_lock_install();') < r.index('    hud_readouts_install();'): wrong.append('replace.cpp: hud_readouts before aam_lock (both wrap 609BD0)')
    return wrong
def main():
    out = os.path.join(C, 'obj', 't', 'hud_readouts'); os.makedirs(out, exist_ok=True)
    exe = os.path.join(out, 'hud_readouts_test.exe')
    flags = ['/nologo', '/std:c++20', '/EHsc', '/O1', '/W4', '/WX']
    r = subprocess.run([toolchain.tool('cl.exe')] + flags + ['/Fo' + out + '\\', '/Fe' + exe, os.path.join(HERE, 'hud_readouts_test.cpp')],
                       env=toolchain.env(), capture_output=True)
    if r.returncode: print(r.stdout.decode('mbcs', 'replace')[-3000:]); return 1
    read = lambda f: open(os.path.join(REPO, f), encoding='utf-8').read() if os.path.exists(os.path.join(REPO, f)) else None
    wrong = sites(read)
    if wrong: print('FAIL hud_readouts sites:\n  ' + '\n  '.join(wrong)); return 1
    if '--plant' in sys.argv:                                              # every place taken out once: the site check must see it
        for file, want in SITES:
            for w in want:
                if not sites(lambda f: (read(f) or '').replace(w, '') if f == file else read(f)): print('FAIL: site plant not caught: %s "%s"' % (file, w.strip())); return 1
    r = subprocess.run([exe], capture_output=True, text=True); print(r.stdout.strip())
    if r.returncode or '--plant' not in sys.argv: return r.returncode
    missed = []
    for p in PLANTS:
        q = subprocess.run([exe, p], capture_output=True, text=True)
        if q.returncode != 1: missed.append(p)
        print('plant %-8s -> %s' % (p, 'caught' if q.returncode == 1 else 'NOT CAUGHT (exit %d)' % q.returncode))
    if missed: print('FAIL: plants not caught: ' + ' '.join(missed)); return 1
    print('hud_readouts: %d plants caught' % len(PLANTS)); return 0
if __name__ == '__main__':
    sys.exit(main())
