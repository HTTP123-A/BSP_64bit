# night_light.py - builds and runs night_light_test.cpp: as it is (must pass) and with each plant /DNIGHT_LIGHT_PLANT=1..11 (each must fail).
#   python -B src/x64/clean/tests/fx/night_light.py
# Plants: 1 star shells by day, 2 a flare never burns out, 3 a searchlight user is not seen farther, 4 every light to the renderer, 5 no flare cap,
#   6 the key does not switch the lamp, 7 the beam ignores the selection, 8 AA bonus outside the beam, 9 detection bonus outside the cone, 10 no dark between Morse flashes.
# The header is also compiled once with <windows.h> included first (min/max/near/far macros).
import os, subprocess, sys
HERE = os.path.dirname(os.path.abspath(__file__)); C = os.path.dirname(os.path.dirname(HERE)); REPO = os.path.dirname(os.path.dirname(os.path.dirname(C)))
sys.path.insert(0, os.path.join(REPO, 'tools', 'build')); import toolchain
PLANTS = {1: 'day shells', 2: 'no burn out', 3: 'no user penalty', 4: 'no light cap', 5: 'no flare cap', 6: 'key dead', 7: 'beam ignores selection', 8: 'AA bonus outside the beam', 9: 'cone ignored', 10: 'Morse never dark', 11: 'hold fire not heard'}
OUT = os.environ.get('NIGHT_LIGHT_OUT') or os.path.join(C, 'obj', 't')
def build_and_run(plant, extra=()):
    out = os.path.join(OUT, 'night_light_%d' % plant); os.makedirs(out, exist_ok=True); exe = os.path.join(out, 'night_light_test.exe')
    r = subprocess.run([toolchain.tool('cl.exe'), '/nologo', '/O2', '/std:c++20', '/EHsc', '/fp:precise', '/W3', '/DNIGHT_LIGHT_PLANT=%d' % plant, *extra, '/Fo' + out + '\\', '/Fe' + exe,
                        os.path.join(HERE, 'night_light_test.cpp')], env=toolchain.env(), capture_output=True, cwd=out)
    if r.returncode: print(r.stdout.decode('mbcs', 'replace')[-2500:]); return None, ''
    r = subprocess.run([exe], capture_output=True, text=True)
    return r.returncode, r.stdout
# all variants are built and run at the same time (each in its own folder), then judged in order; the test pool's own limit stays: at most 4 compilers
import concurrent.futures as F
with F.ThreadPoolExecutor(min(4, os.cpu_count() or 1)) as pool:
    jobs = {p: pool.submit(build_and_run, p, ('/FIwindows.h',) if p == 99 else ()) for p in (0, 99, *PLANTS)}   # 99: no plant has this number
    done = {p: j.result() for p, j in jobs.items()}
code, text = done[0]; print(text.strip())
if code != 0: sys.exit('night_light: FAILED' if code is not None else 'night_light: build failed')
code, text = done[99]
if code is None: sys.exit('night_light: does not build with windows.h included first')
print('night_light: builds and passes with windows.h included first' if code == 0 else 'night_light: FAILED with windows.h')
if code != 0: sys.exit(1)
for plant, what in PLANTS.items():
    code, text = done[plant]
    if code == 0 or code is None: print(text.strip()); sys.exit('night_light: plant %d (%s) was NOT caught' % (plant, what))
    print('night_light: plant %d (%s) caught (%d checks failed)' % (plant, what, text.count('FAIL ')))
print('night_light: OK, %d/%d plants caught' % (len(PLANTS), len(PLANTS)))
