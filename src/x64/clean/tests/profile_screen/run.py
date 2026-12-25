# run.py - Linux: the profile screen at "press Enter" (imports/picker.cpp + imp_xlive.cpp), driven as the game drives it, with a small game folder made here.
#   python -B src/x64/clean/tests/profile_screen/run.py [--plant]     exit 0 = holds. Windows: tests/picker/run.py and tests/imports/c_profile.cpp have it.
# Until 24.12 Linux had no such screen: one profile named after the computer's user, the save folders of every other profile out of reach.
#   --plant: the old way (nobody is asked), letters never asked for (SDL gives none then), and the profile list looked for beside "\\" (the folder of xlive_stub.ini not found).
import os, struct, subprocess, sys, tempfile
HERE = os.path.dirname(os.path.abspath(__file__)); X = os.path.dirname(os.path.dirname(os.path.dirname(HERE))); OUT = os.path.join(X, 'clean', 'obj', 't', 'profile_screen')
if os.name == 'nt': print('PROFILE OK (Windows: tests/picker/run.py)'); sys.exit(0)
os.makedirs(OUT, exist_ok=True)
I = X + '/imports'; F = ['-std=c++20', '-O1', '-w', '-pthread', '-fnon-call-exceptions', '-no-pie', '-include', X + '/clean/linux/native/compat_gcc.h'] + ['-I' + X + p for p in ('/clean/linux/boot/inc', '/clean/linux/boot', '/runtime', '/imports', '/clean/linux/native_player')]
OBJ = {}
def cc(src, *extra):
    o = os.path.join(OUT, os.path.basename(src) + ('.%d' % len(OBJ)) + '.o'); r = subprocess.run(['g++', *F, *extra, '-c', src, '-o', o], capture_output=True, text=True)
    if r.returncode: sys.exit('PROFILE FAIL: %s does not compile\n%s' % (src, r.stderr[-3000:]))
    OBJ[o] = 1; return o
REST = [cc(p) for p in (I + '/picker.cpp', I + '/xlive_offline.cpp', I + '/imp_system.cpp', I + '/linux/file_posix.cpp', I + '/linux/k32_posix.cpp', X + '/runtime/paths.cpp')]
def build(xlive, name):
    exe = os.path.join(OUT, name); r = subprocess.run(['g++', '-no-pie', '-pthread', '-o', exe, cc(HERE + '/profile_screen_test.cpp', '-DXLIVE_CPP="%s"' % xlive), *REST, '-Wl,--unresolved-symbols=ignore-all'], capture_output=True, text=True)
    if r.returncode: sys.exit('PROFILE FAIL: does not link\n' + r.stderr[-3000:])
    return exe
def game(d):                                                                 # the pictures' tables only: the renderer is not here
    T = d + '/Interface/Textures'; os.makedirs(T); os.makedirs(d + '/fonts')
    open(T + '/common_dxt5_1.ats', 'w').write('TextureAtlas common_dxt5_1.dds\n' + ''.join('TextureItem interface/textures/common/%s { Param U1 0 Param V1 0 Param U2 0.1 Param V2 0.1 }\n' % n for n in
        ('framebox/framebox_06.tga', 'whitegui.tga', 'framebox/framebox_text_select.tga')))
    for f in ('viper19', 'arial18'):
        g = b''.join(struct.pack('<HffffhHH', c, 0, 0, 0.1, 0.1, 0, 10, 10) for c in range(32, 127))
        open(d + '/fonts/%s.dat' % f, 'wb').write(struct.pack('<IH', 95, 26) + g); open(d + '/fonts/%s.tga' % f, 'wb').write(b'\0' * 12 + struct.pack('<HH', 512, 256) + b'\0\0')
def fly(exe, show=True):
    bad = 0
    with tempfile.TemporaryDirectory(dir=OUT) as t:
        g, s = t + '/Spiel \u00fc', t + '/Spiel \u00fc saves'; os.makedirs(g); game(g)
        env = {k: v for k, v in os.environ.items() if k != 'XLIVE_STUB_INI'}
        for step in ('first', 'second', 'click', 'nolayer', 'enter'):
            r = subprocess.run([exe, g, s + ' new' * (step == 'enter'), step], capture_output=True, text=True, errors='replace', env=env, cwd=t, timeout=60); ok = r.returncode == 0 and r.stdout.strip().endswith('PROFILE PASS'); bad += not ok
            if show: print('%-8s %s' % (step, 'PASS' if ok else 'rc %d\n%s' % (r.returncode, r.stdout[-1800:])))
    return bad
def main():
    src = I + '/imp_xlive.cpp'; bad = fly(build(src, 'profile_screen_test')); print('PROFILE %s' % ('OK' if not bad else 'FAIL'))
    if '--plant' in sys.argv:
        t = open(src, newline='').read().replace('#include "', '#include "%s/' % I)
        for i, (what, a, b) in enumerate((('nobody is asked', '&& !prof::Open(UserOk(0))', ''), ('no letters asked for', 'Typing(g_ui.typing()); ', ''), ('the folder of the list', "strrchr(c.dir, '/')", "strrchr(c.dir, '\\\\')"),
                                                ("the computer's user in the log", 'c.named ? c.name : "(none given)"', 'c.name'))):
            assert t.count(a) == 1; p = os.path.join(OUT, 'xlive_planted%d.cpp' % i); open(p, 'w', newline='').write(t.replace(a, b))
            n = fly(build(p, 'planted%d' % i), False); print('plant (%s): %s' % (what, 'CAUGHT' if n else 'MISSED')); bad += not n
    return bool(bad)
sys.exit(main())
