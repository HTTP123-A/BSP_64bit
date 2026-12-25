r"""mission_run.py - every mission the player can start, played offline to its end in the game's own Lua VM (24.12, task mislogic).

  python -B tools/checks/mission_run/mission_run.py OVERLAY .. GAME [--only ID,ID] [--scenario win,loss,..] [--difficulty 0,1,2] [--seeds N] [--log DIR]
                                                    [--jobs N] [--selftest] [--list] [--ends]
The first folder that has a file wins. world.lua is the stand-in for the engine (its head says what is real), lua_vm.cpp the VM, built from own/lua64.
Each mission is played as a player who wins (win: the targets of the main objectives; rout: everything at once), who loses (loss), by chance (mixed), and
not at all (idle); win again with a save and a load on the way. ends/ID_won.lua and ends/ID_lost.lua show the way to an end these players do not find.
--ends: only the question whether every mission can be won and can be lost, each proven by one run, a plan also with a save and a load on the way (a minute or two); exit 1 with the names of those without a proof.
What is a fault (exit 1; KNOWN holds those looked at and left, each with the reason):
  R1 error      a Lua error in a function of the mission: the rest of the function is lost, a think stops at the same line every time
  R2 no_end     neither win nor rout ends the mission as won (a player who kills all targets is left standing), or loss does not end it as lost
  R3 two_ends   the mission ends twice, or as won and lost
  R4 open_goal  won while a main objective is still open
  R5 no_unit    GenerateObject / SpawnNew / DoFile / a callback asks for something that is nowhere
  R6 save       after a save and a load an error comes that does not come without them, or the mission does not end any more
  R7 left       an objective is completed because its targets left the map: nobody sank them
  R8 flood      the same unit made again and again: a function that makes it stops with an error and is called again at every step
Not judged here: balance, guns, the AI, how long anything takes (everything sails six times as fast as in the game)."""
import argparse, collections, concurrent.futures, functools, hashlib, json, os, re, shutil, subprocess, sys, tempfile
HERE = os.path.dirname(os.path.abspath(__file__)); CHECKS = os.path.dirname(HERE); TOOLS = os.path.dirname(CHECKS); REPO = os.path.dirname(TOOLS)
sys.path[:0] = [CHECKS, os.path.join(TOOLS, 'missionkit')]
import class_refs as R, mk_mock, mklib as mk, mode_boxes
import scn_enum_check as enums
from pathlib import Path

CLEAN = os.path.join(REPO, 'src', 'x64', 'clean')
M = 'universe/scenes/missions/'
SIDE = {'Allied': 0, 'Japanese': 1, 'Neutral': 2}
SCRIPTS = ('scripts/fundamentals.lua', 'scripts/global/luamw_init.lua', 'scripts/global/timetable.lua', 'scripts/global/commandhelpers.lua', 'scripts/global/messagesender.lua')
# registered in the exe under a name mk_mock.natives() does not know
EXE = ('AddPowerup', 'AddAirBasePlanes', 'AddUntouchableUnit', 'SetSimplifiedReconMultiplier', 'GetSimplifiedReconMultiplier', 'GetAvailablePowerups', 'Scoring_SetMissionScore', 'ClearPlayerScore',
       'UpdateInferiorsInRange', 'SetFovBase', 'luaSetName', 'DoFile', 'log')
TYPES = {'AirField': 'AirField', 'CommandBuilding': 'CommandBuilding', 'Shipyard': 'Shipyard', 'LandFort': 'LandFort', 'CoastGun': 'LandFort', 'LandVehicle': 'LandVehicle', 'LandConvoy': 'LandVehicle'}
GENS = {'PlaneSquadronGen': 'planeclasses', 'MotherShipGen': 'shipclasses'}
PLACES = {'NavPoint', 'SpawnPoint', 'LandingPoint', 'Waypoint', 'ObjectiveArea', 'Area', 'Landscape', 'PointEffect', 'Object', 'Sphere'}


# ---- the VM
@functools.lru_cache(None)
def vm():
    """lua_vm built from the sources of the tree (once for each state of the sources), or BSP_MISSION_VM. Not BSP_LUA: the data stage sets that to a
    plain Lua 5.1 for other checks, whose debug.traceback has another form; then one fault reached on two ways counts twice (25.12: 49 false cases in waitfor)"""
    if os.environ.get('BSP_MISSION_VM'): return os.environ['BSP_MISSION_VM']
    lua = os.path.join(CLEAN, 'own', 'lua64'); src = os.path.join(HERE, 'lua_vm.cpp'); h = hashlib.sha256(open(src, 'rb').read())
    for f in sorted(os.listdir(lua)):
        if f.endswith(('.c', '.h', '.inc')): h.update(open(os.path.join(lua, f), 'rb').read())
    out = os.path.join(tempfile.gettempdir(), 'bsp_lua_vm_%s%s' % (h.hexdigest()[:16], '.exe' if os.name == 'nt' else ''))
    if os.path.isfile(out): return out
    part = '%s.%d%s' % (out, os.getpid(), '.exe' if os.name == 'nt' else '')
    if os.name == 'nt':
        sys.path.append(os.path.join(TOOLS, 'build')); import toolchain
        with tempfile.TemporaryDirectory() as d:
            r = subprocess.run([toolchain.tool('cl.exe'), '/nologo', '/std:c++20', '/O2', '/EHs', '/w', '/D_CRT_SECURE_NO_WARNINGS', '/I' + lua, src, 'bcrypt.lib', '/Fe' + part, '/Fo' + d + os.sep], env=toolchain.env(), cwd=d, capture_output=True, text=True, errors='replace')
    else: r = subprocess.run([shutil.which('g++') or 'c++', '-std=c++20', '-O2', '-w', '-fpermissive', '-I', lua, src, '-o', part], capture_output=True, text=True)
    if r.returncode: sys.exit('mission_run: lua_vm.cpp does not compile\n' + (r.stdout + r.stderr)[-3000:])
    os.replace(part, out); return out


def q(s): return '"' + str(s).replace('\\', '\\\\').replace('"', '\\"').replace('\n', '\\n').replace('\r', '') + '"'
def lv(v):
    if isinstance(v, bool): return 'true' if v else 'false'
    if v is None: return 'nil'
    if isinstance(v, (int, float)): return '%.10g' % v
    if isinstance(v, str): return q(v)
    if isinstance(v, (list, tuple)): return '{' + ','.join(lv(x) for x in v) + '}'
    return '{' + ','.join('[%s]=%s' % (lv(k), lv(x)) for k, x in v.items() if x is not None) + '}'


def takes_unit():
    """the engine functions that read a unit as their first argument (own/script/*.cpp): a nil there is a Lua error"""
    out, d = set(), os.path.join(CLEAN, 'own', 'script')
    for f in sorted(os.listdir(d)):
        if not f.endswith('.cpp'): continue
        t = open(os.path.join(d, f), encoding='utf-8').read(); body = {}
        for m in re.finditer(r'(?m)^(?:template <[^\n]*> )?(?:inline )?void (\w+)\(Call& call\) \{', t):
            e = t.find('\n}', m.end()); nl = t.find('\n', m.end()); one = t[m.end():nl]
            body[m[1]] = one if one.rstrip().endswith('}') else t[m.end():e]
        for m in re.finditer(r'ROW\(0x[0-9A-F]+, "(\w+)", (\w+)', t):
            b = body.get(m[2], ''); k = re.search(r'call\.(?:object|pointed)(?:<\w+>)?\(0\)|damageable\(call\)', b)
            if k and (not re.search(r'call\.(?:count|has|is\w+|type)\w*\(', b[:k.end()]) or m[1] == 'AddProximityTrigger'): out.add(m[1])     # EnableMessages(on), GetBorderCross(point): the unit may be left out
    return sorted(out)


# ---- the data
def template_type(path, enum):
    """the word of the class list a template stands for: 'USA\\AIR\\F4F Wildcat' -> Wildcat, 'USA\\SEA\\Lexington-class' -> Lexington"""
    word = re.sub(r'-class$', '', re.split(r'[\\\\/]', path)[-1])
    while word and word.lower() not in enum and ' ' in word: word = word.split(' ', 1)[1]
    return word


class Game:
    def __init__(s, dirs, game):
        s.data = enums.Data([*dirs, game]); s.refs = R.Data(dirs, game); s.dirs = [*dirs, game]
        mk.GAME = Path(game); mk.STAGE = next((Path(d).parent for d in dirs if Path(d).name == 'overlay'), None)
        s.enums = {}
        src = enums.no_comments(s.data.text('universe/library/global.enums'))
        for name, body in enums.ENUM.findall(src):
            t = s.enums.setdefault(name.lower(), {}); last = -1
            for a, b, n in re.findall(r'(?:"([^"\n]*)"|([^\s=,"]+))[ \t]*(?:=[ \t]*(-?\d+))?', body): last = int(n) if n else last + 1; t.setdefault((a or b).lower(), last)
        s.classes = {c['id']: {'ID': c['id'], 'Type': c['type'], 'Name': c['name'] or '?', 'MaxSpeed': c['speed'] or 0.0, 'HP': 1000, 'Length': c['length'] or 100.0, 'Width': c['width'] or 12.0, 'Height': 20.0, 'ReconClass': 1, 'MaxTorpedoStock': 8, 'MaxTorpedostock': 8, 'MaxSpd': c['speed'] or 0.0, 'ShortName': c['name'] or '?', 'SmokeScreen': False, 'Race': c['race'] or 0}
                     for c in mk.classes().values() if c['type']}
        s.files = {k: p.replace('\\', '/') for k, p in s.data.files.items() if k.endswith('.lua')}
        for d in reversed(s.dirs):                                                            # shipnames.lua, unlocks.lua lie beside the folders
            for f in os.listdir(d):
                if f.lower().endswith('.lua'): s.files[f.lower()] = os.path.join(d, f).replace('\\', '/')
        s.natives = sorted(set(mk_mock.natives()) | set(EXE)); s.takes = takes_unit(); s.common = None

    def missions(s):
        """single player: id, name, scene, side ('allied' / 'japanese'), group"""
        env = mk.lua_load(s.path('scripts/datatables/missiontree.lua'), {'DoFile': lambda *a: None}); out = []
        for g in mk.lua_list(env['MissionTree']['missionGroups']):
            for m in mk.lua_list(g.get('missions')):
                if not isinstance(m, dict) or not isinstance(m.get('sceneFile'), str): continue
                scene = re.sub(r'[\\/]+', '/', m['sceneFile']).strip().lower(); side = next((k for k in ('japanese', 'allied') if isinstance(m.get(k), dict)), None)
                out.append({'group': g.get('groupName'), 'id': m.get('id'), 'name': m.get('name'), 'scene': scene, 'side': side, 'forced': m.get('forcedDifficultyLevel')})
        return out

    def multi(s):
        """multiplayer: every map of the menu with every mode its scene has a script for and the lobby lets a player choose (MenuDIS switches it off)"""
        env = mk.lua_load(s.path('scripts/datatables/missiontree.lua'), {'DoFile': lambda *a: None, 'luaOverrideMultiLobbySettings': lambda t=None, *a: t}); out = []
        for m in mk.lua_list(env['MissionTree']['multiMissionInfos']):
            if not isinstance(m, dict) or not isinstance(m.get('sceneFile'), str): continue
            scene = re.sub(r'[\\/]+', '/', m['sceneFile']).strip().lower(); base = {'group': 'multi', 'name': m.get('name'), 'scene': scene, 'side': 'allied', 'mode': 'Single'}
            if scene not in s.data.files: out.append({**base, 'id': 'MP%s' % m.get('id')}); continue
            boxes = mode_boxes.parse(s.data.text(scene).replace('\r', ''))[1]; found = 0
            for key, script in re.findall(r'StageScript(Competiton|Duel|Escort|IslandCapture|Siege) = S "([^"]+)"', s.data.text(scene)):
                rel = 'scripts/missions/' + re.sub(r'[\\/]+', '/', script).lower() + '.lua'
                modes = {'Competiton': ['Competitive'], 'IslandCapture': [b for b in boxes if b.startswith('IslandCapture')] or ['IslandCapture1v1']}.get(key, [key])
                for mode in modes:
                    found += 1
                    if s.barred(m, mode): continue
                    out.append({**base, 'id': 'MP%s_%s' % (m.get('id'), mode.replace('IslandCapture', 'IC')), 'mode': mode, 'script': rel})
            if not found: out.append({**base, 'id': 'MP%s' % m.get('id')})
        return out

    @staticmethod
    def barred(m, mode):
        """the lobby's rows 2 (game mode) and 3 (map size) of this map: MenuDIS"""
        rows = m.get('UniqueMultiSettings'); at = lambda row, n: isinstance(rows, dict) and isinstance(rows.get(row), dict) and isinstance(rows[row].get(n), dict) and bool(rows[row][n].get('MenuDIS'))
        size = {'IslandCapture1v1': 0, 'IslandCapture2v2': 1, 'IslandCapture3v3': 2, 'IslandCapture4v4': 3}.get(mode)
        if size is not None: return at(2, size) or at(3, size)
        return at(2, {'Duel': 4, 'Escort': 5, 'Siege': 6, 'Competitive': 7}.get(mode, -1))

    def path(s, rel): return s.data.files[rel.lower()]

    def script(s, sc):
        """the script of a scene: StageScript, or GameStageScript"""
        for key in ('StageScript', 'GameStageScript'):
            for k, v in sc['header'].items():
                if k.split('/')[-1] == key and v.strip().strip('"'):
                    rel = re.sub(r'[\\/]+', '/', v.strip().strip('"')).lower(); rel = rel[:-4] if rel.endswith('.lua') else rel
                    for r in ('scripts/missions/' + rel + '.lua', rel + '.lua', 'scripts/' + rel + '.lua'):
                        if r in s.files: return r
        return None

    def scene(s, rel, mode=None):
        """the scene as tables for world.lua"""
        text = s.data.text(rel); sc = mk.parse_scene(rel, text); there = s.made(text, mode, sc['ents']); units, points, paths = [], [], []
        ids = {**s.enums.get('vehicleclasses', {}), **s.enums.get('shipclasses', {}), **s.enums.get('planeclasses', {})}
        for n, e in enumerate(sc['ents']):
            if there is not None and n not in there: continue
            if not e.name or e.world is None: continue
            x, y, z = (float(v) for v in e.world[3][:3]); hid = bool(mk.val(e, 'Hidden', False)); word = mk.val(e, 'Type') or ''
            if e.kind == 'Path': paths.append({'name': e.name, 'points': [list(p) for p in mk.path_world(e)]}); continue
            side = SIDE.get(mk.val(e, 'Party'), SIDE.get(mk.side_of(e), 2)); d = {'name': e.name, 'x': x, 'y': y, 'z': z, 'hidden': hid, 'party': side}
            table = next((v[1].split(':')[0].strip().lower() for k, v in e.props.items() if k == 'Type' and v[0] == 'E'), '')
            if not word and getattr(e, 'template', None) and e.kind in GENS: word = template_type(e.template, s.enums.get(GENS[e.kind], {})); table = GENS[e.kind]   # no Type of its own: the template's
            cid = s.enums.get(table, {}).get(word.lower()); cls = s.classes.get(cid)
            kind = cls['Type'] if cls else TYPES.get(e.kind)
            if e.kind in PLACES or not kind: points.append(d); continue
            if not cls or e.kind in TYPES: kind = TYPES.get(e.kind, kind); cid = cid if cls and cls['Type'] == kind else -1
            units.append({**d, 'kind': 'unit', 'class': cid, 'type': kind, 'generate': bool(mk.val(e, 'GenerateInGame', True)), 'slots': int(n) if (n := str(mk.val(e, 'NumSlots', 4))).isdigit() else 4})
        b = [mk.header_num(sc['header'], 'BorderSize' + k) or 60000.0 for k in 'XY']
        return sc, units, points, paths, {'x': b[0], 'z': b[1]}

    def made(s, text, mode, ents):
        """the numbers of the units a skirmish mode makes (mode_boxes.py), None = all"""
        if mode in (None, 'Single'): return None
        units, boxes = mode_boxes.parse(text.replace('\r', ''))[:2]
        if mode not in boxes: return None
        if [u.name for u in units] != [e.name for e in ents]: raise ValueError('two readings of one scene differ: %d and %d units' % (len(units), len(ents)))
        got = mode_boxes.made(units, boxes[mode], mode); return {i for i, u in enumerate(units) if u in got}

    def shared(s, folder):
        """classes, natives, files: the same for every run, written once"""
        p = os.path.join(folder, 'shared.lua')
        if s.common != p:                                                                     # once for each folder and run
            s.common = p
            open(p, 'w', encoding='latin-1', errors='replace').write('return {classes=%s,natives=%s,takes_unit=%s,files=%s,scripts=%s}' % (lv(s.classes), lv(s.natives), lv(s.takes), lv(s.files), lv([s.path(r).replace('\\', '/') for r in SCRIPTS])))
        return p.replace('\\', '/')


FUNCTION = re.compile(r'(?m)^[ \t]*function[ \t]+(\w+)[ \t]*\(')
class Mission:
    def __init__(s, game, info, folder, text=None):
        s.info, s.folder = info, folder; s.ok = info['scene'] in game.data.files
        if not s.ok: s.why = 'no scene ' + info['scene']; return
        sc, units, points, paths, border = game.scene(info['scene'], info.get('mode')); s.rel = info.get('script') or game.script(sc)
        if not s.rel: s.ok = False; s.why = 'no script'; return
        s.text = game.data.text(s.rel) if text is None else text; s.shared = game.shared(folder)
        key = re.sub(r'\W', '_', '%s_%s' % (info['id'], os.path.basename(info['scene'])))
        s.world = os.path.join(folder, key + '_scene.lua').replace('\\', '/'); s.key = key
        s.path = game.path(s.rel).replace('\\', '/')
        if text is not None: s.path = os.path.join(folder, key + '_script.lua').replace('\\', '/'); open(s.path, 'w', encoding='latin-1', newline='').write(text)
        open(s.world, 'w', encoding='latin-1', errors='replace').write('return {units=%s,points=%s,paths=%s,border=%s,functions=%s,script=%s}' % (lv(units), lv(points), lv(paths), lv(border), lv(sorted(set(FUNCTION.findall(s.text)))), lv(s.path)))

    def run(s, scenario, difficulty=1, seed=1, save=(), skip=False, tmax=3600, limit=100, play=None, luck=None, named=()):
        name = '%s_%s_%d_%d%s%s' % (s.key, scenario, difficulty, seed, '_save' if save else '', '_skip' if skip else '') + ('_%s%d' % luck[:2] + ''.join('_' + re.sub(r'\W', '', w) for w in luck[2:]) if luck else '') + ('_' + os.path.basename(play)[:-4] if play else '')
        boot = os.path.join(s.folder, name + '.lua').replace('\\', '/')
        extra = {'player': 0 if s.info['side'] == 'allied' else 1, 'difficulty': difficulty, 'seed': seed, 'scenario': scenario, 'tmax': tmax, 'save': list(save), 'skip': skip, 'named': list(named), 'luck': luck and {'kind': luck[0], 'step': luck[1], 'name': (*luck, None)[2]}, 'play': play and os.path.abspath(play).replace('\\', '/'), 'multi': bool(s.info.get('mode')), 'mode': s.info.get('mode'), 'map': s.info.get('name'), 'lobby': s.info.get('lobby') or {}}
        open(boot, 'w', encoding='latin-1').write('W=assert(loadfile(%s))()\nfor k,v in pairs(assert(loadfile(%s))()) do W[k]=v end\nfor k,v in pairs(%s) do W[k]=v end\nassert(loadfile(%s))()\n' % (q(s.shared), q(s.world), lv(extra), q(HERE.replace('\\', '/') + '/world.lua')))
        try: r = subprocess.run([vm(), boot], capture_output=True, timeout=limit); out = r.stdout.decode('latin-1').replace('\r\n', '\n'); code = r.returncode
        except subprocess.TimeoutExpired as e: out = (e.stdout or b'').decode('latin-1').replace('\r\n', '\n') + '\nTIMEOUT'; code = -1
        r = Run(name, scenario, difficulty, out, code); r.enemy = 1 - extra['player']; return r


class Run:
    def __init__(s, name, scenario, difficulty, out, code):
        s.name, s.scenario, s.difficulty, s.out, s.code = name, scenario, difficulty, out, code; rows = [l.split('\t', 2) for l in out.split('\n')]
        s.rows = [(r[0], float(r[1]), r[2]) for r in rows if len(r) == 3 and re.fullmatch(r'[\d.]+', r[1])]
        get = lambda k: [r[2] for r in s.rows if r[0] == k]
        s.faults, s.ends, s.open, s.notes, s.lost = get('FAULT'), get('END'), get('OPEN'), get('NOTE'), get('LOST')
        s.state = {' '.join(x.split(' ')[:2]): x.split(' ')[2] for x in get('STATE')}; s.never = set((get('NEVER') or [''])[0].split()); s.finished = bool(get('RESULT'))
        s.counts = {x.split(' ', 1)[1]: int(x.split(' ')[0]) for x in get('COUNT')}; s.enemy = 1
        s.end_time = next((r[1] for r in s.rows if r[0] == 'END'), None)


if __name__ == '__main__':
    import mission_judge; sys.exit(mission_judge.main(__doc__))
