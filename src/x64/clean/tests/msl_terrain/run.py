# run.py - builds and runs the offline test of the missiles' terrain following (src/shared/msl_terrain.h, msl_core.h GuideStep) on the island of
# the Palawan passage scene (palawan.grid / palawan_shots.tsv = make_fixture.py). No game, no install.
#   python -B src/x64/clean/tests/msl_terrain/run.py            the test (exit 0 = all hold)
#   python -B src/x64/clean/tests/msl_terrain/run.py --plant    the test, then every plant must fail
import os, shutil, subprocess, sys
HERE = os.path.dirname(os.path.abspath(__file__)); C = os.path.dirname(os.path.dirname(HERE)); REPO = os.path.dirname(os.path.dirname(os.path.dirname(C)))
sys.path.insert(0, os.path.join(REPO, 'tools', 'build')); import toolchain
# the same with a fault written into a copy of msl_terrain.h: (name, text, fault)
HEADER_PLANTS = [
    ('sam_never_climbs', 'if (slope > need) need = slope, blocked = true;', ''),
    ('coarse_look', 'return s + (s < 300 ? step / 4 : s < 1000 ? step / 2 : step);', 'return s + step;'),
    ('no_lead', 'return speed * kNoseUpSeconds;', 'return speed * 0;'),
    ('hill_costs_nothing', 'return length <= reach || straight > reach;', 'return true;'),
]
PLANTS = ['terrain_off', 'short_look', 'clearance_zero', 'blind', 'flat_climb', 'gate_open', 'sam_straight']
def main():
    out = os.path.join(C, 'obj', 't', 'msl_terrain'); os.makedirs(out, exist_ok=True)
    exe = os.path.join(out, 'msl_terrain_test.exe')
    flags = ['/nologo', '/std:c++20', '/EHsc', '/O1', '/W4', '/WX']
    r = subprocess.run([toolchain.tool('cl.exe')] + flags + ['/Fo' + out + '\\', '/Fe' + exe, os.path.join(HERE, 'msl_terrain_test.cpp')],
                       env=toolchain.env(), capture_output=True)
    if r.returncode: print(r.stdout.decode('mbcs', 'replace')[-3000:]); return 1
    r = subprocess.run([exe, HERE], capture_output=True, text=True); print(r.stdout.strip())
    if r.returncode or '--plant' not in sys.argv: return r.returncode
    missed = []
    for p in PLANTS:
        q = subprocess.run([exe, HERE, p], capture_output=True, text=True)
        if q.returncode != 1: missed.append(p)
        print('plant %-14s -> %s' % (p, 'caught' if q.returncode == 1 else 'NOT CAUGHT (exit %d)' % q.returncode))
    top = os.path.join(out, 'planted'); clean = os.path.join(top, 'src', 'x64', 'clean', 'tests')
    for name, text, fault in HEADER_PLANTS:
        shutil.rmtree(top, ignore_errors=True)
        shutil.copytree(os.path.join(REPO, 'src', 'shared'), os.path.join(top, 'src', 'shared'), ignore=lambda d, names: [n for n in names if not n.startswith('msl_') or not n.endswith('.h')])
        shutil.copytree(HERE, os.path.join(clean, 'msl_terrain')); shutil.copy(os.path.join(C, 'tests', 'test_plant.h'), clean)
        f = os.path.join(top, 'src', 'shared', 'msl_terrain.h'); s = open(f, encoding='utf-8').read(); assert s.count(text) == 1, name
        open(f, 'w', encoding='utf-8').write(s.replace(text, fault))
        r = subprocess.run([toolchain.tool('cl.exe')] + flags + ['/wd4189', '/wd4100', '/Fo' + top + '\\', '/Fe' + os.path.join(top, 'planted.exe'), os.path.join(clean, 'msl_terrain', 'msl_terrain_test.cpp')],
                           env=toolchain.env(), capture_output=True)
        q = subprocess.run([os.path.join(top, 'planted.exe'), HERE], capture_output=True, text=True) if r.returncode == 0 else r
        caught = r.returncode == 0 and q.returncode == 1
        if not caught: missed.append(name)
        print('plant %-14s -> %s' % (name, 'caught: ' + next(l for l in q.stdout.splitlines() if l.startswith('FAIL'))[:110] if caught else 'NOT CAUGHT ' + str(r.stdout)[-600:]))
    shutil.rmtree(top, ignore_errors=True)
    if missed: print('FAIL: plants not caught: ' + ' '.join(missed)); return 1
    print('msl_terrain: %d plants caught' % (len(PLANTS) + len(HEADER_PLANTS))); return 0
if __name__ == '__main__':
    sys.exit(main())
