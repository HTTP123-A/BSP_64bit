"""layer.py - stage data layer 23 "newmis" (B20.8 NEWMIS, 22.12): three new missions made only from assets the game has.
  WW2SAVO  Battle of Savo Island, 9 Aug 1942, Japanese side        -> Side Missions - Japan & Axis (group 3)
  WW2RPLT  Battle of the River Plate, 13 Dec 1939, Royal Navy side  -> Side Missions - Allies (group 4)
  PW02     Post-War P02 Chumonchin Chan, 2 Jul 1950, US / RN side  -> Post-War Campaign (group 6) when the menu has the Training group 5 (branch
           trainrow), else Side Missions - Allies (group 4) for now
  B20.11 NEWMIS2 (23.12), round 2:
  WW2TASS  Battle of Tassafaronga, 30 Nov 1942, Japanese side       -> Side Missions - Japan & Axis (group 3)
  WW2DMST  Battle of the Denmark Strait, 24 May 1941, German side   -> Side Missions - Japan & Axis (group 3)
  PW04     Post-War P04 "Sitting Ducks", Wolmi-do, 13 Sep 1950     -> as PW02; shore batteries = top-level LandFort entities (missions.F, FORTS)
           N2 checks their LandFortClasses id, N4 that they stand on land (plants fort_in_sea, unknown_fort; N7 plant tass_range)
Designs: MOD/docs/proposals/new_missions_1222.md, postwar_campaign_1222.md. Units, paths: tools/newmis/missions.py; scripts: tools/newmis/lua/*.lua;
menu texts: tools/newmis/texts.py; translations: tools/newmis/loc.tsv (ja, zh-TW, th, vi; empty = English shows).

  python -B tools/newmis/layer.py --src D:\\BSP_work\\b208\\data_loc --out D:\\BSP_work\\b208\\data_newmis [--check] [--plant] [--maps] [--no-remote]
--src: the newest stage folder (overlay\\ before\\ files.tsv ...); copied to --out (never changed), then this layer is added there. --check: checks only.

Files (overlay\\): NEW scripts/missions/newmis/<script>.lua, universe/scenes/missions/newmis/<scene>.scn + .nav (the .nav of the template scene: the
landscape stays where it was). EDITED scripts/datatables/missiontree.lua (3 entries, maybe group 6), lockit/englishauthentic.lan (the two side labels,
new records FE.mtree_<id>_*, FE.main_postwar*, missionglobals.newmis_<key>_*), lockit/bsp_<lang>.lan (the same ids translated), fonts/bsp_<lang>/*
(rebuilt with tools/loc/fonts.py only when a new text needs a glyph the atlas lacks), loc_report/thai_clusters.tsv (new Thai clusters appended).
Texts: every visible text is a lockit key (menu: FE, mission: missionglobals, as the game's own missions); the scripts keep the English in NMT and the
layer writes the key in its place (English as a comment). No L.<hash> needed: works with and without the loc code.
Checks (each has a plant that must be caught):
  N1 Lua parses: LuaCheck.cs + stock Lua 5.1.5 luac -p on a Linux host (out/newmis_luac.txt)          plants lua_syntax, tree_syntax
  N2 every unit class: enum ShipClasses has it with the expected id, VehicleClass[id] exists, unitlib lists it   plant unknown_class
  N3 every entity / path / point / objective / NMT text a script uses exists; a win and a loss call exist       plants missing_entity, missing_objective
  N4 placement: ships and path points on water (draft by kind), inside the nav grid and the border, no two ships closer than 150 m
                                                                                                         plants on_land, out_of_nav, overlap
  N5 menu: missiontree parses, ids once, entries in their groups, side lists by date, sides match, scene / picture / movie exist,
     every key an entry uses has an English record; tree = input + only these entries                     plants dup_id, wrong_group, unsorted, extra_edit, no_picture
  N6 lockit: English records = texts.py / NMT / labels; every translated text in its language file (Thai encoded); glyphs in both atlases
                                                                                                         plants no_english, no_translation, glyph_missing
  N7 scale / history: no enemy pair in gun range at start (new ranges, wlib); Savo: the Japanese start out of sight of every Allied ship
                                                                                                         plant in_range
  N8 files.tsv lists every new / edited file for newmis                                                plant not_listed
  + the loc layer's own checks on the result (G1 W1 F1 T1 V1 L1 S1), run as tools/loc/layer.py --check --out <out>
"""
import argparse, collections, glob, math, os, re, shutil, subprocess, sys, tempfile, unicodedata

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.dirname(os.path.dirname(HERE))
sys.path.insert(0, HERE)
import missions as MS, texts as TX, scn

LOC_REPO = os.environ.get('BSP_LOC_REPO') or next(p for p in (REPO, r'C:\BSP\BSP_Source', r'C:\BSP\w\loc') if os.path.exists(os.path.join(p, 'tools', 'loc', 'fonts.py')))
sys.path.insert(0, os.path.join(LOC_REPO, 'tools', 'loc'))
import lan, fonts, layout
import layer as LOC                                                         # tools/loc/layer.py: LANGS, thai_breaks, lang_names, run_checks

WORLD = r'C:\BSP\Battlestation Pacifics\MOD\docs\proposals\scale_ranges\world'
GAME = os.environ.get('BSP_GAME') or r'C:\BSP\BSP_Source\out\game'   # B20.10: build_release.py sets BSP_GAME = the clean game (out\game has older data installed)
LAYER = 'newmis'
MT = 'scripts/datatables/missiontree.lua'
EN_LAN = 'lockit/englishauthentic.lan'
LUA_DIR, SCN_DIR = 'scripts/missions/newmis/', 'universe/scenes/missions/newmis/'
UNITLIB = 'scripts/datatables/unitlib.lua'
VC = 'scripts/datatables/autoload/vehicleclasses.lua'
ENUMS = 'universe/library/global.enums'
CHANGES = 'newmis_changes.tsv'
INPUT = 'newmis_input'                    # copies of the edited files as the stage had them (input of this layer, for N5 and --revert)
def _luac():
    """('user@host', path of a stock Lua 5.1.5 luac there): env NEWMIS_LUAC "user@host path", else out/newmis_luac.txt of the flight tree (not in git)"""
    s = os.environ.get('NEWMIS_LUAC', '')
    p = os.path.join(os.environ.get('G', r'C:\BSP\g2d_wt'), 'out', 'newmis_luac.txt')
    if not s and os.path.exists(p): s = open(p).read().strip()
    return tuple(s.split(None, 1)) if len(s.split(None, 1)) == 2 else None
LUAC = _luac()
NAVAL_ACADEMY = '{ 1, 2, 21, 22, 23, 25, 26, 27, 48 }'                   # ship combat lessons (as LOMP07)
GROUP_OF = {'japan': 3, 'allies': 4}
POSTWAR_GROUP = 6
SIDE_GROUPS = (3, 4, POSTWAR_GROUP)


# ---------------------------------------------------------------- small helpers
def rd(p): return open(p, 'rb').read().decode('latin1')
def wr(p, t):
    os.makedirs(os.path.dirname(p), exist_ok=True)
    open(p, 'wb').write(t.encode('latin1') if isinstance(t, str) else t)


def game_path(rel):
    cur = GAME
    for part in rel.replace('\\', '/').split('/'):
        hit = [x for x in os.listdir(cur) if x.lower() == part.lower()] if os.path.isdir(cur) else []
        if not hit: return None
        cur = os.path.join(cur, hit[0])
    return cur


def stage_file(ov, rel):
    """the file the stage ships: its overlay copy, else the game's"""
    p = os.path.join(ov, rel)
    if os.path.exists(p): return p
    for root, dirs, files in [(ov, None, None)]:
        q = os.path.join(root, *[x for x in rel.split('/')])
    g = game_path(rel)
    if g: return g
    # case-insensitive in the overlay
    cur = ov
    for part in rel.split('/'):
        hit = [x for x in os.listdir(cur) if x.lower() == part.lower()] if os.path.isdir(cur) else []
        if not hit: return None
        cur = os.path.join(cur, hit[0])
    return cur


def lid(m): return m['id'].lower()
def lua_rel(m): return LUA_DIR + m['script'].split('/')[-1] + '.lua'
def scn_rel(m): return SCN_DIR + m['script'].split('/')[-1] + '.scn'
def nav_rel(m): return scn_rel(m)[:-4] + '.nav'
def lua_src(m): return os.path.join(HERE, 'lua', m['script'].split('/')[-1] + '.lua')


def mission_group(m, ngroups):
    if m['group'] == 'postwar':
        return POSTWAR_GROUP if ngroups >= 6 else 4
    return GROUP_OF[m['group']]


# ---------------------------------------------------------------- texts
NMT_LINE = re.compile(r'^(\t(\w+) = )"((?:[^"\\\n]|\\.)*)",[ \t]*$', re.M)


def nmt(text):
    """[(name, English)] of a script's NMT table"""
    m = re.search(r'^NMT = \{\n(.*?)^\}', text, re.S | re.M)
    if not m: return []
    return [(n, v) for _, n, v in NMT_LINE.findall(m.group(1))]


def nmt_key(m, name): return 'missionglobals.newmis_%s_%s' % (m['key'], name)


def staged_lua(m, text):
    """the script with every NMT English text replaced by its lockit key (English kept as a comment)"""
    a = re.search(r'^NMT = \{\n', text, re.M); b = text.index('\n}', a.end())
    body = NMT_LINE.sub(lambda x: '%s"%s",\t-- %s' % (x.group(1), nmt_key(m, x.group(2)), x.group(3)), text[a.end():b])
    return text[:a.end()] + body + text[b:]


def menu_records(m):
    """[(lockit id, English)] of a mission's menu entry"""
    t, k = TX.MENU[m['id']], 'FE.mtree_%s_' % lid(m)
    out = [(k + f, t[f]) for f in ('name', 'shortname', 'helpline', 'background', 'debriefing')]
    out += [(k + 'obj_p%d' % (i + 1), x) for i, x in enumerate(t['p'])] + [(k + 'obj_s%d' % (i + 1), x) for i, x in enumerate(t['s'])]
    out += [(k + 'hint%d' % (i + 1), x) for i, x in enumerate(t['hints'])]
    return out


def english_records():
    """[(id, English)] this layer writes or changes in englishauthentic.lan, in order"""
    out = list(TX.LABELS.items()) + list(TX.POSTWAR_LABELS.items())
    for m in MS.MISSIONS:
        out += menu_records(m)
        out += [(nmt_key(m, n), e) for n, e in nmt(rd(lua_src(m)))]
    return out


def memory():
    """{English: {lang code: text}} of tools/newmis/loc.tsv (NFC)"""
    out = {}
    for r in lan.read_tsv(os.path.join(HERE, 'loc.tsv')):
        out[r['en']] = {c: unicodedata.normalize('NFC', r.get(c, '')) for c, _, _ in LOC.LANGS}
    return out


def thai_table(out):
    """{cluster: PUA code} of the loc layer (loc_report/thai_clusters.tsv of the stage)"""
    p = os.path.join(out, 'loc_report', 'thai_clusters.tsv')
    return {r['cluster']: int(r['code'], 16) for r in lan.read_tsv(p)} if os.path.exists(p) else {}


def thai_extend(table, text):
    """new clusters of text get the next free codes (the loc layer's codes stay)"""
    nxt = max(table.values(), default=fonts.PUA0 - 1) + 1
    for piece, cl in fonts.thai_clusters(text):
        if cl and piece not in table:
            table[piece] = nxt; nxt += 1
    return table


def translated(code, en, mem, table=None):
    """the text of a language for English en ('' = none: English shows), Thai encoded with table"""
    t = mem.get(en, {}).get(code, '')
    if not t or t == en: return ''
    if code == 'th':
        t = LOC.thai_breaks(t, en)
        t = fonts.thai_encode(t, thai_extend(table, t))
    return t


# ---------------------------------------------------------------- scenes
def ship_entity(u):
    enum = u['cls']; vid, kind, tmpl = MS.CLASSES[enum]
    cmd = ('      Command = E CommandType : Follow  ;\r\n      CommandTarget = R "%s" ;\r\n' % u['follow']) if u['follow'] else \
          '      Command = E CommandType : Cruise  ;\r\n      CommandTarget = R "" ;\r\n'
    lines = ['entity "%s" (%s) {' % (u['name'], kind), '  ' + scn.localframe(u['x'], u['z'], u['hdg']), '  template "%s" ;' % tmpl, '',
             '  properties (Common, Command, GameUnit, Ship)  {', '    "Command" {', cmd.rstrip('\r\n'), '    }',
             ] + (['    Crew = E CrewXPLevels : %s  ;' % u['crew']] if u.get('crew') else []) + [
             '    FireStance = E FireStances : %s  ;' % u['stance'], '    GuiName = S "%s" ;' % u['gui']]
    if u['hidden']: lines.append('    Hidden = B true ;')
    lines += ['    OwnerPlayer = E Players :"%s" ;' % ('Any Player' if u['player'] else 'AI control'), '    Party = E Party : %s  ;' % u['party'],
              '    Race = E Races : %s  ;' % u['race'], '    RepairZoneArea = R "" ;', '    StartSpeed = F %.4f ;' % u['speed']]
    if kind == 'TBoatGen': lines.append('    TorpedoDirector = B %s ;' % ('true' if u['torp'] else 'false'))
    lines += ['    Type = E ShipClasses : %s  ;' % enum, '  }', '}']
    return '\r\n'.join(lines) + '\r\n'


def fort_entity(f):
    """a shore battery: top-level LandFort as bsm_06 writes them, snapped to the terrain (newmis2)"""
    _, tmpl = MS.FORTS[f['cls']]
    lines = ['entity "%s" (LandFort) {' % f['name'], '  ' + scn.localframe(f['x'], f['z'], f['hdg']), '  template "%s" ;' % tmpl, '',
             '  properties (Common, LandFort, CommandBuildingInferior)  {', '    "MultiType" {', '    }',
             '    Party = E Party : %s  ;' % f['party'], '    Race = E Races : %s  ;' % f['race'], '    RepairZoneArea = R "" ;',
             '    Stationary = B false ;', '    Type = E LandFortClasses : %s  ;' % f['cls'], '    __SnapToTerrain = B true ;', '  }', '}']
    return '\r\n'.join(lines) + '\r\n'


def path_entity(name, pts):
    x0, z0 = pts[0]
    lines = ['entity "%s" (Path) {' % name, '  ' + scn.localframe(x0, z0, 0), '  template "Path" ;', '',
             '  properties (Common, Path)  {', '    Party = E Party : Neutral  ;', '    "PathPoints" {']
    for i, (x, z) in enumerate(pts):
        lines += ['      "Point%02d" {' % i, '        Pos = V3 %.4f 0.0000 %.4f ;' % (x - x0, z - z0), '      }']
    lines += ['    }', '  }', '}']
    return '\r\n'.join(lines) + '\r\n'


def point_entity(name, x, z):
    return '\r\n'.join(['entity "%s" (NavPoint) {' % name, '  ' + scn.localframe(x, z, 0), '  template "Navpoint" ;', '',
                        '  properties (Common)  {', '    Party = E Party : Neutral  ;', '  }', '}']) + '\r\n'


TAIL = 'traffic {\r\n}\r\ngroups {\r\n}\r\nSceneBrowserGroups {\r\n\r\n}\r\n'


CHILD = re.compile(r'^([ \t]+)entity "([^"]*)" \(([A-Za-z0-9_]+)\) \{', re.M)
KEEP_CHILDREN = ('Path',)          # avoid zones of the terrain stay; its forts, AA guns, buildings and trains go (a train without its
                                   # rails' scripts crashed PW02 at load, flight R3 23/12; the forts were the template battle's sides)


def strip_children(block):
    """a Landscape block without its nested entities except Path; brace matching from each nested 'entity' line"""
    out, pos = [], 0
    for mm in CHILD.finditer(block):
        if mm.start() < pos: continue
        depth, i = 0, block.index('{', mm.start())
        while True:
            c = block[i]
            if c == '{': depth += 1
            elif c == '}':
                depth -= 1
                if depth == 0: break
            elif c == '"':
                i = block.index('"', i + 1)
            i += 1
        end = block.find('\n', i) + 1
        if mm.group(3) not in KEEP_CHILDREN:
            out.append(block[pos:mm.start()]); pos = end
    out.append(block[pos:])
    return ''.join(out)


def scene_text(m, tmpl_text):
    head, ents, _ = scn.blocks(tmpl_text)
    stage = m['script'].replace('/', '\\\\')                               # written as in the game's scenes: "Dir\\name" (two backslashes)
    edits = [(r'(StageScript = S )"[^"]*"', lambda x: x.group(1) + '"%s"' % stage), (r'(StageScriptIslandCapture = S )"[^"]*"', r'\1""'),
             (r'(Title = S )"[^"]*"', r'\1"%s"' % m['title']), (r'(BorderSizeX = F )[\d.]+', r'\g<1>%.4f' % m['border'][0]),
             (r'(BorderSizeY = F )[\d.]+', r'\g<1>%.4f' % m['border'][1]), (r'(GameMode = E GameMode : )\w+', r'\1Single')]
    for pat, rep in edits:
        head, n = re.subn(pat, rep, head, count=1)
        if n != 1: raise ValueError('%s: header has no %s' % (m['id'], pat))
    body = ''.join(strip_children(t) for n, k, t in ents if k == 'Landscape')               # the terrain stays where it was (the .nav is the template's)
    body += ''.join(ship_entity(u) for u in m['units'])
    body += ''.join(fort_entity(f) for f in m.get('forts', []))
    body += ''.join(path_entity(n, p) for n, p in m['paths'].items())
    body += ''.join(point_entity(n, x, z) for n, (x, z) in m['points'].items())
    return head + body + TAIL


# ---------------------------------------------------------------- mission tree
TOK = re.compile(r'''
 (?P<ws>\s+)
|(?P<bcom>--\[(?P<eq>=*)\[.*?\](?P=eq)\])
|(?P<lcom>--[^\n]*)
|(?P<lstr>\[(?P<eq2>=*)\[.*?\](?P=eq2)\])
|(?P<str>"(?:\\.|[^"\\\n])*"|'(?:\\.|[^'\\\n])*')
|(?P<num>-?\d+(?:\.\d*)?(?:[eE][-+]?\d+)?|-?\.\d+)
|(?P<name>[A-Za-z_][A-Za-z0-9_]*)
|(?P<op>\.\.|==|~=|<=|>=|[{}\[\]=,;().+\-*/<>#:%^])
''', re.S | re.X)


def tokens(text):
    pos, out = 0, []
    while pos < len(text):
        m = TOK.match(text, pos)
        if not m: raise SyntaxError('bad char %r at %d' % (text[pos], pos))
        k = m.lastgroup
        if k in ('eq', 'eq2'): k = 'bcom' if m.group('bcom') else 'lstr'
        if k not in ('ws', 'bcom', 'lcom'): out.append((k, m.group(), m.start(), m.end()))
        pos = m.end()
    return out


class Parser:
    def __init__(self, toks): self.t, self.i = toks, 0
    def peek(self, o=0): return self.t[self.i + o] if self.i + o < len(self.t) else (None, None, -1, -1)
    def take(self, v=None):
        if self.i >= len(self.t): raise SyntaxError('unexpected end')
        tk = self.t[self.i]
        if v is not None and tk[1] != v: raise SyntaxError('want %r got %r at %d' % (v, tk[1], tk[2]))
        self.i += 1; return tk
    def value(self):
        if self.peek()[1] == '{': return self.table()
        parts = []
        while True:
            k, v, s, e = self.take()
            if k == 'str': parts.append(re.sub(r'\\(.)', lambda m: {'n': '\n', 't': '\t'}.get(m[1], m[1]), v[1:-1]))
            elif k == 'num': parts.append(float(v) if '.' in v or 'e' in v.lower() else int(v))
            elif k == 'name': parts.append({'nil': None, 'true': True, 'false': False}[v] if v in ('nil', 'true', 'false') else '$' + v)
            else: raise SyntaxError('value %r at %d' % (v, s))
            if self.peek()[1] == '..': self.take(); continue
            break
        return parts[0] if len(parts) == 1 else ''.join(str(p) for p in parts)
    def table(self):
        start = self.take('{')[2]; arr, d = [], {}
        while self.peek()[1] != '}':
            k, v, s, e = self.peek()
            if v == '[':
                self.take(); key = self.value(); self.take(']'); self.take('='); d[key] = self.value()
            elif k == 'name' and self.peek(1)[1] == '=':
                self.take(); self.take('='); d[v] = self.value()
            else: arr.append(self.value())
            if self.peek()[1] in (',', ';'): self.take()
        end = self.take('}')[3]
        return {'arr': arr, 'd': d, 'span': (start, end)}


def parse_groups(text):
    toks = tokens(text); p = Parser(toks)
    hit = [j for j, t in enumerate(toks) if t[1] == '"missionGroups"' and toks[j - 1][1] == '[' and toks[j - 2][1] == 'MissionTree']
    if len(hit) != 1: raise SyntaxError('MissionTree["missionGroups"] found %d times' % len(hit))
    p.i = hit[0] + 3
    return p.table()


def groups_of(text):
    """[(index, name, missions span, [entries])]; entry = dict(id, date, side, text, span, d)"""
    out = []
    for gi, g in enumerate(parse_groups(text)['arr']):
        ms = g['d']['missions']; ents = []
        for e in ms['arr']:
            d = e['d']
            ents.append(dict(id=d.get('id'), date=tuple(d.get('date', {}).get('arr', [])[:3]), side=[k for k in ('japanese', 'allied') if k in d],
                             span=e['span'], text=text[e['span'][0]:e['span'][1]], d=d))
        out.append((gi, g['d'].get('groupName'), ms['span'], ents))
    return out


def lua_list(items, ind):
    return '{\n' + ''.join('%s\t"%s",\n' % (ind, x) for x in items) + ind + '}'


def entry_text(m):
    k = 'FE.mtree_%s_' % lid(m); t = TX.MENU[m['id']]; ind = '\t\t\t\t'
    side = m['side']; y, mo, d = m['date']
    ids = sorted(m['player_classes']); nums = [m['player_classes'][i] for i in ids]
    L = ['{ -- %s %s (B20.8 NEWMIS, tools/newmis)' % (m['id'], t['name']),
         '%s["id"] = "%s",' % (ind, m['id']), '%s["name"] = "%sname",' % (ind, k), '%s["helpline"] = "%shelpline",' % (ind, k),
         '%s["background"] = "%sbackground",' % (ind, k), '%s["backgroundVoice"] = "",' % ind, '%s["backgroundMovie"] = "%s",' % (ind, m['movie']),
         '%s["debriefingText"] = "%sdebriefing",' % (ind, k), '%s["debriefingVoice"] = "",' % ind,
         '%s["sceneFile"] = sceneFilePath.."newmis/%s",' % (ind, scn_rel(m).split('/')[-1]),
         '%s["date"] = { %d, %02d, %02d },' % (ind, y, mo, d), '%s["Pos"] = { %.6f, %.6f, 5.000000 },' % (ind, m['pos'][0], m['pos'][1]),
         '%s["prerequisites"] = {},' % ind, '%s["description"] = "",' % ind, '%s["navalacademy"] = %s,' % (ind, NAVAL_ACADEMY),
         '%s["picture"] = "%s",' % (ind, m['picture']), '%s["forcedDifficultyLevel"] = nil,' % ind, '%s["MovieName"] = "",' % ind,
         '%s["%s"] = {' % (ind, side), '%s\t["briefingGuiLayer"] = "",' % ind,
         '%s\t["primaryObjectives"] = %s,' % (ind, lua_list([k + 'obj_p%d' % (i + 1) for i in range(len(t['p']))], ind + '\t')),
         '%s\t["secondaryObjectives"] = %s,' % (ind, lua_list([k + 'obj_s%d' % (i + 1) for i in range(len(t['s']))], ind + '\t')),
         '%s\t["hiddenObjectives"] = %s,' % (ind, lua_list([''], ind + '\t')), '%s\t["hiddenHints"] = %s,' % (ind, lua_list([''], ind + '\t')),
         '%s\t["hints"] = %s,' % (ind, lua_list([k + 'hint%d' % (i + 1) for i in range(len(t['hints']))], ind + '\t')),
         '%s\t["allunitsid"] = {%s},' % (ind, ','.join('"%d"' % i for i in ids)), '%s\t["allunitsnum"] = {%s},' % (ind, ','.join('"%d"' % n for n in nums)),
         '%s\t["allunitslockid"] = {},' % ind, '%s\t["allunitslocknum"] = {},' % ind, '%s\t["changeables"] = {},' % ind, '%s},' % ind, '\t\t\t}']
    return '\n'.join(L)


GROUP6 = ('\t{ -- Post-War Campaign (B20.8 NEWMIS; Single Player row: exe as branch trainrow, row key 7 -> page 8 -> group 6)\n'
          '\t\t["groupName"] = "Post-War Campaign",\n\t\t["helpLine"] = "FE.main_postwar_help",\n'
          '\t\t["gratMsg"] = "FE.rewards_congratulations_uscampaign",\n\t\t["gratDate"] = { 1953, 07, 27 },\n\t\t["missions"] = {\n\n'
          '\t\t\t-- B20.8 NEWMIS: post-war missions 1949-1971 by date (postwar_campaign_1222.md)\n\n\t\t},\n\t},\n')


def edit_tree(text):
    """input tree + the new entries (each in its group, by date) [+ group 6]"""
    groups = groups_of(text)
    if len(groups) >= 6 and not any(n == 'Post-War Campaign' for _, n, _, _ in groups):
        top = parse_groups(text)['span']
        end = top[1] - 1                                                        # the closing } of missionGroups
        last = parse_groups(text)['arr'][-1]['span'][1]
        cut = last + 1 if text[last] == ',' else last
        text = text[:cut] + ('' if text[last] == ',' else ',') + '\n\n' + GROUP6 + text[cut:end].lstrip('\n') + text[end:]
        groups = groups_of(text)
    ng = len(groups)
    for m in MS.MISSIONS:
        if not m.get('menu', True): continue                                    # B20.11: staged (script, scene, texts) but no tree entry (menu=False)
        gi = mission_group(m, ng)
        _, _, span, ents = groups[gi]
        later = [e for e in ents if e['date'] > m['date']]
        et = entry_text(m)
        if later:
            at = later[0]['span'][0]
            text = text[:at] + et + ',\n\n\t\t\t' + text[at:]
        elif ents:
            at = ents[-1]['span'][1]
            if text[at] == ',': at += 1
            text = text[:at] + '\n\n\t\t\t' + et + ',' + text[at:]
        else:
            at = span[1] - 1
            text = text[:at].rstrip('\t') + '\t\t\t' + et + ',\n\n\t\t' + text[at:]
        groups = groups_of(text)
    return text


def strip_new(text):
    """the tree without this layer's entries / group (N5: must equal the input)"""
    for gi, name, span, ents in reversed(groups_of(text)):
        for e in reversed(ents):
            if e['id'] in {m['id'] for m in MS.MISSIONS}:
                s, x = e['span']
                pre = text.rfind('\n', 0, s)
                x2 = x + 1 if text[x:x + 1] == ',' else x
                text = text[:pre] + text[x2:] if text[pre + 1:s].strip() == '' and text[x2:x2 + 3].startswith('\n') else text[:s] + text[x2:]
    i = text.find('\t{ -- Post-War Campaign (B20.8 NEWMIS')
    if i >= 0:
        j = text.find('\n\t},\n', i) + len('\n\t},\n')
        text = text[:i] + text[j:]
    return text


def norm(t):  # compare trees ignoring blank lines / indentation (the entries leave whitespace)
    return re.sub(r'\s+', '', t)


# ---------------------------------------------------------------- build
def pic_src(m):
    """the mission's own menu picture in tools/newmis/pics (name = the picture's file name), None = it uses a stock picture"""
    p = os.path.join(HERE, 'pics', os.path.basename(m['picture']))
    return p if os.path.exists(p) else None


def pic_rel(m): return 'interface/textures/' + m['picture'] if pic_src(m) else None


def stage_paths(out):
    return os.path.join(out, 'overlay'), os.path.join(out, 'before')


def build(src, out, in_place=False):
    """in_place (B20.10, a step of build_release.py): src is the stage itself, nothing is copied. A stage without the language files
    (layer 22 loc runs after this layer there) gets only the English records + newmis_loc_rows/<code>.tsv: the loc layer takes those rows in"""
    if in_place:
        if os.path.abspath(src) != os.path.abspath(out): raise SystemExit('--in-place: --src and --out must be the same stage')
        if os.path.exists(os.path.join(out, INPUT)): raise SystemExit('--in-place: the stage has layer newmis already (%s)' % os.path.join(out, INPUT))
    else:
        if os.path.abspath(src) == os.path.abspath(out): raise SystemExit('--out must be a new folder, not the source stage')
        if os.path.exists(out): shutil.rmtree(out)
        print('copy %s -> %s' % (src, out))
        shutil.copytree(src, out)
    ov, before = stage_paths(out)
    files = {}                                                                   # rel -> 'new' | 'edit'
    # inputs of the edited files
    for rel in [MT, EN_LAN] + ['lockit/%s.lan' % lf for _, lf, _ in LOC.LANGS]:
        p = stage_file(ov, rel)
        if p is None and rel != MT and rel != EN_LAN: continue                  # no language files yet: layer 22 comes later
        wr(os.path.join(out, INPUT, rel), open(p, 'rb').read())
    # scripts, scenes, navs
    for m in MS.MISSIONS:
        wr(os.path.join(ov, lua_rel(m)), staged_lua(m, rd(lua_src(m))))
        tmpl = stage_file(ov, 'universe/scenes/' + m['template'] + '.scn')
        wr(os.path.join(ov, scn_rel(m)), scene_text(m, rd(tmpl)))
        nav = stage_file(ov, 'universe/scenes/' + m['template'] + '.nav')
        wr(os.path.join(ov, nav_rel(m)), open(nav, 'rb').read())
        files.update({lua_rel(m): 'new', scn_rel(m): 'new', nav_rel(m): 'new'})
    # menu pictures (23.12): tools/newmis/pics/<id>.dds (444x256 DXT1, 1 level, header of the stock usn_8_cape.dds) -> interface/textures/<picture>
    for m in MS.MISSIONS:
        rel = pic_rel(m)
        if rel:
            wr(os.path.join(ov, rel), open(pic_src(m), 'rb').read()); files[rel] = 'new'
    # mission tree
    wr(os.path.join(ov, MT), edit_tree(rd(os.path.join(out, INPUT, MT)))); files[MT] = 'edit'
    # English
    recs = lan.read_lan(os.path.join(out, INPUT, EN_LAN))
    want = english_records(); have = {i: n for n, (i, _) in enumerate(recs)}
    for i, t in want:
        if i in have: recs[have[i]] = (i, t)
        else: recs.append((i, t)); have[i] = len(recs) - 1
    wr(os.path.join(ov, EN_LAN), lan.lan_bytes(recs)); files[EN_LAN] = 'edit'
    # languages
    mem = memory(); table = thai_table(out); report = []
    for code, lanfile, name in LOC.LANGS:
        rel = 'lockit/%s.lan' % lanfile
        if not os.path.exists(os.path.join(out, INPUT, rel)): continue          # before layer 22: the rows below carry the translations
        recs = lan.read_lan(os.path.join(out, INPUT, rel)); have = {i: n for n, (i, _) in enumerate(recs)}
        for i, en in want:
            t = translated(code, en, mem, table if code == 'th' else None)
            if not t:
                if i in have: recs[have[i]] = None                               # an old translation of a changed English label: English shows
                continue
            if i in have: recs[have[i]] = (i, t)
            else: recs.append((i, t)); have[i] = len(recs) - 1
        recs = [r for r in recs if r]
        wr(os.path.join(ov, rel), lan.lan_bytes(recs)); files[rel] = 'edit'
        # glyphs: rebuild the language atlases when a text needs a code they lack
        texts = ''.join(t for _, t in recs) + ''.join(LOC.lang_names().values())
        need = False
        for fname, upper in (('arial18', False), ('viper19', True)):
            f = layout.Font(os.path.join(ov, 'fonts', lanfile, fname + '.dat'), None, 1.0, upper)
            if f.missing_codes(texts): need = True
        if need:
            chars = set(texts); chars |= {chr(layout.upper_latin(ord(c))) for c in chars}
            for fname in LOC.FONT_FILES:
                dat, tga, rep = fonts.build(code, fname, os.path.join(GAME, 'fonts'), chars, table if code == 'th' else None)
                wr(os.path.join(ov, 'fonts', lanfile, fname + '.dat'), dat); wr(os.path.join(ov, 'fonts', lanfile, fname + '.tga'), tga)
                files['fonts/%s/%s.dat' % (lanfile, fname)] = files['fonts/%s/%s.tga' % (lanfile, fname)] = 'edit'
                report.append(rep)
                print('  atlas %-5s %-8s %dx%d +%d glyphs%s' % (code, fname, rep['size'][0], rep['size'][1], rep['added'],
                                                              (', MISSING ' + ' '.join('%04X' % c for c in rep['missing'])) if rep['missing'] else ''))
    if table:
        lan.write_tsv(os.path.join(out, 'loc_report', 'thai_clusters.tsv'), ['code', 'cluster'],
                      [{'code': '%04X' % c, 'cluster': k} for k, c in sorted(table.items(), key=lambda kv: kv[1])])
    # rows for the loc pipeline (data/loc/<lang>.tsv of tools/loc): id, text (untransformed), so a later loc build keeps them
    for code, _, _ in LOC.LANGS:
        lan.write_tsv(os.path.join(out, 'newmis_loc_rows', code + '.tsv'), ['id', 'text'],
                      [{'id': i, 'text': mem.get(e, {}).get(code, '')} for i, e in want if mem.get(e, {}).get(code)])
    # files.tsv
    ft = os.path.join(out, 'files.tsv')
    lines = [l for l in open(ft, encoding='utf-8').read().split('\n') if l]
    at = {l.split('\t')[0].lower(): n for n, l in enumerate(lines)}
    for rel, kind in sorted(files.items()):
        if rel.lower() in at:
            c = lines[at[rel.lower()]].split('\t')
            if LAYER not in c[1].split('+'): c[1] += '+' + LAYER
            lines[at[rel.lower()]] = '\t'.join(c)
        else:
            repl = bool(game_path(rel))
            if repl and not os.path.exists(os.path.join(before, rel)):
                os.makedirs(os.path.dirname(os.path.join(before, rel)), exist_ok=True); shutil.copy2(game_path(rel), os.path.join(before, rel))
            lines.append('%s\t%s\t%s' % (rel, LAYER, repl))
    open(ft, 'w', encoding='utf-8', newline='\n').write('\n'.join(lines) + '\n')
    # change table
    with open(os.path.join(out, CHANGES), 'w', encoding='utf-8', newline='\n') as f:
        f.write('id\tname\tdate\tgroup\tside\tscene\tscript\ttemplate\tunits\n')
        ng = len(groups_of(rd(os.path.join(ov, MT))))
        for m in MS.MISSIONS:
            f.write('\t'.join([m['id'], TX.MENU[m['id']]['name'], '%d-%02d-%02d' % m['date'], str(mission_group(m, ng)), m['side'], scn_rel(m), lua_rel(m),
                               m['template'], ' '.join('%s=%s' % (u['name'], u['cls']) for u in m['units'] + m.get('forts', []))]) + '\n')
    print('layer newmis: %d files (%d new, %d edited)' % (len(files), sum(v == 'new' for v in files.values()), sum(v == 'edit' for v in files.values())))


# ---------------------------------------------------------------- checks
def load(out):
    ov, _ = stage_paths(out)
    o = {'out': out, 'ov': ov, 'files.tsv': [l for l in open(os.path.join(out, 'files.tsv'), encoding='utf-8').read().split('\n') if l]}
    for m in MS.MISSIONS:
        o['lua:' + m['id']] = rd(os.path.join(ov, lua_rel(m))) if os.path.exists(os.path.join(ov, lua_rel(m))) else ''
        o['scn:' + m['id']] = rd(os.path.join(ov, scn_rel(m))) if os.path.exists(os.path.join(ov, scn_rel(m))) else ''
        o['nav:' + m['id']] = os.path.exists(os.path.join(ov, nav_rel(m)))
        o['src:' + m['id']] = rd(lua_src(m))
    o['mt'] = rd(os.path.join(ov, MT)); o['mt_in'] = rd(os.path.join(out, INPUT, MT))
    o['en'] = dict(lan.read_lan(os.path.join(ov, EN_LAN))); o['en_in'] = dict(lan.read_lan(os.path.join(out, INPUT, EN_LAN)))
    o['langs'] = {c: dict(lan.read_lan(os.path.join(ov, 'lockit', lf + '.lan'))) for c, lf, _ in LOC.LANGS}
    o['fonts'] = {}
    for c, lf, _ in LOC.LANGS:
        for fname, upper in (('arial18', False), ('viper19', True)):
            o['fonts'][(c, fname)] = layout.Font(os.path.join(ov, 'fonts', lf, fname + '.dat'), None, 1.0, upper)
    o['enums'] = rd(stage_file(ov, ENUMS)); o['vc'] = rd(stage_file(ov, VC)); o['unitlib'] = rd(stage_file(ov, UNITLIB))
    return o


def enum_ids(t, name='ShipClasses'):
    a = t.find('enum ' + name); b = t.find('}', a)
    return {k: int(v) for k, v in re.findall(r'^\s*(\w+)\s*=\s*(\d+)', t[a:b], re.M)}


def world():
    sys.path.insert(0, WORLD)
    import wlib
    return wlib


_WL = None
def wl():
    global _WL
    if _WL is None:
        _WL = world(); _WL.register_staged_terrains(os.path.dirname(OUT_OV))
    return _WL


def check_lua(o, m):
    bad = []; t, src = o['lua:' + m['id']], o['src:' + m['id']]
    _, ents, _ = scn.blocks(o['scn:' + m['id']])
    names = {n: k for n, k, _ in ents}
    for n in re.findall(r'FindEntity\("([^"]+)"\)', t):
        if n not in names: bad.append('N3 %s: FindEntity("%s"): no such entity in %s' % (m['id'], n, scn_rel(m)))
    for n in re.findall(r'FindEntity\("([^"]+)"\)', t):
        if names.get(n) == 'Path':
            pts = [p for p in m['paths'].get(n, [])]
            if len(pts) < 2: bad.append('N3 %s: path %s has %d points' % (m['id'], n, len(pts)))
    defined = {n for n, _ in nmt(src)}
    for n in set(re.findall(r'\bNMT\.(\w+)', t)) | set(re.findall(r'NMT\[k\]', t) and []):
        if n not in defined: bad.append('N3 %s: NMT.%s used but not defined' % (m['id'], n))
    for k in re.findall(r'"(dlg_\w+)"', t):
        if k not in defined: bad.append('N3 %s: dialog %s has no text' % (m['id'], k))
    objs = re.search(r'this\.Objectives = \{(.*?)\n\t\}', t, re.S)
    have = collections.defaultdict(set)
    if objs:
        for lvl, body in re.findall(r'\["(primary|secondary|hidden)"\] = \{(.*?)\n\t\t\}', objs.group(1), re.S):
            have[lvl] = {int(x) for x in re.findall(r'\[(\d+)\] = \{', body)}
    for fn, lvl, num in re.findall(r'(luaObj_\w+)\("(\w+)", (\d+)', t):
        if int(num) not in have[lvl]: bad.append('N3 %s: %s("%s", %s): no such objective' % (m['id'], fn, lvl, num))
    if 'luaMissionCompletedNew(' not in t or 'luaMissionFailedNew(' not in t: bad.append('N3 %s: no win or no loss call' % m['id'])
    ss = re.search(r'StageScript = S "([^"]*)"', o['scn:' + m['id']])
    want = m['script'].replace('/', '\\\\')
    if not ss or ss.group(1) != want or not stage_file(o['ov'], 'scripts/missions/' + ss.group(1).replace('\\\\', '/') + '.lua'):
        bad.append('N3 %s: StageScript %r is not "%s" (the scene would load no script)' % (m['id'], ss and ss.group(1), want))
    kids = [k for _, _, k in CHILD.findall(o['scn:' + m['id']]) if k not in KEEP_CHILDREN]
    if kids: bad.append('N3 %s: %d nested entities left in the landscape (%s): forts / trains of the template battle' % (m['id'], len(kids), ', '.join(sorted(set(kids)))))
    if staged_lua(m, src) != t: bad.append('N3 %s: staged script differs from tools/newmis/lua + keys' % m['id'])
    if re.search(r'\bmath\.random\b', t): bad.append('N3 %s: math.random is nil in the game (use the global random(), flight WW2DMST R2)' % m['id'])
    return bad


def check_units(o, m):
    bad = []; ids = enum_ids(o['enums'])
    _, ents, _ = scn.blocks(o['scn:' + m['id']])
    for n, k, tx in ents:
        ty = scn.enum_of(tx)
        if k in ('DestroyerGen', 'TBoatGen'):
            if ty not in ids: bad.append('N2 %s %s: class %s not in enum ShipClasses' % (m['id'], n, ty)); continue
            vid = ids[ty]
            if ty in MS.CLASSES and MS.CLASSES[ty][0] != vid: bad.append('N2 %s %s: %s = %d, expected %d' % (m['id'], n, ty, vid, MS.CLASSES[ty][0]))
            if not re.search(r'^VehicleClass\[%d\]\s*=' % vid, o['vc'], re.M): bad.append('N2 %s %s: VehicleClass[%d] missing' % (m['id'], n, vid))
            if not re.search(r'\["VehicleClass"\]\s*=\s*%d\b' % vid, o['unitlib']): bad.append('N2 %s %s: class %d not in unitlib' % (m['id'], n, vid))
        if k == 'LandFort':
            fids = enum_ids(o['enums'], 'LandFortClasses'); ty = scn.enum_of(tx)
            if ty not in fids: bad.append('N2 %s %s: fort class %s not in enum LandFortClasses' % (m['id'], n, ty)); continue
            vid = fids[ty]
            if ty in MS.FORTS and MS.FORTS[ty][0] != vid: bad.append('N2 %s %s: %s = %d, expected %d' % (m['id'], n, ty, vid, MS.FORTS[ty][0]))
            if not re.search(r'^VehicleClass\[%d\]\s*=' % vid, o['vc'], re.M): bad.append('N2 %s %s: VehicleClass[%d] missing' % (m['id'], n, vid))
    return bad


OUT_OV = ''
def check_place(o, m):
    bad = []; W = wl()
    path = os.path.join(o['ov'], scn_rel(m))
    sc = W.parse_scene(path, o['scn:' + m['id']]); wd = W.World(sc)
    ni = W.nav_info(path) if o['nav:' + m['id']] else None
    navh = ni['half'] if ni else 0
    _, ents, _ = scn.blocks(o['scn:' + m['id']])
    bx = float(re.search(r'BorderSizeX = F ([\d.]+)', o['scn:' + m['id']]).group(1)) / 2
    bz = float(re.search(r'BorderSizeY = F ([\d.]+)', o['scn:' + m['id']]).group(1)) / 2
    ships = []
    for n, k, tx in ents:
        if k == 'LandFort':                                          # newmis2: a shore battery stands on dry land, inside the border
            f = scn.frame(tx); x, z = f[12], f[14]; h = float(wd.height([x], [z])[0])
            if h < 3.0: bad.append('N4 %s LandFort %s: (%.0f, %.0f) ground %.1f m, a battery needs land above 3 m' % (m['id'], n, x, z, h))
            if abs(x) > bx - 200 or abs(z) > bz - 200: bad.append('N4 %s %s: (%.0f, %.0f) outside the border' % (m['id'], n, x, z))
            continue
        if k not in ('DestroyerGen', 'TBoatGen', 'NavPoint', 'Path'): continue
        f = scn.frame(tx); x, z = f[12], f[14]
        pts = [(x, z)]
        if k == 'Path':
            pts = [(x + float(a), z + float(b)) for a, _, b in re.findall(r'Pos = V3 ([-\d.]+) ([-\d.]+) ([-\d.]+)', tx)]
        if k in ('DestroyerGen', 'TBoatGen'):
            ships.append((n, x, z))
            L = 30 if k == 'TBoatGen' else 90; fx, fz = f[8], f[10]
            pts = [(x, z), (x + fx * L, z + fz * L), (x - fx * L, z - fz * L)]
        draft = -1.5 if k == 'TBoatGen' else -6.0
        if k == 'Path':                                              # newmis2: the legs between the points too (every 100 m, 3 m of water)
            for (ax, az), (cx, cz) in zip(pts, pts[1:]):
                steps = max(1, int(math.hypot(cx - ax, cz - az) / 100))
                for s in range(1, steps):
                    qx, qz = ax + (cx - ax) * s / steps, az + (cz - az) * s / steps
                    hq = float(wd.height([qx], [qz])[0])
                    if hq > -3.0:
                        bad.append('N4 %s Path %s: leg (%.0f, %.0f)-(%.0f, %.0f) crosses ground %.1f m at (%.0f, %.0f)' % (m['id'], n, ax, az, cx, cz, hq, qx, qz)); break
                else: continue
                break
        for px, pz in pts:
            h = float(wd.height([px], [pz])[0])
            if h > draft: bad.append('N4 %s %s %s: (%.0f, %.0f) ground %.1f m, needs water below %.1f m' % (m['id'], k, n, px, pz, h, draft)); break
            if navh and (abs(px) > navh - 300 or abs(pz) > navh - 300): bad.append('N4 %s %s: (%.0f, %.0f) outside the nav grid +-%.0f' % (m['id'], n, px, pz, navh)); break
            if abs(px) > bx - 200 or abs(pz) > bz - 200: bad.append('N4 %s %s: (%.0f, %.0f) outside the border' % (m['id'], n, px, pz)); break
    if not o['nav:' + m['id']]: bad.append('N4 %s: no .nav' % m['id'])
    for i in range(len(ships)):
        for j in range(i + 1, len(ships)):
            d = math.hypot(ships[i][1] - ships[j][1], ships[i][2] - ships[j][2])
            if d < 150: bad.append('N4 %s: %s and %s only %.0f m apart' % (m['id'], ships[i][0], ships[j][0], d))
    return bad


def check_range(o, m):
    """N7: nobody in gun range of an enemy at the start (new ranges); Savo: the Japanese out of the Allies' sight range"""
    bad = []; W = wl()
    a = W.analyze(os.path.join(o['ov'], scn_rel(m)), W.classes(), o['scn:' + m['id']])
    pairs = W.in_range_pairs(a['ships'])
    for s, t, d in pairs[:3]:
        bad.append('N7 %s: %s can hit %s at the start (%.0f m < %.0f m)' % (m['id'], s.get('name'), t.get('name'), d, s['gun_new']))
    if m['id'] == 'WW2SAVO':
        ij = [(u['x'], u['z']) for u in m['units'] if u['party'] == 'Japanese']
        al = [(u['name'], u['x'], u['z']) for u in m['units'] if u['party'] == 'Allied']
        _, ents, _ = scn.blocks(o['scn:' + m['id']])
        pos = {n: scn.pos(tx) for n, k, tx in ents if k == 'DestroyerGen'}
        jp = [pos[u['name']] for u in m['units'] if u['party'] == 'Japanese']
        for u in m['units']:
            if u['party'] != 'Allied': continue
            q = pos[u['name']]
            dmin = min(math.hypot(q[0] - p[0], q[2] - p[2]) for p in jp)
            if dmin < 2 * 2600: bad.append('N7 WW2SAVO: %s starts %.0f m from the Japanese (< 2 x sight 2600 m: no surprise)' % (u['name'], dmin))
    return bad


def check_tree(o):
    bad = []
    try: gs = groups_of(o['mt'])
    except SyntaxError as x: return ['N5 missiontree: parse %s' % x]
    ng = len(gs)
    ids = [e['id'] for _, _, _, ents in gs for e in ents]
    for m in MS.MISSIONS:
        n = ids.count(m['id'])
        if not m.get('menu', True):                                             # B20.11: a hidden mission must not be in the tree
            if n: bad.append('N5 %s is menu=False but in the tree %d times' % (m['id'], n))
            continue
        if n != 1: bad.append('N5 %s in the tree %d times' % (m['id'], n)); continue
        gi = [g for g, _, _, ents in gs if any(e['id'] == m['id'] for e in ents)][0]
        if gi != mission_group(m, ng): bad.append('N5 %s in group %d, want %d' % (m['id'], gi, mission_group(m, ng)))
        e = [e for _, _, _, ents in gs for e in ents if e['id'] == m['id']][0]
        if e['side'] != [m['side']]: bad.append('N5 %s side %s, want %s' % (m['id'], e['side'], m['side']))
        sf = str(e['d'].get('sceneFile', '')).replace('$sceneFilePath', 'universe/Scenes/missions/')
        if not stage_file(o['ov'], sf.replace('universe/Scenes', 'universe/scenes')): bad.append('N5 %s: scene %s missing' % (m['id'], sf))
        pic = 'interface/textures/' + e['d'].get('picture', '')
        if not stage_file(o['ov'], pic): bad.append('N5 %s: picture %s missing' % (m['id'], pic))
        if not stage_file(o['ov'], e['d'].get('backgroundMovie', '')): bad.append('N5 %s: movie %s missing' % (m['id'], e['d'].get('backgroundMovie')))
        for key in re.findall(r'"(FE\.mtree_[a-z0-9_]+)"', e['text']):
            if key not in o['en']: bad.append('N5 %s: key %s has no English record' % (m['id'], key))
    if len(set(ids)) != len(ids): bad.append('N5 ids twice in the tree: %s' % sorted({i for i in ids if ids.count(i) > 1})[:5])
    for gi, name, _, ents in gs:
        if gi in SIDE_GROUPS:
            for a, b in zip(ents, ents[1:]):
                if b['date'] < a['date']: bad.append('N5 group %d %s: %s %s before %s %s' % (gi, name, a['id'], a['date'], b['id'], b['date'])); break
        side = {3: 'japanese', 4: 'allied', 6: 'allied'}.get(gi)
        if side:
            for e in ents:
                if e['side'] != [side]: bad.append('N5 group %d: %s side %s' % (gi, e['id'], e['side']))
    try:
        if norm(strip_new(o['mt'])) != norm(o['mt_in']): bad.append('N5 missiontree: output != input + the new entries')
    except Exception as x: bad.append('N5 strip: %s' % x)
    return bad


def check_lockit(o):
    bad = []; mem = memory()
    want = english_records()
    for i, t in want:
        if o['en'].get(i) != t: bad.append('N6 English %s = %r, want %r' % (i, o['en'].get(i), t[:40]))
    wids = {i for i, _ in want}
    for i in o['en_in']:
        if i not in wids and o['en'][i] != o['en_in'][i]: bad.append('N6 English %s changed (not a record of this layer)' % i)
    for code, lanfile, _ in LOC.LANGS:
        L = o['langs'][code]
        for i, en in want:
            t = mem.get(en, {}).get(code, '')
            if t and t != en:
                if i not in L: bad.append('N6 %s: %s has no translation record' % (code, i)); continue
                plain = L[i]
                if code != 'th' and plain != unicodedata.normalize('NFC', t): bad.append('N6 %s: %s differs from loc.tsv' % (code, i))
            elif i in L and i in TX.LABELS: bad.append('N6 %s: %s keeps an old translation of a changed label' % (code, i))
        texts = ''.join(L.values())
        for fname in ('arial18', 'viper19'):
            miss = o['fonts'][(code, fname)].missing_codes(texts)
            if miss: bad.append('N6 %s %s: %d codes missing in the atlas, e.g. %s' % (code, fname, len(miss), ' '.join('%04X' % c for c in miss[:8])))
    for en in {e for _, e in want}:
        if en not in mem: bad.append('N6 loc.tsv has no row for %r' % en[:50])
    return bad


def check_files(o):
    bad = []; rows = {l.split('\t')[0].lower(): l.split('\t') for l in o['files.tsv'][1:]}
    rels = [MT, EN_LAN] + ['lockit/%s.lan' % lf for _, lf, _ in LOC.LANGS if os.path.exists(os.path.join(o['out'], INPUT, 'lockit', lf + '.lan'))] + \
           [r for m in MS.MISSIONS for r in (lua_rel(m), scn_rel(m), nav_rel(m))] + [pic_rel(m) for m in MS.MISSIONS if pic_rel(m)]   # B20.10: language files only when this layer edited them (else layer 22 owns them)
    for rel in rels:
        r = rows.get(rel.lower())
        if not r or LAYER not in r[1].split('+'): bad.append('N8 files.tsv: %s not listed for %s' % (rel, LAYER))
    return bad


def checks(o):
    bad = []
    for m in MS.MISSIONS:
        if not o['lua:' + m['id']] or not o['scn:' + m['id']]: bad.append('N8 %s: script or scene missing' % m['id']); continue
        bad += check_lua(o, m) + check_units(o, m) + check_place(o, m) + check_range(o, m)
    bad += check_tree(o) + check_lockit(o) + check_files(o)
    return bad


def parse_lua(paths, remote=True):
    """N1: LuaCheck.cs (repository) and stock Lua 5.1.5 luac -p on the Ubuntu host; {path: error or ''}"""
    out = {p: '' for p in paths}
    cs = r'C:\BSP\BSP_Source\tools\mod\scripts\LuaCheck.cs'
    ps = ('$ErrorActionPreference="Stop"; Add-Type -Path "%s"; foreach($f in (Get-Content -LiteralPath $args[0])){ $e=[LuaCheck]::Check([IO.File]::ReadAllText($f,[Text.Encoding]::GetEncoding(28591))); '
          'if($e){ Write-Output ("FAIL "+$f+": "+$e) } }; Write-Output ("checked "+@(Get-Content -LiteralPath $args[0]).Count)' % cs)
    lst = tempfile.NamedTemporaryFile('w', suffix='.txt', delete=False, encoding='utf-8'); lst.write('\n'.join(paths)); lst.close()
    r = subprocess.run(['powershell', '-NoProfile', '-Command', '& {' + ps + '} "' + lst.name + '"'], capture_output=True, text=True)
    os.unlink(lst.name)
    for l in (r.stdout + r.stderr).splitlines():
        if l.startswith('FAIL '):
            p, e = l[5:].split(': ', 1); out[p] = 'LuaCheck: ' + e
    if 'checked %d' % len(paths) not in r.stdout: raise SystemExit('LuaCheck did not run: ' + (r.stdout + r.stderr)[:300])
    if remote and not LUAC: print('N1: no luac host (NEWMIS_LUAC or out/newmis_luac.txt): LuaCheck only')
    if remote and LUAC:
        host, luac = LUAC
        d = '/tmp/newmis_lua_%d' % os.getpid()
        subprocess.run(['ssh', '-o', 'BatchMode=yes', '-o', 'ConnectTimeout=10', host, 'mkdir -p ' + d], capture_output=True)
        names = []
        for i, p in enumerate(paths):
            n = '%s/f%d.lua' % (d, i); names.append(n)
            subprocess.run(['scp', '-q', '-o', 'BatchMode=yes', p, '%s:%s' % (host, n)], capture_output=True)
        r = subprocess.run(['ssh', '-o', 'BatchMode=yes', host, 'for f in %s; do %s -p $f 2>&1 || true; done; rm -rf %s' % (' '.join(names), luac, d)],
                           capture_output=True, text=True, timeout=120)
        if r.returncode != 0 and not r.stdout: raise SystemExit('luac on %s did not run: %s' % (host, r.stderr[:200]))
        for l in r.stdout.splitlines():
            mm = re.search(r'f(\d+)\.lua:(\d+): (.*)', l)
            if mm: out[paths[int(mm.group(1))]] += ' luac51: line %s: %s' % (mm.group(2), mm.group(3))
    return out


# ---------------------------------------------------------------- plants (each must be caught)
def _m(o, i): return [m for m in MS.MISSIONS if m['id'] == i][0]
def _scn(o, i, f): o['scn:' + i] = f(o['scn:' + i])
def p_unknown_class(o): _scn(o, 'WW2SAVO', lambda t: t.replace('ShipClasses : Kuma ', 'ShipClasses : Kuma1938 ', 1))
def p_missing_entity(o): _scn(o, 'PW02', lambda t: t.replace('entity "Harbour"', 'entity "Harbor"', 1))
def p_missing_objective(o): o['lua:WW2RPLT'] = o['lua:WW2RPLT'].replace('luaObj_Completed("secondary", 1)', 'luaObj_Completed("secondary", 2)', 1)
def _move(o, i, name, x, z):
    def f(t):
        h, ents, tail = scn.blocks(t)
        out = ''
        for n, k, tx in ents:
            if n == name:
                fr = scn.frame(tx); hd = math.degrees(math.atan2(fr[8], fr[10]))
                tx = re.sub(r'^  localframe [^;]*;', '  ' + scn.localframe(x, z, hd), tx, count=1, flags=re.M)
            out += tx
        return h + out + tail
    _scn(o, i, f)
def p_on_land(o): _move(o, 'WW2SAVO', 'Blue', -4000, 6500)                 # on Savo
def p_out_of_nav(o): _move(o, 'PW02', 'Ammo_6', 2800, 12500)
def p_overlap(o): _move(o, 'WW2RPLT', 'Achilles', 9050, 2540)
def p_in_range(o): _move(o, 'WW2RPLT', 'GrafSpee', 6000, 3000)
def p_dup_id(o):
    gs = groups_of(o['mt']); e = [e for _, _, _, ents in gs for e in ents if e['id'] == 'WW2SAVO'][0]
    o['mt'] = o['mt'][:e['span'][1] + 1] + '\n\t\t\t' + e['text'] + ',' + o['mt'][e['span'][1] + 1:]
def p_wrong_group(o):
    t = o['mt']; gs = groups_of(t); e = [e for _, _, _, ents in gs for e in ents if e['id'] == 'WW2RPLT'][0]
    s, x = e['span']; x2 = x + 1 if t[x] == ',' else x
    t = t[:s] + t[x2:]
    g3 = groups_of(t)[3]; at = g3[3][0]['span'][0]
    o['mt'] = t[:at] + e['text'] + ',\n\t\t\t' + t[at:]
def p_unsorted(o):
    t = o['mt']; gs = groups_of(t); e = [e for _, _, _, ents in gs for e in ents if e['id'] == 'WW2SAVO'][0]
    o['mt'] = t[:e['span'][0]] + re.sub(r'\["date"\] = \{ 1942, 08, 09 \}', '["date"] = { 1945, 08, 09 }', e['text']) + t[e['span'][1]:]
def p_extra_edit(o): o['mt'] = o['mt'].replace('["name"] = "FE.mtree_trn01_name"', '["name"] = "FE.mtree_trn02_name"', 1)
def p_no_picture(o): o['mt'] = o['mt'].replace('"%s"' % MS.MISSIONS[1]['picture'], '"fe/missions/KMS99.dds"', 1)   # the River Plate entry (own picture since 23.12)
def p_no_english(o): o['en'] = dict(o['en']); o['en'].pop('FE.mtree_ww2savo_obj_p1', None)
def p_no_translation(o): o['langs'] = dict(o['langs']); o['langs']['vi'] = {k: v for k, v in o['langs']['vi'].items() if k != 'missionglobals.newmis_rplate_obj1'}
def p_glyph_missing(o):
    f = o['fonts'][('ja', 'arial18')]
    o['fonts'] = dict(o['fonts']); g = layout.Font.__new__(layout.Font); g.__dict__.update(f.__dict__); g.g = dict(f.g); g.g.pop(ord('鳥'), None)
    o['fonts'][('ja', 'arial18')] = g
def p_not_listed(o): o['files.tsv'] = [l for l in o['files.tsv'] if not l.lower().startswith(SCN_DIR + 'ww2_savo')]
def p_stage_script(o): _scn(o, 'WW2SAVO', lambda t: t.replace('newmis\\\\ww2_savo', 'newmis\\ww2_savo', 1))
def p_child_left(o):
    t = o['scn:WW2SAVO']; i = t.index('entity "Landscape'); j = t.index('\n', i) + 1
    o['scn:WW2SAVO'] = t[:j] + '  entity "Fort" (LandFort) {\n  }\n' + t[j:]
def p_fort_in_sea(o): _move(o, 'PW04', 'Battery_4', 4000, 1000)
def p_unknown_fort(o): _scn(o, 'PW04', lambda t: t.replace('LandFortClasses : coastal_gun_jap ', 'LandFortClasses : coastal_gun_nk ', 1))
def p_leg_on_land(o):
    def f(t):
        return re.sub(r'(entity "DDRun" \(Path\).*?"Point01" \{\s*Pos = V3 )[-\d.]+ ([-\d.]+) [-\d.]+', lambda x: x.group(1) + '-3000.0000 ' + x.group(2) + ' 3500.0000', t, count=1, flags=re.S)
    _scn(o, 'PW04', f)
def p_math_random(o): o['lua:WW2DMST'] = o['lua:WW2DMST'].replace('(random and random())', '(math.random())', 1)
def p_tass_range(o): _move(o, 'WW2TASS', 'Minneapolis', -9000, 0)
def p_bad_nmt(o): o['lua:PW02'] = o['lua:PW02'].replace('NMT.fail_time', 'NMT.fail_timeout', 1)

PLANTS = {'unknown_class': p_unknown_class, 'missing_entity': p_missing_entity, 'missing_objective': p_missing_objective, 'bad_nmt': p_bad_nmt, 'stage_script': p_stage_script, 'child_left': p_child_left,
          'on_land': p_on_land, 'out_of_nav': p_out_of_nav, 'overlap': p_overlap, 'in_range': p_in_range, 'dup_id': p_dup_id,
          'wrong_group': p_wrong_group, 'unsorted': p_unsorted, 'extra_edit': p_extra_edit, 'no_picture': p_no_picture,
          'no_english': p_no_english, 'no_translation': p_no_translation, 'glyph_missing': p_glyph_missing, 'not_listed': p_not_listed,
          'fort_in_sea': p_fort_in_sea, 'unknown_fort': p_unknown_fort, 'tass_range': p_tass_range, 'leg_on_land': p_leg_on_land, 'math_random': p_math_random}


def run_checks(out, plant=False, remote=True, loc=True):
    global OUT_OV
    OUT_OV = os.path.join(out, 'overlay')
    o = load(out)
    bad = checks(o)
    luas = [os.path.join(o['ov'], lua_rel(m)) for m in MS.MISSIONS] + [os.path.join(o['ov'], MT)]
    res = parse_lua(luas, remote)
    bad += ['N1 %s: %s' % (os.path.basename(p), e) for p, e in res.items() if e]
    for b in bad: print('FAIL', b)
    ok = not bad
    if ok: print('newmis checks N1 (LuaCheck%s) N2 N3 N4 N5 N6 N7 N8: PASS' % (' + luac 5.1.5' if remote else ''))
    if plant:
        missed = []
        for name, f in PLANTS.items():
            p = {k: (list(v) if isinstance(v, list) else v) for k, v in o.items()}
            try:
                f(p); got = checks(p)
            except Exception as x: got = ['exception %s' % x]
            print('  plant %-18s -> %s' % (name, ('caught: ' + got[0][:110]) if got else 'NOT CAUGHT')); missed += [] if got else [name]
        # N1 plants: a broken script and a broken tree must fail the parsers
        with tempfile.TemporaryDirectory() as d:
            a = os.path.join(d, 'lua_syntax.lua'); open(a, 'wb').write(o['lua:WW2SAVO'].replace('\nend\n', '\n', 1).encode('latin1'))
            b = os.path.join(d, 'tree_syntax.lua'); open(b, 'wb').write(o['mt'].replace('["id"] = "PW02",', '["id"] = "PW02", {', 1).encode('latin1'))
            r = parse_lua([a, b], remote)
            for p in (a, b):
                print('  plant %-18s -> %s' % (os.path.basename(p)[:-4], ('caught: ' + r[p][:110]) if r[p] else 'NOT CAUGHT')); missed += [] if r[p] else [p]
        print('newmis plants: %d of %d caught%s' % (len(PLANTS) + 2 - len(missed), len(PLANTS) + 2, (' MISSED ' + ', '.join(missed)) if missed else ''))
        ok &= not missed
    if loc:
        print('loc layer checks on the result (tools/loc/layer.py run_checks; E1 without this layer\'s own keys and the input\'s stale rows):')
        if hasattr(LOC, 'check_fresh'): LOC.check_fresh = fresh_wrapper(LOC.check_fresh, out)
        ok &= bool(LOC.run_checks(out, False))
    return ok


def fresh_wrapper(orig, out):
    """the loc layer's E1 judges translations by its own data/loc tables: the keys this layer writes (labels, FE.mtree_*, missionglobals.newmis_*)
    are translated here (loc.tsv, rows for the loc tables in newmis_loc_rows), and rows already stale in the input stage are not this layer's;
    any other stale row is still a failure"""
    import strings as S
    mine = {i for i, _ in english_records()}
    src = os.path.join(os.path.dirname(out), 'data_loc') if not os.environ.get('NEWMIS_SRC') else os.environ['NEWMIS_SRC']
    before = set()
    if os.path.isdir(os.path.join(src, 'overlay')):
        st = LOC.read_stage(src); en = {r['id']: r['en'] for r in S.build(st['ov'])}
        for code, _, _ in LOC.LANGS:
            s = []; LOC.texts_of(code, en, s); before |= {(code, i) for i in s}
    def check(out_, en_rows, plant=None):
        bad, rewritten = orig(out_, en_rows, plant)
        if plant: return bad, rewritten
        en = {i: r['en'] for i, r in en_rows.items()}
        bad = [b for b in bad if not b.startswith('E1 ') or 'changed since' not in b]
        for code, _, _ in LOC.LANGS:
            s = []; LOC.texts_of(code, en, s)
            new = [i for i in s if i not in mine and (code, i) not in before]
            inherited = [i for i in s if i not in mine and (code, i) in before]
            if new: bad.append('E1 %s: %d translations of English that has changed since (newmis), e.g. %s' % (code, len(new), new[:4]))
            if inherited: print('  note E1 %s: %d stale rows already in the input stage (not this layer), e.g. %s' % (code, len(inherited), inherited[:3]))
        return bad, rewritten
    return check


def render_maps(out, dest):
    """top-down pictures of the new scenes (wlib / world_map.py): land, ships by side, gun rings at the new ranges"""
    W = wl(); sys.path.insert(0, WORLD); import world_map as M
    os.makedirs(dest, exist_ok=True)
    for m in MS.MISSIONS:
        a = W.analyze(os.path.join(out, 'overlay', scn_rel(m)), W.classes())
        M.render(a, M.view(a), 900, '%s %s (B20.8 NEWMIS)' % (m['id'], TX.MENU[m['id']]['name'])).save(os.path.join(dest, m['id'] + '.png'))
    print('maps -> %s' % dest)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--src', default=r'D:\BSP_work\b208\data_loc')
    ap.add_argument('--out', default=r'D:\BSP_work\b208\data_newmis')
    ap.add_argument('--check', action='store_true'); ap.add_argument('--plant', action='store_true'); ap.add_argument('--maps', action='store_true')
    ap.add_argument('--no-remote', action='store_true'); ap.add_argument('--no-loc', action='store_true')
    ap.add_argument('--in-place', action='store_true', help='B20.10: add the layer to the stage --src = --out itself (a step of build_release.py)')
    a = ap.parse_args()
    if not a.check: build(a.src, a.out, a.in_place)
    global OUT_OV
    OUT_OV = os.path.join(a.out, 'overlay')
    if a.maps: render_maps(a.out, os.path.join(a.out, 'newmis_maps'))
    sys.exit(0 if run_checks(a.out, a.plant, not a.no_remote, not a.no_loc) else 1)


if __name__ == '__main__':
    main()
