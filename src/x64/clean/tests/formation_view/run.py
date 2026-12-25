# run.py - builds and runs the offline test of the formation screen's view (own/menu/formation_view.h, B20.11 deployzoom: the circle at 90 %
# of the height, zoom on the pointer, pan, drag exact at every zoom, marker size) and checks that the game code still goes through it. No game.
#   python -B src/x64/clean/tests/formation_view/run.py            the test (exit 0 = all hold)
#   python -B src/x64/clean/tests/formation_view/run.py --plant    the test, then every plant must fail (player.py runs this form)
import ctypes, os, subprocess, sys
if os.name == "nt": ctypes.windll.kernel32.SetErrorMode(3)
HERE = os.path.dirname(os.path.abspath(__file__)); C = os.path.dirname(os.path.dirname(HERE)); REPO = os.path.dirname(os.path.dirname(os.path.dirname(C)))
sys.path.insert(0, os.path.join(REPO, 'tools', 'build')); import toolchain
OWN = 'src/x64/clean/own/'
PLANTS = ['oldbox', 'aspect', 'noclamp', 'nopan', 'cursor', 'sign', 'marker']
# the places in the game code that use the view: 53A8E0 (every mapping, the camera, the markers, the pick), 535430 (the camera), the module
SITES = [(OWN + 'generated_ai/h53a8e0_01.cpp', ['formation_view::frame(self, x1);',
                                                 'formation_view::toScreen(self, memberRecordAt->field_10, memberRecordAt->field_20, x2, x3);',
                                                 'formation_view::toScreen(self, memberRecordAt2->field_10, memberRecordAt2->field_20, x6, x7);',
                                                 'formation_view::toFormation(self, floatOf(string.length), floatOf(string.characters.address), fx, fz);',
                                                 'formation_view::pickNearest(self);',
                                                 'formation_view::toScreen(self, -place.x, -place.z, sx, sy);',
                                                 'formation_view::toScreen(self, -local4.field_0, -local4.field_8, sx, sy);',
                                                 'formation_view::centreWorld(self, reinterpret_cast<const float*>(object), centre);',
                                                 'local3.field_0 = 0.5f * formation_view::markerScale(self);']),
         (OWN + 'menu/formation_view.cpp', ['formation_view::centreWorld(self, reinterpret_cast<const float*>(object), centre);',
                                            'exe::Camera_SetGuiOrthoProjection(self->camera_10, 0.5f * -x_302, x_302 * 0.5f, -x_34 * 0.5f, x_34 * 0.5f',
                                            '"formation_view", "InterfaceView_DrawTargetOrtho", enter_535430', 'toScreen(screen, fld<float>(record, 16), fld<float>(record, 32), sx, sy);',
                                            'writeBox(screen, s);', 'zoomAt(s.view, s.frame, x, y, factor);', 'grab(s.view, s.frame, x - s.lastX, y - s.lastY);',
                                            'edgePan(s.view, s.frame, x, y, dt);']),
         ('src/x64/clean/modules.json', ['"formation_view": {"own": "menu/formation_view.cpp"'])]
# the old ways must be gone: the map's box (field_30 / field_34 in a mapping of 53A8E0), the leader as the camera's centre, 535F50 called
GONE = [(OWN + 'generated_ai/h53a8e0_01.cpp', ['/ self->field_30', '/ self->field_34', '* self->field_30', '* -self->field_34',
                                                'exe::HudFormationScreen_DragPickNearestMember(self)', 'const Vec3 middle{object->field_30, 0.0f, object->field_38};']),
        (OWN + 'generated_render/xrender4d2660e_01.cpp', ['enter_535430', 'k3a_00535430'])]
def sites(read):
    return ['%s: lost "%s"' % (f, w.strip()) for f, want in SITES for w in want if w not in (read(f) or '')] + \
           ['%s: still has "%s"' % (f, w) for f, old in GONE for w in old if w in (read(f) or '')]
def main():
    out = os.path.join(C, 'obj', 't', 'formation_view'); os.makedirs(out, exist_ok=True)
    exe = os.path.join(out, 'formation_view_test.exe')
    flags = ['/nologo', '/std:c++20', '/EHsc', '/O1', '/W4', '/WX']
    r = subprocess.run([toolchain.tool('cl.exe')] + flags + ['/Fo' + out + '\\', '/Fe' + exe, os.path.join(HERE, 'formation_view_test.cpp')],
                       env=toolchain.env(), capture_output=True)
    if r.returncode: print(r.stdout.decode('mbcs', 'replace')[-3000:]); return 1
    read = lambda f: open(os.path.join(REPO, f), encoding='utf-8').read() if os.path.exists(os.path.join(REPO, f)) else None
    wrong = sites(read)
    if wrong: print('FAIL formation_view sites:\n  ' + '\n  '.join(wrong)); return 1
    if '--plant' in sys.argv:
        for file, want in SITES:
            for w in want:
                if not sites(lambda f: (read(f) or '').replace(w, '') if f == file else read(f)): print('FAIL: site plant not caught: %s "%s"' % (file, w.strip())); return 1
        if not sites(lambda f: (read(f) or '') + '\n/ self->field_30\n' if f == GONE[0][0] else read(f)): print('FAIL: plant (old box mapping back) not caught'); return 1
    r = subprocess.run([exe], capture_output=True, text=True); print(r.stdout.strip())
    if r.returncode or '--plant' not in sys.argv: return r.returncode
    missed = []
    for p in PLANTS:
        q = subprocess.run([exe, p], capture_output=True, text=True)
        if q.returncode != 1: missed.append(p)
        print('plant %-8s -> %s' % (p, 'caught' if q.returncode == 1 else 'NOT CAUGHT (exit %d)' % q.returncode))
    if missed: print('FAIL: plants not caught: ' + ' '.join(missed)); return 1
    print('formation_view: %d plants caught' % len(PLANTS)); return 0
if __name__ == '__main__':
    sys.exit(main())
