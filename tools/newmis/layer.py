"""layer.py - stage data layer 23 "newmis" (B20.8 NEWMIS, 22.12): three new missions made only from assets the game has.
  WW2SAVO  Battle of Savo Island, 9 Aug 1942, Japanese side        -> Side Missions - Japan & Axis (group 3)
  WW2RPLT  Battle of the River Plate, 13 Dec 1939, Royal Navy side  -> Side Missions - Allies (group 4)
  PW02     Post-War P02 Chumonchin Chan, 2 Jul 1950, US / RN side  -> Post-War Campaign (group 6) when the menu has the Training group 5 (branch
           trainrow), else Side Missions - Allies (group 4) for now
  B20.11 NEWMIS2 (23.12), round 2:
  WW2TASS  Battle of Tassafaronga, 30 Nov 1942, Japanese side       -> Side Missions - Japan & Axis (group 3)
  WW2DMST  Battle of the Denmark Strait, 24 May 1941, German side   -> Side Missions - Japan & Axis (group 3)
  PW04     Post-War P04 "Sitting Ducks", Wolmi-do, 13 Sep 1950     -> as PW02; shore batteries = top-level LandFort entities (missions.F, FORTS)
           N2 checks their LandFortClasses id, N4 that they stand on land, at its height (plants fort_in_sea, fort_buried, unknown_fort; N7 plant tass_range)
  B20.12 NEWMIS3 (23.12), round 3 - one module per mission tools/newmis/r3_<key>.py (+ lua/, loc_<key>.tsv, pics/<ID>.dds), missions.py R3:
  WW2JAVA  Battle of the Java Sea, 27 Feb 1942, Japanese side       -> Side Missions - Japan & Axis (group 3)
  WW2CESP  Battle of Cape Esperance, 11 Oct 1942, US side (night)   -> Side Missions - Allies (group 4)
  WW2KMDR  Battle of the Komandorski Islands, 26 Mar 1943, US side  -> Side Missions - Allies (group 4)
           hidden objectives (texts 'h' / 'hh' -> hiddenObjectives / hiddenHints; N3 plant hidden_never); a source stage that has this layer
           already (built in place) is taken back to "without newmis" first (strip_new, unlayer_en). Flights: tools/newmis/fly (Linux).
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
  N1 Lua parses: LuaCheck.cs + stock Lua 5.1.5 luac -p on pctest (env NEWMIS_LUAC=none: without)      plants lua_syntax, tree_syntax
  N2 every unit class: enum ShipClasses has it with the expected id, VehicleClass[id] exists, unitlib lists it   plant unknown_class
  N3 every entity / path / point / objective / NMT text a script uses exists; a win and a loss call exist       plants missing_entity, missing_objective
     Player1 of the scene is the mission's side; each subtitle is in the message map       plants no_unit, no_message(_map)
  N4 placement: ships and path points on water (draft by kind), inside the nav grid and the border, no two ships closer than 150 m
                                                                                                         plants on_land, out_of_nav, overlap
  N5 menu: missiontree parses, ids once, entries in their groups, side lists by date, sides match, scene / picture / movie exist,
     every key an entry uses has an English record; tree = input + only these entries                     plants dup_id, wrong_group, unsorted, extra_edit, no_picture
  N6 lockit: English records = texts.py / NMT / labels; every translated text in its language file (Thai encoded); glyphs in both atlases
                                                                                                         plants no_english, no_translation, glyph_missing
  N7 scale / history: no enemy pair in gun range at start (new ranges, wlib); Savo: the Japanese start out of sight of every Allied ship
  N9 the fight the script waits for happens: Savo, idle player, the column passes each group inside its seeRange and is stopped by no corner
                                                          plants nobody_there, north_far, sharp_corner, short_sight
                                                                                                         plant in_range
  N8 files.tsv lists every new / edited file for newmis                                                plant not_listed
  + the loc layer's own checks on the result (G1 W1 F1 T1 V1 L1 S1), run as tools/loc/layer.py --check --out <out>
  bigmap1 (24.12), round 4 - modules tools/newmis/r4_<key>.py, as round 3:
  WW2OKIN  Okinawa: Operation Iceberg, 1 Apr 1945, US side          -> Side Missions - Allies (group 4)
           Big stock map with bases: MISSION['keep'] names what stays of the template battle (keep_plan below): nested entities of the landscape, by name
           (new name, party) or as scenery (classes within a radius), and top-level entities. N3: exactly those are left and every reference of a kept
           entity leads to one of the scene (plants kept_extra, kept_ref). Carriers (MotherShipGen), submarines (SubmarineGen) and aircraft
           (PlaneSquadronGen): missions.CV / PL and class kind SubmarineGen, checked by N2 / N4 (plants cv_class, plane_class, sub_on_land).
  WW2NORM  Normandy: Omaha Beach, 6 Jun 1944, US side               -> Side Missions - Allies (group 4)
           A landing: command buildings, landing points, roads, columns of vehicles, the sky of another scene = beach.py, checked by N9 with its own plants
  WW2TRUK  Truk: Operation Hailstone, 16-18 Feb 1944, US side       -> Side Missions - Allies (group 4)
           A scene of twelve landscapes: MISSION['keep']['lands'] names what stays per landscape. N3: every name is there once in the whole scene and every
           reference into a landscape leads to an entity of that landscape (plants land_twice, land_ref, land_ref2)
"""
import argparse, collections, glob, io, math, os, re, shutil, subprocess, sys, tarfile, tempfile, unicodedata

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.dirname(os.path.dirname(HERE))
sys.path.insert(0, HERE)
import missions as MS, texts as TX, scn, extras as EX, beach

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
sys.path.insert(0, os.path.join(os.path.dirname(HERE), 'linuxfly'))
import pctest                                                                # the one way to the Linux test machine (nothing on big, 24.12)
LUAC = os.environ.get('NEWMIS_LUAC') or 'pctest'                             # stock Lua 5.1.5 luac: pctest (its kit, made there from ~/lua51src when missing) or none
if LUAC not in ('pctest', 'none'): sys.exit("NEWMIS_LUAC: 'pctest' or 'none' (out/newmis_luac.txt is not read any more: it names big, the owner's play machine)")
LUAC_CMD = """K=~/%s/lua51; S=~/lua51src/lua-5.1.5/src
if [ ! -x $K/luac ]; then
  [ -f $S/luac.c ] || { echo "no luac source $S"; exit 4; }
  mkdir -p $K && gcc -O2 -w -o $K/luac.$$ $(ls $S/*.c | grep -v '/lua[.]c$') -lm && mv $K/luac.$$ $K/luac || exit 4
fi
$K/luac -v 2>&1; T=$(mktemp -d) && cd $T && tar -xf - && for f in f*.lua; do $K/luac -p $f 2>&1 && echo "$f parsed"; done; rm -r "${T:?}"
""" % pctest.KIT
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
    out, n = re.subn(r'^(\tthis\.Party = SetParty\([^\n]*\n)', lambda x: x.group(1) + '\t' + message_call(m) + '\t-- without it a subtitle shows its key: <missionglobals...>\n', text[:a.end()] + body + text[b:], count=1, flags=re.M)
    if n != 1: raise ValueError('%s: no line this.Party = SetParty(..)' % m['id'])
    return out


# ---------------------------------------------------------------- subtitles (25.12, train 5: there since B20.8)
# A dialogue names a record of a message map ("dlg19a"); a name without a record is shown as "<name>" (705E00 ResolveNamed). So the layer writes a map of its
# own, one number a mission, the records named by their lockit keys. The digit before ^ is the speaker's side: 1 Allied, 2 Japanese, as in the game's maps.
MESSAGES = 'scripts/datatables/messagemaps/newmisdlg.lua'


def message_call(m): return 'LoadMessageMap("newmisdlg", %d)' % (1 + [x['id'] for x in MS.MISSIONS].index(m['id']))


# No voice: the line needs its end (seconds, by its length); with end 0 the game waits for the end of a voice that is not there and stops (5BBF10). true: shown also when
# the player has the subtitles off - nobody speaks these lines.
def reading_time(text): return max(4.0, 1.5 + 0.07 * len(text))


def message_map(missions):
    out = 'CHAR = 0.08\nActors =\n{\n\t"crystal",\n}\nMessages =\n{\n'
    for i, m in enumerate(missions):
        out += '-- %s\n\t[%d] = {\n' % (m['id'], i + 1)
        for n, e in nmt(rd(lua_src(m))):
            if n.startswith('dlg_'):
                out += '\t\t["%s"] = {\n\t\t\t["subtitles"] = {\n\t\t\t\t{"%d^%s",  0.000,  %.1f, "", true},  --  %s\n\t\t\t},\n\t\t\t["voice"] = "",\n\t\t},\n' % (nmt_key(m, n), 1 if m['side'] == 'allied' else 2, nmt_key(m, n), reading_time(e), e)
        out += '\t},\n'
    return out + '}\n'


def menu_records(m):
    """[(lockit id, English)] of a mission's menu entry"""
    t, k = TX.MENU[m['id']], 'FE.mtree_%s_' % lid(m)
    out = [(k + f, t[f]) for f in ('name', 'shortname', 'helpline', 'background', 'debriefing')]
    out += [(k + 'obj_p%d' % (i + 1), x) for i, x in enumerate(t['p'])] + [(k + 'obj_s%d' % (i + 1), x) for i, x in enumerate(t['s'])]
    out += [(k + 'hint%d' % (i + 1), x) for i, x in enumerate(t['hints'])]
    out += [(k + 'obj_h%d' % (i + 1), x) for i, x in enumerate(t.get('h', []))] + [(k + 'hhint%d' % (i + 1), x) for i, x in enumerate(t.get('hh', []))]   # B20.12 NEWMIS3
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
    for f in ['loc.tsv'] + sorted(os.path.basename(x) for x in glob.glob(os.path.join(HERE, 'loc_*.tsv'))):   # B20.12 NEWMIS3: loc_<key>.tsv of round 3
        for r in lan.read_tsv(os.path.join(HERE, f)):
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
def carrier_entity(u, tmpl):
    """a carrier as usn_14 writes them: stocks = what is on board, slots = the squadrons ready at the start"""
    lines = ['entity "%s" (MotherShipGen) {' % u['name'], '  ' + scn.localframe(u['x'], u['z'], u['hdg']), '  template "%s" ;' % tmpl, '',
             '  properties (Common, GameUnit, Ship, Command, MotherShipPlanes)  {', '    "Command" {', '      Command = E CommandType : Cruise  ;', '      CommandTarget = R "" ;', '    }',
             '    FireStance = E FireStances : %s  ;' % u['stance'], '    GuiName = S "%s" ;' % u['gui'], '    OwnerPlayer = E Players :"%s" ;' % ('Any Player' if u['player'] else 'AI control'),
             '    Party = E Party : %s  ;' % u['party']]
    for i, (cls, n) in enumerate(u['planes']):
        lines += ['    "PlaneStock %d" {' % (i + 1), '      Count = E PlaneCount :%s ;' % ('" %d"' % n if n < 10 else ' %d ' % n), '      SquadLimit = E MaxSquadSize : 3  ;', '      Type = E PlaneClasses : %s  ;' % cls, '    }']
    lines += ['    Race = E Races : %s  ;' % u['race'], '    RepairZoneArea = RPath "" ;']
    for i in range(8):
        lines += ['    "Slot %d" {' % (i + 1)]
        if i < len(u['planes']):
            lines += (['      Arm = E EquipmentIndex : 1  ;'] if u['planes'][i][0] in MS.ARMED else []) + ['      Count = E PlaneCount :" 3" ;', '      Type = E PlaneClasses : %s  ;' % u['planes'][i][0]]
        else: lines.append('      Count = E PlaneCount :" 0" ;')
        lines.append('    }')
    lines += ['    StartSpeed = F %.4f ;' % u['speed'], '    Type = E ShipClasses : %s  ;' % u['cls'], '  }', '}']
    return '\r\n'.join(lines) + '\r\n'


def sub_entity(u, tmpl):
    """a submarine as us_asw writes them: 20 m down, at periscope depth"""
    lines = ['entity "%s" (SubmarineGen) {' % u['name'], '  ' + scn.localframe(u['x'], u['z'], u['hdg'], -20.0), '  template "%s" ;' % tmpl, '',
             '  properties (Common, Sub, Command, MultiEntity)  {', '    "Command" {', '      Command = E CommandType : Cruise  ;', '      CommandTarget = R "" ;', '    }',
             '    Dive = E Depth : Periscope  ;', '    FireStance = E FireStances : %s  ;' % u['stance'], '    GuiName = S "%s" ;' % u['gui']]
    if u['hidden']: lines.append('    Hidden = B true ;')
    lines += ['    "MultiType" {', '    }', '    OwnerPlayer = E Players :"%s" ;' % ('Any Player' if u['player'] else 'AI control'), '    Party = E Party : %s  ;' % u['party'],
              '    Race = E Races : %s  ;' % u['race'], '    RepairZoneArea = RPath "" ;', '    StartSpeed = F %.4f ;' % u['speed'], '    Type = E ShipClasses : %s  ;' % u['cls'], '  }', '}']
    return '\r\n'.join(lines) + '\r\n'


def plane_entity(u):
    """a squadron as us_asw writes them (template text = the editor's, the class decides)"""
    lines = ['entity "%s" (PlaneSquadronGen) {' % u['name'], '  ' + scn.localframe(u['x'], u['z'], u['hdg'], u['y']), '  template "Japan\\AIR\\Betty" ;', '',
             '  properties (Common, GameUnit, PlaneSquadronWNavpoint, Command)  {', '    "Command" {', '      CommandTarget = R "" ;', '    }', '    HomeBase = R "" ;']
    if u.get('equip'): lines.append('    Equipment = E EquipmentIndex : %d  ;' % u['equip'])                   # dunkirk: 1.. = Equipments[n] of the class; without it guns only
    if u['hidden']: lines.append('    Hidden = B true ;')
    lines += ['    Party = E Party : %s  ;' % u['party'], '    Race = E Races : %s  ;' % u['race'], '    Type = E PlaneClasses : %s  ;' % u['cls'],
              '    WingCount = E PlaneWingCount :" %d" ;' % u['wing'], '    Velocity = F %.4f ;' % u['speed'], '  }', '}']
    return '\r\n'.join(lines) + '\r\n'


def ship_entity(u):
    if u.get('wing'): return plane_entity(u)
    enum = u['cls']; vid, kind, tmpl = MS.CLASSES[enum]
    if kind == 'MotherShipGen': return carrier_entity(u, tmpl)
    if kind == 'SubmarineGen': return sub_entity(u, tmpl)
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


def fort_entity(f, ground):
    """a shore battery: top-level LandFort as bsm_06 writes them, at the height of the ground. The height has to be in the file: __SnapToTerrain
    is a mark of the scene editor, the game does not know it. PW04 had its batteries at 0 m, 3.5-7 m under the ground: the destroyers' guns
    found ground on the line of fire to six of the eight (ddshore, 24.12)"""
    _, tmpl = MS.FORTS[f['cls']]
    lines = ['entity "%s" (LandFort) {' % f['name'], '  ' + scn.localframe(f['x'], f['z'], f['hdg'], f['y'] if 'y' in f else ground(f['x'], f['z'])), '  template "%s" ;' % tmpl, '',
             '  properties (Common, LandFort, CommandBuildingInferior)  {'] + (['    Hidden = B true ;'] if f.get('hidden') else []) + ['    "MultiType" {', '    }',
             '    Party = E Party : %s  ;' % f['party']] + (['    Race = E Races : %s  ;' % f['race']] if f['race'] else []) + ['    RepairZoneArea = R "" ;'] + ([] if f.get('prop') else ['    Stationary = B false ;']) + [
             '    Type = E LandFortClasses : %s  ;' % f['cls'], '    __SnapToTerrain = B true ;', '  }', '}']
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


def children(block):
    """[(name, kind, start, end)] of a Landscape block's nested entities; brace matching from each nested 'entity' line"""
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
        pos = block.find('\n', i) + 1
        out.append((mm.group(2), mm.group(3), mm.start(), pos))
    return out


def undent(t): return '\n'.join(l[2:] if l.startswith('  ') else l for l in t.split('\n'))


def land_name(block): return re.search(r'entity "([^"]*)" \(Landscape\)', block).group(1)


def keep_plan(m, block):
    """what MISSION['keep'] leaves of the landscape's nested entities: {name in the template: (new name, party or None = as it is)}
    keep = dict(children = {name: party | (new name, party) | None}, scenery = [(class names, x, z, radius, most)], top = {name: party | None})
    A scene of several landscapes (bigmap2, WW2TRUK: twelve, the same child names in several of them): keep = dict(lands = {landscape: dict(children, scenery, tag = added to the names of the scenery)}, top); a landscape
    that is not named loses all its nested entities. N3: every name of a kept entity is there once in the whole scene"""
    k = m.get('keep')
    if not k: return {}
    if 'lands' in k: k = k['lands'].get(land_name(block), {})
    kids = children(block); plan = {}; org = scn.pos(block)
    for n, v in k.get('children', {}).items():
        if n not in {x[0] for x in kids}: raise ValueError('%s: keep: the landscape has no %s' % (m['id'], n))
        plan[n] = v if isinstance(v, tuple) else (n, v)
    for classes, x, z, radius, most in k.get('scenery', []):
        near = []
        for n, kind, a, b in kids:
            if kind != 'LandFort' or n in plan: continue
            t = undent(block[a:b]); p = scn.pos(t)
            if scn.enum_of(t) not in classes or scn.prop(t, 'Party') not in (None, 'Party : Neutral'): continue
            d = math.hypot(p[0] + org[0] - x, p[2] + org[2] - z)
            if d <= radius: near.append((d, n))
        for d, n in sorted(near)[:most]: plan[n] = (n + k.get('tag', ''), None)
    return plan


def retitle(t, name, party):
    """an entity's text with another name / party"""
    t = re.sub(r'^(\s*entity )"[^"]*"', lambda x: x.group(1) + '"%s"' % name, t, count=1)
    if party:
        t, n = re.subn(r'(Party = E Party : )\w+', r'\g<1>' + party, t, count=1)
        if n != 1: raise ValueError('%s has no Party line' % name)
    return t


def strip_children(block, plan=None):
    """a Landscape block without its nested entities except Path and those of the plan (keep_plan). A child with a new name takes the references of the others along
    ("Landscape 06\\Multi Hangar 1", written with either slash)"""
    out, pos, plan = [], 0, plan or {}
    for n, kind, a, b in children(block):
        if kind in KEEP_CHILDREN: continue
        out.append(block[pos:a]); pos = b
        if n in plan: out.append(retitle(block[a:b], *plan[n]))
    out.append(block[pos:])
    text, land = ''.join(out), land_name(block) if plan else ''
    for n, (new, _) in plan.items():
        if new != n: text = re.sub(r'(= R\w* "%s(?:/|\\+))%s"' % (re.escape(land), re.escape(n)), lambda x: x.group(1) + new + '"', text)
    return text


def kept_names(m, tmpl_text):
    """the names of the nested entities (without Path) the scene of this mission must have"""
    return sorted(v[0] for n, k, t in scn.blocks(tmpl_text)[1] if k == 'Landscape' for v in keep_plan(m, t).values()) + EX.nested_names(m)


P1_PARTY = r'("Player1"\s*\{\s*Party\s*=\s*E\s+Party\s*:\s*)(\w+)'
SIDE_PARTY = {'allied': 'Allied', 'japanese': 'Japanese'}
# the symbols of enum PlaneCount, as the game's own scenes write them; any other one stops the game while it loads the scene (flight WW2OKIN O1: 36, 24, 9)
PLANE_COUNTS = {' %d' % n for n in (0, 2, 3, 4, 5, 6, 7, 8, 9)} | {str(n) for n in (10, 12, 14, 15, 16, 17, 18, 19, 20, 27, 30, 40, 45)}


def scene_text(m, tmpl_text, read_scene=None):
    head, ents, _ = scn.blocks(tmpl_text)
    stage = m['script'].replace('/', '\\\\')                               # written as in the game's scenes: "Dir\\name" (two backslashes)
    edits = [(r'(StageScript = S )"[^"]*"', lambda x: x.group(1) + '"%s"' % stage), (r'(StageScriptIslandCapture = S )"[^"]*"', r'\1""'),
             (r'(Title = S )"[^"]*"', r'\1"%s"' % m['title']), (r'(BorderSizeX = F )[\d.]+', r'\g<1>%.4f' % m['border'][0]),
             (r'(BorderSizeY = F )[\d.]+', r'\g<1>%.4f' % m['border'][1]), (r'(GameMode = E GameMode : )\w+', r'\1Single')]
    for pat, rep in edits:
        head, n = re.subn(pat, rep, head, count=1)
        if n != 1: raise ValueError('%s: header has no %s' % (m['id'], pat))
    head = EX.header(m, head, read_scene)
    if m.get('sky_of'): head = beach.look(head, scn.blocks(rd(stage_file(OUT_OV, 'universe/scenes/' + m['sky_of'][0] + '.scn')))[0], m['sky_of'][1])   # sky and light of another scene (WW2NORM)
    head = scn.player_side(head, m['side'])
    land = ''.join(strip_children(t, keep_plan(m, t)) for n, k, t in ents if k == 'Landscape')
    body = land   # the terrain stays where it was (the .nav is the template's)
    if m.get('command') or m.get('men'):
        wn = wl().World(wl().parse_scene(scn_rel(m), head + land + TAIL)); body = EX.nest(m, land, lambda x, z: float(wn.height([x], [z])[0]))
    top = m.get('keep', {}).get('top', {}); have = {n: (k, t) for n, k, t in ents}
    for n in m.get('keep', {}).get('lands', {}):
        if have.get(n, ('',))[0] != 'Landscape': raise ValueError('%s: keep: the template has no landscape %s' % (m['id'], n))
    for n, party in top.items():
        if n not in have: raise ValueError('%s: keep: the template has no %s' % (m['id'], n))
        body += retitle(have[n][1], n, party).rstrip() + '\r\n'
    body += ''.join(ship_entity(u) for u in m['units'])
    if m.get('forts') or beach.has(m):
        wd = wl().World(wl().parse_scene(scn_rel(m), head + body + TAIL)); ground = lambda x, z: float(wd.height([x], [z])[0])
        body += ''.join(fort_entity(f, ground) for f in m.get('forts', [])) + beach.entities(m, ground)
    body += ''.join(path_entity(n, p) for n, p in m['paths'].items())
    body += ''.join(point_entity(n, x, z) for n, (x, z) in m['points'].items())
    return beach.nest_ways(m, head + body + EX.tail(m, TAIL))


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
         '%s["%s"] = {' % (ind, side), '%s\t["briefingGuiLayer"] = "IJN05",' % ind,
         '%s\t["primaryObjectives"] = %s,' % (ind, lua_list([k + 'obj_p%d' % (i + 1) for i in range(len(t['p']))], ind + '\t')),
         '%s\t["secondaryObjectives"] = %s,' % (ind, lua_list([k + 'obj_s%d' % (i + 1) for i in range(len(t['s']))], ind + '\t')),
         '%s\t["hiddenObjectives"] = %s,' % (ind, lua_list([k + 'obj_h%d' % (i + 1) for i in range(len(t.get('h', [])))] or [''], ind + '\t')),
         '%s\t["hiddenHints"] = %s,' % (ind, lua_list([k + 'hhint%d' % (i + 1) for i in range(len(t.get('hh', [])))] or [''], ind + '\t')),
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


def unlayer_en(recs, before):
    """English records without this layer's: an id this layer writes goes back to its value before the layer (before = <src>/newmis_input),
    or out when it had none; every other record (also those of later layers) stays"""
    mine = {i for i, _ in english_records()} | {i for i, _ in recs if i.startswith('FE.mtree_') and i not in before} | \
           {i for i, _ in recs if i.startswith('missionglobals.newmis_') and i not in before}
    return [(i, before[i]) if i in mine and i in before else (i, x) for i, x in recs if i not in mine or i in before]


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
    global OUT_OV, _WL
    OUT_OV, _WL = ov, None                                                       # the terrains of this stage
    files = {}                                                                   # rel -> 'new' | 'edit'
    # inputs of the edited files
    # B20.12 NEWMIS3: a source stage that has this layer already (the B20.11 data: build_release.py ran it in place, later layers such as
    # postwar_units edited the same files after it) is taken back to "without newmis" here: the tree without this layer's entries / group
    # (strip_new), the English without the records this layer added (back to <src>/newmis_input's value where it had one). Before: every
    # entry twice in the tree (N5 "in the tree 2 times", baseline 23.12); taking newmis_input whole would lose the later layers' records.
    had = os.path.exists(os.path.join(src, INPUT, EN_LAN)) and not in_place
    for rel in [MT, EN_LAN] + ['lockit/%s.lan' % lf for _, lf, _ in LOC.LANGS]:
        p = stage_file(ov, rel)
        if p is None and rel != MT and rel != EN_LAN: continue                  # no language files yet: layer 22 comes later
        data = open(p, 'rb').read()
        if had and rel == MT: data = strip_new(data.decode('latin1')).encode('latin1')
        if had and rel == EN_LAN: data = lan.lan_bytes(unlayer_en(lan.read_lan(p), dict(lan.read_lan(os.path.join(src, INPUT, EN_LAN)))))
        wr(os.path.join(out, INPUT, rel), data)
    if had: print('source stage has layer newmis already: tree and English taken back to without it (input of %s)' % src)
    # scripts, scenes, navs
    for m in MS.MISSIONS:
        wr(os.path.join(ov, lua_rel(m)), staged_lua(m, rd(lua_src(m))))
        tmpl = stage_file(ov, 'universe/scenes/' + m['template'] + '.scn')
        wr(os.path.join(ov, scn_rel(m)), scene_text(m, rd(tmpl), lambda s: rd(stage_file(ov, 'universe/scenes/' + s + '.scn'))))
        nav = stage_file(ov, 'universe/scenes/' + m['template'] + '.nav')
        wr(os.path.join(ov, nav_rel(m)), open(nav, 'rb').read())
        files.update({lua_rel(m): 'new', scn_rel(m): 'new', nav_rel(m): 'new'})
    wr(os.path.join(ov, MESSAGES), message_map(MS.MISSIONS)); files[MESSAGES] = 'new'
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
    o['messages'] = rd(os.path.join(ov, MESSAGES)) if os.path.exists(os.path.join(ov, MESSAGES)) else ''
    for m in MS.MISSIONS:
        o['lua:' + m['id']] = rd(os.path.join(ov, lua_rel(m))) if os.path.exists(os.path.join(ov, lua_rel(m))) else ''
        o['scn:' + m['id']] = rd(os.path.join(ov, scn_rel(m))) if os.path.exists(os.path.join(ov, scn_rel(m))) else ''
        o['nav:' + m['id']] = os.path.exists(os.path.join(ov, nav_rel(m)))
        o['src:' + m['id']] = rd(lua_src(m))
        o['kept:' + m['id']] = kept_names(m, rd(stage_file(ov, 'universe/scenes/' + m['template'] + '.scn'))) if m.get('keep') or m.get('command') else []
    o['mt'] = rd(os.path.join(ov, MT)); o['mt_in'] = rd(os.path.join(out, INPUT, MT))
    o['en'] = dict(lan.read_lan(os.path.join(ov, EN_LAN))); o['en_in'] = dict(lan.read_lan(os.path.join(out, INPUT, EN_LAN)))
    o['langs'] = {c: dict(lan.read_lan(os.path.join(ov, 'lockit', lf + '.lan'))) for c, lf, _ in LOC.LANGS}
    o['fonts'] = {}
    for c, lf, _ in LOC.LANGS:
        for fname, upper in (('arial18', False), ('viper19', True)):
            o['fonts'][(c, fname)] = layout.Font(os.path.join(ov, 'fonts', lf, fname + '.dat'), None, 1.0, upper)
    o['men'] = rd(stage_file(ov, 'scripts/datatables/autoload/landingtroopclasses.lua'))          # dunkirk: soldier classes of the traffic block
    o['enums'] = rd(stage_file(ov, ENUMS)); o['vc'] = rd(stage_file(ov, VC)); o['unitlib'] = rd(stage_file(ov, UNITLIB))
    return o


def enum_ids(t, name='ShipClasses'):
    a = t.find('enum ' + name); b = t.find('}', a)
    return {k: int(v) for k, v in re.findall(r'^\s*"?([\w\-]+)"?\s*=\s*(\d+)', t[a:b], re.M)}   # newbunker-small: names with a hyphen too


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
    ours = set(m.get('roads', {})) | {c['name'] for c in m.get('columns', [])}
    nested = [(n, k) for _, k0, b in ents if k0 == 'Landscape' for n, k, _, _ in children(b) if n not in ours]
    names.update({c['name']: 'LandConvoy' for c in m.get('columns', [])})
    if m.get('command'): names.update({n: k for n, k in nested if k == 'CommandBuilding'})   # dunkirk: the script may ask for its command building
    if m.get('keep'):
        names.update(dict(nested)); own_roads = {n for _, k0, b in ents if k0 == 'Landscape' for n, _, _, _ in children(b) if n in m.get('roads', {})}      # the mission's own roads for its columns (Normandy, train 8), only those that stand in the scene
        for r in sorted(set(re.findall(r'= R(?:Path|Fort|PlnShp)? "([^"]+)"', o['scn:' + m['id']]))):       # hangars and paths of the kept bases
            if re.split(r'[\\/]', r)[-1] not in names and re.split(r'[\\/]', r)[-1] not in own_roads: bad.append('N3 %s: a kept entity refers to "%s", which is not in the scene' % (m['id'], r))
    if m.get('keep'):
        twice = collections.Counter([n for n, k, _ in ents] + [n for n, k in nested if k not in KEEP_CHILDREN])      # bigmap2: the game finds one of two, and a checkpoint gives the dead one back
        for n in sorted(n for n, c in twice.items() if c > 1): bad.append('N3 %s: the name "%s" is there %d times in the scene' % (m['id'], n, twice[n]))
        for land, block in [(n, b) for n, k, b in ents if k == 'Landscape']:
            own = {n for n, _, _, _ in children(block)}
            for n in sorted(set(re.findall(r'= R\w* "%s(?:/|\\+)([^"\\/]+)"' % re.escape(land), o['scn:' + m['id']])) - own):
                bad.append('N3 %s: a kept entity refers to "%s" of %s, which is not there' % (m['id'], n, land))
    for n in re.findall(r'FindEntity\("([^"]+)"\)', t):
        if n not in names: bad.append('N3 %s: FindEntity("%s"): no such entity in %s' % (m['id'], n, scn_rel(m)))
    for lst, var in re.findall(r'for _, \w+ in ipairs\(\{([^{}]*)\}\) do\s[^\n]*?(?:\n[^\n]*?)?FindEntity\((\w+)\)', t):   # ng2_balance: a list of names looked up in a loop
        for n in re.findall(r'"([^"]+)"', lst):
            if n not in names: bad.append('N3 %s: FindEntity(%s) of the list: "%s": no such entity in %s' % (m['id'], var, n, scn_rel(m)))
    for n in re.findall(r'FindEntity\("([^"]+)"\)', t):
        if names.get(n) == 'Path':
            pts = [p for p in m['paths'].get(n, [])]
            if len(pts) < 2 and n not in dict(nested): bad.append('N3 %s: path %s has %d points' % (m['id'], n, len(pts)))
    defined = {n for n, _ in nmt(src)}
    for n in set(re.findall(r'\bNMT\.(\w+)', t)) | set(re.findall(r'NMT\[k\]', t) and []):
        if n not in defined: bad.append('N3 %s: NMT.%s used but not defined' % (m['id'], n))
    part = re.search(r'LoadMessageMap\("newmisdlg", (\d+)\)', t); part = part and re.search(r'^\t\[%s\] = \{\n(.*?)^\t\},' % part.group(1), o['messages'], re.S | re.M)
    known = set(re.findall(r'\["([^"]+)"\] = \{\n\t\t\t\["subtitles"\]', part.group(1))) if part else set()
    for k in re.findall(r'"(dlg_\w+)"', t):
        if k not in defined: bad.append('N3 %s: dialog %s has no text' % (m['id'], k))
        elif nmt_key(m, k) not in known: bad.append('N3 %s: subtitle %s is in no message map the script loads: the player sees the key' % (m['id'], k))
    seat = scn.SEAT.search(o['scn:' + m['id']])
    if not seat or seat[3].lower() != m['side']: bad.append('N3 %s: Player1 of the scene is %s, the mission is %s: the player gets no unit' % (m['id'], seat and seat[3], m['side']))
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
    kids = [k for _, k in nested if k not in KEEP_CHILDREN]
    if m.get('keep') or m.get('command'):
        have_k, want_k = collections.Counter(n for n, k in nested if k not in KEEP_CHILDREN), collections.Counter(o['kept:' + m['id']])
        if have_k != want_k: bad.append('N3 %s: nested entities are not those of keep: %d too many %s, %d missing %s' % (m['id'], sum((have_k - want_k).values()), sorted(have_k - want_k)[:3],
                                        sum((want_k - have_k).values()), sorted(want_k - have_k)[:3]))
    elif kids: bad.append('N3 %s: %d nested entities left in the landscape (%s): forts / trains of the template battle' % (m['id'], len(kids), ', '.join(sorted(set(kids)))))
    if staged_lua(m, src) != t: bad.append('N3 %s: staged script differs from tools/newmis/lua + keys' % m['id'])
    # B20.12 NEWMIS3: hidden objectives - the menu's list (texts 'h', hints 'hh') = the script's ["hidden"] table, each one can be completed
    h, hh = TX.MENU[m['id']].get('h', []), TX.MENU[m['id']].get('hh', [])
    if len(hh) != len(h): bad.append('N3 %s: %d hidden objectives in the menu but %d hidden hints' % (m['id'], len(h), len(hh)))
    if have['hidden'] != set(range(1, len(h) + 1)): bad.append('N3 %s: hidden objectives in the script %s, in the menu %d' % (m['id'], sorted(have['hidden']), len(h)))
    for i in sorted(have['hidden']):
        if not re.search(r'luaObj_Completed\("hidden", %d\b' % i, t): bad.append('N3 %s: hidden objective %d is never completed (no luaObj_Completed("hidden", %d))' % (m['id'], i, i))
    if re.search(r'(?<![.\w])random\(\s*\)', re.sub(r'--[^\n]*', '', t)): bad.append('N3 %s: random() gives a whole number 0..32767, not 0..1 (use random(0, n) / n, flight WW2OKIN O3)' % m['id'])
    if re.search(r'\bmath\.random\b', t): bad.append('N3 %s: math.random is nil in the game (use the global random(), flight WW2DMST R2)' % m['id'])
    return bad


def check_units(o, m):
    bad = []; ids = enum_ids(o['enums'])
    p1 = re.search(P1_PARTY, o['scn:' + m['id']])
    if not p1 or p1.group(2) != SIDE_PARTY[m['side']]: bad.append('N2 %s: Player1 of the scene header is %s, the mission is played by the %s side' % (m['id'], p1 and p1.group(2), m['side']))
    for q, w in re.findall(r'E PlaneCount :\s*(?:"([^"]*)"|(\w+))', o['scn:' + m['id']]):
        if (q or w) not in PLANE_COUNTS: bad.append('N2 %s: PlaneCount "%s" is no symbol of the game (it stops while it loads the scene)' % (m['id'], q or w))
    _, ents, _ = scn.blocks(o['scn:' + m['id']])
    for n, k, tx in ents:
        ty = scn.enum_of(tx)
        if k == 'PlaneSquadronGen' or k == 'MotherShipGen':
            pids = enum_ids(o['enums'], 'PlaneClasses')
            for p in ([ty] if k == 'PlaneSquadronGen' else re.findall(r'Type = E PlaneClasses : (\w+)', tx)):
                if p not in pids: bad.append('N2 %s %s: plane class %s not in enum PlaneClasses' % (m['id'], n, p))
                elif not re.search(r'^VehicleClass\[%d\]\s*=' % pids[p], o['vc'], re.M): bad.append('N2 %s %s: VehicleClass[%d] missing' % (m['id'], n, pids[p]))
        if k == 'MotherShipGen': ty = scn.enum_of(tx[tx.rindex('Type = E ShipClasses') - 6:]) if 'Type = E ShipClasses' in tx else None
        if k in SHIP_KINDS:
            if ty not in ids: bad.append('N2 %s %s: class %s not in enum ShipClasses' % (m['id'], n, ty)); continue
            vid = ids[ty]
            if ty in MS.CLASSES and MS.CLASSES[ty][0] != vid: bad.append('N2 %s %s: %s = %d, expected %d' % (m['id'], n, ty, vid, MS.CLASSES[ty][0]))
            if not re.search(r'^VehicleClass\[%d\]\s*=' % vid, o['vc'], re.M): bad.append('N2 %s %s: VehicleClass[%d] missing' % (m['id'], n, vid))
            if ty not in MS.NO_UNITLIB and not re.search(r'\["VehicleClass"\]\s*=\s*%d\b' % vid, o['unitlib']): bad.append('N2 %s %s: class %d not in unitlib' % (m['id'], n, vid))
        if k == 'LandFort':
            fids = enum_ids(o['enums'], 'LandFortClasses'); ty = scn.enum_of(tx)
            if ty not in fids: bad.append('N2 %s %s: fort class %s not in enum LandFortClasses' % (m['id'], n, ty)); continue
            vid = fids[ty]
            if ty in MS.FORTS and MS.FORTS[ty][0] != vid: bad.append('N2 %s %s: %s = %d, expected %d' % (m['id'], n, ty, vid, MS.FORTS[ty][0]))
            if not re.search(r'^VehicleClass\[%d\]\s*=' % vid, o['vc'], re.M): bad.append('N2 %s %s: VehicleClass[%d] missing' % (m['id'], n, vid))
    return bad


SHIP_KINDS = ('DestroyerGen', 'TBoatGen', 'MotherShipGen', 'SubmarineGen', 'LandingShipGen')
OUT_OV = ''
FORT_OFF = 1.5                                                             # m a fort may stand off the ground (the game's own scenes: 95 % within -1.5..3 m)
def check_place(o, m):
    bad = []; W = wl()
    path = os.path.join(o['ov'], scn_rel(m))
    sc = W.parse_scene(path, o['scn:' + m['id']]); wd = W.World(sc)
    ni = W.nav_info(path) if o['nav:' + m['id']] else None
    navh = ni['half'] if ni else 0
    _, ents, _ = scn.blocks(o['scn:' + m['id']])
    bx = float(re.search(r'BorderSizeX = F ([\d.]+)', o['scn:' + m['id']]).group(1)) / 2
    bz = float(re.search(r'BorderSizeY = F ([\d.]+)', o['scn:' + m['id']]).group(1)) / 2
    ships = []; on_land = beach.land_paths(m); small = {n for n, k, _ in ents if k == 'LandingShipGen'}
    for n, k, tx in ents:
        if k == 'PlaneSquadronGen':
            f = scn.frame(tx)
            if abs(f[12]) > bx - 200 or abs(f[14]) > bz - 200: bad.append('N4 %s %s: (%.0f, %.0f) outside the border' % (m['id'], n, f[12], f[14]))
            if f[13] < 200: bad.append('N4 %s %s: an aircraft at %.0f m' % (m['id'], n, f[13]))
            continue
        if k == 'LandFort' and m.get('keep') and n in m['keep'].get('top', {}): continue                       # where the game has it (a boat shed at the quay)
        if k == 'LandFort':                                          # newmis2: a shore battery stands on dry land, inside the border
            f = scn.frame(tx); x, z = f[12], f[14]; h = float(wd.height([x], [z])[0])
            wet = EX.fort_place(m, n, x, f[13], z, lambda a, b: float(wd.height([a], [b])[0]))   # dunkirk: pier pieces and floating things have their own rule
            if wet is not None: bad += wet; continue
            if abs(f[13] - h) > FORT_OFF: bad.append('N4 %s LandFort %s: at %.1f m, the ground is at %.1f m (the game puts it where the file says)' % (m['id'], n, f[13], h))
            if h < 3.0: bad.append('N4 %s LandFort %s: (%.0f, %.0f) ground %.1f m, a battery needs land above 3 m' % (m['id'], n, x, z, h))
            if abs(x) > bx - 200 or abs(z) > bz - 200: bad.append('N4 %s %s: (%.0f, %.0f) outside the border' % (m['id'], n, x, z))
            continue
        if k not in SHIP_KINDS + ('NavPoint', 'Path') or (m.get('keep') and n in m['keep'].get('top', {})) or n in on_land: continue   # kept yard paths begin at the quay
        f = scn.frame(tx); x, z = f[12], f[14]
        pts = [(x, z)]
        if k == 'Path':
            pts = [(x + float(a), z + float(b)) for a, _, b in re.findall(r'Pos = V3 ([-\d.]+) ([-\d.]+) ([-\d.]+)', tx)]
        if k in SHIP_KINDS:
            ships.append((n, x, z))
            L = 30 if k in ('TBoatGen', 'LandingShipGen') else 130 if k == 'MotherShipGen' else 90; fx, fz = f[8], f[10]
            pts = [(x, z), (x + fx * L, z + fz * L), (x - fx * L, z - fz * L)]
        draft = -1.5 if k in ('TBoatGen', 'LandingShipGen') else -30.0 if k == 'SubmarineGen' else -6.0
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
            if d < (50 if ships[i][0] in small and ships[j][0] in small else 150): bad.append('N4 %s: %s and %s only %.0f m apart' % (m['id'], ships[i][0], ships[j][0], d))
    ground = lambda x, z: float(wd.height([x], [z])[0])
    bad += beach.check(m, o['scn:' + m['id']], ground, beach.GUNS.get, lambda e: enum_ids(o['enums'], e), o['vc'])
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


# N9: a fight that the script waits for must happen. mission -> (leading ship's path, its speed m/s as flown, {group of the script: (path, speed)}, seconds)
MEETINGS = {'WW2SAVO': ('IJNRoute', 16.7, {'south': ('SouthPatrol', 6.0), 'north': ('NorthPatrol', 6.0)}, 1500)}
CORNER = 45.0                                                              # degrees: 42 was sailed through, at 50 the leading ship stopped (flights of 25.12)


def path_points(scene, name):
    tx = [t for n, k, t in scn.blocks(scene)[1] if n == name and k == 'Path'][0]
    x, _, z = scn.pos(tx); q = [tuple(map(float, v)) for v in re.findall(r'Pos = V3 ([-\d.]+) [-\d.]+ ([-\d.]+) ;', tx)]
    return [(x + a, z + b) for a, b in q]


def sail(points, speed, t, round_and_round=False):
    """where a ship is after t seconds on its path"""
    p = points + points[:1] if round_and_round else points
    legs = [math.dist(a, b) for a, b in zip(p, p[1:])]; way = speed * max(t, 0.0)
    if round_and_round: way %= sum(legs)
    for a, b, l in zip(p, p[1:], legs):
        if way <= l: return (a[0] + (b[0] - a[0]) * way / l, a[1] + (b[1] - a[1]) * way / l)
        way -= l
    return p[-1]


def check_meeting(o, m):
    """N9: the column that sails by itself comes within the group's seeRange (the script's own number), also when the group is 200 s early or late (corners cost time), and no
    corner stops the column"""
    if m['id'] not in MEETINGS: return []
    bad = []; lead, speed, groups, end = MEETINGS[m['id']]; scene, lua = o['scn:' + m['id']], o['lua:' + m['id']]; route = path_points(scene, lead)
    ways = [math.degrees(math.atan2(b[1] - a[1], b[0] - a[0])) for a, b in zip(route, route[1:])]
    for i, (a, b) in enumerate(zip(ways, ways[1:])):
        turn = abs((b - a + 180) % 360 - 180)
        if turn > CORNER: bad.append('N9 %s: %s turns %.0f degrees at (%.0f, %.0f), the leading ship stops there (at most %.0f)' % (m['id'], lead, turn, *route[i + 1], CORNER))
    for name, (path, slow) in groups.items():
        r = re.search(r'name = "%s".*?seeRange = (\d+)' % name, lua, re.S)
        if not r: bad.append('N9 %s: the script has no group %s' % (m['id'], name)); continue
        beat = path_points(scene, path)
        for shift in (-200, 0, 200):
            near, t = min((math.dist(sail(route, speed, t), sail(beat, slow, t + shift, True)), t) for t in range(0, end, 5))
            if near > 0.9 * int(r[1]): bad.append('N9 %s: the column passes the group %s at %.0f m (t %d, group %+d s), it wakes at %s m: no fight' % (m['id'], name, near, t, shift, r[1])); break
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
                if i.startswith(('FE.mtree_ww2rplt_', 'FE.mtree_ww2rpls_')) and os.path.exists(os.path.join(os.path.dirname(OUT_OV) or '.', 'missionkit_changes.tsv')): continue   # missionkit (later) rewrites these two briefings; its S-checks read them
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
           [MESSAGES] + [r for m in MS.MISSIONS for r in (lua_rel(m), scn_rel(m), nav_rel(m))] + [pic_rel(m) for m in MS.MISSIONS if pic_rel(m)]   # B20.10: language files only when this layer edited them (else layer 22 owns them)
    for rel in rels:
        r = rows.get(rel.lower())
        if not r or LAYER not in r[1].split('+'): bad.append('N8 files.tsv: %s not listed for %s' % (rel, LAYER))
    return bad


def checks(o):
    bad = []
    for m in MS.MISSIONS:
        if not o['lua:' + m['id']] or not o['scn:' + m['id']]: bad.append('N8 %s: script or scene missing' % m['id']); continue
        bad += check_lua(o, m) + check_units(o, m) + check_place(o, m) + check_range(o, m) + check_meeting(o, m)
        if EX.nested_names(m) or m.get('men'):                        # dunkirk: N9
            wd = wl().World(wl().parse_scene(os.path.join(o['ov'], scn_rel(m)), o['scn:' + m['id']])); bad += EX.check(m, o['scn:' + m['id']], lambda x, z: float(wd.height([x], [z])[0]), o['men'])
    bad += check_tree(o) + check_lockit(o) + check_files(o)
    return bad


LUAC_RUN = {'why': 'not asked'}                                              # '' = stock luac gave a verdict on every file


def luac_silent(said, n):
    """'' when luac's output holds a verdict (parsed / an error line) for each of the n files, else what is wrong"""
    k = len({int(x) for x in re.findall(r'f(\d+)\.lua(?: parsed|:\d+: )', said)})
    return '' if k == n else 'luac gave a verdict on %d of %d files: ' % (k, n)


def parse_lua_here(paths):
    """N1 on Linux (no PowerShell, so no LuaCheck.cs): stock Lua 5.1.5 luac -p of this machine (LOCAL_LUAC, else ~/lua51src as LUAC_CMD builds it). Without one it stops: no verdict is no PASS"""
    luac = next((p for p in (os.environ.get('LOCAL_LUAC'), os.path.expanduser('~/lua51src/lua-5.1.5/src/luac')) if p and os.access(p, os.X_OK)), None)
    if not luac or 'Lua 5.1' not in subprocess.run([luac, '-v'], capture_output=True, text=True).stdout: raise SystemExit('N1: no Lua 5.1 luac here (LOCAL_LUAC=)')
    out = {}
    for p in paths:
        r = subprocess.run([luac, '-p', p], capture_output=True, text=True)
        out[p] = '' if r.returncode == 0 else ' luac51: ' + ((r.stdout + r.stderr).strip() or 'exit %d' % r.returncode).replace(p, os.path.basename(p))
    LUAC_RUN['why'] = ''; return out


def parse_lua(paths, remote=True):
    """N1: LuaCheck.cs (repository) and stock Lua 5.1.5 luac -p on the Ubuntu host; {path: error or ''}"""
    out = {p: '' for p in paths}
    if os.name != 'nt': return parse_lua_here(paths)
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
    if remote and LUAC == 'none': LUAC_RUN['why'] = 'NEWMIS_LUAC=none'
    if remote and LUAC == 'pctest':
        # 23.12: a host whose luac is gone answered "No such file" for every file, no line matched and N1 said "luac 5.1.5 ... PASS". luac -v is asked
        # first and every file must come back with its own verdict line. 24.12: one connection, the scripts go through stdin (before: a copy each in /tmp of big).
        buf = io.BytesIO()
        with tarfile.open(fileobj=buf, mode='w') as tf:
            for i, p in enumerate(paths): tf.add(p, arcname='f%d.lua' % i)
        try: r = pctest.run(LUAC_CMD, buf.getvalue(), True, timeout=180); said = (r.stdout + r.stderr).decode('utf-8', 'replace')
        except (SystemExit, subprocess.TimeoutExpired) as x: said = str(x)
        if 'Lua 5.1' not in said:
            LUAC_RUN['why'] = 'no luac on pctest: ' + ' '.join(said.split())[-120:]
            print('N1: luac NOT run (%s): LuaCheck only' % LUAC_RUN['why'])
            return out
        e = luac_silent(said, len(paths))
        if e: raise SystemExit(e + said[:200])
        LUAC_RUN['why'] = ''
        for l in said.splitlines():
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
def _path(o, name, *points):                                                # other points for a path of WW2SAVO
    def f(t):
        i = t.index('entity "%s" (Path)' % name); a = t.index('"PathPoints" {', i); e = t.index('\n    }', a); x, z = points[0]
        return t[:a] + '"PathPoints" {' + ''.join('\n      "Point%02d" {\n        Pos = V3 %.4f 0.0000 %.4f ;\n      }' % (k, q[0] - x, q[1] - z) for k, q in enumerate(points)) + t[e:]
    _scn(o, 'WW2SAVO', f)
def p_nobody_there(o): _path(o, 'SouthPatrol', (-3500, -1800), (1500, -4500), (-4500, -1200))   # as it was until 25.12
def p_north_far(o): _path(o, 'NorthPatrol', (0, 6000), (2500, 10500), (6500, 9500), (4000, 5000))
def p_sharp_corner(o): _path(o, 'IJNRoute', (-14500, 1500), (-10000, 300), (-6000, 1000), (-3000, -1000), (1500, 2500), (2700, 5700), (2800, 7200), (2000, 9000))
def p_short_sight(o): o['lua:WW2SAVO'] = re.sub(r'(path = "SouthPatrol", seeRange = )\d+', r'\g<1>600', o['lua:WW2SAVO'])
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
def p_fort_buried(o):                                                       # as PW04 was until 24.12
    def f(t):
        i = t.index('entity "Battery_8"'); j = t.index(';', i)
        return t[:i] + re.sub(r'(1125\.0000 )[-\d.]+( -2375\.0000)', r'\g<1>0.0000\2', t[i:j]) + t[j:]
    _scn(o, 'PW04', f)
def p_unknown_fort(o): _scn(o, 'PW04', lambda t: t.replace('LandFortClasses : coastal_gun_jap ', 'LandFortClasses : coastal_gun_nk ', 1))
def p_leg_on_land(o):
    def f(t):
        return re.sub(r'(entity "DDRun" \(Path\).*?"Point01" \{\s*Pos = V3 )[-\d.]+ ([-\d.]+) [-\d.]+', lambda x: x.group(1) + '-3000.0000 ' + x.group(2) + ' 3500.0000', t, count=1, flags=re.S)
    _scn(o, 'PW04', f)
def _rnd(o, new):                                                            # staged and source alike: only the rule about random may catch it (not 'staged script differs')
    for k in ('lua:', 'src:'): o[k + 'WW2DMST'] = o[k + 'WW2DMST'].replace('random(0, 1000) / 1000', new, 1)
def p_math_random(o): _rnd(o, 'math.random()')
def p_random_unit(o): _rnd(o, 'random()')
def p_player1(o): _scn(o, 'WW2RPLT', lambda t: re.sub(P1_PARTY, r'\g<1>Japanese', t, count=1))
def p_tass_range(o): _move(o, 'WW2TASS', 'Minneapolis', -9000, 0)
def _okin(o, a, b, rx=False):                                               # bigmap1: the scene of the big map
    t = o['scn:WW2OKIN']; o['scn:WW2OKIN'] = re.sub(a, b, t, count=1) if rx else t.replace(a, b, 1)
    if o['scn:WW2OKIN'] == t: raise SystemExit('plant not placed: %s' % a)
def p_kept_extra(o): _okin(o, r'(entity "Landscape[^\n]*\n)', r'\1  entity "Fort" (LandFort) {\n  }\n', True)
def p_kept_ref(o): _okin(o, 'entity "Hangar 01" (LandFort)', 'entity "Hangar 09" (LandFort)')
def p_cv_class(o): _okin(o, 'ShipClasses : Essex ', 'ShipClasses : Essex1946 ')
def p_plane_class(o): _okin(o, 'PlaneClasses : KamikazeZero ', 'PlaneClasses : KamikazeOhka22 ')
def p_plane_count(o): _okin(o, 'PlaneCount : 30 ', 'PlaneCount : 36 ')
def p_plane_count9(o): _okin(o, 'PlaneCount :" 9"', 'PlaneCount : 9 ')
def p_sub_on_land(o): _move(o, 'WW2OKIN', 'Threadfin', 6000, 6000)
def _truk(o, a, b):                                                          # bigmap2: a scene of twelve landscapes
    t = o['scn:WW2TRUK']; o['scn:WW2TRUK'] = t.replace(a, b)
    if o['scn:WW2TRUK'] == t: raise SystemExit('plant not placed: %s' % a)
def p_land_twice(o): _truk(o, '"Hangar_Moen"', '"Hangar_Param"')             # as the three "Multi Hangar 1" of the template: one name in two landscapes, each reference right in its own
def p_land_ref(o): _truk(o, 'Landscape 06\\Hangar_Param', 'Landscape 06\\Multi Hangar 1')
def p_land_ref2(o): _truk(o, 'Landscape 06\\Hangar_Param', 'Landscape 06\\Hangar_Moen')   # a name of the scene, but of another island
def _beach():                                                               # WW2NORM: the plants of beach.py, on every mission that has a beach
    return {n: (lambda o, i=m['id'], f=f: _scn(o, i, f)) for m in MS.MISSIONS if beach.has(m) for n, f in beach.plants(m).items()}
def _r3(): return [m["id"] for m in MS.R3_MISSIONS()][:1]
def p_hidden_never(o):   # B20.12 NEWMIS3: the first round-3 mission's hidden objective 1 can no longer be completed
    i = _r3()[0]
    for k in ('lua:', 'src:'):   # staged and source alike: only the hidden-objective check may catch it (not "staged script differs")
        o[k + i] = re.sub(r'luaObj_Completed\("hidden", 1\b', 'luaObj_Failed("hidden", 1', o[k + i])
def p_no_unit(o): _scn(o, 'WW2SAVO', lambda t: scn.player_side(t, 'allied'))   # as Savo, Tassafaronga, River Plate and Komandorski were until 25.12
def p_no_message_map(o): o['lua:WW2DMST'] = re.sub(r'\tLoadMessageMap[^\n]*\n', '', o['lua:WW2DMST'])
def p_no_message(o): o['messages'] = o['messages'].replace('["missionglobals.newmis_tassa_dlg_hit"]', '["missionglobals.newmis_tassa_dlg_hits"]', 1)
def p_bad_nmt(o): o['lua:PW02'] = o['lua:PW02'].replace('NMT.fail_time', 'NMT.fail_timeout', 1)

PLANTS = {'no_unit': p_no_unit, 'no_message_map': p_no_message_map, 'no_message': p_no_message, 'unknown_class': p_unknown_class, 'missing_entity': p_missing_entity, 'missing_objective': p_missing_objective, 'bad_nmt': p_bad_nmt, 'stage_script': p_stage_script, 'child_left': p_child_left,
          'on_land': p_on_land, 'out_of_nav': p_out_of_nav, 'overlap': p_overlap, 'in_range': p_in_range, 'dup_id': p_dup_id,
          'wrong_group': p_wrong_group, 'unsorted': p_unsorted, 'extra_edit': p_extra_edit, 'no_picture': p_no_picture,
          'no_english': p_no_english, 'no_translation': p_no_translation, 'glyph_missing': p_glyph_missing, 'not_listed': p_not_listed,
          'fort_in_sea': p_fort_in_sea, 'fort_buried': p_fort_buried, 'unknown_fort': p_unknown_fort, 'tass_range': p_tass_range, 'leg_on_land': p_leg_on_land, 'math_random': p_math_random, 'random_unit': p_random_unit, 'player1': p_player1,
           'nobody_there': p_nobody_there, 'north_far': p_north_far, 'sharp_corner': p_sharp_corner, 'short_sight': p_short_sight,
           **({'hidden_never': p_hidden_never} if MS.R3 else {}),
           **({'kept_extra': p_kept_extra, 'kept_ref': p_kept_ref, 'cv_class': p_cv_class, 'plane_class': p_plane_class, 'plane_count': p_plane_count, 'plane_count9': p_plane_count9, 'sub_on_land': p_sub_on_land} if any(m['id'] == 'WW2OKIN' for m in MS.MISSIONS) else {}),
           **({'land_twice': p_land_twice, 'land_ref': p_land_ref, 'land_ref2': p_land_ref2} if any(m['id'] == 'WW2TRUK' for m in MS.MISSIONS) else {}),
           **{n: (lambda o, n=n: _scn(o, 'WW2DUNK', EX.plant(n))) for n in EX.PLANTS if any(m['id'] == 'WW2DUNK' for m in MS.MISSIONS)}, **_beach()}   # B20.12 NEWMIS3: only round 3 has hidden objectives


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
    if ok: print('newmis checks N1 (%s%s) N2 N3 N4 N5 N6 N7 N8 N9: PASS' % ('LuaCheck + ' if os.name == 'nt' else '', 'luac 5.1.5' if not LUAC_RUN['why'] else 'luac not run: ' + LUAC_RUN['why']))
    if plant:
        missed = []
        for name, f in PLANTS.items():
            p = {k: (list(v) if isinstance(v, list) else v) for k, v in o.items()}
            try:
                f(p); got = [g for g in checks(p) if g not in bad]   # B20.12 NEWMIS3: only a NEW failure catches a plant (B2010 src: every plant was "caught" by the base's own N2 line)
            except Exception as x: got = ['exception %s' % x]
            print('  plant %-18s -> %s' % (name, ('caught: ' + got[0][:110]) if got else 'NOT CAUGHT')); missed += [] if got else [name]
        # N1 plants: the answer of a host without luac (the fault of 23.12) must not count as a verdict; a broken script and a broken tree must fail the parsers
        gone = ''.join('bash: line 1: /x/luac51: No such file or directory\n' for _ in luas); fine = ''.join('/tmp/d/f%d.lua parsed\n' % i for i in range(len(luas)))
        got = luac_silent(gone, len(luas)); hit = bool(got) and not luac_silent(fine, len(luas))
        print('  plant %-18s -> %s' % ('luac_gone', ('caught: ' + got) if hit else 'NOT CAUGHT')); missed += [] if hit else ['luac_gone']
        with tempfile.TemporaryDirectory() as d:
            a = os.path.join(d, 'lua_syntax.lua'); open(a, 'wb').write(o['lua:WW2SAVO'].replace('\nend\n', '\n', 1).encode('latin1'))
            b = os.path.join(d, 'tree_syntax.lua'); open(b, 'wb').write(o['mt'].replace('["id"] = "PW02",', '["id"] = "PW02", {', 1).encode('latin1'))
            r = parse_lua([a, b], remote)
            for p in (a, b):
                print('  plant %-18s -> %s' % (os.path.basename(p)[:-4], ('caught: ' + r[p][:110]) if r[p] else 'NOT CAUGHT')); missed += [] if r[p] else [p]
        print('newmis plants: %d of %d caught%s' % (len(PLANTS) + 3 - len(missed), len(PLANTS) + 3, (' MISSED ' + ', '.join(missed)) if missed else ''))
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
