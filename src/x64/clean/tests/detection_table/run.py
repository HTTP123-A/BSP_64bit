# run.py - who sees whom, end to end: grid.tsv (ship pair x hour x rain x date x size x eye / radar) with metres worked out by hand from the rules, against
# everything that answers the question: the sensor pass, the map rings, the captain's hold, the torpedo lookouts, the fire by radar. No game, no install.
#   python -B src/x64/clean/tests/detection_table/run.py            the grid, keys on and off
#   python -B src/x64/clean/tests/detection_table/run.py --plant    the same, then each fault below must fail (player.py runs this)
#   python -B src/x64/clean/tests/detection_table/run.py --cost     ns for a pair, rules on and off
# Linux: the same file with g++ (python3).
import os, re, shutil, subprocess, sys
HERE = os.path.dirname(os.path.abspath(__file__)); C = os.path.dirname(os.path.dirname(HERE)); REPO = os.path.dirname(os.path.dirname(os.path.dirname(C)))
SENSOR = REPO + '/src/game/units/sensor/'
OWN = ['ships/detection.cpp', 'ships/radar_date.cpp']; HEADERS = ['weapons/realism.h', 'weapons/torpedo_sight.h', 'ships/radar_date.h', 'ships/radar_contact.h']
R, W, DET, DATE = 'weapons/realism.h', 'weapons/torpedo_sight.h', 'ships/detection.cpp', 'ships/radar_date.h'
PLANTS = [('dark and rain multiplied', R, 'return share < cut ? share / cut : 1.0f;', 'return share;'),
          ('the rain is forgotten by the captain', R, 'return sane(c.sensorCut) * sensorRangeFactor(kVision, c);', 'return eyeShare(c);'),
          ('the rain is forgotten by the torpedo lookouts', W, 'cut = realism::sane(c.sensorCut);', 'cut = 1.0f;'),
          ('the rain counts twice for them', W, '(cut < share ? cut : share) / l.daylight', '(cut < share ? cut : share)'),
          ('lookouts at dusk', R, '!settings().nightLookout || !atNight(day)', '!settings().nightLookout || daylight(day) >= 1.0f'),
          ('the map has no lookouts', R, 'return radius * sensorRangeFactor(kVision, day) * lookoutFactor(observer, day);', 'return radius * sensorRangeFactor(kVision, day);'),
          ('the size of a boat at night twice', DET, 'f.vision *= realism::nightSizeFactor(p.targetClass, p.day);', 'f.vision *= realism::nightSizeFactor(p.targetClass, p.day) * realism::nightSizeFactor(p.targetClass, p.day);'),
          ('the day of the battle after the size', DET, '''        if (isTooNew(now)) now.distSq = mostSq;
        if (e->raw == realism::kVision) now.distSq *= f.vision * f.vision;
        if (e->raw == realism::kRadar) now.distSq *= f.radar * f.radar;
''', '''        if (e->raw == realism::kVision) now.distSq *= f.vision * f.vision;
        if (e->raw == realism::kRadar) now.distSq *= f.radar * f.radar;
        if (isTooNew(now)) now.distSq = mostSq;
'''),
          ('the map does not know the day', DET, 'std::min(ring, most) : ring', 'ring : ring'),
          ('a date moved', DATE, '{kUsDestroyer,   19430601, kNoLimit}', '{kUsDestroyer,   19420601, kNoLimit}'),
          ('metres for kilometres', DATE, '{kUsDestroyer,   19420101, 3100.0f}', '{kUsDestroyer,   19420101, 10000.0f}')]
def read(f): return open(f, encoding='utf-8', newline=None).read()
def write(f, t): os.makedirs(os.path.dirname(f), exist_ok=True); open(f, 'w', encoding='utf-8', newline='\n').write(t)
def build(out, plant=None):
    """a copy of the files with the rules stands before the tree on the include path, so that a plant in a header reaches every reader"""
    shutil.rmtree(out, ignore_errors=True); os.makedirs(out)
    copies = {f: read(C + '/own/' + f) for f in OWN + HEADERS}
    if plant:
        what, f, a, b = plant
        if copies[f].count(a) != 1: return None, 'the text to break is there %d times' % copies[f].count(a)
        copies[f] = copies[f].replace(a, b)
    for f, t in copies.items():
        here = f.split('/')[0]
        write(out + '/own/' + f, re.sub(r'#include "(\.\./)?((?:\w+/)?\w+\.h)"', lambda m: '#include "own/%s"' % (m[2] if m[1] else here + '/' + m[2]), t))
    for f in ('ships/detection.h', 'mission/day_clock.h', 'fx/night_light.h', 'ships/sub_realism.h', 'ships/sonar_arc.h', 'ships/mission_dates.h'):   # they include the files above by their place
        here = f.split('/')[0]
        write(out + '/own/' + f, re.sub(r'#include "(\.\./)?((?:\w+/)?\w+\.h)"', lambda m: '#include "own/%s"' % (m[2] if m[1] else here + '/' + m[2]), read(C + '/own/' + f)))
    exe = out + '/table_test.exe'; src = [HERE + '/table_test.cpp', SENSOR + 'src/sensor_eval.cpp'] + [out + '/own/' + f for f in OWN]; inc = [out, C, C + '/own/ships', SENSOR + 'include']
    if os.name == 'nt':
        sys.path.insert(0, os.path.join(REPO, 'tools', 'build')); import toolchain
        cmd = [toolchain.tool('cl.exe'), '/nologo', '/std:c++20', '/EHsc', '/O2', '/fp:precise', '/W3', '/D_CRT_SECURE_NO_WARNINGS', '/DNOMINMAX'] + ['/I' + i for i in inc] + ['/Fo' + out + '\\', '/Fe' + exe] + src; env = toolchain.env()
    else: cmd = ['g++', '-std=c++20', '-O2', '-ffp-contract=off', '-Wall', '-Wno-unknown-pragmas', '-pthread'] + ['-I' + i for i in inc] + ['-o', exe] + src; env = None
    r = subprocess.run(cmd, env=env, capture_output=True, cwd=out)
    return (exe, '') if r.returncode == 0 else (None, (r.stdout + r.stderr).decode('utf-8', 'replace')[-3000:])
def main():
    out = os.path.join(os.environ.get('DETECTION_OUT') or os.path.join(C, 'obj', 't'), 'detection_table'); grid = os.path.join(HERE, 'grid.tsv')
    exe, text = build(out)
    if not exe: print('detection_table: does not build\n' + text); return 1
    run = lambda exe, *a: subprocess.run([exe, *a], capture_output=True, text=True)
    if '--cost' in sys.argv: print(run(exe, 'cost', 'off').stdout + run(exe, 'cost', 'on').stdout); return 0
    for mode in ('off', 'on'):
        r = run(exe, grid, mode); print(r.stdout.strip())
        if r.returncode: return 1
    if '--plant' not in sys.argv: return 0
    missed = []
    for plant in PLANTS:
        exe, text = build(out + '_plant', plant)
        if not exe: missed.append(plant[0] + ' (' + text[-300:] + ')'); continue
        failed = run(exe, grid, 'on').returncode; print('plant %-46s -> %s' % (plant[0], 'caught' if failed == 1 else 'NOT CAUGHT (exit %d)' % failed))
        if failed != 1: missed.append(plant[0])
    if missed: print('FAIL: plants not caught: ' + '; '.join(missed)); return 1
    print('detection_table: %d plants caught' % len(PLANTS)); return 0
if __name__ == '__main__': sys.exit(main())
