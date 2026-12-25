"""fix2010_check.py - the B20.10 review fixes stay in the code (review_b2010 REPORT.md items 1-9, 11, 14, 16; L20.10 Lua STOPs in JM05 / IJN01).

  python -B tools/checks/fix2010_check.py           exit 0 = every rule holds
  python -B tools/checks/fix2010_check.py --plant   then each plant (the old code put back, in memory) must be caught by its rule

Each rule names a file and what must be in it (regexes, all must match; 'not' ones must not). The plants are the B20.10 code of that place, so a merge
that brings the old code back fails here. The math of item 5 is tested by src/x64/clean/tests/sinking/run.py (S9, plant even_uses_now).
"""
import os, re, sys

REPO = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
OWN = 'src/x64/clean/own/'

# id, file, must match (all), must not match, plant (old -> new text applied to the file before the rules run), why
RULES = [
    ('L1', OWN + 'shared/frame_jobs.cpp', [r'thread_local int t_frameJobDepth', r'bool inFrameJob\(\)', r'struct Depth \{ Depth\(\) \{ \+\+t_frameJobDepth;'], [],
     ('    struct Depth { Depth() { ++t_frameJobDepth; } ~Depth() { --t_frameJobDepth; } } const depth;\n', ''),
     'a job of FrameJobPool knows it is one (Lua is never read from a job)'),
    ('L2', OWN + 'effects/effect_library.cpp',
     [r'if \(::game::inFrameJob\(\)\) \{\s*tellMissingInJob\(number\);\s*return out;\s*\}\s*const ScriptGlobals globals;',
      r'Ref<EffectKind>\* effectKind\([^)]*\) \{[^}]*const std::lock_guard<std::recursive_mutex> hold\(kindsLock\(\)\);',
      r'void destroyEffectKind\(EffectKind\* kind\) \{(?:(?!\n\}).)*kindsLock\(\)'], [],
     ('    if (::game::inFrameJob()) {\n        tellMissingInJob(number);\n        return out;\n    }\n', ''),
     'effectKind: no Lua read inside a frame job (L20.10 JM05 / IJN01 STOP), the kinds tree under one lock'),
    ('A1', OWN + 'menu/airgroup_panel.cpp', [r'node == global<u32>\(list \+ 4\)', r'table >= kRdataFirst && table < kRdataEnd'], [r'return node \? global<u32>\(node \+ 8\) : 0;'],
     ('    if (!plausible(list) || !plausible(node) || node == global<u32>(list + 4)) return 0;', '    if (!node) return 0;'),
     'Support Manager cursor at end(): the list head is no unit (crash, item 1)'),
    ('D1', OWN + 'ships/deck_crew.cpp', [r'void forgetFires\(\) \{[^\n]*\n(?:[^\n]*\n){0,3}\s*const ::game::Guard guard\(effectsLock\(\)\);\s*for \(auto& \[ship, f\] : g_fireShips\)'], [],
     ('        const ::game::Guard guard(effectsLock());\n        for (auto& [ship, f] : g_fireShips)', '        for (auto& [ship, f] : g_fireShips)'),
     'forgetFires lets go of the hose effects under the effect lock (item 2)'),
    ('D2', OWN + 'ships/deck_crew.cpp', [r'sweepFireShips\(ship, t\);\s*FireShip& f = g_fireShips\[ship\];\s*if \(f\.cls != cls \|\|', r'if \(!alive\(ship\)\) forgetSections\(ship\);',
                                          r'it = g_fireShips\.erase\(it\);'], [],
     ('    sweepFireShips(ship, t);\n', ''),
     'fire-team entries of a ship that is gone end and are erased; another class at the address is a new ship (item 4)'),
    ('D3', OWN + 'ships/deck_crew.cpp', [r'plan->fillTryAt'], [r'if \(plan && !plan->filled\) fillClass\('],
     ('    if (plan && !plan->filled && (plan->fillTryAt < 0.0f || t >= plan->fillTryAt || t + 1.0f < plan->fillTryAt)) {', '    if (plan && !plan->filled) {'),
     'fillClass is tried once a second per class, not every tick (item 16)'),
    ('P1', OWN + 'planes/plane_unit_instance_destruct.cpp', [r'planes::arrest_game::forgetPlane\(self\);'], [],
     ('    planes::arrest_game::forgetPlane(self);', ''), 'a plane\'s wire run ends with the plane (item 6)'),
    ('P2', OWN + 'planes/arrest.h', [r'if \(::arrest::atRest\(r\)\) \{ t\.runs\.erase\(it\);', r'inline void forget\(const void\* plane\)'], [],
     ('    if (::arrest::atRest(r)) { t.runs.erase(it);', '    if (false) { t.runs.erase(it);'), 'a run at rest ends (item 6)'),
    ('P3', OWN + 'planes/plane_steps.cpp', [r'void forgetPlane\(const void\* plane\) \{ forget\(plane\); \}'], [],
     ('void forgetPlane(const void* plane) { forget(plane); }', 'void forgetPlane(const void*) {}'), 'forgetPlane forgets'),
    ('G1', OWN + 'planes/airgroup.cpp', [r'\{ g_bases\.erase\(base\); return nullptr; \}', r'it->second\.carrierCls == carrierClassOf\(owner\) && t - it->second\.steppedAt <= 3\.0f'], [],
     ('{ g_bases.erase(base); return nullptr; }', 'return nullptr;'), 'a dead carrier\'s base state is erased; reuse needs the same class (item 7)'),
    ('G2', OWN + 'planes/airgroup.cpp', [r'if \(\(b->player \|\| settings\(\)\.ai\) && both', r'if \(it == g_bases\.end\(\) \|\| !\(it->second\.player \|\| settings\(\)\.ai\)\) return;'], [],
     ('if ((b->player || settings().ai) && both', 'if (both'), 'rearm time and queue hold only for the player (item 8)'),
    ('G3', OWN + 'planes/airgroup.cpp', [r'b\.preset = number;\s*if \(!b\.player\) return;'], [],
     ('    if (!b.player) return;', ''), 'an AI carrier never saves the player\'s preset choice (item 12)'),
    ('G4', OWN + 'planes/airgroup.cpp', [r'std::recursive_mutex g_basesLock;', r'hold\(g_basesLock\); watchSlots\(base\);', r'hold\(g_basesLock\); holdQueue\(base\);',
                                        r'int airgroupPanel\(u32 unit, char \(\*lines\)\[96\], int most\) \{\s*const std::lock_guard<std::recursive_mutex> hold\(g_basesLock\);'], [],
     ('if (base) { const std::lock_guard<std::recursive_mutex> hold(g_basesLock); watchSlots(base); }', 'if (base) watchSlots(base);'),
     'carrier base steps run in parallel jobs: g_bases under one lock (AG_F2311: four carriers at once)'),
    ('S1', OWN + 'ships/hydro.cpp', [r'pose = sinking::poseOf\(isDead, state\.fate'], [r'state\.fate == sinking::kEven \|\| state\.fate == sinking::kAfloat\) \{ pose = \{state\.now'],
     ('pose = sinking::poseOf(isDead, state.fate', 'pose = sinking::sinkingPose(state.fate'), 'a dead even sinker keeps its pose at death (item 5)'),
    ('F1', 'src/x64/imports/fmod_events.h', [r'std::deque<EDef> e;', r'std::deque<ESet> set;'], [r'std::vector<EDef> e;', r'std::vector<ESet> set;'],
     ('std::deque<EDef> e;', 'std::vector<EDef> e;'), 'event aliases appended after load move no element (item 3)'),
    ('X1', 'src/x64/d3d9/linux/d3d9_posix.h', [r'd3d9p_sdl<int \(\*\)\(int\)>\("SDL_GetNumDisplayModes"\)', r'dlsym\(RTLD_DEFAULT, name\)'], [r'SDL_GetNumDisplayModes\(int\) __attribute__\(\(weak\)\)'],
     ('const auto count = d3d9p_sdl<int (*)(int)>("SDL_GetNumDisplayModes");', 'extern "C" int SDL_GetNumDisplayModes(int) __attribute__((weak)); const auto count = SDL_GetNumDisplayModes;'),
     'Linux display modes from the loaded SDL, not from weak names that stay null (item 9)'),
    ('R1', 'src/x64/renderer/src/host_dx11/bsp_r4host.cpp', [r'return userCacheBuildDir\(\) / rel;'], [r'return userCacheDir\(\) / rel;'],
     ('return userCacheBuildDir() / rel;', 'return userCacheDir() / rel;'), 'run-time shader blobs are kept per build (item 11)'),
    ('U1', OWN + 'lua64/lstrlib.c', [r'\(LUA_INTFRM_T\)\(long long\)luaL_checknumber', r'\(unsigned LUA_INTFRM_T\)\(long long\)luaL_checknumber'], [],
     ('(LUA_INTFRM_T)(long long)luaL_checknumber', '(LUA_INTFRM_T)luaL_checknumber'), 'string.format %d as _ftol2 (item 14)'),
]


def read(path, plant=None):
    with open(os.path.join(REPO, path), encoding='utf-8', errors='replace') as f: s = f.read()
    if plant:
        old, new = plant
        if old not in s: return None
        s = s.replace(old, new, 1)
    return s


def judge(rule, text):
    _, _, must, mustnot, _, _ = rule
    return [m for m in must if not re.search(m, text, re.S)] + ['NOT ' + m for m in mustnot if re.search(m, text, re.S)]


def main():
    fails = 0
    for r in RULES:
        bad = judge(r, read(r[1]))
        print('%s %s %s: %s' % ('PASS' if not bad else 'FAIL', r[0], r[1], r[5] if not bad else 'missing ' + '; '.join(bad)[:300]))
        fails += bool(bad)
    if '--plant' in sys.argv:
        missed = 0
        for r in RULES:
            t = read(r[1], r[4])
            if t is None: print('PLANT %s: the old text to plant is not in %s (rule or plant out of date)' % (r[0], r[1])); missed += 1; continue
            caught = bool(judge(r, t))
            print('plant %s -> %s' % (r[0], 'CAUGHT' if caught else 'NOT CAUGHT')); missed += not caught
        print('fix2010: %d rules, %d plants caught of %d' % (len(RULES), len(RULES) - missed, len(RULES)))
        fails += missed
    print('fix2010_check: %s' % ('OK' if not fails else '%d FAILED' % fails))
    return 1 if fails else 0


if __name__ == '__main__':
    sys.exit(main())
