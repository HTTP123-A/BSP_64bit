# sea_motion.py - builds and runs sea_motion_test.cpp twice: as it is (must pass) and with the plant /DSEA_PLANT=1 (must fail). No game, no install.
#   python -B src/x64/clean/tests/ships/sea_motion.py [--selftest]   (--selftest: the same; the plant always runs)
import os, subprocess, sys
HERE = os.path.dirname(os.path.abspath(__file__)); C = os.path.dirname(os.path.dirname(HERE)); REPO = os.path.dirname(os.path.dirname(os.path.dirname(C)))
sys.path.insert(0, os.path.join(REPO, 'tools', 'build')); import toolchain
def build_and_run(plant):
    out = os.path.join(C, 'obj', 't', 'sea_motion_%d' % plant); os.makedirs(out, exist_ok=True); exe = os.path.join(out, 'sea_motion_test.exe')
    r = subprocess.run([toolchain.tool('cl.exe'), '/nologo', '/O2', '/std:c++20', '/EHsc', '/fp:precise', '/W3', '/DSEA_PLANT=%d' % plant, '/Fo' + out + '\\', '/Fe' + exe,
                        os.path.join(HERE, 'sea_motion_test.cpp')], env=toolchain.env(), capture_output=True, cwd=out)
    if r.returncode: print(r.stdout.decode('mbcs', 'replace')[-2500:]); return None, ''
    r = subprocess.run([exe], capture_output=True, text=True)
    return r.returncode, r.stdout
code, text = build_and_run(0); print(text.strip())
if code != 0: sys.exit('sea_motion: FAILED' if code is not None else 'sea_motion: build failed')
code, text = build_and_run(1)
if code == 0 or code is None: print(text.strip()); sys.exit('sea_motion: the plant (every hull the bare slope) was NOT caught')
print('sea_motion: plant caught (%d checks failed)' % text.count('FAIL '))
