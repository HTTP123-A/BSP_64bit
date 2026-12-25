"""Ratchet mutable C++ storage. --list prints locations, --selftest also plants regressions."""
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
import os
import re
import sys

ROOT = Path(__file__).resolve().parents[2]
ROOTS = ('src/x64/clean/own', 'src/shared', 'src/x64/renderer', 'src/x64/d3d9', 'src/x64/runtime')
TABLE = Path(__file__).with_suffix('.tsv')
SKIP = re.compile(r'^(gen_|asm)|bsp_r4host_temporal[.]inl|dlss|private|assets', re.I)
DECL = re.compile(r'(?:inline\s+)?(?:(?:static|thread_local|volatile|unsigned|signed|long)\s+)*'
                  r'(?!return\b|using\b|extern\b|namespace\b|typedef\b|case\b|delete\b|throw\b)'
                  r'(?:[\w:]+(?:<[^;{}()]+>)?)(?:\s*[*&]+\s*|\s+)(\w+)\s*(?=[;=,{\[])')


def files():
    for root in ROOTS:
        for folder, dirs, names in os.walk(ROOT / root):
            dirs[:] = [d for d in dirs if not SKIP.search(d)]
            for name in names:
                if name.endswith(('.h', '.hpp', '.cpp', '.cc', '.c', '.inc', '.inl')) and not SKIP.search(name):
                    yield Path(folder, name)


def declarations(source):
    for n, raw in enumerate(source.splitlines(), 1):
        line = raw.partition('//')[0].rstrip()
        if not line or line.lstrip().startswith(('#', '*', '/')):
            continue
        starts = [0] if line[0].isalpha() else []
        if 'namespace' in line:
            block = re.match(r'\s*namespace\s*[\w:]*\s*\{\s*', line)
            if block:
                starts.append(block.end())
        if 'static ' in line or 'thread_local ' in line:
            starts += [m.start() for m in re.finditer(r'\b(?:static|thread_local)\s+', line)]
        for start in sorted(set(starts)):
            s = line[start:]
            # A pointer to a const unit is mutable storage too.
            if re.match(r'(?:inline |static )*const [\w:]+\s*\*\s*\w+\s*[=;{]', s):
                s = s.replace('const ', '', 1)
            match = DECL.match(s)
            if re.match(r'(struct|union|class|enum|template|public|private|namespace)\b', s):
                continue
            if not match or re.search(r'\b(?:constexpr|constinit|const|static_assert)\b', s[:match.end()].replace('const void*', 'void*').split('<')[0]) and '*' not in s[:match.end()]:
                continue
            if re.search(r'\b(?:Rep|Registered)\b|=\s*(?:global<|owners::|slot<)', s):
                continue
            if start and line[:start].strip() in ('inline', 'static', 'inline static', 'inline thread_local'):
                continue
            name = match[1]
            if start and '(' in line[:start]:
                fn = re.search(r'(\w+)\([^()]*\)\s*\{\s*$', line[:start])
                if fn:
                    name = fn[1] + '.' + name
            # Include additional declarators on the same statement, skipping nested initializers.
            tail = s[match.end():].split(';', 1)[0]
            depth = 0
            for i, ch in enumerate(tail):
                if ch in '({[':
                    depth += 1
                elif ch in ')}]':
                    depth -= 1
                elif ch == ',' and depth == 0:
                    extra = re.match(r'\s*[*&]*\s*(\w+)\s*(?=[=,{\[]|$)', tail[i+1:])
                    if extra:
                        name += ',' + extra[1]
            yield n, name, s.strip()


def scan(path):
    rel = path.relative_to(ROOT).as_posix()
    source = path.read_text(encoding='utf8', errors='replace')
    rows = list(declarations(source))
    if rows:
        rows.extend(members(source, rows))
    return rel, rows


def members(source, rows):
    """Also inventory data fields of local aggregate types used as storage."""
    types = set()
    for _, _, text in rows:
        m = re.match(r'(?:(?:static|inline|thread_local) )*([A-Z]\w*)[ &*]', text)
        if m:
            types.add(m[1])
    if not types:
        return
    for m in re.finditer(r'(?m)^\s*(?:struct|class)\s+(\w+)\s*\{', source):
        if m[1] not in types:
            continue
        depth = 1
        start = m.end()
        for token in re.finditer(r'[{};]|//[^\n]*', source[start:]):
            c = token[0]
            if c.startswith('//'):
                continue
            if c == '{':
                depth += 1
            elif c == '}':
                depth -= 1
                if not depth:
                    break
            elif depth == 1:
                end = m.end() + token.end()
                field = re.sub(r'//[^\n]*', '', source[start:end]).strip()
                start = end
                if '(' in field or 'static ' in field:
                    continue
                for _, name, _ in declarations(field):
                    yield source.count('\n', 0, end) + 1, m[1] + '::' + name, field


# Require the actual invalidations too. A registration alone does not cover
# state added later in the same file. Ignore comments and whitespace.
RULES = {
    'ocean/field.cpp': ['match = {}; sea_state::isKnown.store(false)', 'sea_state::shipsHs.store(0.0f)', 'sea_state::tellShownSea(0.0f)'],
    'ai/gunnery_step.cpp': ['ddshore::tally().clear()'],
    'planes/arrest_wires.h': ['("arresting wires", +[]', 'endAll(ship)', 'letGoOf(e)', 's.rowMissing = s.said = false'],
    'planes/arrest.h': ['t.runs.clear()', 't.live = 0'],
    'planes/flaps.h': ['r.planes.clear()'],
    'planes/airgroup.cpp': ['g_bases.clear()', 'g_testNext = 0; g_testLog = g_lastTime = 0.0f', 't >= b.messageAt'],
    'ships/hydro.cpp': [x + 'States.clear()' for x in ('sinking', 'turnLoss', 'accel', 'spin')],
    'ships/ship_memory.h': ['now < slot.lastStep', 'for (auto& slot : slots) slot = {}'],
    'ships/heel.cpp': ['heelStates.clear()', 'a.count = 0; for (auto& room : rooms)'],
    'ships/motion.cpp': ['contacts.of.clear()', 'st.boats.clear()'],
    'ships/hits.cpp': ['fireNotes.clear()', 'gunnery_log::reset(book)'],
    'ships/deck_crew.cpp': ['("deck_crew", &missionEnds, &worldIsGone)', 'forgetFires();', 'g_classes.clear(); knownClasses = ended', 'g_ticked = false; g_rowMissingSaid = 0;'],
    'weapons/gun_path.h': ['memory().clear()', 'rows.fill(Kept{})'],
    'weapons/missiles/aam_lock.cpp': ['publish(0, 0, -1.0f)'],
    'weapons/missiles/missile_flight.cpp': [
        'clearRooms();', 'selectNoMissiles();', 'for (RoomAsk& r : g_rooms) r = RoomAsk{}',
        'for (unsigned& n : g_granted) n = 0', 't < r.asked || t < r.at',
        't >= found->at && t - found->at <= kRoomFresh', 't >= r.asked && t - r.asked <= kRoomAskedLately',
        't < r.at || t - r.at > kRoomFresh / 2', 't < r.refusedSaid ||'],
    'weapons/missiles/player_shot.h': ['until <= now + kManualHold', 'until <= now + kPressKept'],
    'weapons/missiles/missile_look.cpp': ['if (shot.rocket) end(shot.rocket)'],
    'weapons/parts/weapon_groups.cpp': ['lastAction = 0; lastTime = -1.0f;'],
    'weapons/aa/aa_layers.cpp': ['last.store(-1.0f)', 'known().fuze.store(1.0f)'],
    'mission/mission_end.h': ['aa_layers::known().count.store(0)', 'aafire::forgetClasses()', 'aafire::state().reset()', 'classesEnded.fetch_add(1)'],
    'weapons/aa/aa_settings.h': ['bands().clear()', 'entries[slot] = Entry{}'],
    'fx/flags.cpp': ['flagTimes().clear()'],
    'ai/tactics.cpp': ['g_lastMerge = 0; g_mark = 0', 'now >= g_lastMerge &&', 'now < g_last)'],
    'ai/attack_ctl_torpedo_run.cpp': ['memos().clear()'],
    'ai/bot_state_dive_bomb_aim_glide_tick.cpp': ['memos().clear()', 'pushMemos().clear()'],
    'ai/helm_law.cpp': ['tested().clear(); g_nextRound = 30.0f; g_roundOrders = 0'],
    'menu/hud_readouts.cpp': ['g_sub = {}; g_plane = {};', 'g_wayUnit.store(nullptr)'],
    'menu/aids/aa_aids.cpp': ['heldGuns = {}', 'g_marked.publish(g_newModels)', 'now >= it->second.time'],
    'menu/formation_view.cpp': ['g = {};'],
    'menu/order_of_battle.cpp': ['g_plan = {};'],
    'menu/support_double_click.cpp': ['presses = {};'],
    'script/time_compression.cpp': ['pace = {};'],
    'effects/lightning.cpp': ['g_struck = {}; g_thunder = {};', 'g_farThunder = false'],
    'fx/fire_fx.cpp': ['("fire_fx", &missionEnds)'],
    'fx/birds.cpp': ['st.sim = Sim{}', 'st.bursts.clear()'],
    'src/x64/clean/own/fx/flak_splash.h': ['now < p.lastNow) freeAll(p, out)'],
    'src/x64/clean/own/fx/fire_fx.h': ['if (now < s.lastNow) forgetAll(s, out)'],
    'fx/night_light.cpp': ['now < k.lastNow)', 'now >= f.lastPuff && now - f.lastPuff < kPuffEvery'],
    'src/x64/clean/own/fx/night_light.h': [
        'now < k.lastNow)', 'now < f.start ||', 'b.owner == unit && now >= b.refreshed',
        'b.live && now >= b.refreshed && now - b.refreshed < kBeamHold && b.signalUntil',
        'now < b.refreshed || now - b.refreshed >= kBeamHold || b.signalUntil',
        'now < b.refreshed || now - b.refreshed >= kBeamHold) continue', 'if (now < p.lastPress) p = {}'],
    'src/x64/clean/own/scene/scene_walk.cpp': [
        'shaderWorld != world', 'for (auto& entry : seen) entry = {}', 'viewWorld != world', 'views.clear()'],
    'src/x64/renderer/src/host_dx11/bsp_r4host.cpp': [
        'H->reserved[r7s::kHostCapsIndex] |= wake::kHostCapForgetWorld',
        'r7gh::boundary(); r7gh::g_clones.clear()', 'r7gh::g_texUse.erase(u[0])', 'g_boxes.clear()', '++g_shaderGen; invalidateBinds(); g_layouts.clear()',
        'for (auto& ship : hdecal::g_s) ship = hdecal::HostShip{}', 'hdecal::g_active = 0',
        'hdecal::g_meshes.clear(); hdecal::g_geoBytes = 0', 'nightl::g_count = 0',
        'islandh::g_have = islandh::g_pending = false', 'farmarksh::g_marks.clear()', 'flagsh::g_list.clear()',
        'rainfx::g_pktFrame = ~0u', 'rainfx::g_bright = -1.f', 'for (auto& copy : flashmeter::g_copies) copy.pending = false',
        'v5::g_seaKey.clear()', 'v5::g_seaCur = -1', 'for (auto& tile : v5::foamTiles) tile.pending = false',
        'v5::tileId = 0', 'v5::lastCsFrame = ~0u', 'v5::csRuns = 0',
        'for (int i = 0; i < 2; ++i) { ctx->ClearUnorderedAccessViewFloat(v5::surfUav[i].Get(), flat)', 'ctx->GenerateMips(v5::surfSrv[i].Get())',
        'if (g_mesh.size() < 100000) g_mesh[key]++', 'if (g_pass.size() < 100000) g_pass.insert(e.passId)',
        'if (e.material && g_mat.size() < 100000) g_mat.insert(e.material)',
        'v5::autoN = 0', 'rtg::forgetWorld()'],
    'src/x64/renderer/src/host_dx11/bsp_r4host_rt.inl': [
        'void forgetWorld() { drain()', 'cls.clear(); g_skR.m.clear(); g_skW.m.clear(); vsInfo(0, nullptr); declInfo(0, true)',
        'g_vsInfo.clear()', 'g_recent = {}; g_wFrame = ~0u', 'last = {}; m.clear(); g_declInfo.clear()', 'fb.inst.clear(); fb.misses.clear(); fb.verifies.clear()',
        'for (const auto& entry : g_mesh) releasePieces(entry.second)', 'g_mesh.clear(); g_tris = 0',
        'g_meshBox.erase(piece.second)', 'g_meshVs.erase(piece.second)', 'releasePieces(M)', 'releasePieces(e->second)',
        'g_prevW.clear(); g_curW.clear()', 'g_histFrame = ~0u - 1; g_haveCollect = g_done = false'],
    'fx/ship_wake.cpp': ['sendReset(state())', 'if (!sendReset(s)) return; sendScene', 'sceneWorld != ended',
                         'age < 0 || age >= 2.5f', 'wake::kHostCapForgetWorld | wake::kHostCapShipWake', 'courses().clear()', 'runouts().clear()', 'snap.ships.clear()', 'blasts.calibres.clear()',
                         'state().resetHost = true', 'wake::kForgetWorld', 'if (!marker)'],
    'fx/splash_foam.cpp': ['queue.count = 0'],
    'fx/water_rounds.cpp': ['queue.count = 0'],
    'src/x64/renderer/src/host_dx11/bsp_r4host_wake.inl': [
        'h.version == wake::kForgetWorld', 'g_paths.clear(); g_keys.clear(); g_ships.clear()', 'g_originSet = false; g_csRuns = 0', 'forgetRendererWorld(); forgetSplashes(); g_have = false'],
    'src/game/world/game_world/src/gw_game32.cpp': [
        'if (hasWorld) x64_mission_ends(0); game_destroy_world_4d2bb0(e, s); if (hasWorld) x64_mission_ends(1);'],
}


def compact(text):
    return re.sub(r'\s+', '', re.sub(r'//[^\n]*|/\*.*?\*/', '', text, flags=re.S))


def missing(source, requirements):
    code = compact(source)
    return [part for part in requirements if compact(part) not in code]


def unlisted(path, rows, allowed):
    from collections import Counter
    left = Counter(allowed)
    for line, key, _ in rows:
        left[key] -= 1
        if left[key] < 0:
            yield f'{path}:{line} {key} needs teardown or a retention reason in {TABLE.name}'


VERDICTS = ('cleared at mission end', 'rebuilt before use', 'holds nothing of a mission', 'FAULT')


def classified(reason):
    return any(reason.startswith(v + ' - ') and reason[len(v)+3:].strip() for v in VERDICTS)


def selftest():
    assert not classified('Review: renderer lifetime')
    assert not classified('FAULT - ')
    assert classified('rebuilt before use - current draw overwrites slot')
    assert list(unlisted('src/x64/d3d9/device.cpp', declarations('static Tex* previous;'), []))
    for plant in ('namespace { float last; }', 'float g_last;', 'static Ship* owner;', 'inline unsigned selected[4];',
                  'void f() { static int said; }', '    static thread_local Task* task;',
                  'inline Cache& cache() { static Cache c; return c; }', 'std::unordered_map<int, Ship*> ships;'):
        assert list(unlisted('plant', declarations(plant), [])), plant
    assert list(unlisted('plant', declarations('int a, b;'), ['a']))
    code = 'struct Cache { int old; float last; };\nCache g;'
    assert list(unlisted('plant', members(code, list(declarations(code))), ['Cache::old']))
    assert not list(declarations('constexpr int limit = 42;\n    int local;\n// static Ship* old;'))
    for parts in RULES.values():
        for part in parts:
            assert missing('// ' + part + '\n/* ' + part + ' */', [part])
    # Change the release phase, leave a queued effect, or accept a negative age.
    for path, good, bad in [
        ('planes/arrest_wires.h', '("arresting wires", +[]', '("arresting wires", nullptr, +[]'),
        ('fx/splash_foam.cpp', 'queue.count = 0', 'queue.count = 1'),
        ('ai/tactics.cpp', 'now >= g_lastMerge &&', ''),
        ('fx/night_light.cpp', 'now < k.lastNow', 'now + 1.f < k.lastNow'),
        ('weapons/missiles/missile_flight.cpp', 't >= found->at &&', ''),
        ('ships/deck_crew.cpp', 'g_classes.clear();', '')]:
        source = (ROOT / ROOTS[0] / path).read_text(encoding='utf8')
        assert not missing(source, RULES[path]), path
        assert missing(source.replace(good, bad), RULES[path]), path
    # Mutate the implementation, keeping other reset branches and comments intact.
    host = ROOT / 'src/x64/renderer/src/host_dx11'
    for name, good, bad in [
        ('bsp_r4host.cpp', 'ship = hdecal::HostShip{}', 'ship.count = 0'),
        ('bsp_r4host.cpp', 'tile.pending = false', 'tile.pending = true'),
        ('bsp_r4host.cpp', 'i < 2; ++i) {\n            ctx->ClearUnorderedAccessViewFloat(v5::', 'i < 1; ++i) {\n            ctx->ClearUnorderedAccessViewFloat(v5::'),
        ('bsp_r4host_rt.inl', '    g_histFrame = ~0u - 1;', '    g_histFrame = g_frame;'),
        ('bsp_r4host_rt.inl', 'g_meshVs.erase(piece.second);', ''),
        ('bsp_r4host_rt.inl', 'void forgetWorld() {\n    drain();', 'void forgetWorld() {'),
        ('bsp_r4host_wake.inl', 'forgetRendererWorld();\n        forgetSplashes();', 'forgetSplashes();')]:
        file = host / name
        source = file.read_text(encoding='utf8')
        rules = RULES[file.relative_to(ROOT).as_posix()]
        assert not missing(source, rules) and missing(source.replace(good, bad, 1), rules), (name, good)
    print('mission_state: planted storage, phase, queue, clock, cache, history and worker faults detected')


def main():
    if '--list' in sys.argv:
        sys.stdout.reconfigure(encoding='utf8')
    if '--selftest' in sys.argv:
        selftest()
    allowed = {}
    for line in TABLE.read_text(encoding='utf8').splitlines():
        if not line or line.startswith('#'):
            continue
        path, keys, reason = line.split('\t')
        if not reason.strip() or not keys.strip() or reason.startswith('Review:') or (
                path.startswith(('src/x64/renderer/', 'src/x64/d3d9/')) and not classified(reason)):
            sys.exit('Missing mission state verdict for ' + path)
        allowed.setdefault(path, []).extend(keys.split())
    errors = []
    for path, parts in RULES.items():
        file = ROOT / (path if path.startswith('src/') else ROOTS[0] + '/' + path)
        source = file.read_text(encoding='utf8')
        if not path.startswith('src/') and path not in ('mission/mission_end.h', 'ships/ship_memory.h', 'weapons/missiles/player_shot.h', 'fx/flags.cpp', 'weapons/aa/aa_settings.h'):
            parts = parts + ['mission_end::Registered']
        if '--selftest' in sys.argv:
            for part in parts:
                needle = compact(part)
                assert missing(compact(source).replace(needle, ''), [part]), (path, part)
        errors.extend(f'{file}: missing {part}' for part in missing(source, parts))
    count = 0
    with ThreadPoolExecutor(3) as pool:
        for path, rows in pool.map(scan, files()):
            count += len(rows)
            errors.extend(unlisted(path, rows, allowed.get(path, [])))
            if '--list' in sys.argv:
                for n, key, text in rows:
                    print(f'{path}:{n}\t{key}\t{" ".join(text.split())}')
    for error in errors:
        print(error)
    print(f'mission_state: {count} declarations and members, {len(errors)} errors')
    return int(bool(errors))


if __name__ == '__main__':
    sys.exit(main())
