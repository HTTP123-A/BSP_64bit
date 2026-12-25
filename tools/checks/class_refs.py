"""class_refs.py - every unit class the missions ask for is in the data (24.12, task prepclass; the wider twin of data_limits.py rule prepare_class).

  python -B tools/checks/class_refs.py [OVERLAY ..] [--game GAME_DIR] [--plant] [--idle]     exit 0 clean, 1 a FAIL line or a plant missed
  OVERLAY = release data overlays (the first that has a file wins); files in none of them come from GAME_DIR.

The mod base dropped classes of the sold game (36, 86, 203 ...) and renumbered others (2006 -> 253), while scripts and scenes kept the old number.
data_limits.py sees PrepareClass(N) only; a unit is asked for in more ways:
  FAIL = the unit is made: PrepareClass(N), ["Type"] = N of a SpawnNew group, unittype = N, a number put into a list of ids; in a scene the game can
         start: Type = E ShipClasses : Word of a unit, or of a stock that is not empty (Count -1 = no end). The word gets its number from universe/library/global.enums.
  IDLE = nothing is made: Class.ID == N, AISetTargetWeight(N, M), ChangeableNames[N], a stock with Count 0, a scene no script names. Counted; --idle
         lists them. The line does nothing in the game (a name, a weight or a score is missing).
A word that is in no enum table is the business of scn_enum_check.py (branch scnenum)."""
import collections, os, re, sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import data_limits as D

LUA = [   # (what, makes a unit, pattern; every group is a class id)
    ('PrepareClass', True, r'\bPrepareClass\s*\(\s*(\d+)\s*\)'),
    ('Type of a group', True, r'\[\s*"Type"\s*\]\s*=\s*(\d+)\b'),
    ('unittype', True, r'\bunittype\s*=\s*(\d+)\b'),
    ('list of ids', True, r'\btable\.insert\s*\(\s*[\w.]*(?:ClassIDs?|ShipIDs)\s*,\s*(\d+)\s*\)'),
    ('Class.ID', False, r'(?:\.Class\.ID|\bn?ClassID)\s*[=~]=\s*(\d+)'),
    ('AISetTargetWeight', False, r'\bAISetTargetWeight\s*\(\s*(\d+)\s*,\s*(\d+)'),
    ('ChangeableNames', False, r'\bChangeableNames\s*\[\s*(\d+)\s*\]'),
    ('name list', False, r'\[\s*"(\d{1,4})"\s*\]\s*=\s*\{\s*"[^"\n]*"'),
]
LUA = [(n, m, re.compile(p)) for n, m, p in LUA]
CLASS_ENUMS = ('vehicleclasses', 'shipclasses', 'planeclasses')
SCENE = re.compile(r'(?:Count = I (-?\d+) ;\s*SquadSize = I \d+ ;\s*)?\bType = E (\w+) *: *"?([^\s;"]+)', re.I)
BY_NUMBER = ('universe/scenes/missions/multi/', 'universe/scenes/traininggrounds/')


class Data(D.Data):
    def __init__(self, overlays, game, over=None):
        D.Data.__init__(self, None, game, over); self.dirs = [d for d in overlays if os.path.isdir(d)] + self.dirs


def enums(data):
    """{table: {word: number}} of the class tables, lower case (the game compares without case); a word without a number is the last one + 1"""
    out = {}
    for m in re.finditer(r'\benum\s+(\w+)\s*\{(.*?)\}', re.sub(r'//[^\n]*', '', data.text('universe/library/global.enums')), re.S):
        if m[1].lower() not in CLASS_ENUMS: continue
        words, last = out.setdefault(m[1].lower(), {}), -1
        for w, n in re.findall(r'"?([^\s=,"{}]+)"?[ \t]*(?:=[ \t]*(-?\d+))?', m[2]):
            last = int(n) if n else last + 1; words[w.lower()] = last
    return out


def can_start(data):
    named = set()
    for rel in data.names('scripts/', '.lua'):
        t = data.text(rel)
        if '.scn' in t.lower(): named.update(re.sub(r'[\\/]+', '/', s).strip().lstrip('/') for s in re.findall(r'"([^"\n]*?\.scn)\s*"', D.strip_comments(t).lower()))
    return lambda rel: rel.startswith(BY_NUMBER) or any(rel == n or rel.endswith('/' + n) for n in named)


def check(data):
    """([(severity, class id, line)], number of references read)"""
    have, res, seen = D.defined_classes(data), [], 0
    for rel in data.names('scripts/', '.lua'):
        if '/datatables/' in rel: continue
        t = D.strip_comments(data.text(rel))
        for what, makes, pat in LUA:
            for m in pat.finditer(t):
                for g in m.groups():
                    seen += 1
                    if int(g) and int(g) not in have: res.append(('FAIL' if makes else 'IDLE', int(g), '%s: %s %s, no VehicleClass[%s] in the data' % (rel, what, g, g)))
    known, start = enums(data), can_start(data)
    for rel in data.names('universe/scenes/', '.scn'):
        bad = collections.Counter()
        for m in SCENE.finditer(data.text(rel)):
            i = known.get(m[2].lower(), {}).get(m[3].lower()); seen += i is not None
            if i and i not in have: bad[i, m[3], 'IDLE' if m[1] == '0' or not start(rel) else 'FAIL', 'a stock' if m[1] else 'a unit'] += 1
        for (i, word, sev, what), n in sorted(bad.items()): res += [(sev, i, '%s: %s of type %s = %d, no VehicleClass[%d] in the data' % (rel, what, word, i, i))] * n
    return res, seen


def report(res, idle):
    for s in ('FAIL', 'IDLE') if idle else ('FAIL',):
        for (_, _, t), n in sorted(collections.Counter(r for r in res if r[0] == s).items()): print('%s %s%s' % (s, t, ' (%d times)' % n if n > 1 else ''))


LIB, ZZ, MIS = 'universe/library/global.enums', 'scripts/datatables/autoload/zz_classes.lua', 'scripts/missions/m.lua'
MINI = {LIB: 'enum ShipClasses\n{\n\tNone\n\tLexington =1 // CV\n\tTroopTransUS\t=36\n\tJap_LST =37\n}\n', 'scripts/datatables/autoload/vehicleclasses.lua': 'VehicleClass = {}\nVehicleClass[1] = {\n}\n',
        ZZ: 'VehicleClass[36] = copy(VehicleClass[1])\n', MIS: 'PrepareClass(36)\n--PrepareClass(99)\nx = {\n["Type"] = 36,\n}\nif u.Class.ID == 99 then end\ns = "multi/Old.scn"\n',
        'universe/scenes/missions/multi/scene1.scn': 'Type = E ShipClasses : TroopTransUS  ;\r\nCount = I 0 ;\r\n SquadSize = I 1 ;\r\n Type = E ShipClasses : jap_lst  ;\r\n',
        'universe/scenes/missions/chg/idle.scn': 'Type = E ShipClasses : Jap_LST  ;\r\n'}
def mini(rel, a, b):
    assert a in MINI[rel]; return dict(MINI, **{rel: MINI[rel].replace(a, b, 1)})
PLANTS = [('the restored class taken out', lambda: mini(ZZ, 'VehicleClass[36]', '--VehicleClass[36]'), 3), ('PrepareClass of a class nobody has', lambda: mini(MIS, '--Prep', 'Prep'), 1),
          ('a group of a class nobody has', lambda: mini(MIS, '["Type"] = 36', '["Type"] = 1785'), 1), ('a unit of a scene', lambda: mini('universe/scenes/missions/multi/scene1.scn', ': TroopTransUS', ': Jap_LST'), 1),
          ('a stock without end', lambda: mini('universe/scenes/missions/multi/scene1.scn', 'Count = I 0', 'Count = I -1'), 1), ('a stock that is filled', lambda: mini('universe/scenes/missions/multi/scene1.scn', 'Count = I 0', 'Count = I 2'), 1), ('an idle scene that a script names', lambda: mini(MIS, 'multi/Old.scn', 'CHG\\\\idle.scn'), 1),
          ('the enum word points at another number', lambda: mini(LIB, '=36', '=316'), 1)]


def plants(data, res):
    missed = 0
    def say(name, ok): print('plant %-60s %s' % (name, 'caught' if ok else 'MISSED'))
    base = check(Data([], '', MINI))[0]
    if [r[0] for r in base].count('FAIL') or len(base) != 3: print('plant base: the clean set gives %s' % base); missed += 1
    for name, make, want in PLANTS:
        ok = sum(r[0] == 'FAIL' for r in check(Data([], '', make()))[0]) == want; missed += not ok; say(name, ok)
    zz = [r for r in data.names('scripts/datatables/autoload/', '.lua') if r.endswith('zz_restored_classes.lua')]      # the real data: each restored class taken out once
    for rel in zz:
        t = data.text(rel); before = {r[1] for r in res if r[0] == 'FAIL'}
        for i in re.findall(r'(?m)^VehicleClass\[(\d+)\] =', t):
            data.over[rel] = re.sub(r'(?m)^(?=VehicleClass\[%s\] =)' % i, '-- ', t); lost = set(D.defined_classes(data)); data.over.pop(rel)
            users = [r for r in data.names('scripts/missions/', '.lua') if re.search(r'\bPrepareClass\s*\(\s*%s\s*\)' % i, D.strip_comments(data.text(r)))]
            ok = int(i) not in lost and int(i) not in before and users; missed += not ok; say('VehicleClass[%s] taken out of the data (%d scripts ask for it)' % (i, len(users)), ok)
    return missed


def main(argv):
    game = argv[argv.index('--game') + 1] if '--game' in argv else D.DEFAULT_GAME
    dirs = [a for a in argv if not a.startswith('--') and a != game]; data = Data(dirs, game); res, seen = check(data); report(res, '--idle' in argv)
    n = collections.Counter(r[0] for r in res)
    print('CLASS REFS: %d references, %d classes; %d FAIL, %d IDLE (ids %s); %s' % (seen, len(D.defined_classes(data)), n['FAIL'], n['IDLE'], ' '.join(map(str, sorted({r[1] for r in res}))) or 'none', 'FAIL' if n['FAIL'] else 'PASS'))
    missed = plants(data, res) if '--plant' in argv else 0
    if '--plant' in argv: print('CLASS REFS PLANTS: ' + ('%d missed' % missed if missed else 'all caught'))
    return 1 if n['FAIL'] or missed else 0


if __name__ == '__main__': sys.exit(main(sys.argv[1:]))
