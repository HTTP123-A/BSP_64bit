# flak_splash.py - builds and runs flak_splash_test.cpp: as it is (must pass) and with each plant /DFLAK_SPLASH_PLANT=1..5 (each must fail). No game, no install.
#   python -B src/x64/clean/tests/fx/flak_splash.py
# Plants: 1 no cap on live puffs / columns, 2 no LOD cull, 3 slots of the last mission never free, 4 dye row ignored, 5 newest recycled instead of oldest.
# The build windows.h-safety: the header is also compiled once with <windows.h> included first (min/max/near/far/small macros).
import os, subprocess, sys
HERE = os.path.dirname(os.path.abspath(__file__)); C = os.path.dirname(os.path.dirname(HERE)); REPO = os.path.dirname(os.path.dirname(os.path.dirname(C)))
sys.path.insert(0, os.path.join(REPO, 'tools', 'build')); import toolchain
PLANTS = {1: 'no cap', 2: 'no LOD cull', 3: 'stale slots', 4: 'dye ignored', 5: 'newest recycled'}
OUT = os.environ.get('FLAK_SPLASH_OUT') or os.path.join(C, 'obj', 't')
def build_and_run(plant, extra=()):
    out = os.path.join(OUT, 'flak_splash_%d' % plant); os.makedirs(out, exist_ok=True); exe = os.path.join(out, 'flak_splash_test.exe')
    r = subprocess.run([toolchain.tool('cl.exe'), '/nologo', '/O2', '/std:c++20', '/EHsc', '/fp:precise', '/W3', '/DFLAK_SPLASH_PLANT=%d' % plant, *extra, '/Fo' + out + '\\', '/Fe' + exe,
                        os.path.join(HERE, 'flak_splash_test.cpp')], env=toolchain.env(), capture_output=True, cwd=out)
    if r.returncode: print(r.stdout.decode('mbcs', 'replace')[-2500:]); return None, ''
    r = subprocess.run([exe], capture_output=True, text=True)
    return r.returncode, r.stdout
code, text = build_and_run(0); print(text.strip())
if code != 0: sys.exit('flak_splash: FAILED' if code is not None else 'flak_splash: build failed')
code, text = build_and_run(9, ('/FIwindows.h',))
if code is None: sys.exit('flak_splash: does not build with windows.h included first')
print('flak_splash: builds and passes with windows.h included first' if code == 0 else 'flak_splash: FAILED with windows.h')
if code != 0: sys.exit(1)
for plant, what in PLANTS.items():
    code, text = build_and_run(plant)
    if code == 0 or code is None: print(text.strip()); sys.exit('flak_splash: plant %d (%s) was NOT caught' % (plant, what))
    print('flak_splash: plant %d (%s) caught (%d checks failed)' % (plant, what, text.count('FAIL ')))
print('flak_splash: OK, %d/%d plants caught' % (len(PLANTS), len(PLANTS)))
