# run.py - builds and runs the offline test of [sinking] physics=1 (own/ships/sinking.h): list to the flooded side, monotone, no capsize from
# a small flood, counter-flooding, fates (Yamato, Musashi, Fletcher), speed, sane numbers, cost. No game, no install.
#   python -B src/x64/clean/tests/sinking/run.py            the test (exit 0 = all hold)
#   python -B src/x64/clean/tests/sinking/run.py --plant    the test, then every plant must fail (player.py runs this form)
import os, subprocess, sys
HERE = os.path.dirname(os.path.abspath(__file__)); C = os.path.dirname(os.path.dirname(HERE)); REPO = os.path.dirname(os.path.dirname(os.path.dirname(C)))
sys.path.insert(0, os.path.join(REPO, 'tools', 'build')); import toolchain
PLANTS = ['flip_side', 'no_monotone', 'small_capsize', 'same_side', 'no_room_cap', 'fate_wrong_side', 'speed_gain', 'bad_scale', 'slow', 'even_uses_now', 'no_stand']
# sides negated, free surface also on the heeling arm, leastShare 0 + ratio 0, counter-flood into the heavy side, room ignored,
# capsize to the high side, water speeds a ship up, NaN trimScale, a 200 x dearer step
OWN = 'src/x64/clean/own/'
SITES = [(OWN + 'ships/hydro.h', ['#include "sinking.h"']),
         (OWN + 'ships/hydro.cpp', ['if (!inWater.hasFlood) torque += controller->floodTorque;', 'sinking::damageControl(', 'sinking::fateOf(', 'sinking::poseOf(isDead, state.fate, state.now, state.atDeath', 'wanted *= sinkingSpeedFactor(controller, ship)']),
         (OWN + 'ships/heel.cpp', ['ultra::IniInt("sinking", "physics", 0)', 'state.seaPitch.angle + state.floodTrim', 'sinking::standShare(sinking::fullRollOf(axes.right.y, axes.up.y), commandedAll)']),
         ('config/game/bsp_ultra.ini', ['[sinking]'])]
def sites(read):
    return ['%s: lost "%s"' % (f, w) for f, want in SITES for w in want if w not in (read(f) or '')]
def main():
    out = os.path.join(C, 'obj', 't', 'sinking'); os.makedirs(out, exist_ok=True)
    exe = os.path.join(out, 'sinking_test.exe')
    flags = ['/nologo', '/std:c++20', '/EHsc', '/O1', '/W4', '/WX']
    r = subprocess.run([toolchain.tool('cl.exe')] + flags + ['/Fo' + out + '\\', '/Fe' + exe, os.path.join(HERE, 'sinking_test.cpp')],
                       env=toolchain.env(), capture_output=True)
    if r.returncode: print(r.stdout.decode('mbcs', 'replace')[-3000:]); return 1
    read = lambda f: open(os.path.join(REPO, f), encoding='utf-8', errors='replace').read() if os.path.exists(os.path.join(REPO, f)) else None
    wrong = sites(read)                                                      # reported, the test still runs; the result fails at the end
    if wrong: print('FAIL sinking sites:\n  ' + '\n  '.join(wrong))
    r = subprocess.run([exe], capture_output=True, text=True, cwd=HERE); print(r.stdout.strip())
    if r.returncode: return r.returncode
    if '--plant' in sys.argv:
        missed = []
        for p in PLANTS:
            q = subprocess.run([exe, p], capture_output=True, text=True, cwd=HERE)
            if q.returncode != 1: missed.append(p)
            caught = [l.split(':')[0][5:] for l in q.stdout.splitlines() if l.startswith('FAIL ')]
            print('plant %-16s -> %s' % (p, 'caught by ' + ', '.join(caught) if q.returncode == 1 else 'NOT CAUGHT (exit %d)' % q.returncode))
        if missed: print('FAIL: plants not caught: ' + ' '.join(missed)); return 1
        print('sinking: %d plants caught' % len(PLANTS))
    return 1 if wrong else 0
if __name__ == '__main__':
    sys.exit(main())
