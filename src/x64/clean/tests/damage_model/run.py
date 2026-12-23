# run.py - builds and runs the offline test of the damage model (own/ships/damage_model.h) on the cross-check rows of the Python simulator
# (cases.tsv = MOD/docs/proposals/scale_ranges/damage_sim.py --cases; write it again when a number of the model changes). No game, no install.
#   python -B src/x64/clean/tests/damage_model/run.py            the test (exit 0 = all hold)
#   python -B src/x64/clean/tests/damage_model/run.py --plant    the test, then every plant must fail (player.py runs this form)
import os, subprocess, sys
HERE = os.path.dirname(os.path.abspath(__file__)); C = os.path.dirname(os.path.dirname(HERE)); REPO = os.path.dirname(os.path.dirname(os.path.dirname(C)))
sys.path.insert(0, os.path.join(REPO, 'tools', 'build')); import toolchain
PLANTS = ['no_arming', 'no_ricochet', 'he_full', 'magazine_mild', 'rule_thin', 'no_drag', 'no_obliquity', 'ends_lost', 'deck_flat',
          'parts_shifted', 'scale_all', 'rolls_fixed', 'rows_shifted', 'rows_ignored',
          'torpedo_flat', 'leak_flat', 'fuel_cold', 'zones_off', 'id_offset', 'registry_blind', 'barbette_mild',
          'flash_off', 'mount_thick', 'fire_uncapped', 'worth_flat', 'ai_margin_off', 'magazine_any', 'mounts_shifted', 'mount_rows_off', 'warhead_flat', 'warheads_shifted']
def main():
    out = os.path.join(C, 'obj', 't', 'damage_model'); os.makedirs(out, exist_ok=True)
    exe = os.path.join(out, 'damage_model_test.exe')
    flags = ['/nologo', '/std:c++20', '/EHsc', '/O1', '/W4', '/WX']
    r = subprocess.run([toolchain.tool('cl.exe')] + flags + ['/Fo' + out + '\\', '/Fe' + exe, os.path.join(HERE, 'damage_model_test.cpp')],
                       env=toolchain.env(), capture_output=True)
    if r.returncode: print(r.stdout.decode('mbcs', 'replace')[-3000:]); return 1
    cases = os.path.join(HERE, 'cases.tsv')
    r = subprocess.run([exe, cases], capture_output=True, text=True); print(r.stdout.strip())
    if r.returncode or '--plant' not in sys.argv: return r.returncode
    missed = []
    for p in PLANTS:
        q = subprocess.run([exe, cases, p], capture_output=True, text=True)
        if q.returncode != 1: missed.append(p)
        print('plant %-14s -> %s' % (p, 'caught' if q.returncode == 1 else 'NOT CAUGHT (exit %d)' % q.returncode))
    if missed: print('FAIL: plants not caught: ' + ' '.join(missed)); return 1
    print('damage_model: %d plants caught' % len(PLANTS)); return 0
if __name__ == '__main__':
    sys.exit(main())
