# run.py - builds and runs the offline test of [crew] fire_teams (own/ships/fire_team.h, fire_team_classes.h): stations, hoses, caps.
# No game, no install.
#   python -B src/x64/clean/tests/fire_team/run.py            the test (exit 0 = all hold)
#   python -B src/x64/clean/tests/fire_team/run.py --plant    the test, then every plant must fail (and the site plants)
import os, re, subprocess, sys
HERE = os.path.dirname(os.path.abspath(__file__)); C = os.path.dirname(os.path.dirname(HERE)); REPO = os.path.dirname(os.path.dirname(os.path.dirname(C)))
sys.path.insert(0, os.path.join(REPO, 'tools', 'build')); import toolchain
PLANTS = ['no_cap', 'no_cull', 'keep_out', 'no_reach', 'plug_shared', 'dead_plug', 'any_class', 'stations_out', 'hose_past_nozzle']
OWN = 'src/x64/clean/own/'
# the places that run the rules (game code, not in the test): each must still call them
SITES = [(OWN + 'ships/deck_crew.cpp', ['if (!gun_crew::atLoad(t, wall, g_ticked, gs)) {',
                                        'fire_team::classOf(at<s32>(cls + kClassId))',
                                        'const int want = fire_team::postsOf(*table, fs);',
                                        'fire_team::shipGetsHoses(fs, d2, g_fireRanker.rankOf(ship))',
                                        'fire_team::plan(c, fires, n, plugs, hoses, t, f.hoses);',
                                        'if (ourOtherPost(plan, i)) return fireShown(g, *plan, i);',
                                        'fireTick(ship, t);',
                                        'p.frame = checkFrame(p, cls, ship) ? 1 : -1;',
                                        '::game::call(::game::exe::fn::pointEffect::stopAllParts, effect);']),
         (OWN + 'ships/repair.cpp', ['fire_team::noteSection(shellAddress(orders(r).ship), part, place, made != nullptr);',
                                     'fire_team::noteSection(shellAddress(orders(r).ship), part, nullptr, false);']),
         (OWN + 'effects/kept_effects.h', ['{"FireHoseSegment", ', '{"FireHoseSpray", ']),
         ('config/game/bsp_ultra.ini', ['[crew]', 'fire_teams=1', 'fire_spray_cut=0'])]


def sites(read):
    bad = ['%s: lost "%s"' % (f, w) for f, want in SITES for w in want if w not in (read(f) or '')]
    # posts only at mission load: addPost is called in manClass only (the gun crews' loop and the fire teams' loop), never in a tick
    dc = read(OWN + 'ships/deck_crew.cpp') or ''
    calls = [m.start() for m in re.finditer(r'\baddPost\(cls,', dc)]
    a, b = dc.find('void manClass(u32 ship) {'), dc.find('// the matrix the posts are placed by')
    if len(calls) != 2 or not all(a < c < b for c in calls): bad.append('deck_crew.cpp: addPost called outside manClass (%d calls): a post made while the mission runs' % len(calls))
    return bad


def main():
    out = os.path.join(C, 'obj', 't', 'fire_team'); os.makedirs(out, exist_ok=True)
    exe = os.path.join(out, 'fire_team_test.exe')
    flags = ['/nologo', '/std:c++20', '/EHsc', '/O1', '/W4', '/WX']
    r = subprocess.run([toolchain.tool('cl.exe')] + flags + ['/Fo' + out + '\\', '/Fe' + exe, os.path.join(HERE, 'fire_team_test.cpp')],
                       env=toolchain.env(), capture_output=True)
    if r.returncode: print(r.stdout.decode('mbcs', 'replace')[-3000:]); return 1
    read = lambda f: open(os.path.join(REPO, f), encoding='utf-8').read() if os.path.exists(os.path.join(REPO, f)) else None
    wrong = sites(read)
    if wrong: print('FAIL fire_team sites:\n  ' + '\n  '.join(wrong)); return 1
    if '--plant' in sys.argv:
        site_plants = {
            'no load gate': lambda f: (read(f) or '').replace('if (!gun_crew::atLoad(t, wall, g_ticked, gs)) {', 'if (false) {') if f.endswith('deck_crew.cpp') else read(f),
            'post in a tick': lambda f: (read(f) or '') + '\nvoid later(u32 cls) { addPost(cls, gun_crew::Role::kSailor, false); }\n' if f.endswith('deck_crew.cpp') else read(f),
            'no section note': lambda f: (read(f) or '').replace('fire_team::noteSection(shellAddress(orders(r).ship), part, place, made != nullptr);', '') if f.endswith('repair.cpp') else read(f),
        }
        for name, fn in site_plants.items():
            caught = bool(sites(fn))
            print('site plant %-16s -> %s' % (name, 'caught' if caught else 'NOT CAUGHT'))
            if not caught: print('FAIL: site plant not caught'); return 1
    r = subprocess.run([exe], capture_output=True, text=True, cwd=HERE); print(r.stdout.strip())
    if r.returncode or '--plant' not in sys.argv: return r.returncode
    missed = []
    for p in PLANTS:
        q = subprocess.run([exe, p], capture_output=True, text=True, cwd=HERE)
        if q.returncode != 1: missed.append(p)
        print('plant %-16s -> %s' % (p, 'caught' if q.returncode == 1 else 'NOT CAUGHT (exit %d)' % q.returncode))
    if missed: print('FAIL: plants not caught: ' + ' '.join(missed)); return 1
    print('fire_team: %d plants caught (+3 site plants)' % len(PLANTS)); return 0


if __name__ == '__main__':
    sys.exit(main())
