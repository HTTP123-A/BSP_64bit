# run.py - builds and runs the offline test of own/ships/assault.h ([assault]: landing craft machine guns, losses on the run-in). No game, no install.
#   python -B src/x64/clean/tests/assault/run.py            the test (exit 0 = all hold)
#   python -B src/x64/clean/tests/assault/run.py --plant    the test, then every plant must fail
import os, subprocess, sys
HERE = os.path.dirname(os.path.abspath(__file__)); C = os.path.dirname(os.path.dirname(HERE)); REPO = os.path.dirname(os.path.dirname(os.path.dirname(C)))
sys.path.insert(0, os.path.join(REPO, 'tools', 'build')); import toolchain
PLANTS = ['q_zero', 'q_high', 'scratch_full', 'shells_scaled', 'plane_any', 'deadly_weak', 'health_blind']
def main():
    out = os.path.join(C, 'obj', 't', 'assault'); os.makedirs(out, exist_ok=True)
    exe = os.path.join(out, 'assault_test.exe')
    flags = ['/nologo', '/std:c++20', '/EHsc', '/O1', '/W4', '/WX']
    r = subprocess.run([toolchain.tool('cl.exe')] + flags + ['/Fo' + out + '\\', '/Fe' + exe, os.path.join(HERE, 'assault_test.cpp')],
                       env=toolchain.env(), capture_output=True)
    if r.returncode: print(r.stdout.decode('mbcs', 'replace')[-3000:]); return 1
    r = subprocess.run([exe], capture_output=True, text=True); print(r.stdout.strip())
    if r.returncode or '--plant' not in sys.argv: return r.returncode
    missed = []
    for p in PLANTS:
        q = subprocess.run([exe, p], capture_output=True, text=True)
        if q.returncode != 1: missed.append(p)
        print('plant %-14s -> %s' % (p, 'caught' if q.returncode == 1 else 'NOT CAUGHT (exit %d)' % q.returncode))
    if missed: print('FAIL: plants not caught: ' + ' '.join(missed)); return 1
    print('assault: %d plants caught' % len(PLANTS)); return 0
if __name__ == '__main__':
    sys.exit(main())
