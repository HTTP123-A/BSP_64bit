# run.py - builds and runs the offline test of the help at the AA guns (own/menu/aids/aa_aids.h, the size rule of far_marks_packet.h). No game, no install.
#   python -B src/x64/clean/tests/aa_aids/run.py            the test (exit 0 = all hold)
#   python -B src/x64/clean/tests/aa_aids/run.py --plant    the test, then every plant must fail
import ctypes, os, subprocess, sys
if os.name == "nt": ctypes.windll.kernel32.SetErrorMode(3)
HERE = os.path.dirname(os.path.abspath(__file__)); C = os.path.dirname(os.path.dirname(HERE)); REPO = os.path.dirname(os.path.dirname(os.path.dirname(C)))
sys.path.insert(0, os.path.join(REPO, 'tools', 'build')); import toolchain
PLANTS = ['machine', 'colour', 'plane_only', 'sticky', 'cap', 'puff_ends', 'pop', 'always', 'puff_shrinks', 'puff_black', 'spam', 'bearing', 'minutes', 'mission']
# the places that run the rules: each must still be there
O, R = 'src/x64/clean/own/', 'src/x64/renderer/src/host_dx11/'
SITES = [(O + 'menu/aids/aa_aids.cpp', ['aimedAt(candidates, before)', 'm.distance > aa_layers::reachOf(s.shot, m.point.y)', 'callRegisters(exe::fn::crew::leadTarget, &muzzle, plane, {s.speed,', 'altitudeText(to, size,', 'warner.step(now, placeAt(own), known,',
                                        'k->contacts.get()', 'p.observerSide != g_ownSide', 'settings().mostPuffs', 'x32::ring::begin(farmk::OP_FAR_MARKS,']),
         (O + 'menu/hud/markers.cpp', ['aa_aids::hooks.altitude(unit,', 'to->append("|  / ");']), (O + 'menu/hud/marker_drawing.cpp', ['    colourByReach(m->distance.get(), unit);', '    colourByReach(distanceText, unit);']),
         (O + 'weapons/shells.h', ['if (drawn && ::aa_aids::hooks.burst) ::aa_aids::hooks.burst(&place->x);']), (O + 'ships/detection.cpp', ['::aa_aids::hooks.sensed(p, held);']),
         (O + 'scene/scene_walk.cpp', ['!keepsLastLevel(*look.node, look.size, *last)', 'walk.camera->kind == kShadow || walk.camera->kind == kReflection) return;']),   # no jump from dot to model
         (O + 'menu/aids/aa_aids.cpp', ['hot::keepsLastLevel = &keepsLast;', 'showModels(g_newModels);']),
         (R + 'far_marks.hlsl', ['float room = saturate(2.0 - body / max(least, 1e-6)) * m.b.z;', 'float size = puff ? least * 2.0 : least * room;', 'puff ? (corner != 0 ? 0.0 : 0.6 * room) : 1.0', 'clip(i.col.a - 0.05);', 'length(vp[1].xyz) * 0.5']),
         (R + 'bsp_r4host_farmarks.inl', ['bl.RenderTarget[0].BlendEnable = TRUE;', 'dd.DepthEnable = TRUE;', 'dd.DepthFunc = D3D11_COMPARISON_LESS_EQUAL;']),
         (R + 'bsp_r4host.cpp', ['    farmarksh::onDraw(vs, ps);', 'inline void afterDraw() { if (farmarksh::pending) farmarksh::draw();', 'farmarksh::onRecord(r);', 'farmarksh::caps();']),
         (R + 'lib/bsp_r4lib_impl.inl', ['farmarksh::caps();']),                 # without it the linked-in renderer (every player's) never gets a mark: found by flight
         ('src/x64/clean/replace.cpp', ['    aa_aids_install();\n']), ('src/x64/clean/linux/boot/rows.mk', ['BOOT_EXTRA+=own/menu/aids/aa_aids.cpp']),
         ('src/x64/clean/modules.json', ['"aa_aids": {"own": "menu/aids/aa_aids.cpp"']), ('config/game/bsp_ultra.ini', ['[aa_aids]'])]
def lost(read): return ['%s: lost "%s"' % (f, w.strip()) for f, want in SITES for w in want if w not in read(f)]
def main():
    out = os.path.join(C, 'obj', 't', 'aa_aids'); os.makedirs(out, exist_ok=True); exe = os.path.join(out, 'aa_aids_test.exe')
    r = subprocess.run([toolchain.tool('cl.exe'), '/nologo', '/std:c++20', '/EHsc', '/O1', '/W4', '/WX', '/Fo' + out + '\\', '/Fe' + exe, os.path.join(HERE, 'aa_aids_test.cpp')], env=toolchain.env(), capture_output=True)
    if r.returncode: print(r.stdout.decode('mbcs', 'replace')[-3000:]); return 1
    text = {f: open(os.path.join(REPO, f), encoding='utf-8', newline='').read().replace('\r\n', '\n') for f, _ in SITES}
    if lost(text.get): print('FAIL sites:\n  ' + '\n  '.join(lost(text.get))); return 1
    r = subprocess.run([exe], capture_output=True, text=True); print(r.stdout.strip())
    if r.returncode or '--plant' not in sys.argv: return r.returncode
    missed = [p for p in PLANTS if subprocess.run([exe, p], capture_output=True).returncode != 1]
    missed += [w for f, want in SITES for w in want if not lost(lambda x: text[x].replace(w, '') if x == f else text[x])]
    print('FAIL: plants not caught: %s' % missed if missed else 'aa_aids: %d plants caught' % (len(PLANTS) + sum(len(w) for _, w in SITES)))
    return 1 if missed else 0
if __name__ == '__main__': sys.exit(main())
