# run.py - builds and runs the offline test of the helm law's rudder (own/ai/helm_math.h, branch helm2): the logged weak rudder of the
# game's band with the realism turn data, simulated 45 / 90 / 180 degree turns of ten classes with their real rudder, the law of train 4 (goes too far), the far-goal weight.
#   python -B src/x64/clean/tests/helm_turn/run.py            the test (exit 0 = all hold)
#   python -B src/x64/clean/tests/helm_turn/run.py --plant    the test, then every plant must fail
import concurrent.futures, os, subprocess, sys
HERE = os.path.dirname(os.path.abspath(__file__)); C = os.path.dirname(os.path.dirname(HERE)); REPO = os.path.dirname(os.path.dirname(os.path.dirname(C)))
PLANTS = ['classic', 'quarter', 'wide', 'old', 'blind', 'jump', 'weight', 'noclear', 'endless', 'noback', 'box', 'slow', 'creeps', 'wrongway', 'coarse', 'spawnland']
# what the sources must say, and what must not come back. (file, text, must it be there); the plant puts the fault in
LAW = 'src/x64/clean/own/ai/helm_law.cpp'
DRIVE = 'src/x64/clean/own/ai/ship_drive.cpp'
LIVE = '::weapons::director::shipSettingsOf(director).avoidsLand'
SITES = [(LAW, LIVE, True),                                                  # the look ahead asks the live setting
         (LAW, '[0x242]', False), (LAW, '[578]', False), (LAW, 'oldAvoidsLand', False),           # the dead byte of the Director (0 for every ship: the look ahead was off)
         (LAW, 'mover{place.x, place.y, heading, speed, yaw, halfOf(ship), ship->beam * 0.5f}', True),                   # ship->halfLength is the whole length
         (LAW, 'boxesTouch(navigation->place, along, halfOf(ship) * 0.95f', True),
         (LAW, 'static std::unordered_map<', False),                                      # maps that end before the workers do: a stop at QUIT
         (LAW, 'ship->classId == kLandingShip || isBelow(ship)', True),          # landing ships reach the beach
         (LAW, 'return math::freeWay(arcShipOf(navigation', True),                     # the arc that is tested here
         (DRIVE, 'if (gear != kAstern) helm::lookAhead(', True)]             # all that moves ahead, boats on an attack run (goesAhead 0) too
SITE_PLANTS = {'old_byte': (LIVE + ' != 0', 'reinterpret_cast<const u8*>(director)[0x242] != 0'),
               'long_hull': ('yaw, halfOf(ship), ship->beam', 'yaw, ship->halfLength, ship->beam'), 'long_hit': ('along, halfOf(ship) * 0.95f', 'along, ship->halfLength * 0.95f'),
               'no_beach': ('ship->classId == kLandingShip || isBelow(ship)', 'isBelow(ship)'),
               'dying_map': ('static auto& m = *new std::unordered_map<u16, Course>;', 'static std::unordered_map<u16, Course> m;'),
               'own_arc': ('return math::freeWay(arcShipOf(navigation', 'return coarseWay(arcShipOf(navigation'), 'means_ahead': ('if (gear != kAstern) helm', 'if (gear == kAhead && goesAhead) helm')}
def sites(read):
    return ['%s: %s "%s"' % (f, 'lost' if want else 'has again', text) for f, text, want in SITES if (text in read(f)) != want]
def source(f):
    with open(os.path.join(REPO, f), encoding='utf-8') as file: return file.read()
def build(out):
    src = os.path.join(HERE, 'helm_turn_test.cpp')
    if os.name == 'nt':
        sys.path.insert(0, os.path.join(REPO, 'tools', 'build')); import toolchain
        exe = os.path.join(out, 'helm_turn_test.exe')
        r = subprocess.run([toolchain.tool('cl.exe'), '/nologo', '/std:c++17', '/EHsc', '/O2', '/W4', '/WX', '/Fo' + out + '\\', '/Fe' + exe, src],
                           env=toolchain.env(), capture_output=True)
        out_text = r.stdout.decode('mbcs', 'replace')
    else:
        exe = os.path.join(out, 'helm_turn_test')
        r = subprocess.run(['g++', '-std=c++17', '-O2', '-Wall', '-Wextra', '-Werror', '-o', exe, src], capture_output=True, text=True)
        out_text = r.stdout + r.stderr
    if r.returncode: print(out_text[-3000:]); return None
    return exe
def main():
    wrong = sites(source)
    if wrong: print('FAIL helm sites:\n  ' + '\n  '.join(wrong)); return 1
    out = os.path.join(C, 'obj', 't', 'helm_turn'); os.makedirs(out, exist_ok=True)
    exe = build(out)
    if not exe: return 1
    r = subprocess.run([exe], capture_output=True, text=True); print(r.stdout.strip())
    if r.returncode or '--plant' not in sys.argv: return r.returncode
    missed = []
    with concurrent.futures.ThreadPoolExecutor(4) as pool: runs = list(pool.map(lambda p: subprocess.run([exe, p], capture_output=True, text=True), PLANTS))
    for p, q in zip(PLANTS, runs):
        if q.returncode != 1: missed.append(p)
        print('plant %-8s -> %s' % (p, 'caught' if q.returncode == 1 else 'NOT CAUGHT (exit %d)' % q.returncode))
    for p, (good, bad) in SITE_PLANTS.items():
        seen = any(good in source(f) for f in (LAW, DRIVE)) and bool(sites(lambda f: source(f).replace(good, bad)))
        if not seen: missed.append(p)
        print('plant %-8s -> %s' % (p, 'caught' if seen else 'NOT CAUGHT'))
    if missed: print('FAIL: plants not caught: ' + ' '.join(missed)); return 1
    print('helm_turn: %d plants caught' % (len(PLANTS) + len(SITE_PLANTS))); return 0
if __name__ == '__main__':
    sys.exit(main())
