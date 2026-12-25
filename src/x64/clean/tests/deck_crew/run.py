# run.py - builds and runs the offline test of [crew] deck (own/ships/deck_crew.h): peace, battle stations, stand-down, cull, caps, cost.
# No game, no install.
#   python -B src/x64/clean/tests/deck_crew/run.py            the test (exit 0 = all hold)
#   python -B src/x64/clean/tests/deck_crew/run.py --plant    the test, then every plant must fail
import os, subprocess, sys
HERE = os.path.dirname(os.path.abspath(__file__)); C = os.path.dirname(os.path.dirname(HERE)); REPO = os.path.dirname(os.path.dirname(os.path.dirname(C)))
sys.path.insert(0, os.path.join(REPO, 'tools', 'build'))
PLANTS = ['stay_outside', 'officers_leave', 'no_gun_crew', 'no_cull', 'no_cap', 'no_standdown', 'no_hurry', 'not_sparse',
          'crew_too_many', 'no_gun_trim', 'no_figure_cap', 'dead_mount_crew', 'runtime_posts', 'full_peace', 'clock_only']
OWN = 'src/x64/clean/own/'
# the places that run the rules (game code, not in the test): each must still call them
SITES = [(OWN + 'ships/deck_crew.cpp', ['wrap_fn(::game::exe::fn::scene::ShipIdleActors_Tick, &postsTick)', 'wrap_fn(::game::exe::fn::other::BSP_unit_path_in_view_00480c60, &pathInView)',
                                        'postShown(settings(), g.kinds[i], s.watch.alert, age,', 'walk = walkers(settings(), s.watch.alert, ageOf(s.watch, t), rank);',
                                        'return shipShown(settings(), d, g_ranker.rankOf(ship));',
                                        'wrap_fn(::game::exe::fn::other::BSP_UnitTraffic_Create, &trafficCreate)', 'wrap_fn(::game::exe::fn::ship::init, &shipSetUp)', 'if (recordCount(cls) != 0 || at<u32>(cls + kPathsOfClass + 4) != at<u32>(cls + kPathsOfClass + 8)) return;', '::game::call(::game::exe::fn::other::BSP_UnitTraffic_Create, traffic, {ship});', 'g_frames.tick(ship, t);', 'if (!gun_crew::atLoad(t, wall, g_ticked, gs)) {',
                                        'gun_crew::trim(men, mounts, std::min(room, kMostPosts - plan.native - fireTeams - static_cast<int>(plan.walks.size())));',
                                        'const bool there = gun != 0 && at<u32>(gun + kGunUnit) == g.gunUnit[i] && (mountAlive(gun)', 'return gun_crew::postShown(gun_crew::settings(), there, alert,']),
         ('src/x64/clean/replace.cpp', ['    deck_crew_install();']),
         ('src/x64/k3/exclude.txt', ['00822C20', '004A6830']),                       # wrapped: the direct calls must not go past the wraps
         ('src/x64/clean/modules.json', ['"ship_deckcrew": {"own": "ships/deck_crew.cpp"']),
         ('config/game/bsp_ultra.ini', ['[crew]', 'deck=1', 'gun_crews=1', 'walkers=1', 'figures_most=', 'trace=0', 'plant=0'])]
def sites(read):
    return ['%s: lost "%s"' % (f, w) for f, want in SITES for w in want if w not in (read(f) or '')]
def main():
    out = os.path.join(C, 'obj', 't', 'deck_crew'); os.makedirs(out, exist_ok=True)
    exe = os.path.join(out, 'deck_crew_test.exe'); src = os.path.join(HERE, 'deck_crew_test.cpp')
    if os.name == 'nt':
        import toolchain
        r = subprocess.run([toolchain.tool('cl.exe'), '/nologo', '/std:c++20', '/EHsc', '/O1', '/W4', '/WX', '/Fo' + out + '\\', '/Fe' + exe, src], env=toolchain.env(), capture_output=True)
    else: r = subprocess.run(['g++', '-std=c++20', '-O1', '-Wall', '-Wextra', '-Werror', '-o', exe, src], capture_output=True)
    if r.returncode: print((r.stdout + r.stderr).decode('utf-8', 'replace')[-3000:]); return 1
    read = lambda f: open(os.path.join(REPO, f), encoding='utf-8').read() if os.path.exists(os.path.join(REPO, f)) else None
    wrong = sites(read)
    if wrong: print('FAIL deck_crew sites:\n  ' + '\n  '.join(wrong)); return 1
    if '--plant' in sys.argv and not sites(lambda f: (read(f) or '').replace('    deck_crew_install();', '') if f.endswith('replace.cpp') else read(f)):
        print('FAIL: site plant not caught'); return 1
    r = subprocess.run([exe], capture_output=True, text=True, cwd=HERE); print(r.stdout.strip())
    if r.returncode or '--plant' not in sys.argv: return r.returncode
    missed = []
    for p in PLANTS:
        q = subprocess.run([exe, p], capture_output=True, text=True, cwd=HERE)
        if q.returncode != 1: missed.append(p)
        print('plant %-14s -> %s' % (p, 'caught' if q.returncode == 1 else 'NOT CAUGHT (exit %d)' % q.returncode))
    if missed: print('FAIL: plants not caught: ' + ' '.join(missed)); return 1
    print('deck_crew: %d plants caught (+1 site plant)' % len(PLANTS)); return 0
if __name__ == '__main__':
    sys.exit(main())
