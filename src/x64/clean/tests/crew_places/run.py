# run.py - builds and runs the offline test of own/ships/crew_places.h (the men at the guns, the walkers). No game, no install. Windows (cl) and Linux (g++).
#   python -B src/x64/clean/tests/crew_places/run.py            the test (exit 0 = all hold)
#   python -B src/x64/clean/tests/crew_places/run.py --plant    the test, then each planted fault 1..9 of crew_places.h must fail, and each site plant
import os, subprocess, sys
HERE = os.path.dirname(os.path.abspath(__file__)); C = os.path.dirname(os.path.dirname(HERE)); REPO = os.path.dirname(os.path.dirname(os.path.dirname(C)))
sys.path.insert(0, os.path.join(REPO, 'tools', 'build'))
PLANTS = {1: 'men before the barrels', 2: 'men where no place is free', 3: 'men under water', 4: 'men on a capsized ship', 5: 'walkers stay out at the alarm', 8: 'men 1.2 m over the deck', 9: 'a new figure taken for the old one'}
# 6 and 7 are kept by the game side: the text of deck_crew.cpp that does it (and judged in flights: [crew] plant)
F = 'src/x64/clean/own/ships/deck_crew.cpp'
SITES = {6: 'if (!crew_places::tuning().classUniform) plan.japan = !plan.japan;', 7: '(mountAlive(gun) || !crew_places::tuning().mountGone);',
         'uniform': 'plan.japan = places ? places->japan : at<s32>(ship + kSide) == 1;', 'ring': 'crew_places::stepRing(g.rings[j], plan.places->mounts[m.place], gunYaw(gun), m.men, dt);',
         'walk': 'crew_places::step(g.walkers[j], plan.walks[j].length, alert, dt,', 'dry': 'if (!crew_places::canStand(foot, up)) { g.dryFrom[i] = t + kWashedS; return false; }',
         'all': 'if (wanted(g, plan, i, s, age) && canBeThere(g, plan, frame, cls, i, up, sinking, t))', 'own': 'if (places) { plan.places = places; rightOwnPosts(plan, cls); }',
         'fresh': 'const bool fresh = !isPut(man, figure);', 'new': '!isPut(g.men[i], figure)) moveMan(g, plan, i, figure, t);',
         'cap': 'g_cap.tell(ship, ofTier, t, g_ranker, settings().figuresMost);'}


def lost(text): return [str(k) for k, w in SITES.items() if w not in text]


def main():
    out = os.path.join(C, 'obj', 't', 'crew_places'); os.makedirs(out, exist_ok=True); src = os.path.join(HERE, 'crew_places_test.cpp')
    exe = os.path.join(out, 'crew_places_test.exe')
    if os.name == 'nt':
        import toolchain
        r = subprocess.run([toolchain.tool('cl.exe'), '/nologo', '/std:c++20', '/EHsc', '/O2', '/W4', '/WX', '/Fo' + out + '\\', '/Fe' + exe, src], env=toolchain.env(), capture_output=True)
    else: r = subprocess.run(['g++', '-std=c++20', '-O2', '-Wall', '-Wextra', '-Werror', '-o', exe, src], capture_output=True)
    if r.returncode: print((r.stdout + r.stderr).decode('utf-8', 'replace')[-3000:]); return 1
    path = os.path.join(REPO, F)
    if os.path.exists(path) or os.name == 'nt':
        text = open(path, encoding='utf-8').read(); gone = lost(text)
        if gone: print('FAIL crew_places sites lost in %s: %s' % (F, ' '.join(gone))); return 1
        if '--plant' in sys.argv and any(not lost(text.replace(w, '')) for w in SITES.values()): print('FAIL: a site plant was not caught'); return 1
    r = subprocess.run([exe], capture_output=True, text=True); print(r.stdout.strip())
    if r.returncode or '--plant' not in sys.argv: return r.returncode
    missed = 0
    for n, what in PLANTS.items():
        q = subprocess.run([exe, str(n)], capture_output=True, text=True); missed += q.returncode != 1
        print('plant %d %-32s -> %s' % (n, what, 'caught' if q.returncode == 1 else 'NOT CAUGHT (exit %d)' % q.returncode))
    print('FAIL: %d plants not caught' % missed if missed else 'crew_places: %d plants caught, %d site plants' % (len(PLANTS), len(SITES)))
    return 1 if missed else 0


if __name__ == '__main__': sys.exit(main())
