# run.py - builds and runs the test of the texts that are put together at run time (src/shared/player_text.h) and of the calls that need it.
#   python -B src/x64/clean/tests/player_text/run.py [--plant] [--cxx g++]      exit 0 = all hold; --plant: every fault put in must fail too
import ctypes, os, subprocess, sys
if os.name == 'nt': ctypes.windll.kernel32.SetErrorMode(3)
HERE = os.path.dirname(os.path.abspath(__file__)); C = os.path.dirname(os.path.dirname(HERE)); REPO = os.path.dirname(os.path.dirname(os.path.dirname(C)))
CXX = sys.argv[sys.argv.index('--cxx') + 1] if '--cxx' in sys.argv else None if os.name == 'nt' else 'g++'
OWN = 'src/x64/clean/own/'
SITES = [(OWN + 'menu/localization_resolve_key.cpp', ['appendFormatted(wideString3.localization_8.get(), wideString,', 'else reportKey(pointer<char>(value3), at<s32>(&string2, 8));', '::text::piecesOf(bytes', '::text::expand(format.data()']),
         (OWN + 'generated_effects/xeffects60abd0f_01.cpp', ['weapon_line::apart(pointer<char>(game::exe::var::ultra::ultra_1255100), 256)'])]


def build(out, plant):
    exe = os.path.join(out, 'player_text_%d%s' % (plant, '.exe' if os.name == 'nt' else ''))
    src = os.path.join(HERE, 'player_text_test.cpp')
    if CXX: cmd, env = [CXX, '-std=c++20', '-O1', '-Wall', '-Wextra', '-Werror', '-DPLANT=%d' % plant, src, '-o', exe], None
    else:
        sys.path.insert(0, os.path.join(REPO, 'tools', 'build')); import toolchain
        cmd = [toolchain.tool('cl.exe'), '/nologo', '/std:c++20', '/utf-8', '/EHsc', '/O1', '/W4', '/WX', '/DPLANT=%d' % plant, '/Fo' + out + '\\', '/Fe' + exe, src]; env = toolchain.env()
    r = subprocess.run(cmd, env=env, capture_output=True)
    if r.returncode: print((r.stdout + r.stderr).decode('utf-8', 'replace')[-3000:]); sys.exit(1)
    return subprocess.run([exe], capture_output=True, text=True, encoding='utf-8', errors='replace')


def main():
    out = os.path.join(C, 'obj', 't', 'player_text'); os.makedirs(out, exist_ok=True)
    r = build(out, 0); print(r.stdout.strip())
    if r.returncode: return 1
    lost = ['%s: lost "%s"' % (f, w) for f, want in SITES for w in want if w not in open(os.path.join(REPO, f), encoding='utf-8').read()]
    if lost: print('FAIL player_text sites:\n  ' + '\n  '.join(lost)); return 1
    if '--plant' in sys.argv:
        for plant in (1, 2, 3):
            if build(out, plant).returncode == 0: print('FAIL plant %d not caught' % plant); return 1
        print('player_text: 3 plants caught')
    return 0


sys.exit(main())
