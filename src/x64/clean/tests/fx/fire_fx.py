# fire_fx.py - builds and runs the offline test of own/fx/fire_fx.h (burning oil, smoke columns, [fire_fx]); no game, no install.
#   python -B src/x64/clean/tests/fx/fire_fx.py           the test (exit 0 = all hold), then every plant must fail (player.py runs this)
import os, subprocess, sys
HERE = os.path.dirname(os.path.abspath(__file__)); C = os.path.dirname(os.path.dirname(HERE)); REPO = os.path.dirname(os.path.dirname(os.path.dirname(C)))
sys.path.insert(0, os.path.join(REPO, 'tools', 'build')); import toolchain
PLANTS = {1: 'no patch cap', 2: 'smoke without fire', 3: 'bend upwind', 4: 'no fill guard', 5: 'no LOD cull', 6: 'never burns out'}
def main():
    out = os.path.join(C, 'obj', 't', 'fire_fx'); os.makedirs(out, exist_ok=True)
    exe = os.path.join(out, 'fire_fx_test.exe')
    r = subprocess.run([toolchain.tool('cl.exe'), '/nologo', '/std:c++20', '/EHsc', '/O2', '/W4', '/WX', '/Fo' + out + '\\', '/Fe' + exe,
                        os.path.join(HERE, 'fire_fx_test.cpp')], env=toolchain.env(), capture_output=True)
    if r.returncode: print(r.stdout.decode('mbcs', 'replace')[-3000:]); return 1
    r = subprocess.run([exe], capture_output=True, text=True); print(r.stdout.strip())
    if r.returncode: return r.returncode
    missed = []
    for n, what in PLANTS.items():
        q = subprocess.run([exe, str(n)], capture_output=True, text=True)
        caught = q.returncode == 1
        print('plant %d %-18s -> %s%s' % (n, what, 'caught' if caught else 'NOT CAUGHT', '' if caught else ' (exit %d)' % q.returncode))
        if not caught: missed.append(what)
    if missed: print('FAIL: plants not caught: ' + ', '.join(missed)); return 1
    print('fire_fx: %d plants caught' % len(PLANTS)); return 0
if __name__ == '__main__':
    sys.exit(main())
