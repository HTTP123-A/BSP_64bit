r"""escort_layer.py - layer "escort" of scale_release_stage (25.12): an Escort battle of the skirmish takes 10 to 20 minutes. STAGED only: no install.
The world layer moved the ships of the multi scenes 30 to 80 km apart; the goals, spawnpoints and hidden templates the Escort scripts use stayed where the sold
game has them. Map 1: Lexington 70 km from her destroyers and her goal, two hours of sailing; map 14: the battleships so far from the first shipyard that their
script never gives them an order. This layer puts the Escort units and paths of 15 scenes back to a battle of one place: the sold game's places, moved as far as the
longer guns of this mod ask for (nobody fires in the first seconds), ways led round land, shallows and mines.
  escort_places.tsv   scene, unit | path, name, from, to: x,z in metres; a path: its points in world places. 'from' is what the layers before this one leave
  SCRIPTS             map 901: luaYamatoReachedOkinawa was written and never called, so Yamato's goal did nothing: now a trigger at the nav point
                      (and in the places: the path of the American carriers led out of the map; after 18 minutes they were gone and Japan had won without a shot)
                      map 14: now that the battleships reach their targets, a yard sunk by planes while another is under siege stopped luaE14GetHps (nil * 100) and with it the
                      score line of all players; such a yard counts 0 (mission_run.py --multi --only MP46_Escort found it)
Only places change: no box, border, class or flag, and no unit another mode uses. Maps 10 and 903 are right as they are.
Run on a built stage after mislogic, mapedge and ijnwin, before loc:
  BSP_STAGE_OUT=<dir> [BSP_GAME=<game>] python -B escort_layer.py [--check] [--plant] | --revert        --selftest: without data
Nothing is written unless every line fits. Checks: C1 output = input + exactly these edits; C2 tools/checks/escort_leg.py finds no fault on any of the 17 maps;
C3 the other modes make the units they made, where they stood; C4 the Escort mode makes every unit it made before; C5 files.tsv"""
import math, os, re, shutil, sys

HERE = os.path.dirname(os.path.abspath(__file__)); STAGE = os.environ.get('BSP_STAGE_OUT') or HERE
GAME = os.environ.get('BSP_GAME') or r'C:\BSP\BSP_Source\out\game'
OUT, BEFORE, INPUT = (os.path.join(STAGE, d) for d in ('overlay', 'before', 'escort_input')); LAYER = 'escort'; DATA = os.path.join(HERE, 'escort_places.tsv')
sys.path[:0] = [os.path.join(os.path.dirname(HERE), 'checks')]
SCENE, SCRIPT = 'universe/scenes/missions/multi/scene%s.scn', 'scripts/missions/multi/'
YARDS = ('\t\tluaE14ShipLossNarrative()\n\t\tMission.JPBB2HP = 0\n\tend\n\n\tif not Mission.Base1Destroyed then\n\t\tMission.CurrentBaseHP = luaRound((%s * 100 ))\n\telseif not Mission.Base2Destroyed then\n'
         '\t\tMission.CurrentBaseHP = luaRound((%s * 100 ))\n\telseif not Mission.Base3Destroyed then\n\t\tMission.CurrentBaseHP = luaRound((%s * 100 ))\n')
SCRIPTS = {SCRIPT + 'escort901.lua': [('\tNavigatorMoveOnPath(Mission.Yamato, FindEntity("Yamato_Path"))\n',
    '\tNavigatorMoveOnPath(Mission.Yamato, FindEntity("Yamato_Path"))\n\tAddProximityTrigger(Mission.Yamato, "YamatoOkinawa", "luaYamatoReachedOkinawa", GetPosition(Mission.Okinawa), 500)\n')],
           SCRIPT + 'escort14.lua': [(YARDS % tuple('GetHpPercentage(Mission.Base%d[1])' % i for i in (1, 2, 3)), YARDS % tuple('(Mission.Base%d[1] and GetHpPercentage(Mission.Base%d[1]) or 0)' % (i, i) for i in (1, 2, 3)))]}
# named in the scene for another mode as well, used by no script of that mode
SHARED = {'Escort - LookFrom 2 J', 'Escort - US SP'} | {'Escort - US PutToPoint %d' % i for i in range(1, 8)}


def rd(p): return open(p, 'rb').read().decode('latin-1')
def wr(p, t):
    os.makedirs(os.path.dirname(p), exist_ok=True)
    if os.path.lexists(p): os.remove(p)                                       # never through a link
    open(p, 'wb').write(t.encode('latin-1'))
def find(base, rel):
    d = base
    for part in rel.split('/'):
        hit = [x for x in (os.listdir(d) if os.path.isdir(d) else []) if x.lower() == part.lower()]
        if not hit: return None
        d = os.path.join(d, hit[0])
    return d
def points(s): return [tuple(float(v) for v in p.split(',')) for p in s.split(' ')]
def places():
    """{scene file: [(kind, name, from, to)]}"""
    out = {}
    for l in open(DATA, encoding='utf-8').read().split('\n')[1:]:
        if l.strip(): n, kind, name, a, b = l.split('\t'); out.setdefault(SCENE % n, []).append((kind, name, points(a), points(b)))
    return out
FILES = list(places()) + list(SCRIPTS)


def fail(rel, why): raise ValueError('escort_layer: %s: %s' % (rel.split('/')[-1], why))
def edit_block(rel, block, kind, name, was, to):
    nl = '\r\n' if '\r\n' in block else '\n'; m = re.search(r'^  localframe ([^;]*);', block, re.M)
    if not m: fail(rel, '%s has no localframe' % name)
    f = [float(v) for v in m[1].split()]
    if kind == 'unit':
        if math.dist((f[12], f[14]), was[0]) > 1: fail(rel, '%s stands at %.0f, %.0f and not at %.0f, %.0f: a layer before this one has changed' % (name, f[12], f[14], *was[0]))
        w = m[1].split(); w[12], w[14] = '%.4f' % to[0][0], '%.4f' % to[0][1]; return block[:m.start(1)] + ' '.join(w) + ' ' + block[m.end(1):]
    head = re.search(r'^[ \t]*"PathPoints"[^\n]*\{[^\n]*\n', block, re.M)
    if not head: fail(rel, 'path %s has no points' % name)
    start = end = head.end(); depth = 1
    for line in block[start:].splitlines(True):
        depth += line.count('{') - line.count('}')
        if not depth: break
        end += len(line)
    got = [tuple(float(v) for v in q) for q in re.findall(r'Pos = V3 (\S+) (\S+) (\S+) ;', block[start:end])]
    at = [(x * f[0] + y * f[4] + z * f[8] + f[12], x * f[2] + y * f[6] + z * f[10] + f[14]) for x, y, z in got]
    if len(at) != len(was) or any(math.dist(a, b) > 1 for a, b in zip(at, was)): fail(rel, 'path %s is not the one this layer knows: a layer before this one has changed' % name)
    a, b, c, d = f[0], f[2], f[8], f[10]; det = a * d - b * c                 # x' = x a + z c, z' = x b + z d
    if abs(det) < 0.01: fail(rel, 'the frame of %s stands on its side' % name)
    y = got[0][1]; new = ''
    for i, (x, z) in enumerate(to):
        x, z = x - f[12] - y * f[4], z - f[14] - y * f[6]
        new += nl.join(('      "Point%02d" {' % i, '        Pos = V3 %.4f %.4f %.4f ;' % ((x * d - z * c) / det, y, (z * a - x * b) / det), '      }')) + nl
    return block[:start] + new + block[end:]


def edit(rel, t, table=None):
    todo = (table if table is not None else places()).get(rel, [])
    if todo:
        heads = [(m.start(), m[1]) for m in re.finditer(r'^entity "([^"]*)" \(', t, re.M)]; end = re.search(r'^traffic \{', t, re.M); ends = [a for a, _ in heads[1:]] + [end.start() if end and end.start() > heads[-1][0] else len(t)]
        cuts = []
        for kind, name, was, to in todo:
            hit = [(a, b) for (a, n), b in zip(heads, ends) if n == name and (re.match(r'entity "[^"]*" \(Path\)', t[a:a + 200]) is not None) == (kind == 'path')]
            if len(hit) != 1: fail(rel, '%d %ss named "%s", wanted one' % (len(hit), kind, name))
            cuts.append((*hit[0], edit_block(rel, t[slice(*hit[0])], kind, name, was, to)))
        for a, b, new in sorted(cuts, reverse=True): t = t[:a] + new + t[b:]
    for old, new in SCRIPTS.get(rel, []):
        nl = '\r\n' if '\r\n' in t else '\n'; old, new = (s.replace('\n', nl) for s in (old, new))
        if t.count(old) != 1: fail(rel, '"%s" stands %d times, wanted once' % (old.strip(), t.count(old)))
        if new in t: fail(rel, 'the edit is there already')
        t = t.replace(old, new)
    return t


def read_tsv(): ft = os.path.join(STAGE, 'files.tsv'); return ft, open(ft, encoding='utf-8').read().rstrip('\n').split('\n')
def row_of(lines, rel): return next((i for i, l in enumerate(lines) if i and l.split('\t')[0].lower() == rel.lower()), None)
def apply():
    ft, lines = read_tsv(); todo = []
    if any(LAYER in l.split('\t')[1].split('+') for l in lines[1:]): sys.exit('escort_layer: the stage already has this layer (--revert first)')
    for rel in FILES:                                                         # look at everything first: nothing is written when one edit does not fit
        src = find(OUT, rel); inov = src is not None; src = src or find(GAME, rel)
        if not src: sys.exit('escort_layer: %s is nowhere' % rel)
        t = rd(src)
        try: todo.append((rel, inov, src, t, edit(rel, t)))
        except ValueError as e: sys.exit('%s. Nothing written.' % e)
    new_ones = []
    for rel, inov, src, t, new in todo:
        real = os.path.relpath(src, OUT if inov else GAME).replace('\\', '/'); i = row_of(lines, real)
        if i is not None: f = lines[i].split('\t'); f[1] += '+' + LAYER; lines[i] = '\t'.join(f)
        else:
            lines.append('%s\t%s\tTrue' % (real, LAYER)); old = find(GAME, rel)
            if old and not os.path.exists(os.path.join(BEFORE, real)): wr(os.path.join(BEFORE, real), rd(old))
        if not inov: new_ones.append(real)
        wr(os.path.join(INPUT, real), t); wr(os.path.join(OUT, real), new)
    wr(INPUT + '_new.txt', '\n'.join(new_ones)); open(ft, 'w', encoding='utf-8', newline='\n').write('\n'.join(lines) + '\n')
    print('layer escort: %d units and %d paths in %d scenes, %d scripts' % (*(sum(p[0] == k for v in places().values() for p in v) for k in ('unit', 'path')), len(places()), len(SCRIPTS)))
def revert():
    ft, lines = read_tsv(); keep = [lines[0]]; q = INPUT + '_new.txt'; new_ones = set(rd(q).split('\n')) if os.path.exists(q) else set()
    for l in lines[1:]:
        f = l.split('\t'); parts = f[1].split('+')
        if LAYER not in parts: keep.append(l); continue
        if f[0] in new_ones: os.remove(os.path.join(OUT, f[0]))
        else: wr(os.path.join(OUT, f[0]), rd(os.path.join(INPUT, f[0])))
        if parts == [LAYER]:
            if os.path.exists(os.path.join(BEFORE, f[0])): os.remove(os.path.join(BEFORE, f[0]))
        else: keep.append('\t'.join([f[0], '+'.join(x for x in parts if x != LAYER)] + f[2:]))
    open(ft, 'w', encoding='utf-8', newline='\n').write('\n'.join(keep) + '\n'); shutil.rmtree(INPUT, ignore_errors=True); print('layer escort reverted')


# ---- checks
def by_mode(text):
    """{mode with a script: {unit: its places}}; two units may have one name"""
    import mode_boxes as mb
    units, boxes, _, _ = mb.parse(text); has = {'Duel': 'Duel', 'Siege': 'Siege', 'Competitive': 'Competiton', 'Escort': 'Escort'}; out = {}
    for m in mb.MODES:
        if m not in boxes or not re.search(r'StageScript%s = S "[^"]' % has.get(m, 'IslandCapture'), text): continue
        d = out[m] = {}
        for u in mb.made(units, boxes[m], m):
            if u.cls != 'Path': d.setdefault(mb.key(u), []).append(mb.world(u))
        for v in d.values(): v.sort(key=str)
    return out
def checks(o, leg=True):
    bad = ['C1 %s is not input + the edits of this layer' % r.split('/')[-1] for r in FILES if o['out'][r] != o['want'][r]]
    if leg:
        import escort_leg
        for n, m in escort_leg.MAPS.items():
            sea = o['data'].sea(n, o['out'].get(SCENE % n), o['out'].get(SCRIPT + 'escort%s.lua' % n)); bad += ['C2 ' + b for b in (escort_leg.judge(n, m, sea)[0] if sea else ['map %s: no scene' % n])]
    for r in o['modes']:
        a, b = by_mode(o['in'][r]), by_mode(o['out'][r])
        for mode in a:
            if mode == 'Escort': bad += ['C4 %s: Escort no longer makes %s' % (r.split('/')[-1], k) for k in sorted(set(a[mode]) - set(b[mode]), key=str)]; continue
            for k in sorted(set(a[mode]) | set(b.get(mode, {})), key=str):
                if not any(s in str(k) for s in SHARED) and a[mode].get(k) != b.get(mode, {}).get(k): bad.append('C3 %s: %s has %s at %s, before %s' % (r.split('/')[-1], mode, k, b.get(mode, {}).get(k), a[mode].get(k)))
    for r in FILES:
        i = row_of(o['tsv'], r)
        if i is None or LAYER not in o['tsv'][i].split('\t')[1].split('+'): bad.append('C5 files.tsv does not list %s for %s' % (r, LAYER))
    return bad


def _text(rel, f, rule):
    def go(o): new = f(o['out'][rel]); assert new != o['out'][rel], rel; o['out'] = dict(o['out'], **{rel: new}); o['want'] = o['out'] if rule != 'C1' else o['want']; o['modes'] = [rel] if rel in o['modes'] else []
    return go
def _at(name, x, z):
    def f(t): m = re.search(r'^entity "%s" \(.*?^  localframe ([^;]*);' % re.escape(name), t, re.M | re.S); w = m[1].split(); w[12], w[14] = str(x), str(z); return t[:m.start(1)] + ' '.join(w) + ' ' + t[m.end(1):]
    return f
def _other(t):
    """a unit of a mode that is not Escort goes 5 m aside"""
    import mode_boxes as mb
    units, boxes, _, _ = mb.parse(t); esc = {u.name for u in mb.made(units, boxes['Escort'], 'Escort')}; names = [u.name for u in units]
    u = next(u for u in mb.made(units, boxes['Siege'], 'Siege') if u.cls.endswith('Gen') and u.parent is None and names.count(u.name) == 1 and u.name not in esc); return _at(u.name, u.x + 5, u.z)(t)
def plants():
    s = lambda n: SCENE % n; back = lambda n: ('C2', lambda o: _text(s(n), lambda t: o['in'][s(n)], 'C2')(o))
    out = {'without the edits of map ' + n: back(n) for n in (r[:-4].split('scene')[-1] for r in places())}
    out.update({'one more edit': ('C1', _text(s('1'), lambda t: t + ' ', 'C1')), 'Yamato has no trigger (map 901)': ('C2', lambda o: _text(SCRIPT + 'escort901.lua', lambda t: o['in'][SCRIPT + 'escort901.lua'], 'C2')(o)),
                'the score line of map 14': ('C2', lambda o: _text(SCRIPT + 'escort14.lua', lambda t: o['in'][SCRIPT + 'escort14.lua'], 'C2')(o)),
                'a unit of another mode moved': ('C3', _text(s('5'), _other, 'C3')), 'Lexington outside the box': ('C4', _text(s('1'), _at('Escort - Lexington 02', 600000, 0), 'C4')),
                'not listed': ('C5', lambda o: o.update(tsv=[l.replace('+' + LAYER, '').replace('\t' + LAYER, '\tworld') for l in o['tsv']], modes=[]))})
    return out
def run_checks(plant):
    sys.path.append(os.path.join(os.environ.get('BSP_REPO') or HERE, 'tools', 'checks')); import escort_leg
    got = {r: (find(OUT, r), find(INPUT, r)) for r in FILES}; lost = [r for r, p in got.items() if not all(p)]
    if lost: print('FAIL C1 the layer is not on this stage: ' + ', '.join(lost)); return 1
    o = {'in': {r: rd(p[1]) for r, p in got.items()}, 'out': {r: rd(p[0]) for r, p in got.items()}, 'tsv': read_tsv()[1], 'modes': list(places()), 'data': escort_leg.Data([OUT, GAME])}
    o['want'] = {r: edit(r, t) for r, t in o['in'].items()}; bad = checks(o)
    for b in bad: print('FAIL ' + b)
    if bad: return 1
    print('layer escort checks: C1 %d files = input + edits, C2 %d Escort maps, C3 the other modes as before, C4 nothing lost, C5 files.tsv: PASS' % (len(FILES), len(escort_leg.MAPS)))
    if plant:
        missed = []; every = plants(); all_maps = dict(escort_leg.MAPS)
        for n, (want, f) in every.items():
            p = dict(o); f(p); hit = re.search(r'map (\d+)', n)
            if want == 'C2': escort_leg.MAPS.clear(); escort_leg.MAPS.update({hit[1]: all_maps[hit[1]]})
            try: b = [x for x in checks(p, want == 'C2') if x.startswith(want)]
            finally: escort_leg.MAPS.clear(); escort_leg.MAPS.update(all_maps)
            print('  plant %-36s %s' % (n, 'caught: ' + b[0][:150] if b else 'MISSED'))
            if not b: missed.append(n)
        print('layer escort plants: %d of %d caught' % (len(every) - len(missed), len(every)))
        if missed: return 1
    return 0


def selftest():
    ent = lambda name, kind, x, z, more='': 'entity "%s" (%s) {\n  localframe 1 0 0 0 0 1 0 0 0 0 1 0 %s 0 %s 1 ;\n  properties (Common)  {\n%s  }\n}\n' % (name, kind, x, z, more)
    pts = lambda *p: '    "PathPoints" {\n%s    }\n' % ''.join('      "Point%02d" {\n        Pos = V3 %.4f 0.0000 %.4f ;\n      }\n' % (i, *q) for i, q in enumerate(p))
    good = 'Map {\n}\n' + ent('Ship', 'DestroyerGen', 70000, 5) + ent('Way', 'Path', 100, 0, pts((0, 0), (0, 900))) + ent('Other', 'DestroyerGen', 1, 2) + 'traffic {\n}\n'
    table = {'x': [('unit', 'Ship', [(70000, 5)], [(7000, 5)]), ('path', 'Way', [(100, 0), (100, 900)], [(150, 10), (150, 500), (200, 900)])]}; bad = []
    out = edit('x', good, table); want = 'Map {\n}\n' + ent('Ship', 'DestroyerGen', '7000.0000', '5.0000') + ent('Way', 'Path', 100, 0, pts((50, 10), (50, 500), (100, 900))) + ent('Other', 'DestroyerGen', 1, 2) + 'traffic {\n}\n'
    if out != want: bad.append('the edits do not give the wanted scene')
    for name, t in (('applied twice', out), ('the ship stands elsewhere', good.replace('70000', '69000')), ('the path has changed', good.replace('900.0000', '950.0000')), ('no such ship', good.replace('"Ship"', '"Shop"')), ('two ships of the name', good.replace('"Other"', '"Ship"'))):
        try: edit('x', t, table); bad.append('plant not refused: ' + name)
        except ValueError: pass
    rel, ((old, new),) = SCRIPT + 'escort901.lua', SCRIPTS[SCRIPT + 'escort901.lua']; src = 'a\n' + old + 'b\n'
    if edit(rel, src, {}) != 'a\n' + new + 'b\n' or edit(rel, src.replace('\n', '\r\n'), {}) != ('a\n' + new + 'b\n').replace('\n', '\r\n'): bad.append('the script edit is wrong')
    for name, t in (('script line gone', 'a\n'), ('script edited twice', 'a\n' + new + 'b\n'), ('script line twice', src + old)):
        try: edit(rel, t, {}); bad.append('plant not refused: ' + name)
        except ValueError: pass
    for v in places().values():
        for k, n, a, b in v:
            if a == b or k == 'unit' and len(a + b) != 2: bad.append('escort_places.tsv: %s %s says nothing' % (k, n))
    for b in bad: print('FAIL selftest: ' + b)
    if not bad: print('escort_layer selftest: the edits go in once, 8 plants refused, %d places read' % sum(map(len, places().values())))
    return 1 if bad else 0


if __name__ == '__main__':
    if '--selftest' in sys.argv: sys.exit(selftest())
    if '--revert' in sys.argv: revert(); sys.exit(0)
    if '--check' not in sys.argv: apply()
    sys.exit(run_checks('--plant' in sys.argv))
