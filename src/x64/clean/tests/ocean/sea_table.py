# sea_table.py - builds and runs sea_table_test.cpp three times on sea_table.tsv: as it is (must pass) and with the plants /DSEA_TABLE_PLANT=1 and 2 (must fail).
#   python -B src/x64/clean/tests/ocean/sea_table.py   (the table is made by tools/sea/sea_table.py; no game, no install)
import ctypes, os, subprocess, sys
ctypes.windll.kernel32.SetErrorMode(3)                                    # no error boxes from the child programs
HERE = os.path.dirname(os.path.abspath(__file__)); C = os.path.dirname(os.path.dirname(HERE)); REPO = os.path.dirname(os.path.dirname(os.path.dirname(C)))
sys.path.insert(0, os.path.join(REPO, 'tools', 'build')); import toolchain
TABLE = os.path.join(HERE, 'sea_table.tsv')
def build_and_run(plant):
    out = os.path.join(C, 'obj', 't', 'sea_table_%d' % plant); os.makedirs(out, exist_ok=True); exe = os.path.join(out, 'sea_table_test.exe')
    r = subprocess.run([toolchain.tool('cl.exe'), '/nologo', '/O2', '/std:c++20', '/EHsc', '/fp:precise', '/W3', '/DSEA_TABLE_PLANT=%d' % plant, '/Fo' + out + '\\', '/Fe' + exe,
                        os.path.join(HERE, 'sea_table_test.cpp')], env=toolchain.env(), capture_output=True, cwd=out)
    if r.returncode: print(r.stdout.decode('mbcs', 'replace')[-2500:]); return None, ''
    r = subprocess.run([exe, TABLE], capture_output=True, text=True)
    return r.returncode, r.stdout
code, text = build_and_run(0); print(text.strip())
if code is None: sys.exit('sea_table: build failed')
missed = []
for n, what in ((1, 'amplitude x3 after the match'), (2, 'the ships move by F1 whatever the picture shows')):   # always, so a plant is seen even when the table fails
    plant, planted = build_and_run(n)
    caught = plant not in (0, None)
    print('sea_table: plant %d (%s) %s (%d checks failed, %d of them on the made-up seas)' % (n, what, 'caught' if caught else 'NOT caught', planted.count('FAIL '), planted.count('FAIL made-up')))
    if not caught: print(planted.strip()); missed.append('the plant %d (%s) was NOT caught' % (n, what))
if code != 0: sys.exit('sea_table: FAILED')
if missed: sys.exit('sea_table: ' + ', '.join(missed))
