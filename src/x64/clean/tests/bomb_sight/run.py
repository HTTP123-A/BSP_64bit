# run.py - builds and runs the offline test of the bomb sight's rules (own/weapons/bomb_sight.h). No game, no install.
#   python -B src/x64/clean/tests/bomb_sight/run.py            the test (exit 0 = all hold)
#   python -B src/x64/clean/tests/bomb_sight/run.py --plant    the test, then every plant must fail
import ctypes, os, subprocess, sys
if os.name == "nt": ctypes.windll.kernel32.SetErrorMode(3)
HERE = os.path.dirname(os.path.abspath(__file__)); C = os.path.dirname(os.path.dirname(HERE)); REPO = os.path.dirname(os.path.dirname(os.path.dirname(C)))
sys.path.insert(0, os.path.join(REPO, 'tools', 'build')); import toolchain
PLANTS = ['height', 'shaky', 'lost', 'nolead', 'wide', 'front', 'torpedo', 'diver', 'blind', 'stays', 'wheel', 'red', 'sinks', 'rolls', 'gentle', 'leaves', 'far', 'mirror',
          'collide', 'lined', 'jump', 'sticks', 'ring', 'drifts', 'under', 'swap']
# the places that run the rules: each must still be there
SITES = [('src/x64/clean/own/weapons/bomb_sight.cpp', ['follow(g.aim, g.impact - g.place, now, settings().rate);', 'viewAngle(kSeaWidth[g.zoom], length(g.aim.to))', 'cam64::g_bombSightView = {plane,', 'leadPoint(', 'miss(impact, place, velocityOf(unit), fall)', 'exe::fn::session::setUnitView',
                                                          'offsetof(ViewScreen, bombView) == 0xBD', 'isOpen(g.on && g.plane == plane, true, screen.outsideCamera != 0,', 'carries(plane, exe::fn::armedPlane::carriesTorpedo)', 'attack_ctl::bombsLevel(',
                                                          'eyeBelow(', 'holdLevel(g.hold,', '!isOpenOf(plane)', 'command = asked;', 'setZoom(wheelZoom(g.zoom, notches))', 'm.moved[2] = 0;', 'if (a.down && !a.downBefore) pressZoom();', 'if (actionPressed(kZoomAction)) pressZoom();', 'a.downBefore = a.down;', 'ringColour(g.mayDrop, good)', 'const float seen = visiblePart();', 'ringSize(spread / width) * seen',
                                                          'arrowAt(g.aim.to, to)', 'exe::fn::entity::areHostile', 'exe::fn::entity::knowledgeOf', 'closePlace(', 'roomFor(gap, cls.width)', 'g_shares.step(squadron, isOpenOf(leads), now)', 'bomb_spread::radiusAt(g.place.y)', '::shown::altitude(g.place.y)',
                                                          '&onCommand', '&onStation', '&onMouse', '&beforeEffects']),
         ('src/game/camera/camera64/cam_plane.h', ['BombSightPose(g_bombSightView, c.plane,']),
         ('src/x64/clean/replace.cpp', ['    bomb_sight_install();\n']), ('src/x64/clean/linux/boot/rows.mk', ['BOOT_EXTRA+=own/weapons/bomb_sight.cpp']),
         ('src/x64/clean/modules.json', ['"bomb_sight": {"own": "weapons/bomb_sight.cpp"']), ('config/game/bsp_ultra.ini', ['[bomb_sight]\n', '\nenabled=1\naim_rate=4\n'])]
def lost(read): return ['%s: lost "%s"' % (f, w.strip()) for f, want in SITES for w in want if w not in read(f)]
def main():
    out = os.path.join(C, 'obj', 't', 'bomb_sight'); os.makedirs(out, exist_ok=True); exe = os.path.join(out, 'bomb_sight_test.exe')
    r = subprocess.run([toolchain.tool('cl.exe'), '/nologo', '/std:c++20', '/EHsc', '/O1', '/W4', '/WX', '/Fo' + out + '\\', '/Fe' + exe, os.path.join(HERE, 'bomb_sight_test.cpp')], env=toolchain.env(), capture_output=True)
    if r.returncode: print(r.stdout.decode('mbcs', 'replace')[-3000:]); return 1
    text = {f: open(os.path.join(REPO, f), encoding='utf-8', newline='').read().replace('\r\n', '\n') for f, _ in SITES}
    if lost(text.get): print('FAIL sites:\n  ' + '\n  '.join(lost(text.get))); return 1
    r = subprocess.run([exe], capture_output=True, text=True); print(r.stdout.strip())
    if r.returncode or '--plant' not in sys.argv: return r.returncode
    missed = [p for p in PLANTS if subprocess.run([exe, p], capture_output=True).returncode != 1]
    missed += [w for f, want in SITES for w in want if not lost(lambda x: text[x].replace(w, '') if x == f else text[x])]
    print('FAIL: plants not caught: %s' % missed if missed else 'bomb_sight: %d plants caught' % (len(PLANTS) + sum(len(w) for _, w in SITES)))
    return 1 if missed else 0
if __name__ == '__main__': sys.exit(main())
