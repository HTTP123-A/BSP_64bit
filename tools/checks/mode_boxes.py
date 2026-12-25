"""mode_boxes.py - a skirmish scene still makes every unit of every mode after a data layer moved units (24.12, siege11 "attempt to index a nil value").

A multi scene holds the units of all skirmish modes. "MultiPlayMapSizes" gives each mode a box (Siege_nw / Siege_se ...), and the game makes a unit
only when the unit stands INSIDE the box of the running mode and its flag for that mode is not false (0046C550 SceneEntity_ShouldGenerate; the same
box is the edge of the playing field, 004D5BD0). A unit outside is dropped without a word, with its children: on siege11 the two Hiryu carriers were
moved, their spawnpoints were gone, FindEntity gave nil and the mission script died in its first lines - no siege at all.

Rules, for each scene and each of the 8 modes it has a script for, against the game's own scene:
  LOST    a unit the game's scene makes in that mode, the new scene does not
  GAINED  a unit the new scene makes in that mode, the game's scene does not (a larger box took in a unit of another place)
  BOX     a box reaches beyond the scene's border (Map BorderSizeX / Y)
  NAME    a mission script of the scene asks FindEntity("...") / luaFindHidden("...") for a unit only the lost ones carry (told with LOST)

  python -B tools/checks/mode_boxes.py GAME_DIR OVERLAY_DIR     GAME_DIR = clean game data (or the overlay build's before\\ folder), or auto = find it;
                                                                its scenes must be the sold game's (md5 in mode_boxes_stock.tsv)
  python -B tools/checks/mode_boxes.py --selftest               the numbers of the rule equal the source; plants"""
import hashlib, os, re, sys, tempfile
HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
RULE = os.path.join(REPO, 'src', 'x64', 'clean', 'own', 'generated_scene', 'xscene46bd10e_01.cpp')
MODES = ['IslandCapture1v1', 'IslandCapture2v2', 'IslandCapture3v3', 'IslandCapture4v4', 'Duel', 'Escort', 'Siege', 'Competitive']      # the order of Game +614
ALWAYS = {'Path', 'Cloud'}                                     # classes 71 and 61 of SceneDatabase_Construct: made wherever they are
MULTI = 'universe/scenes/missions/multi'
ENTITY = re.compile(r'\s*entity "([^"]*)" \((\w+)\) \{')
BOX = re.compile(r'\s*(\w+)_(nw|se) = V3 (\S+) (\S+) (\S+)')
FLAG = re.compile(r'\s*Multi(\w+) = B (true|false)')


class Unit:
    __slots__ = ('name', 'cls', 'parent', 'x', 'z', 'line', 'flags', 'multi')


def parse(text):
    """units (parents first), boxes {mode: [west, north, east, south]}, lines of the boxes {(mode, 'nw' / 'se'): line}, border (x, y)"""
    units, boxes, where, border, stack, depth, frame = [], {}, {}, [0.0, 0.0], [], 0, None
    for i, l in enumerate(text.split('\n')):
        m = ENTITY.match(l) if 'entity "' in l else None
        if m:
            u = Unit(); u.name, u.cls, u.parent, u.line, u.flags, u.multi = m[1], m[2], stack[-1][1] if stack else None, i, {}, None
            u.x = u.z = None; units.append(u); stack.append((depth, u)); frame = u; depth += 1; continue
        if frame is not None and 'localframe' in l:
            v = l.split()[1:17]
            try: u.x, u.z = float(v[12]), float(v[14])
            except (ValueError, IndexError): u.x = u.z = None      # a number the game reads its own way ('11409..5389' in a stock scene)
            frame = None; continue
        if stack and '"MultiType"' in l: stack[-1][1].multi = i
        elif ' = B ' in l and stack:
            m = FLAG.match(l)
            if m: stack[-1][1].flags[m[1]] = m[2] == 'true'
        elif ' = V3 ' in l and ('_nw' in l or '_se' in l):
            m = BOX.match(l)
            if m and m[1] in MODES: boxes.setdefault(m[1], [0.0] * 4)[0 if m[2] == 'nw' else 2:2 if m[2] == 'nw' else 4] = [float(m[3]), float(m[5])]; where[m[1], m[2]] = i
        elif 'BorderSize' in l:
            m = re.match(r'\s*BorderSize([XY]) = F (\S+)', l)
            if m: border[m[1] == 'Y'] = float(m[2])
        depth += l.count('{') - l.count('}')
        while stack and depth <= stack[-1][0]: stack.pop()
    return units, boxes, where, border


def world(u):                                                  # the game adds a child's place to its parent's, without the parent's turn
    x, z = u.x, u.z
    p = u.parent
    if x is None: return None
    while p is not None:
        if p.x is None: return None
        x += p.x; z += p.z; p = p.parent
    return x, z


def inside(b, at): return b[2] > at[0] > b[0] and b[1] > at[1] > b[3]


def made(units, box, mode):
    """the units the game makes in a mode; a child only when its parent is made"""
    out = set()
    for u in units:
        if u.parent is not None and u.parent not in out: continue
        if u.multi is None or u.cls in ALWAYS: out.add(u); continue
        at = world(u)
        if at is None or (u.flags.get(mode, True) and inside(box, at)): out.add(u)      # unreadable place: the same in both scenes
    return out


def key(u):
    names = []
    while u is not None: names.append(u.name); u = u.parent
    return '/'.join(reversed(names))


def count(units):
    d = {}
    for u in units: d.setdefault(key(u), []).append(u)
    return d


def as_named(old, new, rel):
    """the game's scene with the names the layer mislogic gives its units (RENAME "a" -> "b" in mislogic_edits.txt), as far as the new scene has them: a unit with another name is not lost"""
    names = open(os.path.join(REPO, 'tools', 'scale_release_stage', 'mislogic_edits.txt'), encoding='utf-8').read()
    for block in re.findall(r'(?ms)^@@ \S+ multi/%s\n(.*?)(?=^@@ |\Z)' % re.escape(rel.lower()), names):
        for a, b in re.findall(r'(?m)^RENAME "([^"]+)" -> "([^"]+)"$', block):
            if 'entity "%s"' % b in new and 'entity "%s"' % a not in new: old = old.replace('entity "%s"' % a, 'entity "%s"' % b)
    return old


def playable(text, mode):
    """the scene has a script for this mode; without one the mode cannot be played there, whatever its box takes in (501, 901, 903, 904: Escort only)"""
    scripts = dict(re.findall(r'StageScript(Competiton|Duel|Escort|IslandCapture|Siege) = S "([^"]*)"', text)); word = re.sub(r'\dv\d$', '', mode).replace('Competitive', 'Competiton')
    return not scripts or bool(scripts.get(word))


def compare(old, new, rel, asked=()):
    a, ab, _, _ = parse(as_named(old, new, rel)); b, bb, _, border = parse(new); bad = []
    for m in MODES:
        if m not in ab or m not in bb or not playable(new, m): continue
        x, y = count(made(a, ab[m], m)), count(made(b, bb[m], m))
        lost = [k for k in x if len(y.get(k, ())) < len(x[k])]; got = [k for k in y if len(x.get(k, ())) < len(y[k]) and k in {key(u) for u in a}]
        if lost:
            named = [k.split('/')[-1] for k in lost if k.split('/')[-1] in asked]
            bad.append('%s %s LOST %d units, e.g. %s%s' % (rel, m, len(lost), '; '.join(sorted(lost)[:3]), ('; the script asks for ' + ', '.join(sorted(named)[:4])) if named else ''))
        if got: bad.append('%s %s GAINED %d units, e.g. %s' % (rel, m, len(got), '; '.join(sorted(got)[:3])))
        if ab[m] != bb[m] and max(abs(bb[m][0]), abs(bb[m][2])) > border[0] / 2 + 0.5 or ab[m] != bb[m] and max(abs(bb[m][1]), abs(bb[m][3])) > border[1] / 2 + 0.5:
            bad.append('%s %s BOX %s beyond the border %.0f x %.0f' % (rel, m, bb[m], border[0], border[1]))
    return bad


def is_stock(game, names):
    """'' when game\\ holds the scenes as the game was sold, else the first scene that differs. An installed game folder holds the last release's
    moved scenes: compared with those, a repaired box looks like a fault and a lost carrier looks right."""
    want = dict(l.rstrip('\n').split('\t') for l in open(os.path.join(HERE, 'mode_boxes_stock.tsv'), encoding='utf-8'))
    for f in names:
        p = os.path.join(game, MULTI, f)
        if f.lower() in want and (not os.path.exists(p) or hashlib.md5(open(p, 'rb').read()).hexdigest() != want[f.lower()]): return f
    return ''


def stock_folder(over):
    """a folder with the sold game's scenes for "auto": the stage's before\\ copies, BSP_GAME, or the clean trees of the data stages"""
    d = os.path.join(over, MULTI); names = [f for f in os.listdir(d) if f.lower().endswith('.scn')] if os.path.isdir(d) else []
    tried = [os.path.join(os.path.dirname(os.path.abspath(over)), 'before'), os.environ.get('BSP_GAME'), os.environ.get('BSP_GAME_CLEAN'), r'C:\BSP\BSP_Source\out\game_clean_b207']
    return names, next((g for g in tried if g and os.path.isdir(g) and not is_stock(g, names)), None)


def asked_names(game, over):
    names = set()
    for d in (game, over):
        s = os.path.join(d, 'scripts', 'missions', 'multi')
        for f in os.listdir(s) if os.path.isdir(s) else ():
            names |= set(re.findall(r'(?:FindEntity|luaFindHidden)\s*\(\s*"([^"]+)"\s*\)', open(os.path.join(s, f), encoding='latin1').read()))
    return names


def check(game, over):
    bad, n, asked = [], 0, asked_names(game, over); d = os.path.join(over, MULTI)
    for f in sorted(os.listdir(d)) if os.path.isdir(d) else ():
        g = os.path.join(game, MULTI, f)
        if not f.lower().endswith('.scn') or not os.path.exists(g): continue
        n += 1; bad += compare(open(g, encoding='latin1').read(), open(os.path.join(d, f), encoding='latin1').read(), f, asked)
    return n, bad


def selftest():
    s = open(RULE, encoding='utf-8').read(); cases = s[s.index('SceneEntity_ShouldGenerate(SceneEntity* self'):]
    order = re.findall(r'kText_Multi(\w+)\);\s*return part', cases)[:8]
    if order != MODES: print('FAIL: the modes of ShouldGenerate are', order); return 1
    if re.findall(r'local\.field_0 = (\d+);\s*exe::STL_Tree_InsertUnique\(object3', s) != ['71', '61']: print('FAIL: the classes made everywhere changed'); return 1
    if 'game8->field_70C8 > x_87 && x_87 > game8->field_70BC' not in s: print('FAIL: the box test of Siege changed'); return 1
    frame = lambda x, z: 'localframe 1 0 0 0 0 1 0 0 0 0 1 0 %s 0 %s 1 ;\n' % (x, z)
    multi = '    "MultiType" {\n%s    }\n'
    def scene(cx=5000, box=(2000, 900, 13000, -8000), border=30000, flag='      MultiDuel = B false ;\n', far=''):
        return ('  "Map" {\n    BorderSizeX = F %s ;\n    BorderSizeY = F %s ;\n    "MultiPlayMapSizes" {\n      Siege_nw = V3 %s 0 %s ;\n      Siege_se = V3 %s 0 %s ;\n    }\n  }\n' % (border, border, *box)
                + 'entity "Carrier" (MotherShipGen) {\n  ' + frame(cx, -1900) + '  properties (Common)  {\n' + multi % flag + '  }\n  entity "Point" (SpawnPoint) {\n    ' + frame(30, 20)
                + '    properties (Common)  {\n' + multi % '' + '    }\n  }\n}\nentity "Base" (LandFort) {\n  ' + frame(-9000, 0) + '  properties (Common)  {\n' + multi % far + '  }\n}\nentity "Way" (Path) {\n  '
                + frame(-9000, 0) + '  properties (Common)  {\n' + multi % '' + '  }\n}\n')
    t = tempfile.mkdtemp(); g, o = os.path.join(t, 'g'), os.path.join(t, 'o')
    for d in (g, o): os.makedirs(os.path.join(d, MULTI)); os.makedirs(os.path.join(d, 'scripts/missions/multi'))
    open(os.path.join(g, 'scripts/missions/multi/s.lua'), 'w').write('DeactivateSpawnpoint(FindEntity("Point"))')
    def run(new):
        open(os.path.join(g, MULTI, 'a.scn'), 'w').write(scene()); open(os.path.join(o, MULTI, 'a.scn'), 'w').write(new); return check(g, o)[1]
    lone = lambda s, mode: '    StageScript%s = S "multi/x" ;\n' % mode + s
    good = {'unchanged': scene(), 'a mode without a script': lone(scene(-1759), 'Escort'), 'moved inside': scene(6000), 'moved with its box': scene(-3000, (-6000, 900, 13000, -8000), 60000)}
    for n, new in good.items():
        if run(new): print('FAIL selftest: a good scene was refused (%s): %s' % (n, run(new))); return 1
    open(os.path.join(g, MULTI, 'scene11.scn'), 'w').write(scene())
    if is_stock(g, ['scene11.scn']) != 'scene11.scn': print('FAIL selftest: an installed (changed) scene was taken as the game\'s own'); return 1
    os.remove(os.path.join(g, MULTI, 'scene11.scn'))
    plants = {'carrier outside the box, the mode has its script': (lone(scene(-1759), 'Siege'), 'LOST'), 'carrier outside the box (siege11)': (scene(-1759), 'script asks for Point'), 'flag of the mode false': (scene(flag='      MultiSiege = B false ;\n'), 'LOST 2'),
              'box takes in another base': (scene(-3000, (-9500, 900, 13000, -8000), 60000), 'GAINED 1'), 'box beyond the border': (scene(box=(2000, 900, 16000, -8000)), 'BOX')}
    for n, (new, want) in plants.items():
        bad = run(new)
        if not any(want in b for b in bad): print('FAIL selftest: plant not caught: %s: %s' % (n, bad)); return 1
    print('mode_boxes selftest: the rule equals xscene46bd10e_01.cpp, %d good scenes pass, %d plants caught' % (len(good), len(plants) + 1)); return 0


if __name__ == '__main__':
    if '--selftest' in sys.argv: sys.exit(selftest())
    if len(sys.argv) != 3: print(__doc__); sys.exit(2)
    game, over = sys.argv[1:]; names, found = stock_folder(over)
    if not names: print('mode_boxes: no skirmish scene in the overlay'); sys.exit(0)
    if game == 'auto': game = found
    if not game or is_stock(game, names): print('mode_boxes: FAIL no folder with the scenes as the game was sold (%s)' % (game and 'differs: %s' % is_stock(game, names) or 'set BSP_GAME')); sys.exit(1)
    n, bad = check(game, over)
    print('mode_boxes: %d skirmish scenes, %s' % (n, 'every mode makes the units of the game\'s scene' if not bad else '%d faults:\n  ' % len(bad) + '\n  '.join(bad)))
    sys.exit(1 if bad or not n else 0)
