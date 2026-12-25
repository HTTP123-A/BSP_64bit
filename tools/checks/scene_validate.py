"""Offline mission audit: python -B tools/checks/scene_validate.py [OVERLAY ..] [--game GAME_DIR] [--jobs N] [--verbose] [--selftest]
Judges what the player gets: the overlays (the first that has a file wins) over the game folder, then the scenes tools/newmis makes. No Lua is run.
  FAIL = a fault the player can meet -> exit 1.  WARN = worth a look, no proven fault.  IDLE = a scene no script names: it can not be started.
WARN and IDLE are counted; --verbose lists them. Needs numpy. What each rule fails, and why only that (24.12, triage of 118 failed scenes):
  bounds     A live ship, submarine or squadron outside the border: the game takes the player's own away (826D70, 7C6C30). A SpawnPoint outside gives
             no unit (spawning.cpp LineSearch). An ObjectiveArea that crosses the border, a NavPoint outside as a target of luaObj_Add, a building
             outside by more than 1000 m that the script names: the player can not get there. Right are: towns outside, hidden templates, a NavPoint or
             the end of a path outside (the game's way to let a unit leave the map); a path that is outside only in the middle is a WARN.
  land       25 % of the hull or more (class Length x Width) stands on ground above the sea. Hidden = WARN: scripts place those ships later.
  duplicate  FindEntity (88B1B0) and GenerateObject (46D930) give the first unit of a name: FAIL when the script asks for a name that two units have
             which exist in the same mode, both visible or both hidden (and, on land, on the same landscape). Asked for, but not mixed up = WARN.
  script     A script the mode runs is not there: single player runs StageScript (or GameStageScript), a multi scene one script for each mode.
  class      The class of a unit, or of a stock that is made: a SpawnPoint skips a stock of 0, a Shipyard prepares it whatever its number.
  enum       A word that is in no table: the loader reads address 8 (scn_enum_check.py).
  side       A mission of the tree: in single player the player's side is "Player1" of the scene's header, not what the tree or SetParty say (4C6890, 4DFB70
             claimSinglePlayer). Not the side of the script (SetParty(this, ..); without it: of the tree's block): the player gets no unit (25.12: River Plate, Komandorski, Savo, Tassafaronga).
  subtitle   A dialogue names a record of a message map the script loads (LoadMessageMap); without the record the player reads "<name>" (705E00). FAIL: a lockit
             key without its record (the ten new missions and Fiji until 25.12), or a record without voice and end time (crash); another name without one = WARN (the dialogue may never be started).
  order      Orders that need a parent or a path. The game reads the parent of a LandConvoy and of the ways of a LandingPoint unasked: they lie in a Landscape, or the mission
             stops when the column is made or the first craft lands (Normandy, 25.12). A LandConvoy without its Path, or with one of less than two points, never comes. Any other
             reference to a thing the scene lacks (a way of a landing, CommandTarget, the Path of a yard) = WARN: 13 scenes of the sold game have some.
  lookup     WARN: the script asks for a unit the scene does not have; it gets nil.
"""
import argparse
import bisect
from collections import Counter
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path
import re
import runpy
import struct
import sys
import tempfile

import class_refs as classes
import mode_boxes
import scn_enum_check as enums
from data_limits import defined_classes

TOOLS = Path(__file__).resolve().parents[1]
sys.path[:0] = [str(TOOLS / 'missionkit'), str(TOOLS / 'loc')]
import mklib as mk
import lan

PREFIX = 'universe/scenes/missions/'
LANGS = ('englishauthentic', 'bsp_ja', 'bsp_th', 'bsp_vi', 'bsp_zh_tw')
UNITS = set(mk.SHIPKINDS + mk.BASEKINDS + mk.GROUNDKINDS + mk.PLANEKINDS) | {
    'PlaneSquadronGen', 'LandFort', 'Stationary', 'WaterMine', 'Ship', 'Unit'}
MOVERS = set(mk.SHIPKINDS + mk.PLANEKINDS) | {'PlaneSquadronGen', 'Ship'}
MARKERS = {'NavPoint', 'SpawnPoint', 'LandingPoint', 'Waypoint', 'ObjectiveArea', 'Area'}
MULTI = PREFIX + 'multi/'
MODE_SCRIPTS = {'stagescriptislandcapture': mode_boxes.MODES[:4], 'stagescriptduel': ['Duel'], 'stagescriptescort': ['Escort'],
                'stagescriptsiege': ['Siege'], 'stagescriptcompetiton': ['Competitive']}  # The game's own spelling.
FAR_OUT = 1000   # ship_types.h borderMargin: a unit this far behind the border is taken away at once.
ON_LAND = 0.25   # The berths of the sold game reach 13 % of a hull.
# A whole name only: in FindEntity("Boom_" .. i) the script makes the name.
LOOKUP = re.compile(r'\b(FindEntity|GenerateObject|luaFindHidden)\s*\(\s*("[^"\n]+"|' + r"'[^'\n]+')\s*[,)]")
FIELD = re.compile(r'(?m)^\s*(\w+)\s*=\s*\w+\s+"([^"\n]+)"')
STRING = r"""["']([^"'\n]+)["']"""


def class_ids(data):
    """All seven vehicle families share VehicleClass, including bases and forts."""
    ids = classes.enums(data)
    source = enums.no_comments(data.text('universe/library/global.enums'))
    for table, body in enums.ENUM.findall(source):
        if table.lower() in ('landvehicleclasses', 'landfortclasses', 'airfieldclasses', 'shipyardclasses'):
            ids[table.lower()] = {word.strip('"').lower(): int(number) for word, number in
                                  re.findall(r'("[^"]+"|[^\s=,]+)\s*=\s*(-?\d+)', body)}
    return ids


def line(text, offset):
    return text.count('\n', 0, offset) + 1


def hull_sizes(data):
    """{class number: (length, width)}; a class made as a copy has the size of its sister"""
    out, copies = {}, {}
    for rel in data.names('scripts/datatables/autoload/', '.lua'):
        text = data.text(rel)
        copies.update((int(a), int(b)) for a, b in re.findall(r'(?m)^VehicleClass\[(\d+)\] = copy\(VehicleClass\[(\d+)\]\)', text))
        for block in re.split(r'(?m)^(?=VehicleClass\[\d+\]\s*=)', text)[1:]:
            size = [re.search(r'(?m)^(?:\t| {4})\["' + k + r'"\]\s*=\s*([\d.]+)', block) for k in ('Length', 'Width')]
            if all(size):
                out[int(re.match(r'VehicleClass\[(\d+)', block)[1])] = tuple(float(m[1]) for m in size)
    out.update({a: out[b] for a, b in copies.items() if b in out})
    return out


def on_land(wd, frame, size):
    """share of the hull that stands on ground above the sea, highest ground under it"""
    along, across = mk.np.meshgrid(mk.np.linspace(-.46, .46, 21) * size[0], mk.np.linspace(-.42, .42, 7) * size[1])
    fx, fz = frame[2][0], frame[2][2]
    n = (fx * fx + fz * fz) ** .5 or 1
    fx, fz = fx / n, fz / n
    h = wd.height((frame[3][0] + along * fx + across * fz).ravel(), (frame[3][2] + along * fz - across * fx).ravel(), smooth=True)
    return float((h > 0).mean()), float(h.max())


def unit_flag(e, name, default=False):
    return bool(mk.val(e, name, default))


def geometry(sc, issue, world, multi, scripts, sizes, ids):
    border = [mk.header_num(sc['header'], 'BorderSize' + k) for k in 'XY']
    valid = all(b and b > 0 for b in border)
    if not valid:
        issue(1, 'border', 'missing or invalid map dimensions', 'WARN')

    def beyond(x, z, radius=0):
        return max(abs(x) + radius - border[0]/2, abs(z) + radius - border[1]/2) if valid else 0

    def named(e):
        return any(re.search(r"""["']""" + re.escape(e.name) + r"""["']""", lua, re.I) for lua in scripts.values())

    def is_goal(e):
        for lua in scripts.values():
            find = r"""FindEntity\s*\(\s*["']""" + re.escape(e.name) + r"""["']\s*\)"""
            holds = [re.escape(v) for v in re.findall(r'([\w.]+)\s*=\s*' + find, lua, re.I)]
            if re.search(r'\bluaObj_Add(?:Unit)?\s*\([^\n]*(?:' + '|'.join([find] + [v + r'\b' for v in holds]) + ')', lua, re.I):
                return True
        return False

    ships = []
    for e in sc['ents']:
        if e.kind not in UNITS | MARKERS | {'Path'}:
            continue
        if e.world is None:
            issue(e.line+1, 'frame', 'missing or invalid localframe')
            continue
        x, _, z, _ = e.world[3]
        hidden = unit_flag(e, 'Hidden')
        if e.kind == 'Path':
            points = [beyond(px, pz) > 0 for px, pz in mk.path_world(e)]
            if any(points) and not points[-1] and not points[0] and not e.name.lower().startswith('avoidzone'):
                issue(e.points[points.index(True)][3]+1, 'bounds', 'path leaves the map and comes back', 'WARN')
        else:
            radius = mk.val(e, 'Radius', 0) if e.kind in ('ObjectiveArea', 'Area') else 0
            out = beyond(x, z, radius)
            wrong = out > 0 and (
                e.kind in ('SpawnPoint', 'ObjectiveArea', 'Area')
                # A multi scene makes no unit outside the box of its mode (mode_boxes.py).
                or e.kind in MOVERS and not hidden and not multi and unit_flag(e, 'GenerateInGame', True)
                or e.kind == 'NavPoint' and is_goal(e)
                or e.kind in UNITS - MOVERS and out > FAR_OUT and named(e))
            if wrong:
                issue(e.fline+1, 'bounds', f'{e.kind} "{e.name}" ({x:.1f}, {z:.1f}) radius {radius:g}: {out:.0f} m outside')
        if e.kind in mk.SHIPKINDS or e.kind == 'Ship':
            ships.append((e, hidden or not unit_flag(e, 'GenerateInGame', True)))
    if ships:
        try:
            wd = world(sc)
            if len(wd.parts) < sum(e.kind == 'Landscape' for e in sc['ents']):
                issue(1, 'terrain', 'some landscapes unavailable', 'WARN')
            for e, hidden in ships:
                word = str(mk.val(e, 'Type') or '').strip().lower()
                share, top = on_land(wd, e.world, sizes.get(ids.get('shipclasses', {}).get(word), (60, 10)))
                if share >= ON_LAND:
                    issue(e.fline+1, 'land', f'"{e.name}": {share:.0%} of the hull on ground, up to {top:.1f} m', 'WARN' if hidden else 'FAIL')
        except (ValueError, OSError, struct.error, mk.np.linalg.LinAlgError):
            issue(1, 'terrain', 'height data unreadable', 'WARN')


def names(sc, text, issue, scripts, multi):
    """units that share a name, and names no unit has"""
    ents = [e for e in sc['ents'] if e.name]
    lands = [e for e in ents if e.kind == 'Landscape' and e.world is not None]
    same, first = {}, {}
    for e in ents:
        if e.kind in UNITS:
            same.setdefault(e.name.lower(), []).append(e)
    same = {k: v for k, v in same.items() if len(v) > 1}

    def land_of(e):
        if e.kind in MOVERS or not lands or e.world is None:
            return None
        top = e
        while top.parent is not None:
            top = sc['ents'][top.parent]
            if top.kind == 'Landscape':
                return top.i
        return min(lands, key=lambda l: sum((l.world[3][k] - e.world[3][k]) ** 2 for k in (0, 2))).i

    units, boxes = mode_boxes.parse(text)[:2] if multi and same else ((), {})
    failed = set()
    for key, lua in scripts.items():
        asked = {}
        for m in LOOKUP.finditer(lua):
            asked.setdefault((m[2][1:-1].lower(), m[1] != 'FindEntity'), line(lua, m.start()))
        for (name, hidden), at in asked.items():
            live = [e for e in same.get(name, ()) if unit_flag(e, 'Hidden') == hidden and unit_flag(e, 'GenerateInGame', True)]
            if len(live) < 2:
                continue
            modes = [mode for mode in MODE_SCRIPTS.get(key[1], ()) if mode in boxes and None not in boxes[mode]] if multi else [None]
            for mode in modes:
                there = live
                if mode:
                    lines = {u.line for u in mode_boxes.made(units, boxes[mode], mode)}
                    there = [e for e in live if e.line in lines]
                for e in there[1:]:
                    if e.line not in failed and land_of(e) == land_of(there[0]):
                        failed.add(e.line)
                        issue(e.line+1, 'duplicate', f'"{e.name}": {key[0]}:{at} gets the unit of line {there[0].line+1}')
    asked = {m[2][1:-1].lower() for lua in scripts.values() for m in LOOKUP.finditer(lua)}
    for name, units_of in same.items():
        for e in units_of[1:]:
            if name in asked and e.line not in failed:
                issue(e.line+1, 'duplicate', f'"{e.name}" first at line {units_of[0].line+1}, the script asks for that one', 'WARN')
    have = {e.name.lower() for e in ents}
    for key, lua in scripts.items():
        given = {n.lower() for n in re.findall(r"""(?:\["Name"\]\s*=|GenerateObject\s*\([^)\n]*?,)\s*["']([^"'\n]+)["']""", lua)}
        for m in LOOKUP.finditer(lua):
            name = m[2][1:-1].lower()
            if name not in have | given and name not in first.setdefault(key, set()):
                first[key].add(name)
                issue(line(lua, m.start()), 'lookup', f'{m[1]}({m[2]}): no such unit in the scene', 'WARN', key[0])


def orders(sc, issue):
    """units whose order needs a parent or a path the scene does not have"""
    ents, named = sc['ents'], {}
    for e in ents: named.setdefault(e.name.lower(), []).append(e)

    def within(e):
        while e.parent is not None:
            e = ents[e.parent]
            if e.kind == 'Landscape': return True
        return False

    def find(said):
        *way, last = re.split(r'[\\/]', said.lower()); there = named.get(last, [])
        return next((e for e in there if way and e.parent is not None and ents[e.parent].name.lower() == way[-1]), there[0] if there else None)

    for e in ents:
        if e.kind == 'LandConvoy':
            if not within(e): issue(e.line+1, 'order', f'the convoy "{e.name}" lies in no landscape: the game stops when it is made')
            road = find(mk.val(e, 'Path', ''))
            if road is None or road.kind != 'Path' or len(road.points) < 2: issue(e.line+1, 'order', f'the convoy "{e.name}" has no road "{mk.val(e, "Path", "")}": it stands still')
            continue
        for block, props in [('', e.props), *e.blocks.items()]:
            for key, (kind, value) in props.items():
                said = value.strip().strip('"') if kind in ('R', 'RPath', 'RFort') else ''
                if not said: continue
                to = find(said)
                if to is None: issue(e.line+1, 'order', f'"{e.name}" {block} {key}: "{said}" is not in the scene', 'WARN')
                elif e.kind == 'LandingPoint' and to.kind == 'Path' and not within(to):
                    issue(e.line+1, 'order', f'the way "{to.name}" of the landing point "{e.name}" lies in no landscape: the game stops when a craft lands there')


def objectives(lua):
    """Keep offsets for diagnostics and ignore braces inside quoted strings."""
    for start in re.finditer(r"""(?:\bObjectives|\[['"]Objectives['"]\])\s*=\s*\{""", lua):
        depth = 1
        body = lua[start.end():]
        for token in re.finditer(r""""(?:\\.|[^"\\])*"|'(?:\\.|[^'\\])*'|[{}]""", body):
            depth += (token[0] == '{') - (token[0] == '}')
            if not depth:
                yield start.end(), body[:token.start()]
                break


def tree_sides(tree):
    """{scene file, lower case: the sides ('allied' / 'japanese') of the single missions that start it}"""
    tree = mk.lua_strip(tree)
    tree = tree[:m.start()] if (m := re.search(r'\["MultiPlayMapSizes"\]', tree)) else tree       # the skirmish maps follow the missions
    sides, starts = {}, [m.start() for m in re.finditer(r'\["id"\]\s*=', tree)]
    for a, b in zip(starts, starts[1:] + [len(tree)]):
        if m := re.search(r'\["sceneFile"\]\s*=\s*(sceneFilePath\s*\.\.\s*)?"([^"]+)"', tree[a:b]):
            path = ('universe/scenes/missions/' if m[1] else '') + re.sub(r'[\\/]+', '/', m[2].lower())
            if not path.startswith(MULTI): sides.setdefault(path, set()).update(re.findall(r'\["(allied|japanese)"\]\s*=\s*\{', tree[a:b]))
    return sides


def player1(text):
    m = re.search(r'"Player1"\s*\{[^}]*?\bParty\s*=\s*E\s+Party\s*:\s*"?(\w+)', text)
    return m[1].lower() if m else None


MAPS = {}


def message_map(data, name):
    """{number: names of the records, lower case} of scripts/datatables/messagemaps/<name>.lua; None: no such file"""
    path = 'scripts/datatables/messagemaps/%s.lua' % re.sub(r'[\\/]+', '/', name.lower())
    if (id(data), path) not in MAPS:
        out = None
        if path in data.files or path in data.over:
            t, out = mk.lua_strip(data.text(path)), {}
            starts = [(m.start(), int(m[1])) for m in re.finditer(r'(?m)^\s*\[(\d+)\]\s*=\s*\{', t)]
            for (a, n), (b, _) in zip(starts, starts[1:] + [(len(t), 0)]):
                recs = list(re.finditer(r'\["([^"\n]+)"\]\s*=\s*\{\s*\["(?:subtitles|voice)', t[a:b]))
                for m, z in zip(recs, [r.start() for r in recs[1:]] + [b - a]):
                    body = t[a:b][m.start():z]
                    if '"voice"] = ""' in body and re.search(r'\^[^"]*",\s*[\d.]+,\s*0(?:\.0*)?\s*[,}]', body):
                        continue      # no voice and no end: the game stops at this line (5BBF10)
                    out.setdefault(n, set()).add(m[1].lower())
        MAPS[id(data), path] = out
    return MAPS[id(data), path]


def subtitles(lua, data):
    """[(offset, name, is it a lockit key)] of the dialogue lines without a record"""
    have = set()
    for m in re.finditer(r'\bLoadMessageMap\s*\(\s*' + STRING + r'\s*,\s*(\d+)', lua):
        have |= (message_map(data, m[1]) or {}).get(int(m[2]), set())
    used = {}
    for m in re.finditer(r'\["message"\]\s*=\s*"([^"\n]*)"|"(missionglobals\.\w*dlg_\w+)"', lua):
        used.setdefault((m[1] or m[2] or '').lower(), m.start())
    return [(at, name, name.startswith('missionglobals.')) for name, at in used.items() if name not in have]


def audit(rel, text, data, tables, ids, have, languages, sizes, world=mk.World.from_scene, sides=None):
    hits, multi = [], rel.startswith(MULTI)

    def issue(n, rule, detail, severity='FAIL', file=rel):
        hits.append((severity, file, n, rule, detail))

    # The scripts the game runs: {(file, header key): text}
    scripts, stage = {}, {}
    for m in re.finditer(r'(?im)^\s*((?:Game)?StageScript\w*)\s*=\s*S\s+"([^"\n]+)"', text):
        stage.setdefault(m[1].lower(), (m, m[2]))
    single = stage.get('gamestagescript') or stage.get('stagescript')
    for m, name in [v for k, v in stage.items() if k in MODE_SCRIPTS] if multi else [single] if single else []:
        path = 'scripts/missions/' + re.sub(r'[\\/]+', '/', name.lower()).removesuffix('.lua') + '.lua'
        if path in data.files or path in data.over:
            scripts[path, m[1].lower()] = mk.lua_strip(data.text(path))
        else:
            issue(line(text, m.start(1)), 'script', 'missing ' + path)

    if sides and rel in sides:
        seat, asked = player1(text), {m.lower() for lua in scripts.values() for m in re.findall(r'\bSetParty\s*\(\s*this\s*,\s*PARTY_(\w+)', lua)}
        at = line(text, max(0, text.find('"Player1"')))
        if (asked or sides[rel]) != {seat}:
            issue(at, 'side', 'the mission is for the side %s, Player1 of the scene is %s' % ('+'.join(sorted(asked or sides[rel])) or 'none', seat))
        elif sides[rel] != {seat}:
            issue(at, 'side', 'the tree lists it for the side %s, Player1 and the script are %s' % ('+'.join(sorted(sides[rel])) or 'none', seat), 'WARN')
    sc = mk.parse_scene(rel, text)
    geometry(sc, issue, world, multi, scripts, sizes, ids)
    names(sc, text, issue, scripts, multi)
    orders(sc, issue)
    owners = [(m.start(), m[1]) for m in re.finditer(r'(?m)^\s*entity "[^"\n]*" \((\w+)\)', text)]
    starts = [at for at, _ in owners]
    for m in enums.WORD.finditer(text):
        table, word = m[1].lower(), (m[2] or m[3] or '').lower()
        cid = ids.get(table, {}).get(word)
        if cid is not None:
            if cid > 0 and cid not in have:
                empty = re.search(r'\bCount = I 0 ;\s*SquadSize = I \d+ ;\s*\w+\s*$', text[max(0, m.start()-200):m.start()])
                kind = owners[at-1][1] if (at := bisect.bisect(starts, m.start())) else ''
                issue(line(text, m.start()), 'class', f'missing VehicleClass[{cid}]', 'WARN' if empty and kind != 'Shipyard' else 'FAIL')
        elif word not in tables.get(table, ()):
            detail = m[1] + (' ' + word if word.isdecimal() else '')
            issue(line(text, m.start()), 'enum', 'unknown word in ' + detail)

    groups = set(re.findall(r'(?im)^\s*group\s+"([^"]+)"', text))
    groups.update(re.findall(r'(?im)^\s*Group(?:Name|ID)\s*=\s*(?:[SI]\s+)?"?([^";\r\n]+)', text))
    callbacks, waves, keys = [], [], []
    for m in FIELD.finditer(text):
        k, v = m[1].lower(), m[2]
        if not (k.startswith(('on', 'lua', 'wave', 'reinforcement', 'objective'))
                or k.endswith(('callback', 'function', 'functionname'))):
            continue
        n = line(text, m.start(1))
        if k.endswith(('callback', 'function', 'functionname')) or k.startswith(('on', 'luacallback')):
            callbacks.append((n, v))
        elif k in ('wavegroup', 'reinforcementgroup', 'reinforcementwavegroup'):
            waves.append((rel, n, v))
        elif k in ('objectivetext', 'objectivetextkey', 'objectivekey'):
            keys.append((rel, n, v))

    for n, name in callbacks:
        pat = r'(?:\bfunction\s+' + re.escape(name) + r'\s*\(|\b' + re.escape(name) + r'\s*=\s*function\b)'
        if not any(re.search(pat, lua) for lua in scripts.values()):
            issue(n, 'callback', 'undefined Lua function')
    for path, lua in {path: lua for (path, _), lua in scripts.items()}.items():
        for at, name, key in subtitles(lua, data):
            issue(line(lua, at), 'subtitle', f'"{name[:60]}" has no record in a message map the script loads (or one without voice and end): the player reads <{name[:20]}..>', 'FAIL' if key else 'WARN', path)
        for _, makes, pattern in classes.LUA:
            if makes:
                for m in pattern.finditer(lua):
                    if int(m[1]) and int(m[1]) not in have:
                        issue(line(lua, m.start()), 'class', 'missing VehicleClass[' + m[1] + ']', file=path)
        defined = set(re.findall(r'\b(?:Mission|this)\.(\w+)\s*=(?!=)', lua))
        for m in re.finditer(r'\bluaSpawnAndJoinGroup\s*\(\s*Mission\.(\w+)', lua):
            if m[1] not in defined:
                issue(line(lua, m.start()), 'wave', 'undefined source group', file=path)
        aliases = dict(re.findall(r'(?m)^\s*(\w+)\s*=\s*' + STRING, lua))
        field = r"""(?:\[\s*["']Text(?:Completed|Failed)?["']\s*\]|\bText)\s*=\s*"""
        for offset, block in objectives(lua):
            for m in re.finditer(field + r'(?!nil\b)(?:' + STRING + r'|NMT\.(\w+)|(\w+))', block):
                key = m[1] or aliases.get(m[2], '')
                n = line(lua, offset + m.start())
                if re.fullmatch(r'[\w-]+\.[\w.-]+', key):
                    keys.append((path, n, key))
                else:
                    issue(n, 'literal', 'no static objective key', 'WARN', path)
        groups.update(re.findall(r'\b(?:CreateGroup|DefineGroup)\s*\(\s*' + STRING, lua))
        for m in re.finditer(r'\b(?:ReinforcementWave|SpawnWave|WaveGroup)\s*[=(]\s*' + STRING, lua):
            waves.append((path, line(lua, m.start()), m[1]))
    for file, n, group in waves:
        if group not in groups:
            issue(n, 'wave', 'undefined group', file=file)
    for file, n, key in keys:
        missing = [lang for lang, words in languages.items() if key.lower() not in words]
        if missing:
            issue(n, 'text', 'missing in ' + ', '.join(missing), file=file)
    return hits


def generated(data, languages):
    # Use the generator's pure string functions, with missionkit for fort elevation.
    layer = runpy.run_path(str(TOOLS / 'newmis/layer.py'))
    memory = layer['memory']()
    for key, en in layer['english_records']():
        languages[LANGS[0]].add(key.lower())
        for code, lang, _ in layer['LOC'].LANGS:
            words = languages[lang]
            translation = memory.get(en, {}).get(code)
            if translation and translation != en:
                words.add(key.lower())
            else:
                words.discard(key.lower())

    class TerrainReader:
        parse_scene = staticmethod(mk.parse_scene)
        World = staticmethod(mk.World.from_scene)
    layer['scene_text'].__globals__['_WL'] = TerrainReader
    for m in layer['MS'].MISSIONS:
        MADE.append(m)
        src = layer['rd'](layer['lua_src'](m))
        data.over[layer['lua_rel'](m).lower()] = layer['staged_lua'](m, src)
        template = 'universe/scenes/' + m['template'].lower() + '.scn'
        yield layer['scn_rel'](m).lower(), layer['scene_text'](m, data.text(template), lambda s: data.text('universe/scenes/' + s.lower() + '.scn'))      # the scene whose light a mission takes (donor)


def old_terrain(folder, root):
    """a height map of one node, 5 m of land everywhere, whose model's box would move it by 600 m"""
    for d in ('terrain', 'models/terrain'):
        Path(folder, d).mkdir(parents=True, exist_ok=True)
    node = struct.pack('<IIII', 1200, 0, 0, 0) + bytes(7) + struct.pack('<ff', 5, 1) + struct.pack('<1089H', *[0] * 1089)
    Path(folder, 'terrain/plant_heightmap.tdt').write_bytes(
        struct.pack('<I', len(root)) + root + bytes(4) + struct.pack('<II', 1, 1) + b'NODE' + node)
    Path(folder, 'models/terrain/plant.mmod').write_bytes(b'MMOD' + b'BoundingBox' + bytes(4) + struct.pack('<6f', -300, 0, -300, 0, 9, 0))


def selftest():
    """Each case changes one clean scene, its script or its linked data: the rule must fail (or, for want=None, must not)."""
    frame = 'localframe 1 0 0 0 0 1 0 0 0 0 1 0 4 0 0 1 ;'

    def entity(name, kind, x=4, flags='', more=''):
        return f"""entity "{name}" ({kind}) {{
  {frame.replace(' 4 0 0 1 ', f' {x} 0 0 1 ')}
  properties (Unit) {{
    {flags}
  }}
{more}}}
"""
    scene = f"""header {{
  properties {{
    BorderSizeX = F 20 ;
    BorderSizeY = F 20 ;
    StageScript = S "test" ;
    LuaCallback = S "arrive" ;
    WaveGroup = R "escort" ;
  }}
}}
entity "Alpha" (DestroyerGen) {{
  {frame}
  properties (Ship) {{
    Type = E ShipClasses : Scout ;
    Count = E PlaneCount : 10 ;
  }}
}}
entity "Bravo" (DestroyerGen) {{
  {frame}
}}
entity "Start" (SpawnPoint) {{
  {frame}
}}
entity "Goal" (ObjectiveArea) {{
  {frame}
  properties (Area) {{
    Radius = F 6 ;
  }}
}}
entity "Route" (Path) {{
  {frame}
  properties (Path) {{
    "PathPoints" {{
      "Point00" {{
        Pos = V3 1 0 0 ;
      }}
      "Point01" {{
        Pos = V3 6 0 0 ;
      }}
    }}
  }}
}}
groups {{
  group "escort" {{
  }}
}}
"""
    lua = """function arrive() end
-- function missing() end
this.Objectives = { primary = { [1] = { ["Text"] = "test.win" } } }
Mission.Reserve = {}
luaSpawnAndJoinGroup(Mission.Reserve, false, Mission.Active)
PrepareClass(1)
Mission.Alpha = FindEntity("Alpha")
"""
    empty = mk.World([])

    record = '\t\t["missionglobals.x_dlg_a"] = {\n\t\t\t["subtitles"] = {\n\t\t\t\t{"1^x", 0.0, %s, "", true},\n\t\t\t},\n\t\t\t["voice"] = "",\n\t\t},\n'
    records = 'Messages = {\n\t[2] = {\n' + record % '4.0' + '\t},\n\t[3] = {\n' + record % '0.0' + '\t},\n}\n'

    def check(rule, text=scene, script=lua, missing=None, world=None, want='FAIL', rel='test.scn', note='', sides=None):
        data = enums.Data([], {'scripts/missions/test.lua': script, 'scripts/datatables/messagemaps/own.lua': records})
        MAPS.clear()
        languages = {k: set() if k == missing else {'test.win'} for k in LANGS}
        hits = audit(rel, text, data, {'planecount': {'10'}, 'party': {'allied', 'japanese'}}, {'shipclasses': {'scout': 1, 'absent': 2}}, {1}, languages,
                     {1: (2, 1)}, lambda sc: world or empty, sides=sides)
        got = {h[0] for h in hits if h[2] > 0 and (rule is None or h[3] == rule)}
        others = [h for h in hits if h[0] == 'FAIL' and h[3] != rule]
        if got != ({want} if want else set()) or others:
            raise AssertionError((rule, want, note, hits))
        print('OK selftest', rule or 'clean', 'FAIL' if want == 'FAIL' else want or 'passes', note or missing or '')

    def land(share):
        """a box of land under this share of the ship Alpha (1 m wide, 2 m long, bow to the north)"""
        return mk.World([], [(3, -1, 5, -.92 + 1.84 * share, 2)])

    check(None, want=None)
    # class and enum
    check('class', scene.replace('Scout', 'Absent'))
    check('class', script=lua.replace('PrepareClass(1)', 'PrepareClass(2)'), note='PrepareClass')
    for kind, count, want in (('SpawnPoint', 0, 'WARN'), ('SpawnPoint', 2, 'FAIL'), ('SpawnPoint', -1, 'FAIL'), ('Shipyard', 0, 'FAIL')):
        check('class', scene + entity('Stock', kind, more=f'  Count = I {count} ;\n  SquadSize = I 1 ;\n  Type = E ShipClasses : Absent ;\n'),
              want=want, note=f'{kind} stock of {count}')
    for count in ('45', '27'):
        check('enum', scene.replace('PlaneCount : 10', 'PlaneCount : ' + count))
    # bounds
    check('bounds', scene.replace('(SpawnPoint) {\n  ' + frame, '(SpawnPoint) {\n  ' + frame.replace('4 0 0 1', '11 0 0 1')), note='SpawnPoint')
    check('bounds', scene.replace('Radius = F 6', 'Radius = F 7'), note='ObjectiveArea crosses the border')
    check('bounds', scene + entity('Out', 'DestroyerGen', 11), note='live ship')
    check('bounds', scene + entity('Out', 'PlaneSquadronGen', 11), note='live squadron')
    check('bounds', scene + entity('Out', 'DestroyerGen', 11, 'Hidden = B true ;'), want=None, note='hidden template')
    check('bounds', scene + entity('Out', 'DestroyerGen', 11, 'GenerateInGame = B false ;'), want=None, note='never made')
    goal = lua + 'Mission.Exit = FindEntity("Exit")\n'
    for use, want in (('luaObj_Add("primary", 1, Mission.Exit)', 'FAIL'), ('luaObj_Add("primary", 1, FindEntity("Exit"))', 'FAIL'),
                      ('NavigatorMoveToPos(Mission.Alpha, Mission.Exit)', None)):
        check('bounds', scene + entity('Exit', 'NavPoint', 11), goal + use, want=want, note=use)
    for x, script, want in ((11, lua + 'FindEntity("Town")', None), (1011, lua, None), (1011, lua + 'FindEntity("Town")', 'FAIL')):
        check('bounds', scene + entity('Town', 'LandFort', x), script, want=want, note=f'building at {x}')
    check('bounds', scene.replace('V3 6 0', 'V3 7 0'), want=None, note='path ends outside')
    check('bounds', scene.replace('      "Point01"', '      "Point00b" {\n        Pos = V3 9 0 0 ;\n      }\n      "Point01"'), want='WARN', note='path outside in the middle')
    # land
    check('land', world=land(1))
    check('land', world=land(.4), note='middle of the hull in water')
    check('land', world=land(.1), want=None, note='a berth')
    check('land', scene.replace('Count = E', 'Hidden = B true ;\n    Count = E'), world=land(1), want='WARN', note='hidden')
    with tempfile.TemporaryDirectory() as folder:
        for root, there in ((b'TRN', True), (b'TRNV2', False)):
            old_terrain(folder, root)
            game, stage, mk.GAME, mk.STAGE = mk.GAME, mk.STAGE, Path(folder), None
            mk._CASE.clear()
            plant = mk.Terrain('plant')
            mk.GAME, mk.STAGE = game, stage
            mk._CASE.clear()
            if not plant.ok or bool(plant.local_height([150], [150])[0] == 5) != there or bool(plant.smooth_height([150], [150])[0] == 5) != there:
                raise AssertionError(('height map', root))
            print('OK selftest height map', root.decode(), 'starts at the origin' if there else 'is moved by the box')
    # frame
    check('frame', scene.replace('(SpawnPoint) {\n  ' + frame, '(SpawnPoint) {\n  localframe 1 0 0 ;'))
    check('frame', scene.replace('(SpawnPoint) {\n  localframe ', '(SpawnPoint) {\n  '), want=None, note='the word localframe is missing')
    # script and callback
    check('script', scene.replace('"test"', '"not_found"').replace('LuaCallback', 'Other'), want='FAIL')
    check('script', scene.replace('StageScript =', 'StageScriptSiege = S "A" ;\n    StageScript ='), want=None, note='script of another mode')
    check('script', scene.replace('StageScript =', 'StageScriptSiege = S "A" ;\n    StageScriptDuel ='), rel=MULTI + 'scene1.scn', note='multi')
    check('callback', scene.replace('arrive', 'missing'))
    for lang in LANGS:
        check('text', missing=lang)
    check('wave', scene.replace('R "escort"', 'R "absent"'))
    check('wave', script=lua.replace('Mission.Reserve = {}', ''))
    say = lua + 'NMT = { dlg_a = "missionglobals.x_dlg_a" }\n'
    check('subtitle', script=say, note='no map loaded')
    check('subtitle', script=say + 'LoadMessageMap("own", 1)\n', note='another number of the map')
    check('subtitle', script=say + 'LoadMessageMap("own", 3)\n', note='no voice and no end: a crash')
    check('subtitle', script=say + 'LoadMessageMap("own", 2)\n', want=None, note='the record is there')
    check('subtitle', script=lua + '["message"] = "dlg9"\n', want='WARN', note='a name of the game without a record')
    # duplicate
    twin = scene.replace('Bravo', 'alpha')
    check('duplicate', twin)
    check('duplicate', twin, lua.replace('FindEntity("Alpha")', '1'), want=None, note='no script asks')
    check('duplicate', scene + entity('Alpha', 'DestroyerGen', flags='Hidden = B true ;'), want='WARN', note='one is hidden')
    check('duplicate', scene + entity('Alpha', 'DestroyerGen', flags='GenerateInGame = B false ;'), want='WARN', note='one is never made')
    two = scene + 2 * entity('Wave', 'DestroyerGen', flags='Hidden = B true ;')
    check('duplicate', two, lua + 'GenerateObject("Wave")', note='two hidden, GenerateObject')
    guns = scene + ''.join(entity(f'Isle{x}', 'Landscape', x) for x in (-9, 9))
    check('duplicate', guns + entity('Gun', 'LandFort', 8) + entity('Gun', 'LandFort', 7), lua + 'FindEntity("Gun")', note='two guns of one island')
    check('duplicate', guns + entity('Gun', 'LandFort', 8) + entity('Gun', 'LandFort', -8), lua + 'FindEntity("Gun")', want='WARN', note='guns of two islands')
    duel = (scene.replace('StageScript =', 'StageScriptDuel =').replace('    BorderSizeX', '    Duel_nw = V3 0 0 9 ;\n    Duel_se = V3 9 0 -9 ;\n    BorderSizeX')
            + entity('Twin', 'DestroyerGen', 5, more='  "MultiType" {\n  }\n'))
    for x, want in ((6, 'FAIL'), (-6, 'WARN')):
        check('duplicate', duel + entity('Twin', 'DestroyerGen', x, more='  "MultiType" {\n  }\n'), lua + 'FindEntity("Twin")', want=want,
              rel=MULTI + 'scene1.scn', note='both in the box of the mode' if x > 0 else 'one outside the box of the mode')
    # side
    seats = lambda side: scene.replace('    BorderSizeX', '    "Multiplay" {\n      "Player1" {\n        Party = E Party : %s  ;\n      }\n    }\n    BorderSizeX' % side)
    tree = ('{ ["id"] = "A", ["sceneFile"] = sceneFilePath.."newmis/own.scn",\n["japanese"] = {} },\n{ ["id"] = "B", ["sceneFile"] = "universe\\\\Scenes\\\\missions\\\\b.scn",\n["allied"] = {} },\n'
            '{ ["id"] = "29", ["sceneFile"] = sceneFilePath.."multi/scene1.scn", ["MultiPlayMapSizes"] = {}, ["allied"] = {} }')
    sides = tree_sides(tree)
    if sides != {'universe/scenes/missions/newmis/own.scn': {'japanese'}, 'universe/scenes/missions/b.scn': {'allied'}}: raise AssertionError(sides)
    own = 'universe/scenes/missions/newmis/own.scn'
    check('side', seats('Allied'), rel=own, sides=sides, note='a template of the other side (Savo, 25.12)')
    check('side', rel=own, sides=sides, note='no Player1')
    check('side', seats('Japanese'), rel=own, sides=sides, want=None, note='the right side')
    check('side', seats('Japanese'), lua + 'this.Party = SetParty(this, PARTY_ALLIED)', rel=own, sides=sides, note='the script is for the other side')
    check('side', seats('Allied'), lua + 'this.Party = SetParty(this, PARTY_ALLIED)', rel=own, sides=sides, want='WARN', note='only the tree differs (Surabaya Escape)')
    # order: "Isle" with a road, a way and what uses them
    inner = lambda t: ''.join('  ' + l + '\n' for l in t.splitlines())
    way = lambda n, at=2: entity(n, 'Path', more='    "PathPoints" {\n' + ''.join('      "Point%02d" {\n        Pos = V3 %d 0 0 ;\n      }\n' % (i, i) for i in range(at)) + '    }\n').replace('  properties (Unit) {\n    \n  }\n', '  properties (Path) {\n').replace('    }\n}\n', '    }\n  }\n}\n')
    column = entity('Column', 'LandConvoy', flags='Path = R "Isle\\Road" ;'); point = entity('Beach', 'LandingPoint', flags='"Paths1" {\n      Path = RPath "Isle/Up" ;\n    }')
    isle = lambda *in_: scene + entity('Isle', 'Landscape', more=''.join(map(inner, in_)))
    check('order', isle(way('Road'), way('Up'), column) + point, want=None, note='all in the landscape')
    check('order', isle(way('Road'), way('Up')) + column, note='a column at the top of the scene (Normandy, 25.12)')
    check('order', isle(way('Road'), column) + way('Up') + point, note='the way of a landing at the top of the scene (Normandy, 25.12)')
    check('order', isle(way('Lane'), column), note='the road is not there')
    check('order', isle(way('Road', 1), column), note='a road of one point')
    check('order', isle(way('Road'), column) + point, want='WARN', note='a landing point without its way')
    check('order', scene.replace('Count = E', 'CommandTarget = R "Gone" ;\n    Count = E'), want='WARN', note='a target that is not there')
    # lookup
    check('lookup', script=lua + 'FindEntity("Nobody")', want='WARN')
    check('lookup', script=lua + 'FindEntity("Boom_" .. i)', want=None, note='the script makes the name')
    check('duplicate', scene + 2 * entity("PT 80' 01", 'TBoatGen'), lua + 'FindEntity("PT 80\' 01")', note='a name with an apostrophe')
    check('lookup', script=lua + 'GenerateObject("Bravo", "Made")\nFindEntity("Made")', want=None, note='named by the script')
    return 0


SIDES = {}
MADE = []       # the missions tools/newmis makes
DATA = []       # of one process: data, tables, ids, classes, languages, hull sizes, startable


def load(game, overlays):
    """What the player gets: the overlays (the first that has a file wins) over the game folder."""
    mk.GAME, mk.SUB = Path(game), 1  # Sample the native height grid at spawn points.
    mk.STAGE = next((Path(d).parent for d in overlays if Path(d).name == 'overlay'), None)
    data = enums.Data([str(d) for d in overlays] + [str(game)])
    languages, gone = {}, []
    for lang in LANGS:
        path = next((p for d in [*overlays, game] if (p := Path(d, 'lockit', lang + '.lan')).is_file()), None)
        if path is None:
            gone.append(lang)
        languages[lang] = {k.lower() for k, v in lan.read_lan(path) if v.strip()} if path else set()
    DATA[:] = [data, enums.tables(data), class_ids(data), defined_classes(data), languages, hull_sizes(data), enums.startable(data)]
    SIDES.update(tree_sides(data.text('scripts/datatables/missiontree.lua')))
    return gone


def judged(rel, text):
    """A scene no script names can not be started: its faults are IDLE (FAIL the moment a script names it)."""
    hits = audit(rel, text, *DATA[:-1], sides=SIDES)
    if hits and not DATA[-1](rel):
        hits = [('IDLE', *h[1:]) for h in hits]
    return rel, hits


def judge_file(rel):
    return judged(rel, DATA[0].text(rel))


def report(label, results, verbose):
    counts, rules = Counter(), Counter()
    for rel, hits in results:
        kinds = {h[0] for h in hits}
        counts[next((k for k in ('FAIL', 'WARN', 'IDLE') if k in kinds), 'OK')] += 1
        if verbose and not hits:
            print('OK', label, rel + ':1')
        for severity, file, n, rule, detail in hits:
            rules[severity + ' ' + rule] += 1
            if verbose or severity == 'FAIL':
                print(severity, label, f'{file}:{n}', rule, detail)
    if not counts:
        print('FAIL', label, 'no scenes')
    print(label, dict(counts), dict(sorted(rules.items())), flush=True)
    return bool(counts['FAIL']) or not counts


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument('overlays', nargs='*', type=Path, help='release data overlays, the first that has a file wins')
    parser.add_argument('--game', type=Path, default=Path(enums.DEFAULT_GAME))
    parser.add_argument('--jobs', type=int, default=3)
    parser.add_argument('--verbose', action='store_true', help='list WARN, IDLE and OK, too')
    parser.add_argument('--selftest', action='store_true')
    args = parser.parse_args()
    if args.selftest:
        return selftest()
    missing = [str(d) for d in [*args.overlays, args.game] if not d.is_dir()]
    if missing:
        print('FAIL no such folder:', *missing)
        return 1
    gone = load(args.game, args.overlays)
    for lang in gone:
        print('FAIL data lockit/' + lang + '.lan: missing language table')
    with ProcessPoolExecutor(args.jobs, initializer=load, initargs=(args.game, args.overlays)) as pool:
        failed = report('data', pool.map(judge_file, DATA[0].names(PREFIX, '.scn'), chunksize=4), args.verbose)
    made = list(generated(DATA[0], DATA[4]))
    SIDES.update({'universe/scenes/' + m['script'].lower().replace('newmis/', 'missions/newmis/') + '.scn': {m['side']} for m in MADE})
    DATA[-1] = lambda rel: True       # The newmis layer writes their mission tree entries itself.
    failed |= report('newmis', (judged(*m) for m in made), args.verbose)
    return int(failed or bool(gone))


if __name__ == '__main__':
    sys.exit(main())
