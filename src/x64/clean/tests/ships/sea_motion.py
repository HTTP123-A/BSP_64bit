# sea_motion.py - builds and runs sea_motion_test.cpp four times: as it is (must pass), with the plant /DSEA_PLANT=1 (every hull the bare slope) and with
# /DSEA_PLANT=2 (the bow spray without its heading term) and /DSEA_PLANT=3 (every plunge as hard as the sine: no Rayleigh size). Each plant must fail a check that the real build passes. No game, no install.
#   python -B src/x64/clean/tests/ships/sea_motion.py [--selftest]   (--selftest: the same; the plants always run)
import ctypes, os, subprocess, sys
if hasattr(ctypes, 'windll'): ctypes.windll.kernel32.SetErrorMode(3)       # a crashing test program shows no dialog
HERE = os.path.dirname(os.path.abspath(__file__)); C = os.path.dirname(os.path.dirname(HERE)); REPO = os.path.dirname(os.path.dirname(os.path.dirname(C)))
WIN = os.name == 'nt'                                                     # Linux: g++ or $CXX
if WIN: sys.path.insert(0, os.path.join(REPO, 'tools', 'build')); import toolchain
PLANTS = {1: 'every hull the bare slope', 2: 'bow spray without the heading term', 3: 'every plunge as hard as the sine'}
def build_and_run(plant):
    out = os.path.join(C, 'obj', 't', 'sea_motion_%d' % plant); os.makedirs(out, exist_ok=True); exe = os.path.join(out, 'sea_motion_test.exe')
    if not WIN:
        r = subprocess.run([os.environ.get('CXX', 'g++'), '-std=c++20', '-O2', '-DSEA_PLANT=%d' % plant, os.path.join(HERE, 'sea_motion_test.cpp'), '-o', exe], capture_output=True, text=True)
        if r.returncode: print(r.stderr[-2500:]); return None, ''
        r = subprocess.run([exe], capture_output=True, text=True); return r.returncode, r.stdout
    r = subprocess.run([toolchain.tool('cl.exe'), '/nologo', '/O2', '/std:c++20', '/EHsc', '/fp:precise', '/W3', '/DSEA_PLANT=%d' % plant, '/Fo' + out + '\\', '/Fe' + exe,
                        os.path.join(HERE, 'sea_motion_test.cpp')], env=toolchain.env(), capture_output=True, cwd=out)
    if r.returncode: print(r.stdout.decode('mbcs', 'replace')[-2500:]); return None, ''
    r = subprocess.run([exe], capture_output=True, text=True)
    return r.returncode, r.stdout
def failed(text): return {l.split(' (')[0] for l in text.splitlines() if l.startswith('FAIL ')}
code, text = build_and_run(0); print(text.strip())
if code is None: sys.exit('sea_motion: build failed')
base = failed(text); bad = []
for plant, what in PLANTS.items():
    pcode, ptext = build_and_run(plant)
    new = failed(ptext) - base if pcode is not None else set()
    if pcode is None or pcode == 0 or not new: print(ptext.strip()); bad.append('the plant %d (%s) was NOT caught' % (plant, what))
    else: print('sea_motion: plant %d (%s) caught by %d checks: %s' % (plant, what, len(new), '; '.join(sorted(new))[:400]))
if code != 0: bad.insert(0, 'FAILED (%d checks)' % len(base))
if bad: sys.exit('sea_motion: ' + ', '.join(bad))
