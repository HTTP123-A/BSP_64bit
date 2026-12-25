# run.py - builds and runs the offline test of torpedo wakes and torpedo detection (own/weapons/torpedo_sight.h, [realism] torpedo_wake /
# torpedo_detect). No game, no install. Linux: the same file with g++.
#   python -B src/x64/clean/tests/torpedo_sight/run.py            the test (exit 0 = all hold) and the table of detection ranges
#   python -B src/x64/clean/tests/torpedo_sight/run.py --plant    the test, then every plant must fail (player.py runs this form)
import os, subprocess, sys
HERE = os.path.dirname(os.path.abspath(__file__)); C = os.path.dirname(os.path.dirname(HERE)); REPO = os.path.dirname(os.path.dirname(os.path.dirname(C)))
WINDOWS = os.name == 'nt'
if WINDOWS: sys.path.insert(0, os.path.join(REPO, 'tools', 'build')); import toolchain
PLANTS = ['one_drive', 'no_night', 'no_storm', 'see_all', 'no_latch',                 # every torpedo steam, night ignored, the storm ignored, every ship sees all, no tracking
          'stop_every_frame', 'never_stop']                               # the strips of a wake: all stopped in every frame (the crash of 24.12), none
OWN = 'src/x64/clean/own/'
# the places that run the rules (game code, not in the test): each must still call them
SITES = [(OWN + 'weapons/parts/devices.cpp', ['torpedo_sight::report(torpedo, torpedo->flight.side,', 'if (!torpedo_sight::keepsTrail(drive, torpedo->swimSeconds))',
                                                   'torpedo_sight::leaveNoTrail(place, effect->running.count,', 'worldOf(torpedo).place.y) leaveNoTrail(wake);']),
         (OWN + 'weapons/racks/launch.cpp', ['torpedo_sight::rememberClass(cls, id);']),
         (OWN + 'ai/ship_avoidance.cpp', ['if (::torpedo_sight::knownTo(b.ship->side, &shot) == ::torpedo_sight::Known::kUnknown) continue;']),
         (OWN + 'weapons/missiles/missile_map.cpp', ['torpedo_sight::shownTo(side, seen,', 'withTorpedoes(views, missilesInFlight(views']),
         (OWN + 'weapons/torpedo_sight.cpp', ['judge(observers, n, lightNow(), now, &told);', 'if (day_clock::now(clock)) l = lightOf(clock);', 'wrap_fn(::game::exe::fn::fx::updateInMission, &wrapped)']),
         ('src/x64/clean/replace.cpp', ['    torpedo_sight_install();'])]
def sites(read):
    return ['%s: lost "%s"' % (f, w) for f, want in SITES for w in want if w not in (read(f) or '')]
def main():
    out = os.path.join(C, 'obj', 't', 'torpedo_sight'); os.makedirs(out, exist_ok=True)
    exe = os.path.join(out, 'torpedo_sight_test.exe')
    source = os.path.join(HERE, 'torpedo_sight_test.cpp')
    if WINDOWS: cmd = [toolchain.tool('cl.exe'), '/nologo', '/std:c++20', '/EHsc', '/O1', '/W4', '/WX', '/Fo' + out + '\\', '/Fe' + exe, source]
    else: cmd = ['g++', '-std=c++20', '-O1', '-ffp-contract=off', '-Wall', '-Wno-unknown-pragmas', '-pthread', '-o', exe, source]
    r = subprocess.run(cmd, env=toolchain.env() if WINDOWS else None, capture_output=True)
    if r.returncode: print((r.stdout + r.stderr).decode('mbcs' if WINDOWS else 'utf-8', 'replace')[-3000:]); return 1
    read = lambda f: open(os.path.join(REPO, f), encoding='utf-8').read() if os.path.exists(os.path.join(REPO, f)) else None
    wrong = sites(read)
    if wrong: print('FAIL torpedo_sight sites:\n  ' + '\n  '.join(wrong)); return 1
    if '--plant' in sys.argv and not sites(lambda f: (read(f) or '').replace('::torpedo_sight::knownTo(', '::torpedo_sight::knownToX(') if f.endswith('ship_avoidance.cpp') else read(f)):
        print('FAIL: site plant not caught'); return 1
    r = subprocess.run([exe], capture_output=True, text=True); print(r.stdout.strip())
    if r.returncode or '--plant' not in sys.argv: return r.returncode
    missed = []
    for p in PLANTS:
        q = subprocess.run([exe, p], capture_output=True, text=True)
        if q.returncode != 1: missed.append(p)
        print('plant %-10s -> %s' % (p, 'caught' if q.returncode == 1 else 'NOT CAUGHT (exit %d)' % q.returncode))
    if missed: print('FAIL: plants not caught: ' + ' '.join(missed)); return 1
    print('torpedo_sight: %d plants caught' % len(PLANTS)); return 0
if __name__ == '__main__':
    sys.exit(main())
