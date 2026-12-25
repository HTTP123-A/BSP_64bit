# run.py - builds and runs the offline test of [crew] fire_teams (own/ships/fire_team.h, fire_team_classes.h): stations, hoses, caps.
# No game, no install.
#   python -B src/x64/clean/tests/fire_team/run.py            the test (exit 0 = all hold)
#   python -B src/x64/clean/tests/fire_team/run.py --plant    the test, then every plant must fail (and the site plants)
import os, re, subprocess, sys
HERE = os.path.dirname(os.path.abspath(__file__)); C = os.path.dirname(os.path.dirname(HERE)); REPO = os.path.dirname(os.path.dirname(os.path.dirname(C)))
sys.path.insert(0, os.path.join(REPO, 'tools', 'build'))
PLANTS = ['no_cap', 'no_cull', 'keep_out', 'no_reach', 'plug_shared', 'dead_plug', 'any_class', 'stations_out', 'hose_past_nozzle', 'station_twice', 'one_side', 'too_few',
          'not_nearest', 'through_walls', 'no_far', 'one_fire_hogs', 'no_total',
          'water_order', 'water_elsewhere', 'piece_missing', 'long_hose',
          'no_shrink', 'no_regrow', 'shrinks_away', 'hoses_same', 'poor_same', 'wets_all', 'corner_stays']
OWN = 'src/x64/clean/own/'
# the places that run the rules (game code, not in the test): each must still call them
SITES = [(OWN + 'ships/deck_crew.cpp', ['if (!gun_crew::atLoad(t, wall, g_ticked, gs)) {',
                                        'fire_team::classOf(at<s32>(cls + kClassId))',
                                        'const int want = fire_team::postsOf(*table, fs);',
                                        'fire_team::shipGetsHoses(fs, d2, g_fireRanker.rankOf(ship))',
                                        'fire_team::plan(c, fires, n, plugs, fire_team::hosesLeft(hoses, nearer, fs), t, f.hoses);',
                                        'std::clamp(kMostPosts - plan.native - fireTeams, 0, gs.most)',
                                        'if (ourOtherPost(plan, i)) return fireShown(g, *plan, i);',
                                        'fireTick(ship, t);',
                                        'fire_team::pieces(line[n - 1], hose.lay.end, hose.lay.lob, water, fire_team::kMostPieces);',
                                        'fire_team::effectFrame(strips[k], fire_team::kConeAxis, m);',
                                        'fire_team::effectFrame(water[k], fire_team::kConeAxis, m);',
                                        'p.frame = checkFrame(p, cls, ship) ? 1 : -1;',
                                        '::game::call(::game::exe::fn::pointEffect::stopAllParts, effect);',
                                        'b->share = fire_team::shareAfter(b->share, water, dt, fs);',
                                        'const float water = fire_team::waterOn(f.hoses, b->key);',
                                        'flames += effects::flame_share::ofEffect(s.effect, b.share);',
                                        'if (f.set < 0) { tend(); return; }']),
         (OWN + 'effects/particle_layers.cpp', ['flame_share::forget(::game::addressOf(this));', 'flame_share::drawIn(firstSprite.get(), 4 * (sprites - spritesLeft)']),
         (OWN + 'ships/repair.cpp', ['fire_team::noteSection(shellAddress(orders(r).ship), part, place, made != nullptr, *slot() ? shellAddress(slot()->get()) : 0);',
                                     'fire_team::noteSection(shellAddress(orders(r).ship), part, nullptr, false, 0);']),
         (OWN + 'effects/kept_effects.h', ['{"FireHoseSegment", ', '{"FireHoseStream", ', '{"FireHoseSplash", ']),
         ('config/game/bsp_ultra.ini', ['[crew]', 'fire_teams=1', 'fire_hoses_most=12', 'fire_hoses_total=12', 'fire_spray_cut=0', 'fire_shrink=1', 'fire_flame=1'])]


def sites(read):
    bad = ['%s: lost "%s"' % (f, w) for f, want in SITES for w in want if w not in (read(f) or '')]
    # posts only at mission load: addPost is called in manClass only (the gun crews' loop and the fire teams' loop), never in a tick
    dc = read(OWN + 'ships/deck_crew.cpp') or ''
    calls = [m.start() for m in re.finditer(r'\baddPost\(cls,', dc)]
    a, b = dc.find('void manClass(u32 ship) {'), dc.find('// the matrix the posts are placed by')
    # an effect is used by deck_crew only while its section note stands: repair.cpp takes the note back before it stops the effect (both ways of ending)
    rp = read(OWN + 'ships/repair.cpp') or ''
    off, stop = [m.start() for m in re.finditer(r'nullptr, false, 0\);', rp)], [m.start() for m in re.finditer(r'^ +stopEffect\(', rp, re.M)]
    if len(off) != 2 or len(stop) != 2 or not (off[0] < stop[0] < off[1] < stop[1]): bad.append('repair.cpp: a section fire effect ends before its note is taken back')
    if len(calls) != 2 or not all(a < c < b for c in calls): bad.append('deck_crew.cpp: addPost called outside manClass (%d calls): a post made while the mission runs' % len(calls))
    return bad


def main():
    out = os.path.join(C, 'obj', 't', 'fire_team'); os.makedirs(out, exist_ok=True)
    exe = os.path.join(out, 'fire_team_test.exe'); src = os.path.join(HERE, 'fire_team_test.cpp')
    if os.name == 'nt':
        import toolchain
        cmd, env = [toolchain.tool('cl.exe'), '/nologo', '/std:c++20', '/EHsc', '/O1', '/W4', '/WX', '/Fo' + out + '\\', '/Fe' + exe, src], toolchain.env()
    else: cmd, env = [os.environ.get('CXX', 'g++'), '-std=c++20', '-O1', '-Wall', '-Wextra', '-Werror', '-o', exe, src], None      # Linux: the same source
    r = subprocess.run(cmd, env=env, capture_output=True)
    if r.returncode: print((r.stdout + r.stderr).decode('utf-8', 'replace')[-3000:]); return 1
    read = lambda f: open(os.path.join(REPO, f), encoding='utf-8').read() if os.path.exists(os.path.join(REPO, f)) else None
    wrong = sites(read)
    if wrong: print('FAIL fire_team sites:\n  ' + '\n  '.join(wrong)); return 1
    if '--plant' in sys.argv:
        site_plants = {
            'no load gate': lambda f: (read(f) or '').replace('if (!gun_crew::atLoad(t, wall, g_ticked, gs)) {', 'if (false) {') if f.endswith('deck_crew.cpp') else read(f),
            'post in a tick': lambda f: (read(f) or '') + '\nvoid later(u32 cls) { addPost(cls, gun_crew::Role::kSailor, false); }\n' if f.endswith('deck_crew.cpp') else read(f),
            'no room for teams': lambda f: (read(f) or '').replace('std::clamp(kMostPosts - plan.native - fireTeams, 0, gs.most)', 'std::min(gs.most, kMostPosts - plan.native)') if f.endswith('deck_crew.cpp') else read(f),
            'stream along the front row': lambda f: (read(f) or '').replace('fire_team::effectFrame(water[k], fire_team::kConeAxis, m);', 'fire_team::effectFrame(water[k], 2, m);') if f.endswith('deck_crew.cpp') else read(f),
            'no section note': lambda f: (read(f) or '').replace('fire_team::noteSection(shellAddress(orders(r).ship), part, place, made != nullptr, *slot() ? shellAddress(slot()->get()) : 0);', '') if f.endswith('repair.cpp') else read(f),
            'note after the effect': lambda f: (read(f) or '').replace('static_cast<u32>(effect - effects.first.get()), nullptr, false, 0);\n        if (!*effect) continue;\n        stopEffect(effect->get());',
                                                                      'nothing);\n        if (!*effect) continue;\n        stopEffect(effect->get());\n nullptr, false, 0);') if f.endswith('repair.cpp') else read(f),
            'flames not told': lambda f: (read(f) or '').replace('flames += effects::flame_share::ofEffect(s.effect, b.share);', '') if f.endswith('deck_crew.cpp') else read(f),
        }
        for name, fn in site_plants.items():
            caught = bool(sites(fn))
            print('site plant %-26s -> %s' % (name, 'caught' if caught else 'NOT CAUGHT'))
            if not caught: print('FAIL: site plant not caught'); return 1
    r = subprocess.run([exe], capture_output=True, text=True, cwd=HERE); print(r.stdout.strip())
    if r.returncode or '--plant' not in sys.argv: return r.returncode
    missed = []
    for p in PLANTS:
        q = subprocess.run([exe, p], capture_output=True, text=True, cwd=HERE)
        if q.returncode != 1: missed.append(p)
        print('plant %-16s -> %s' % (p, 'caught' if q.returncode == 1 else 'NOT CAUGHT (exit %d)' % q.returncode))
    if missed: print('FAIL: plants not caught: ' + ' '.join(missed)); return 1
    print('fire_team: %d plants caught (+%d site plants)' % (len(PLANTS), len(site_plants))); return 0


if __name__ == '__main__':
    sys.exit(main())
