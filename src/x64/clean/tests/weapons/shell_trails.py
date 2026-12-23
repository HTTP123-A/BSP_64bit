# shell_trails.py - builds and runs shell_trails_test.cpp: as it is (must pass) and with each plant /DSHELL_TRAILS_PLANT=1..4 (each must fail). No game, no install.
#   python -B src/x64/clean/tests/weapons/shell_trails.py
# Plants: 1 no cap on live trails, 2 far trails not held to far_share, 3 slots of the last mission never free, 4 near and far looks swapped, 5 own-ship rounds without the whoosh.
import os, subprocess, sys
HERE = os.path.dirname(os.path.abspath(__file__)); C = os.path.dirname(os.path.dirname(HERE)); REPO = os.path.dirname(os.path.dirname(os.path.dirname(C)))
sys.path.insert(0, os.path.join(REPO, 'tools', 'build')); import toolchain
PLANTS = {1: 'no cap', 2: 'far not held', 3: 'stale slots', 4: 'LOD swapped', 5: 'no whoosh'}
def build_and_run(plant):
    out = os.path.join(C, 'obj', 't', 'shell_trails_%d' % plant); os.makedirs(out, exist_ok=True); exe = os.path.join(out, 'shell_trails_test.exe')
    r = subprocess.run([toolchain.tool('cl.exe'), '/nologo', '/O2', '/std:c++20', '/EHsc', '/fp:precise', '/W3', '/DSHELL_TRAILS_PLANT=%d' % plant, '/Fo' + out + '\\', '/Fe' + exe,
                        os.path.join(HERE, 'shell_trails_test.cpp')], env=toolchain.env(), capture_output=True, cwd=out)
    if r.returncode: print(r.stdout.decode('mbcs', 'replace')[-2500:]); return None, ''
    r = subprocess.run([exe], capture_output=True, text=True)
    return r.returncode, r.stdout
code, text = build_and_run(0); print(text.strip())
if code != 0: sys.exit('shell_trails: FAILED' if code is not None else 'shell_trails: build failed')
for plant, what in PLANTS.items():
    code, text = build_and_run(plant)
    if code == 0 or code is None: print(text.strip()); sys.exit('shell_trails: plant %d (%s) was NOT caught' % (plant, what))
    print('shell_trails: plant %d (%s) caught (%d checks failed)' % (plant, what, text.count('FAIL ')))
