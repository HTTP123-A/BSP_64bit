# aa_rules.py - builds and runs aa_rules_test.cpp: as it is (must pass) and with each plant /DAA_PLANT=1..4 (each must fail). No game, no install.
#   python -B src/x64/clean/tests/weapons/aa_rules.py
# Plants: 1 every AA round draws its tracer, 2 no cap on guns per plane, 3 a merged round without k times the damage, 4 a CIWS by distance alone.
import os, subprocess, sys
HERE = os.path.dirname(os.path.abspath(__file__)); C = os.path.dirname(os.path.dirname(HERE)); REPO = os.path.dirname(os.path.dirname(os.path.dirname(C)))
sys.path.insert(0, os.path.join(REPO, 'tools', 'build')); import toolchain
PLANTS = {1: 'visuals: every round a tracer', 2: 'spread: no cap', 3: 'merge: no k-fold damage', 4: 'ciws: nearest first'}
def build_and_run(plant):
    out = os.path.join(C, 'obj', 't', 'aa_rules_%d' % plant); os.makedirs(out, exist_ok=True); exe = os.path.join(out, 'aa_rules_test.exe')
    r = subprocess.run([toolchain.tool('cl.exe'), '/nologo', '/O2', '/std:c++20', '/EHsc', '/fp:precise', '/W3', '/DAA_PLANT=%d' % plant, '/Fo' + out + '\\', '/Fe' + exe,
                        os.path.join(HERE, 'aa_rules_test.cpp')], env=toolchain.env(), capture_output=True, cwd=out)
    if r.returncode: print(r.stdout.decode('mbcs', 'replace')[-2500:]); return None, ''
    r = subprocess.run([exe], capture_output=True, text=True)
    return r.returncode, r.stdout
code, text = build_and_run(0); print(text.strip())
if code != 0: sys.exit('aa_rules: FAILED' if code is not None else 'aa_rules: build failed')
for plant, what in PLANTS.items():
    code, text = build_and_run(plant)
    if code == 0 or code is None: print(text.strip()); sys.exit('aa_rules: plant %d (%s) was NOT caught' % (plant, what))
    print('aa_rules: plant %d (%s) caught (%d checks failed)' % (plant, what, text.count('FAIL ')))
