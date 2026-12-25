#!/usr/bin/env python3
"""scn_enum_check.py - every enum word of every scene is a word of its enum table (sweep 23-24.12: CHG06 and JM08 stop while they load).
  python -B tools/checks/scn_enum_check.py [OVERLAY ..] [--game GAME_DIR] [--with-layer] [--plant] [--verbose]
  OVERLAY = the release data overlay (more than one: the first that has a file wins); files not in any come from GAME_DIR (default
  C:/BSP/BSP_Source/out/game), as in data_limits.py.
  --with-layer: judge the data as tools/scale_release_stage/scn_enum_layer.py leaves it (player.py: the game folder may hold data from before the layer).
A scene says NAME = E Table : Word ; and the tables are the `enum Table { "Word" = n }` of universe/library/*.props and *.enums. The scene parser
(8F5A00) looks the word up with EnumSymbol_ReadWord (48E840), and an unknown table with EnumTable_ReadWord (48E960): both read +8 of the node they find,
so a word (or table) that is not there reads address 8 and the game stops. The exe does the same. Upper / lower case does not matter (FindNode compares
without case, 48D480 / 48D4E0); spaces inside quotes do: PlaneCount has " 5" and "10", so `PlaneCount : 5` is an unknown word too.
  FAIL = an unknown word or table in a scene the game can start, or in the library's own default values -> exit 1
  IDLE = the same in a scene no script names (left-overs of the mod: it can not be started; it becomes FAIL the moment a script names it)
Can start = a string "...x.scn" of a .lua outside comments ends the scene's path, or the scene is a multi / training ground scene (named by number).
First written by the Linux sweep (ng2, group G1; A40 sweep_20261223/tools); that version took spaces off, which hid `PlaneCount : 5`."""
import glob, os, re, sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))
DEFAULT_GAME = 'C:/BSP/BSP_Source/out/game'
LIB, SCENES = 'universe/library/', 'universe/scenes/'
BY_NUMBER = ('universe/scenes/missions/multi/', 'universe/scenes/traininggrounds/')
WORD = re.compile(r'=[ \t]*E[ \t]+(\w+)\s*:\s*(?:"([^"\n]*)"|([^\s;"]+(?:[ \t]+[^\s;"]+)*))')
ENUM = re.compile(r'\benum\s+(\w+)\s*\{(.*?)\}', re.S)
ENTRY = re.compile(r'(?:"([^"\n]*)"|([^\s=,"]+))[ \t]*=[ \t]*-?\w+')


def read(p): return open(p, 'rb').read().decode('latin-1')


def no_comments(t): return re.sub(r'//[^\n]*', '', t)


class Data:
    """the overlay over the game folder; `over` = texts put in by the layer or by a plant (relative name, lower case -> text)"""
    def __init__(self, dirs, over=None):
        self.over = dict(over or {}); self.files = {}
        for d in reversed(dirs):                                                                                       # the first folder wins
            for pat in (LIB + '*', SCENES + '**/*.scn', 'scripts/**/*.lua', '*.lua'):
                for p in glob.glob(os.path.join(d, pat), recursive=True):
                    if os.path.isfile(p): self.files[os.path.relpath(p, d).replace('\\', '/').lower()] = p
        self.cache = {}
    def names(self, prefix, ends): return sorted(k for k in set(self.files) | set(self.over) if k.startswith(prefix) and k.endswith(ends))
    def text(self, rel):
        if rel in self.over: return self.over[rel]
        if rel not in self.cache: self.cache[rel] = read(self.files[rel])
        return self.cache[rel]


def tables(data):
    out = {}
    for rel in data.names(LIB, ('.props', '.enums')):
        for m in ENUM.finditer(no_comments(data.text(rel))):
            out.setdefault(m[1].lower(), set()).update((a or b).lower() for a, b in ENTRY.findall(m[2]))
    return out


_LUA = {}
def scenes_named(text):
    """the .scn names a Lua text uses, outside comments: lower case, / between folders"""
    if '.scn' not in text.lower(): return ()
    if text not in _LUA:
        t = re.sub(r'--\[\[.*?\]\]', '', text, flags=re.S)
        t = re.sub(r'--[^\n]*', '', t)
        _LUA[text] = {re.sub(r'[\\/]+', '/', s).strip().lstrip('/') for s in re.findall(r'"([^"\n]*?\.scn)\s*"', t.lower())}
    return _LUA[text]


def startable(data):
    named = set()
    for rel in data.names('', '.lua'): named.update(scenes_named(data.text(rel)))
    return lambda rel: rel.startswith(BY_NUMBER) or any(rel == n or rel.endswith('/' + n) for n in named)


_WORDS = {}
def words(text):
    """[(table, word, offset)] of a scene or library text"""
    if text not in _WORDS:
        _WORDS[text] = [(m[1], m[2] if m[2] is not None else m[3], m.start()) for m in WORD.finditer(text)]
    return _WORDS[text]


def check(data):
    """([(severity, line)], words looked at, scenes looked at)"""
    known, can = tables(data), startable(data)
    res, n, scenes = [], 0, data.names(SCENES, '.scn')
    if not known or not scenes: return [('FAIL', 'no enum tables or no scenes found')], 0, 0
    for rel in data.names(LIB, ('.props', '.enums')) + scenes:
        lib = rel.startswith(LIB)
        text = no_comments(data.text(rel)) if lib else data.text(rel)
        bad = {}
        for table, word, at in words(text):
            n += 1
            have = known.get(table.lower())
            if have is None: bad.setdefault(('no enum %s' % table, word), []).append(at)
            elif word.lower() not in have: bad.setdefault(('enum %s has no word' % table, word), []).append(at)
        for (what, word), at in sorted(bad.items()):
            res.append(('FAIL' if lib or can(rel) else 'IDLE', '%s line %d (%d uses): %s "%s"' % (rel, text.count('\n', 0, at[0]) + 1, len(at), what, word)))
    return res, n, len(scenes)


def with_layer(data):
    sys.path.insert(0, os.path.join(ROOT, 'tools', 'scale_release_stage'))
    import scn_enum_layer
    data.over.update(scn_enum_layer.edits(data.text))
    return data


# ---- plants: one fault each into a clean set of texts; every one must FAIL, the clean set must not
MINI = {
    LIB + 'ship.props': 'properties Ship(Common)\n{\n\tType = E ShipClasses : Lexington;\n}\nenum PlaneCount\n{\n\t" 5" = 5\n\t"10" = 10\n\t"30" = 30\n}\n',
    LIB + 'global.enums': 'enum ShipClasses\n{\n\tLexington\t=1 // CV-2\n\tFletcher =2\n}\nenum Players\n{\n\t"Any player" = 9\n}\nenum FireStances\n{\n\tFreeFire = 1\n}\n',
    'scripts/datatables/missiontree.lua': '["sceneFile"] = sceneFilePath.."CHG\\\\one.scn ",\n--["sceneFile"] = sceneFilePath.."CHG/old.scn",\n',
    SCENES + 'missions/chg/one.scn': 'entity "A" (X) {\r\n  Type = E ShipClasses : FLETCHER  ;\r\n  Count = E PlaneCount :" 5" ;\r\n  B = E PlaneCount : 30  ;\r\n  O = E Players : Any Player ;\r\n  F = E FireStances : FreeFire  ;\r\n}\r\n',
    SCENES + 'missions/chg/old.scn': '  Count = E PlaneCount : 45  ;\n',
    SCENES + 'missions/multi/scene1.scn': '  Count = E PlaneCount : 10  ;\n',
}
def planted(rel, a, b):
    d = dict(MINI)
    if a not in d[rel]: raise SystemExit('plant text %r not in %s' % (a, rel))
    d[rel] = d[rel].replace(a, b, 1); return d
ONE, TREE = SCENES + 'missions/chg/one.scn', 'scripts/datatables/missiontree.lua'
PLANTS = [
    ('count 45 as in CHG06', lambda: planted(ONE, 'PlaneCount : 30', 'PlaneCount : 45')),
    ('count without a space after the colon (":27", JM08)', lambda: planted(ONE, 'PlaneCount : 30', 'PlaneCount :27')),
    ('one digit without quotes: the word is " 5"', lambda: planted(ONE, 'PlaneCount :" 5"', 'PlaneCount : 5')),
    ('a table that does not exist (convoy_chase: Kano)', lambda: planted(ONE, 'E FireStances', 'E Kano')),
    ('a class word nobody has', lambda: planted(ONE, 'FLETCHER', 'PHCalifornia')),
    ('the word taken out of the table', lambda: planted(LIB + 'ship.props', '\t"30" = 30\n', '')),
    ('the word only in a comment of the table', lambda: planted(LIB + 'ship.props', '\t"30" = 30\n', '\t// "30" = 30\n')),
    ('an idle scene that a script names again', lambda: planted(TREE, '--["sceneFile"]', '["sceneFile"]')),
    ('a multi scene (named by number)', lambda: planted(SCENES + 'missions/multi/scene1.scn', ': 10', ': 27')),
    ('a default value of the library', lambda: planted(LIB + 'ship.props', ': Lexington', ': Saratoga')),
]
def plants(verbose):
    missed = 0
    res, n, _ = check(Data([], MINI))
    if [s for s, _ in res] != ['IDLE'] or n != 8: print('plant base: the clean set gives %s, %d words' % (res, n)); missed += 1
    for name, make in PLANTS:
        got = [t for s, t in check(Data([], make()))[0] if s == 'FAIL']
        if len(got) != 1: missed += 1
        if verbose or len(got) != 1: print('plant %-55s %s %s' % (name, 'caught' if len(got) == 1 else 'MISSED', got))
    print('SCENE ENUM PLANTS: %s' % ('%d missed' % missed if missed else 'all %d caught' % len(PLANTS)))
    return missed


def main(argv):
    args = [a for a in argv if not a.startswith('--')]
    game = argv[argv.index('--game') + 1] if '--game' in argv else DEFAULT_GAME
    if '--game' in argv: args.remove(game)
    dirs = args + [game]
    gone = [d for d in dirs if not os.path.isdir(d)]
    rc = 1 if '--plant' in argv and plants('--verbose' in argv) else 0
    if gone == dirs and '--plant' in argv: print('SCENE ENUM: no game data here (%s): only the plants ran' % ', '.join(dirs)); return rc
    if gone: print('FAIL no such folder: ' + ', '.join(gone)); return 1
    data = Data(dirs)
    if '--with-layer' in argv: with_layer(data)
    res, n, scenes = check(data)
    fails = [t for s, t in res if s == 'FAIL']; idle = [t for s, t in res if s == 'IDLE']
    for t in fails: print('FAIL ' + t)
    if '--verbose' in argv:
        for t in idle: print('IDLE ' + t)
    print('SCENE ENUM: %d words of %d scenes and the library on %s%s; %d FAIL, %d IDLE (scenes no script names); %s'
          % (n, scenes, ' + '.join(dirs), ' + scn_enum layer' if '--with-layer' in argv else '', len(fails), len(idle), 'FAIL' if fails else 'PASS'))
    return 1 if fails or rc else 0


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
