# data_limits.py - memguard part 3 (23.12): data counts of the release data against the fixed capacities of the code that reads them.
#   python -B tools/checks/data_limits.py [OVERLAY] [--game GAME_DIR] [--plant] [--self-test]
#   OVERLAY = the release data overlay (D:/BSP_work/b2011/data_B2011/overlay); files not in it come from GAME_DIR (default C:/BSP/BSP_Source/out/game).
# menu_maps.py found one such fault (B20.11: side mission group of 37 missions, map with 30 icons -> null read). This check is its general form:
# every rule reads the CAPACITY from the code of this tree (so a code change moves the limit) and the COUNT from the data, and says where each lies.
#   FAIL = the data can write or read past the end of a fixed table (memory fault, wild write, stack overrun)  -> exit 1
#   CUT  = the code stops at its limit and leaves the rest of the data out without a word (no memory fault; the data does not do what it says)
# Rules (name: code capacity <- data):
#   menu_icons   menu_maps.py M1/M2: icons on the map a mission list page looks up <- missions of the page's group (missiontree.lua)
#   formation    FormationSlots slots[24] (ai/formation_members_on_station.cpp; 70EF30 UnitGroup_AddMember writes slot count, no check)
#                <- shipglobals.lua FormationMaxCount (77F940 UnitGroup_JoinOrMerge refuses a merge only above it)
#   profile_names Archive::Names entries_[250] on the stack (mission/archive.h; the reader's list slot BD5470 / BD6010 appends with no check)
#                <- mission ids of missiontree.lua (profile parts missionScores / singleBestScores keep one name per mission)
#   class_ids    Scene vehicleClass_10[4096] (generated_script/xscript9596f0e_types.h, indexed by class id without a check in 9596F0 and 95BA30)
#                <- VehicleClass[id] = of every .lua under scripts/
#   attack_lists SquadronFreeAttackTargets_Load (generated_planes/h9f89f0): keys "0".."23" read (CUT past), strcpy into char name[64] (FAIL at 64+),
#                classFromName over the exe's 97 class name slots, the last one null: an unknown name = strcmp(name, 0) (FAIL) <- squadronfreeattacktargets.lua
#   squad_size   a squadron has kMostInFormation = 5 planes (planes/squadron_record.h: word 6 of its list is the formation number, not a plane); the
#                hangar slot and the squadron cut a larger number (CUT). The script view (script/types.h planes[5], 8BF170 'cmp eax,4') must agree
#                <- scenes: SquadLimit of "PlaneStock N", Count of "Slot N"
# Looked at and left out: "Stock N" / "PlaneStock N" of scenes (46BD10 preloads Stock 1..20 of a shipyard, PlaneStock 1..12, but the stock itself
# is read by 4E82F0 until the first missing number; the multi scenes' Stock 21..58 belong to player slots), squadronfreeattack list length (CUT only).
# Each rule has a plant (--plant): the data or the code is changed in memory so that the rule must report a FAIL (or a CUT for CUT-only rules).
import glob, os, re, struct, sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))
sys.path.insert(0, HERE)
import menu_maps
import functools
# the missiontree walks of menu_maps take seconds on the 1 MB tree; the rules and the plants ask them many times for the same text
menu_maps.strip_lua_keep_keys = functools.lru_cache(maxsize=8)(menu_maps.strip_lua_keep_keys)
menu_maps.group_counts = functools.lru_cache(maxsize=8)(menu_maps.group_counts)

DEFAULT_GAME = 'C:/BSP/BSP_Source/out/game'
OWN = 'src/x64/clean/own/'
SRC = {
    'formation': OWN + 'ai/formation_members_on_station.cpp',
    'archive': OWN + 'mission/archive.h',
    'scene_types': OWN + 'generated_script/xscript9596f0e_types.h',
    'attack': OWN + 'generated_planes/h9f89f0_01.cpp',
    'attack_types': OWN + 'generated_planes/h9f89f0_types.h',
    'roster': OWN + 'planes/squadron_record.h',
    'script_types': OWN + 'script/types.h',
    'preload': OWN + 'generated_scene/xscene46bd10e_01.cpp',
    'shipyard': OWN + 'generated_ships/xships8433c0e_01.cpp',
    'listener': os.path.relpath(menu_maps.LISTENER, ROOT).replace('\\', '/'),
    'last3': os.path.relpath(menu_maps.LAST3, ROOT).replace('\\', '/'),
    'clones': os.path.relpath(menu_maps.CLONES, ROOT).replace('\\', '/'),
}
# the exe's unit class names (data E0CD80; 9F89F0 classFromName compares with 97 entries, but entry 96 is a null pointer: a name that is none of
# these 96 reaches strcmp(name, 0) = a null read). Checked against the exe when one is found.
CLASS_NAMES = ('NULL GAMEENTITY NETENTITY SCRIPTENTITY FRAGILE VEHICLE SHIP DESTROYER SUBMARINE MOTHERSHIP CRUISER CARGO LANDINGSHIP BATTLESHIP '
               'TORPEDOBOAT PLANE LEVELBOMBER TORPEDOBOMBER DIVEBOMBER FIGHTER RECONPLANE SMALLRECONPLANE LARGERECONPLANE KAMIKAZEPLANE PLANESQUADRON '
               'LANDVEHICLE LANDCONVOY LANDFORT COMMANDBUILDING LANDINGPOINT DEVICE DIRECTOR GUN RFS_GUN T_GUN RT_GUN ST_GUN BOMBPLATFORM '
               'MULTIBOMBPLATFORM DEPTHCHARGELAUNCHER CATAPULT BULLET BOMB TORPEDO DEPTHCHARGE DUMMYOBJECT DUMMYTARGET DUMMYKAMIKAZEPLANE '
               'DUMMYSUBMARINE PARATROOPER FLAKBULLET ROCKET WATERMINE DUMMYTARGET_VEHICLE STATIONARY FAKE FAKE_LANDVEHICLE FAKE_BOMB FAKE_SOLDIER '
               'FAKE_WRECK FAKE_BUOY FAKE_CLOUD FAKE_ANIM FAKE_PLANEPART FAKE_SHIPPART NAVPOINT MOVIECAMPOS MOVIECAMLOOKAT LANDSCAPE AIRFIELD SHIPYARD '
               'GAMEPATH ENTITYPATH NETPATH CAMERAPATH HIGHLVLAI CAMERAMOVER SPAWNPOINT CAMERAMOVER_BOMBCAMERA CAMERAMOVER_SUBMARINE CAMERAMOVER_SHIP '
               'CAMERAMOVER_PLANE CAMERAMOVER_LANDBASE CAMERAMOVER_AIRBASE CAMERAMOVER_MOVCAMNEW CAMERAMOVER_MOVCAM CAMERAMOVER_OBJCAM '
               'EDITORCAMERAMOVER SHIPPARTS EVENT TESTOBJ SIMPLEEFF PERIODEFF FREECAMERAPOS FOAM FOAMSOURCE').split()
CLASS_TABLE = 0xE0CD80


def read_bytes(p): return open(p, 'rb').read().decode('latin-1').replace('\r\n', '\n')


class Code:
    """source files of this tree; plants put a changed text in `over`"""
    def __init__(self, root=ROOT, over=None): self.root, self.over = root, dict(over or {})
    def text(self, key):
        rel = SRC.get(key, key)
        return self.over[rel] if rel in self.over else read_bytes(os.path.join(self.root, rel))
    def number(self, key, pattern, what):
        m = re.search(pattern, self.text(key), re.S)
        if not m: raise ValueError('%s: %s not found in %s (the code moved: update data_limits.py)' % (what, pattern, SRC.get(key, key)))
        return int(m[1], 0)


class Data:
    """the release data: the overlay over the game folder (a file of the overlay replaces the game's whole file); plants add / change texts"""
    def __init__(self, overlay, game, over=None):
        self.dirs = [d for d in (overlay, game) if d and os.path.isdir(d)]
        self.over = {k.lower(): v for k, v in (over or {}).items()}
        self._files = None; self._texts = {}; self._paths = {}; self.maxima = {}
    def _find(self, rel):
        if rel in self._paths: return self._paths[rel]
        for d in self.dirs:                                    # the overlay first
            p = os.path.join(d, rel)
            if os.path.isfile(p): return p
            cur = d                                            # Linux: DLC.lua is not dlc.lua for the file system; inside the loop, so the overlay's file wins
            for part in rel.split('/'):
                hit = sorted(x for x in os.listdir(cur) if x.lower() == part.lower()) if os.path.isdir(cur) else []
                if not hit: break
                cur = os.path.join(cur, hit[0])
            else:
                if os.path.isfile(cur): self._paths[rel] = cur; return cur
        return None
    def names(self, prefix, ext):
        """relative names (lower case) of the files under prefix with this ending, in the overlay, the game and the plants"""
        key = (prefix, ext)
        if self._files is None: self._files = {}
        if key not in self._files:
            got = set()
            for d in self.dirs:
                for p in glob.glob(os.path.join(d, prefix, '**', '*' + ext), recursive=True):
                    rel = os.path.relpath(p, d).replace('\\', '/').lower()
                    self._paths.setdefault(rel, p)
                    got.add(rel)
            self._files[key] = got
        return sorted(self._files[key] | set(k for k in self.over if k.startswith(prefix) and k.endswith(ext)))
    def text(self, rel):
        rel = rel.lower()
        if rel in self.over: return self.over[rel]
        if rel not in self._texts:
            p = self._find(rel)
            if p is None: raise FileNotFoundError(rel)
            self._texts[rel] = read_bytes(p)
        return self._texts[rel]
    def where(self, rel):
        rel = rel.lower()
        if rel in self.over: return '<plant>/' + rel
        p = self._find(rel); return p.replace('\\', '/') if p else rel


# ---- rules: each returns [(severity, text)]
def rule_menu_icons(code, data):
    tree = data.text('scripts/datatables/missiontree.lua')
    bad = menu_maps.run(None, listen_src=code.text('listener'), last3_src=code.text('last3'), clones_src=code.text('clones'), tree=tree)[0]
    return [('FAIL', 'menu_icons ' + b) for b in bad]


def rule_formation(code, data):
    cap = code.number('formation', r'Slot\s+slots\[(\d+)\]', 'FormationSlots')
    bases = [code.number(OWN + 'exe/addresses.h', key + r' = (0x[0-9A-F]+)', 'formation shape')
             for key in ('data_E08FE0', 'data_E090A8', 'data_E09170')]
    shape = min(b-a for a, b in zip(bases, bases[1:])) // struct.calcsize('<ff')  # 70ED30: shape tables E08FE0 / E090A8 / E09170 are 0xC8 apart = 25 entries
    m = re.search(r'\["FormationMaxCount"\]\s*=\s*([0-9.]+)', strip_comments(data.text('scripts/datatables/shipglobals.lua')))
    if not m: return [('FAIL', 'formation: shipglobals.lua has no FormationMaxCount (GameSettings +420h stays as the exe sets it)')]
    n = float(m[1]); out = []
    if n > cap:
        out.append(('FAIL', 'formation: FormationMaxCount %g (%s) > %d member slots of a unit group (%s): member %d writes over the count at +4F8h, then wild writes'
                    % (n, data.where('scripts/datatables/shipglobals.lua'), cap, SRC['formation'], cap + 1)))
    if n > shape:
        out.append(('FAIL', 'formation: FormationMaxCount %g > %d entries of the shape tables E08FE0 (70ED30 reads past them)' % (n, shape)))
    return out


def mission_ids(tree):
    t = menu_maps.strip_lua_keep_keys(tree)
    ids = [tree[m.start(1):m.end(1)] for m in re.finditer(r'\["id"\]\s*=\s*"([^"]*)"', tree) if t[m.start()] == '[']
    return ids


def rule_profile_names(code, data):
    cap = code.number('archive', r'Entry\s+entries_\[(\d+)\]', 'Archive::Names')
    tree = data.text('scripts/datatables/missiontree.lua')
    counts = menu_maps.group_counts(tree); n = sum(counts); ids = set(mission_ids(tree)) or set(range(n))
    n = max(n, len(ids))
    if n > cap:
        return [('FAIL', 'profile_names: %d missions in %s > %d names of Archive::Names (%s): reading a profile part missionScores / singleBestScores '
                 'with more names overruns the 0x7D4-byte list on the stack (the reader BD5470 appends without a check)' % (n, data.where('scripts/datatables/missiontree.lua'), cap, SRC['archive']))]
    return []


def strip_comments(t):
    t = re.sub(r'--\[(=*)\[.*?\]\1\]', lambda m: '\n' * m[0].count('\n'), t, flags=re.S)
    return re.sub(r'--[^\n]*', '', t)


def rule_class_ids(code, data):
    cap = code.number('scene_types', r'vehicleClass_10\[(\d+)\]', 'Scene class table')
    worst = []
    for rel in data.names('scripts/', '.lua'):
        for m in re.finditer(r'(?m)^\s*VehicleClass\s*\[\s*(-?\d+)\s*\]\s*=', strip_comments(data.text(rel))):
            k = int(m[1])
            if k >= cap or k < 0: worst.append((k, rel))
    return [('FAIL', 'class_ids: VehicleClass[%d] in %s outside the %d entries of the scene class table (%s; 9596F0 / 95BA30 index it without a check)'
             % (k, data.where(rel), cap, SRC['scene_types'])) for k, rel in worst]


def defined_classes(data):
    got = set()
    for rel in data.names('scripts/', '.lua'):
        got.update(int(m[1]) for m in re.finditer(r'(?m)^\s*VehicleClass\s*\[\s*(-?\d+)\s*\]\s*=', strip_comments(data.text(rel))))
    return got


def rule_prepare_class(code, data):
    """PrepareClass(N) with a number no VehicleClass has: VehicleClass_GetOrCreate (964790) indexes the nil entry and the Lua error ends the
    script function there (the precache lines after it are skipped). The code must survive it (memguard 24.12, CHG01: the error left 964790
    past its LuaObjects, a tracker in a dead frame); the data should not ask for it. CUT, not FAIL: the shipped game has such lines, too."""
    have = defined_classes(data); worst = []
    for rel in data.names('scripts/missions/', '.lua'):
        for m in re.finditer(r'\bPrepareClass\s*\(\s*(\d+)\s*\)', strip_comments(data.text(rel))):
            if int(m[1]) not in have: worst.append((int(m[1]), rel))
    return [('CUT', 'prepare_class: PrepareClass(%d) in %s, but no VehicleClass[%d] in the data: 964790 runs into a Lua error, the rest of the function is skipped' % (k, data.where(rel), k)) for k, rel in worst]


def rule_attack_lists(code, data, names=None):
    rel = 'scripts/datatables/squadronfreeattacktargets.lua'
    try: t = strip_comments(data.text(rel))
    except FileNotFoundError: return []
    src = code.text('attack')
    keys = code.number('attack', r'for \(s32 i = 0; i < (\d+); \+\+i\) \{\s*exe::FormatString4', 'attack list keys')
    room = code.number('attack_types', r'char name\[(\d+)\];', 'Scratch name')
    known = code.number('attack', r'classFromName.*?for \(s32 i = 0; i < (\d+);', 'classFromName')
    names = list(names or CLASS_NAMES)[:known]
    loaded = re.findall(r'load\(kText_(\w+),', src)
    out = []
    for m in re.finditer(r'AttackLists\s*\[\s*"(\w+)"\s*\]\s*=\s*\{(.*?)\}', t, re.S):
        weapon, body = m[1], m[2]
        if weapon not in loaded: continue
        for e in re.finditer(r'\[\s*"?(-?\d+)"?\s*\]\s*=\s*("([^"]*)"|-?\d+)', body):
            k, name = int(e[1]), e[3]
            if not 0 <= k < keys: out.append(('CUT', 'attack_lists: AttackLists["%s"]["%d"] is never read (9F89F0 reads keys 0..%d)' % (weapon, k, keys - 1)))
            if name is None: continue
            if len(name) + 1 > room:
                out.append(('FAIL', 'attack_lists: AttackLists["%s"]["%d"] name of %d characters: strcpy into char name[%d] (%s) overruns the stack'
                            % (weapon, k, len(name), room, SRC['attack_types'])))
            elif name not in names:
                out.append(('FAIL', 'attack_lists: AttackLists["%s"]["%d"] = "%s" is no unit class name: classFromName (9F89F0) compares it with all %d entries '
                            'of E0CD80 and entry %d is a null pointer -> strcmp reads address 0' % (weapon, k, name, known, len(CLASS_NAMES))))
    return out


SCENES = 'universe/scenes/missions/'
BLOCK = re.compile(r'"(PlaneStock|Slot|Stock) (\d+)" \{(.*?)\n\s*\}', re.S)


def scene_blocks(data):
    for rel in data.names(SCENES, '.scn'):
        t = data.text(rel)
        for m in BLOCK.finditer(t): yield rel, m[1], int(m[2]), m[3]


def rule_squad_size(code, data):
    roster = code.number('roster', r'constexpr std::int32_t kMostInFormation = (\d+);', 'planes of a squadron')
    view = code.number('script_types', r'static constexpr int32_t kMostPlanes = (\d+);', 'script squadron view')
    out, cut = [], {}
    if roster != view: out.append(('FAIL', 'squad_size: %s says %d planes, the script view (%s) %d' % (SRC['roster'], roster, SRC['script_types'], view)))
    for rel, kind, n, body in scene_blocks(data):
        for key, v in re.findall(r'\b(SquadLimit|Count) = E \w+ :"? *(\d+)', body):
            if (kind, key) not in (('PlaneStock', 'SquadLimit'), ('Slot', 'Count')): continue
            v = int(v)
            if v > roster: cut.setdefault((kind, key, v), []).append(rel)
    for (kind, key, v), rels in sorted(cut.items()):
        out.append(('CUT', 'squad_size: %d scene(s) give %s %s %d > %d planes of a squadron (%s): it gets %d, e.g. %s'
                    % (len(rels), kind, key, v, roster, SRC['roster'], roster, rels[0])))
    return out


RULES = [('menu_icons', rule_menu_icons), ('formation', rule_formation), ('profile_names', rule_profile_names), ('class_ids', rule_class_ids),
         ('attack_lists', rule_attack_lists), ('squad_size', rule_squad_size), ('prepare_class', rule_prepare_class)]


# Additional bounded readers. Each scan yields (rule, requested room, location).
# Keep maxima only, so a plant can check the exact boundary without release data.
LIMITS = 'shared/limits.h'
AIR = 'planes/airgroup.h'
FIRE = 'ships/fire_team.h'
INI = 'bin/bsp_ultra.ini'
PROFILE = 'profiles/airgroup_presets.ini'
VEHICLES = 'scripts/datatables/autoload/vehicleclasses.lua'
MISSION = 'scripts/missions/plant.lua'


STRINGS = [
    ('language', 'loc', 'language', 'mission/languages.cpp', r'char wanted\[(\d+)\]'),
    ('helm_test', 'helm', 'test', 'ai/helm_law.cpp', r'char test\[(\d+)\]'),
    ('fleet_actions', 'fleet', 'test_actions', 'ai/tactics.cpp', r'char testActions\[(\d+)\]'),
    ('retired_path', 'debug', 'watch_retired', 'shared/retired_watch.cpp', r'char path\[(\d+)\]'),
    ('heel_text', 'heel', 'type_bb', 'ships/heel.cpp', r'kKeys\[kHeelKinds\].*?char text\[(\d+)\]'),
    ('sink_text', 'sinking', 'type_bb', 'ships/heel.cpp', r'kKeys\[sinking::kKinds\].*?char text\[(\d+)\]'),
]


def languages(data):
    yield 'languages', sum('/' not in p[len('lockit/'):] for p in data.names('lockit/', '.lng')), 'lockit/*.lng'


def settings(data):
    for rel in (INI, 'boot.ini'):
        try: lines = data.text(rel).splitlines()
        except FileNotFoundError: continue
        section = ''
        for line in lines:
            line = line.strip()
            if line.startswith('['):
                section = line[1:].partition(']')[0].lower()
                continue
            key, _, value = line.partition('=')
            key = key.strip().lower()
            for name, group, field, _, _ in STRINGS:
                if section == group and (field == key or field == 'type_bb' and key.startswith('type_')):
                    yield name, len(value.strip()) + 1, rel + ' ' + key
                    if field == 'type_bb':
                        yield name.replace('_text', '_values'), len(value.partition(';')[0].split(',')), rel + ' ' + key
            if (section, key) == ('airgroup', 'test_actions'):
                yield key, len(value.strip()) + 1, rel
            if (section == 'crew' and key in ('gun_most', 'fire_ships', 'fire_hoses_most', 'fire_hoses_total')
                    or section == 'flags' and key == 'flags_quality'):
                m = re.match(r'\s*([+-]?\d+)', value)
                if m: yield key, int(m[1]), rel


def profiles(data):
    try: lines = data.text(PROFILE).splitlines()
    except FileNotFoundError: return
    carrier = None
    for line in lines:
        if line.startswith('['): carrier = re.match(r'\[carrier (\d+)', line)
        if not carrier: continue
        key, _, value = line.partition('=')
        where = PROFILE + ' ' + carrier[0] + '] ' + key
        if key == 'chosen' and value.strip().isdigit():
            yield 'chosen', int(value), where
        if not re.fullmatch(r'p\d+', key): continue
        yield 'presets', int(key[1:]), where
        fields = value.split(';')
        if len(fields) < 4: continue
        yield 'preset_name', len(fields[0]) + 1, where
        for name, field in zip(('share', 'squad', 'want'), fields[1:]):
            parts = field.split(',')
            yield 'preset_' + name, len(parts), where
            if name == 'squad':
                for part in parts:
                    if part.strip().isdigit(): yield 'preset_planes', int(part), where


def scene_tables(data):
    # Numbered children restart for each base. Count siblings, not the
    # largest suffix in a file containing several independent carriers.
    for rel in data.names(SCENES, '.scn'):
        stack = [{}]
        for m in re.finditer(r'"([^"]*)"(?:\s*(\{))?|([{}])', data.text(rel)):
            if m[3] == '}':
                if len(stack) > 1: stack.pop()
            elif m[2] or m[3]:
                if m[2] and re.fullmatch(r'Hangar \d+', m[1]):
                    # Empty editor placeholders have no target.
                    end = data.text(rel).find('}', m.end())
                    if re.search(r'\bObject\s*=\s*R\s*"[^"]+"', data.text(rel)[m.end():end]):
                        stack[-1]['hangars'] = stack[-1].get('hangars', 0) + 1
                        yield 'hangars', stack[-1]['hangars'], rel
                kind = re.fullmatch(r'(PlaneStock|Slot) \d+', m[1] or '')
                if kind:
                    name = 'air_stock' if kind[1] == 'PlaneStock' else 'air_slots'
                    if name == 'air_stock': yield 'party_stock', int(m[1].split()[1]), rel
                    stack[-1][name] = stack[-1].get(name, 0) + 1
                    yield name, stack[-1][name], rel
                stack.append({})


def scripts(data):
    # Mask strings before matching calls, retaining literal field keys.
    token = re.compile(r'''("(?:\\.|[^"\\])*"|'(?:\\.|[^'\\])*'|--\[(=*)\[.*?\]\2\]|--[^\n]*|\[(=*)\[.*?\]\3\])''', re.S)
    def mask(m):
        return m[0] if m[0][1:-1] in ('Idle', 'Traffic', 'Equipments', 'Ammo', 'pathID') else ' '
    for rel in data.names('scripts/', '.lua'):
        t = data.text(rel)
        if not re.search(r'VehicleClass|UnloadClass|IsClassChanged|LuaObjectives_', t): continue
        t = token.sub(mask, t)
        for m in re.finditer(r'\b(UnloadClass|IsClassChanged|LuaObjectives_(?:AddUnit|RemoveUnit|Add|Completed|Failed))\s*\(([^()]*)\)', t):
            args = m[2].split(',')
            name = {'UnloadClass': 'class_place', 'IsClassChanged': 'class_swap'}.get(m[1], 'objective_player')
            for arg in (args if name == 'class_place' else args[1:2] if name == 'objective_player' else args[:1]):
                if arg.strip().isdigit(): yield name, int(arg) + 1, rel + ' ' + m[1] + ' index ' + arg.strip()
        if 'VehicleClass' not in t: continue
        # Each equipment option is a separate loadout. The numeric keys
        # within it are mount IDs, not dense array offsets.
        for cls in re.finditer(r'\bVehicleClass\s*\[\s*(\d+)\s*\]\s*=\s*\{', t):
            where = rel + ' VehicleClass[' + cls[1] + ']'
            stack = ['class']
            paths = set()
            for m in FIELD.finditer(t, cls.end()):
                if m[0] == '}':
                    stack.pop()
                    if not stack: break
                elif m[3]:
                    if stack == ['class', 'Equipments', 'item', 'item'] and m[1] == 'Ammo':
                        yield 'rack_rounds', int(m[3]), where
                    if stack == ['class', 'Traffic', 'item'] and m[1] == 'pathID':
                        paths.add(int(m[3]))
                        yield 'crew_paths', len(paths), where
                else:
                    stack.append(m[1] or 'item')
                    if stack == ['class', 'Idle', 'item']:
                        posts += 1
                        yield 'crew_posts', posts, where
                    if stack == ['class', 'Equipments', 'item']: racks = 0
                    if stack == ['class', 'Equipments', 'item', 'item']:
                        racks += 1
                        yield 'plane_racks', racks, where
                    if stack == ['class', 'Idle']: posts = 0


FIELD = re.compile(r'''(?:\[\s*(?:["'](\w+)["']|(\d+))\s*\]\s*=\s*(?:(\d+)\b|\{))|[{}]''')


AWARDS = 'scripts/datatables/achievements.lua'


def awards(data):
    text = strip_comments(data.text(AWARDS))
    for params in re.findall(r'\["Params"\]\s*=\s*\{([^{}]*)\}', text):
        # readLimits probes individual keys, including after holes.
        last = implicit = 0
        for item in params.split(','):
            if not item.strip(): continue
            key = re.match(r'\s*\[\s*(\d+)\s*\]\s*=', item)
            if not key: implicit += 1
            last = max(last, int(key[1]) if key else implicit)
        yield 'award_params', last, AWARDS


def atlases(data):
    for folder in ('interface/', 'particles/', 'models/', 'terrain/'):
        for rel in data.names(folder, '.ats'):
            for word in re.findall(r'(?im)^[ \t]*Param[ \t]+[UV][12][ \t]+(\S+)', data.text(rel)):
                yield 'atlas_number', len(word) + 1, rel


def particles(data):
    for rel in data.names('particles/', '.pes'):
        stack = []
        pending = ''
        for line in data.text(rel).splitlines():
            line = line.split('//')[0].strip()
            if not line: continue
            if line.startswith('}'):
                if stack: stack.pop()
                continue
            if not line.startswith('{'): pending = line.split()[0]
            if '{' not in line: continue
            if stack:
                owner, counts = stack[-1]
                counts[pending] = counts.get(pending, 0) + 1
                if (owner, pending) in PARTICLES:
                    yield PARTICLES[owner, pending], counts[pending], rel
            stack.append((pending, {}))
            pending = ''


PARTICLES = {('ParticleSystem', 'Emitter'): 'system_emitters', ('ParticleSystem', 'Layer'): 'system_layers',
             ('Emitter', 'Emitter'): 'child_emitters', ('Emitter', 'Particle'): 'emitter_particles'}


def particle_file(parent, child, n):
    kind = {'Layer': '', 'Emitter': ' SphereEmitter', 'Particle': ' SpriteParticle'}[child]
    body = ''.join('%s test%d%s\n{\n}\n' % (child, i, kind) for i in range(n))
    if parent == 'Emitter': body = 'Emitter root SphereEmitter\n{\n' + body + '}\n'
    return {'particles/plant.pes': 'ParticleSystem test\n{\n' + body + '}\n'}


def meshes(data):
    sys.path.insert(0, os.path.join(ROOT, 'tools/build'))
    try: from mesh_streams_check import chunks, subset_head, MESHES
    finally: sys.path.pop(0)
    for rel in data.names('models/', '.mmod'):
        if rel in data.over: raw = data.over[rel]
        else:
            with open(data._find(rel), 'rb') as f: raw = f.read()
        for root, b, e in chunks(raw, 0, len(raw)):
            if root.lower() != 'mmod': continue
            for tag, a, z in chunks(raw, b + 4, e):
                if tag.lower() != 'resource': continue
                for kind, start, end in chunks(raw, a, z):
                    if kind.lower() not in MESHES: continue
                    streams = 0
                    for key, i, j in chunks(raw, start + 4, end):
                        if key.lower() == 'vertexstream': streams += 1
                        if key.lower() != 'subset': continue
                        at = subset_head(raw, i, j)
                        if at is None: raise ValueError('broken subset in ' + rel)
                        n = sum(k.lower() == 'vertexstreamindex' and y-x >= 4 for k, x, y in chunks(raw, at, j))
                        yield 'section_streams', n, rel
                    yield 'mesh_streams', streams, rel


def mesh_file(n, subset):
    def chunk(key, body):
        return struct.pack('<I', len(key)) + key + struct.pack('<I', len(body)) + body
    zero = bytes(4)
    body = chunk(b'VertexStream', zero) * (1 if subset else n)
    if subset: body += chunk(b'Subset', bytes(24) + chunk(b'VertexStreamIndex', zero) * n)
    return {'models/plant.mmod': chunk(b'MMOD', zero + chunk(b'Resource', chunk(b'Mesh', zero + body)))}


def vehicle(field, body):
    return {VEHICLES: 'VehicleClass[1] = {["%s"]={%s}}' % (field, body)}


def preset(field, n):
    parts = ['Test', '1,2,3', '1,2,3', '1,2,3']
    if field == 'name': parts[0] = 'X' * (n-1)
    if field == 'planes': parts[2] = '%d,1,1' % n
    if field in ('share', 'squad', 'want'):
        parts[['name', 'share', 'squad', 'want'].index(field)] = ','.join(['1'] * n)
    lines = ['[carrier 1]', 'chosen=%d' % (n if field == 'chosen' else 1)]
    for i in range(n if field == 'presets' else 1): lines.append('p%d=%s' % (i+1, ';'.join(parts)))
    return {PROFILE: '\n'.join(lines)}


TABLES = {}


def table(name, scan, source, pattern, sample, severity='CUT'):
    def capacity(code):
        n = code.number(OWN + source, pattern, name)
        if name == 'plane_racks':
            n = min(n, code.number(OWN + 'planes/airframe.h', r'struct DeviceLinks.*?capacity = (\d+)', name),
                    code.number(OWN + 'planes/planes_types.h', r'struct RackSlots.*?items\[(\d+)\]', name))
        if name == 'fire_hoses_total': n *= code.number(OWN + FIRE, r'kShipSets = (\d+)', name)
        return n

    def check(code, data):
        cap = capacity(code)
        if scan not in data.maxima:
            best = data.maxima[scan] = {}
            for key, n, where in scan(data):
                if key not in best or n > best[key][0]: best[key] = n, where
        n, where = data.maxima[scan].get(name, (0, 'no matching input'))
        if name == 'rack_rounds' and n > cap:
            where += ', physical objects only, surplus ammo retained'
        return [(severity if n > cap else 'OK', '%s: peak %d / %d (%s)' % (name, n, cap, where))]
    TABLES[name] = capacity, sample, severity, check


def register():
    table('award_params', awards, 'mission/awards.cpp', r'kMostLimits = (\d+)',
          lambda n: {AWARDS: 'Achievements["a"]={["Params"]={' + '1,'*n + '}}'})
    table('hangars', scene_tables, 'planes/airfield.cpp', r'kMostTargets = (\d+)',
          lambda n: {SCENES+'plant.scn': ''.join('"Hangar %d" { Object = R "h%d" ; }\n' % (i+1,i+1) for i in range(n))})
    table('atlas_number', atlases, 'scene/texture_atlas.cpp', r'char copy\[(\d+)\]',
          lambda n: {'particles/test.ats': 'TextureAtlas t.dds\n{\nTextureItem t.dds\n{\nParam U1 %s\n}\n}' % ('0'*(n-1))})
    for (parent, child), name in PARTICLES.items():
        owner = 'SystemKind' if parent == 'ParticleSystem' else 'EmitterKind'
        table(name, particles, 'effects/particle_kinds.h', r'struct %s : CountedObject.*?kMost%ss = (\d+)' % (owner, child),
              functools.partial(particle_file, parent, child))
    table('languages', languages, 'mission/languages.cpp', r'kMost = (\d+)',
          lambda n: {'lockit/bsp_%d.lng' % i: 'lanfile "x"' for i in range(n)})
    for name, group, key, src, pattern in STRINGS:
        table(name, settings, src, pattern, lambda n, g=group, k=key: {INI: '[%s]\n%s=%s' % (g, k, 'x'*(n-1))})
        if key == 'type_bb':
            table(name.replace('_text', '_values'), settings, src, pattern.replace('char text', 'float f'),
                  lambda n, g=group: {INI: '[%s]\ntype_BB=%s' % (g, ','.join(['1']*n))})
    table('party_stock', scene_tables, 'planes/air_base.cpp', r'void registerPartyStock.*?i <= (\d+)',
          lambda n: {SCENES+'plant.scn': ''.join('"PlaneStock %d" { Type = E Class : 1 ; }\n' % (i+1) for i in range(n))})
    for key, src, pattern in [
        ('gun_most', 'ships/gun_crew.h', r'kMostPostsInClass = (\d+)'),
        ('fire_ships', FIRE, r'kShipSets = (\d+)'),
        ('fire_hoses_most', FIRE, r'kMostHoses = (\d+)'),
        ('fire_hoses_total', FIRE, r'kMostHoses = (\d+)'),
        ('flags_quality', 'fx/flags.cpp', r'menuQuality > (\d+)'),
        ('test_actions', 'planes/airgroup.cpp', r'char list\[(\d+)\]')]:
        section = {'flags_quality': 'flags', 'test_actions': 'airgroup'}.get(key, 'crew')
        table(key, settings, src, pattern, lambda n, k=key, s=section:
              {INI: '[%s]\n%s=%s' % (s, k, 'X'*(n-1) if k == 'test_actions' else n)})
    for field, pattern in [('presets', r'kPresets = (\d+)'), ('chosen', r'kPresets = (\d+)'),
                           ('name', r'struct Preset \{ char name\[(\d+)\]'), ('planes', r'kMostPerSquadron = (\d+)'),
                           *[(k, r'kRoles = (\d+)') for k in ('share', 'squad', 'want')]]:
        table(field if field in ('presets', 'chosen') else 'preset_'+field, profiles, AIR, pattern,
              functools.partial(preset, field))
    for key, field, pattern in [('air_stock', 'PlaneStock', r'StockIn in\[(\d+)\]'),
                                ('air_slots', 'Slot', r'SlotView views\[(\d+)\]')]:
        table(key, scene_tables, 'planes/airgroup.cpp', pattern, lambda n, k=field:
              {SCENES+'plant.scn': '"Base" {\n' + ''.join('"%s %d" {\n Count = E PlaneCount : 1 ;\n}\n' % (k, i+1) for i in range(n)) + '}'})
    for key, call in [('class_place', 'UnloadClass'), ('class_swap', 'IsClassChanged')]:
        table(key, scripts, LIMITS, r'kUnitClasses = (0x\w+)', lambda n, c=call: {MISSION: '%s(%d)' % (c, n-1)}, 'FAIL')
    table('objective_player', scripts, 'script/types.h', r'kPlayers = (\d+)',
          lambda n: {MISSION: 'LuaObjectives_Add(nil,%d,"x","x","primary")' % (n-1)})
    table('crew_posts', scripts, 'ships/gun_crew.h', r'kMostPostsInClass = (\d+)',
          lambda n: vehicle('Idle', ''.join('[%d]={["posID"]=%d},' % (i,i) for i in range(1,n+1))))
    table('crew_paths', scripts, 'ships/deck_crew.cpp', r'kMostPaths = (\d+)',
          lambda n: vehicle('Traffic', ''.join('[%d]={["pathID"]=%d},' % (i,i) for i in range(1,n+1))))
    table('plane_racks', scripts, LIMITS, r'kRacksPerPlane = (\d+)',
          lambda n: vehicle('Equipments', '[1]={' + ''.join('[%d]={["Platform"]=1},' % (i+1) for i in range(n)) + '}'), 'FAIL')
    table('rack_rounds', scripts, LIMITS, r'kRoundsPerRack = (\d+)',
          lambda n: vehicle('Equipments', '[1]={[1]={["Ammo"]=%d}}' % n))
    table('mesh_streams', meshes, LIMITS, r'#define BSP_MAX_VERTEX_STREAMS (\d+)', lambda n: mesh_file(n, False))
    table('section_streams', meshes, LIMITS, r'kMaxSectionStreams = (\d+)', lambda n: mesh_file(n, True))


register()
RULES.extend((key, spec[-1]) for key, spec in TABLES.items())


def legacy_boundaries(code):
    """Small stand-alone fixtures for the original rules, independent of the release."""
    tree = 'scripts/datatables/missiontree.lua'
    attack = 'scripts/datatables/squadronfreeattacktargets.lua'
    cap = code.number('archive', r'Entry\s+entries_\[(\d+)\]', 'Archive::Names')
    slots = code.number('formation', r'Slot\s+slots\[(\d+)\]', 'FormationSlots')
    classes = code.number('scene_types', r'vehicleClass_10\[(\d+)\]', 'class table')
    keys = code.number('attack', r'for \(s32 i = 0; i < (\d+); \+\+i\) \{\s*exe::FormatString4', 'attack keys')
    room = code.number('attack_types', r'char name\[(\d+)\];', 'attack name')
    roster = code.number('roster', r'constexpr std::int32_t kMostInFormation = (\d+);', 'roster')
    view = code.number('script_types', r'static constexpr int32_t kMostPlanes = (\d+);', 'view')
    cases = [
        ('formation', 'FAIL', {'scripts/datatables/shipglobals.lua': 'ShipGlobals["FormationMaxCount"]=%d' % (slots+1)}),
        ('profile_names', 'FAIL', {tree: 'MissionTree["missionGroups"]={{["missions"]={' +
                                   ','.join('{["id"]="%d"}' % i for i in range(cap+1)) + '}}}'}),
        ('class_ids', 'FAIL', {VEHICLES: 'VehicleClass[%d]={}' % classes}),
        ('prepare_class', 'CUT', {MISSION: 'PrepareClass(1)'}),
        ('attack_lists', 'CUT', {attack: 'AttackLists["Strike"]={' +
                                 ','.join('["%d"]="CARGO"' % i for i in range(keys+1)) + '}'}),
        ('attack_lists', 'FAIL', {attack: 'AttackLists["Strike"]={["0"]="%s"}' % ('X'*room)}),
        *[('squad_size', severity, {SCENES+'plant.scn': '"Slot 1" {\nCount = E PlaneCount : %d ;\n}' % (n+1)})
          for n, severity in ((roster, 'CUT'),)],
    ]
    # The release clones one icon per mission. Move a clone to another map
    # in memory so a single mission needs exactly one more icon than exists.
    clones = menu_maps.clone_maps(code.text('clones'))
    groups = ['{["missions"]={}}'] * (max(clones) + 1)
    groups[1] = '{["missions"]={{}}}'
    tiny = Data(None, None, {tree: 'MissionTree["missionGroups"]={' + ','.join(groups) + '}'})
    moved = code.text('clones').replace('self->guiWidget_114, self->field_%X)' % clones[1],
                                       'self->guiWidget_114, self->field_%X)' % clones[2])
    altered = Code(code.root, {**code.over, SRC['clones']: moved})
    errors = rule_menu_icons(altered, tiny)
    caught = not rule_menu_icons(code, tiny) and any('1 missions' in msg and '0 icons' in msg for _, msg in errors)
    print('plant', 'caught' if caught else 'MISSED', 'FAIL menu_icons one mission without an icon')
    missed = [] if caught else ['menu_icons']
    for rule, want, files in cases:
        hits = [msg for status, msg in run(code, Data(None, None, files), rule)
                if status == want and 'data file missing' not in msg]
        if not hits: missed.append(rule)
        print('plant', 'caught' if hits else 'MISSED', want, hits[0][:125] if hits else rule)
    return missed


def boundaries(code):
    missed = []
    for name, (capacity, sample, severity, check) in TABLES.items():
        cap = capacity(code)
        for n, want in [(cap, 'OK'), (cap+1, severity)]:
            result, = check(code, Data(None, None, sample(n)))
            ok = result[0] == want and 'peak %d / %d ' % (n, cap) in result[1]
            if not ok: missed.append(name)
            if not ok or n > cap: print('plant', 'caught' if ok else 'MISSED', *result)
    return missed


def exe_class_names():
    """the 97 names at E0CD80 of the game's exe, if one is at hand (BSP_GAME_EXE, assets/ref of this tree or of C:/BSP/BSP_Source)"""
    for p in (os.environ.get('BSP_GAME_EXE'), ROOT + '/assets/ref/bsp_hybrid.exe', 'C:/BSP/BSP_Source/assets/ref/bsp_hybrid.exe'):
        if p and os.path.isfile(p): break
    else: return None
    d = open(p, 'rb').read(); pe = struct.unpack_from('<I', d, 0x3C)[0]; n = struct.unpack_from('<H', d, pe + 6)[0]
    opt = struct.unpack_from('<H', d, pe + 20)[0]; base = struct.unpack_from('<I', d, pe + 52)[0]
    secs = [struct.unpack_from('<IIII', d, pe + 24 + opt + 40 * i + 8) for i in range(n)]
    def off(a):
        for vs, va, rs, ro in secs:
            if va <= a - base < va + rs: return a - base - va + ro
    out = []
    for i in range(97):
        q = struct.unpack_from('<I', d, off(CLASS_TABLE + 4 * i))[0]; o = off(q)
        out.append(d[o:d.index(b'\0', o)].decode('latin-1') if o is not None else None)
    return out


def run(code, data, only=None):
    out = []
    for name, rule in RULES:
        if only and name != only: continue
        try: out += rule(code, data)
        except FileNotFoundError as e: out.append(('FAIL', '%s: data file missing: %s' % (name, e)))
    return out


# ---- plants: one per rule; each must make its rule report (FAIL, or CUT for the CUT-only rule)
def _grow_group(tree, group, times):
    """missiontree with the missions of `group` repeated `times` times (more missions than icons / profile names)"""
    s = menu_maps.strip_lua_keep_keys(tree)
    m = re.search(r'MissionTree\s*\[\s*"missionGroups"\s*\]\s*=\s*\{', s)
    i, depth, g = m.end(), 1, -1
    while i < len(s):
        ch = s[i]
        if ch == '{':
            if depth == 1: g += 1
            elif depth == 2 and g == group and re.search(r'\["missions"\]\s*=\s*$', s[max(0, i - 40):i]):
                j, d = i, 0
                while True:
                    if s[j] == '{': d += 1
                    elif s[j] == '}':
                        d -= 1
                        if d == 0: break
                    j += 1
                inner = tree[i + 1:j].rstrip()
                if not inner.endswith(','): inner += ','
                return tree[:i + 1] + inner * times + tree[j:]
            depth += 1
        elif ch == '}': depth -= 1
        i += 1
    raise ValueError('group %d not found' % group)


def plants(code, data):
    tree = data.text('scripts/datatables/missiontree.lua')
    ship = data.text('scripts/datatables/shipglobals.lua')
    att = 'scripts/datatables/squadronfreeattacktargets.lua'
    cases = [
        ('menu_icons', 'missiontree without the side groups', dict(data={'scripts/datatables/missiontree.lua': menu_maps._drop_groups(tree, 4)})),
        ('menu_icons', 'listener with the exe maps (B20.11)', dict(code={SRC['listener']: re.sub(r'(kPageMapOffset\[\d+\]\s*=\s*)\{[^}]*\}', r'\1{0, 0, 0, 0, 0x30C, 0x308, 0x30C, 0x308, 0x318}', code.text('listener'))})),
        ('formation', 'FormationMaxCount 25', dict(data={'scripts/datatables/shipglobals.lua': re.sub(r'(\["FormationMaxCount"\]\s*=\s*)[0-9.]+', r'\g<1>25', ship)})),
        ('formation', 'code with 16 slots', dict(code={SRC['formation']: code.text('formation').replace('Slot slots[24];', 'Slot slots[16];')})),
        ('profile_names', 'side group x8 (more than 250 missions)', dict(data={'scripts/datatables/missiontree.lua': _grow_group(tree, 3, 8)})),
        ('class_ids', 'VehicleClass[4096] in an autoload file', dict(data={'scripts/datatables/autoload/zz_plant_class.lua': 'VehicleClass[4096] = {}\n'})),
        ('attack_lists', 'unknown class name', dict(data={att: 'AttackLists = {}\nAttackLists["DiveBomb"] = {\n ["1"] = "BATTLESHIPS",\n}\n'})),
        ('attack_lists', 'name of 70 characters', dict(data={att: 'AttackLists = {}\nAttackLists["Strike"] = {\n ["1"] = "%s",\n}\n' % ('X' * 70)})),
        ('prepare_class', 'PrepareClass(4095) in a mission', dict(data={'scripts/missions/zz_plant.lua': 'function luaPrecacheUnits()\n\tPrepareClass(4095)\nend\n'}), 'CUT'),
        ('squad_size', 'PlaneStock SquadLimit 9', dict(data={'universe/scenes/missions/zz_plant.scn': '  "PlaneStock 1" {\n    Count = E PlaneCount : 40  ;\n    SquadLimit = E MaxSquadSize : 9  ;\n  }\n'}), 'CUT'),
        ('squad_size', 'Slot Count 6 (script view)', dict(data={'universe/scenes/missions/zz_plant.scn': '  "Slot 1" {\n    Count = E PlaneCount :" 6" ;\n  }\n'}), 'CUT'),
        ('attack_lists', 'key 24 (never read)', dict(data={att: 'AttackLists = {}\nAttackLists["Kamikaze"] = {\n ["24"] = "CARGO",\n}\n'}), 'CUT'),
    ]
    missed = boundaries(code) + legacy_boundaries(code)
    for case in cases:
        rule, what, kw = case[0], case[1], case[2]; want = case[3] if len(case) > 3 else 'FAIL'
        c = Code(code.root, {**code.over, **kw.get('code', {})}); d = Data(None, None); d.dirs, d._files, d._texts = data.dirs, data._files, data._texts
        d._paths = data._paths
        d.over = {**data.over, **{k.lower(): v for k, v in kw.get('data', {}).items()}}
        got = [t for s, t in run(c, d, rule) if s == want]
        base = [t for s, t in run(code, data, rule) if s == want]
        new = [g for g in got if g not in base]
        print('plant %-14s %-44s %s' % (rule, what, ('caught: ' + new[0][:140]) if new else 'MISSED'))
        if not new: missed.append(rule + ': ' + what)
    return missed


def main(argv):
    if '--self-test' in argv:
        code = Code()
        return int(bool(boundaries(code) + legacy_boundaries(code)))
    args = [a for a in argv if not a.startswith('--')]
    game = argv[argv.index('--game') + 1] if '--game' in argv else DEFAULT_GAME
    if '--game' in argv: args.remove(game)
    overlay = args[0] if args else None
    if overlay and os.path.normcase(os.path.abspath(overlay)) == os.path.normcase(os.path.abspath(game)): overlay = None
    for directory in (overlay, game):
        if directory and not os.path.isdir(directory):
            print('FAIL missing data directory', directory)
            return 1
    code, data = Code(), Data(overlay, game)
    exe = exe_class_names()
    if exe and exe != CLASS_NAMES + [None]: print('FAIL attack_lists: the exe\'s class names at %X differ from data_limits.py CLASS_NAMES' % CLASS_TABLE); return 1
    res = run(code, data)
    fails = [t for s, t in res if s == 'FAIL']; cuts = [t for s, t in res if s == 'CUT']
    for name, _ in RULES:
        rows = [(s,t) for s,t in res if t.startswith(name + ':') or t.startswith(name + ' ')]
        if not rows: print('OK  ', name)
        for status, msg in rows:
            if status == 'OK': print('OK  ', msg)
    for t in fails: print('FAIL ' + t)
    for t in cuts: print('CUT  ' + t)
    print('DATA LIMITS: %d rules on %s; %d FAIL, %d CUT; %s' % (len(RULES), ' + '.join(data.dirs), len(fails), len(cuts), 'PASS' if not fails else 'FAIL'))
    missed = plants(code, data) if '--plant' in argv else []
    if '--plant' in argv: print('DATA LIMITS PLANTS: %d missed' % len(missed) if missed else 'DATA LIMITS PLANTS: all caught')
    return 1 if fails or missed else 0


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
