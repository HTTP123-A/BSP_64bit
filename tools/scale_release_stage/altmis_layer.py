"""altmis_layer.py - layer "altmis" of scale_release_stage (25.12, max_altitude2 step 6): level bombers of the missions fly and spawn at the heights they had
in the war, their escorts and the enemy's fighters with them. STAGED only: no install. The player reads 2 x the metres written here.
One module per mission, tools/altitude/edits/<ID>.py, with HISTORY (what was there, sources), WHAT (one line), and
  LUA    = {script file: [(lines that stand there once, the lines that take their place)]}      blank lines and indents between lines do not matter
  SCENE  = {scene file: [(name of the unit, height that stands there, new height)]}             nothing but the height of its localframe changes
  HEIGHT = {metres: class of game.PLANES that flies there}      every number the edits bring in stands here or in OTHER = {number: what it is}
  THREED = why every luaGetDistance3D of the script still works (needed when it has one; luaMetric(luaGetDistance3D(..)) only writes a distance on the screen)
  ARRIVE = [(who, metres on the way, m/s, height at the start, height wanted, climb m/s, why)]      it has to be at the height before the way is over
Run after nightbal, sweepdata, scenefix, mislogic, ijnwin, usn04 and vehjp, before loctext (it changes no text), or alone:
  python -B altmis_layer.py stage OUT [--only ID,ID] OVERLAY .. GAME     only the changed files go into OUT; the first overlay wins
  python -B altmis_layer.py check OUT [--only ID,ID] OVERLAY .. GAME [--plant]
  BSP_STAGE_OUT=<dir> python -B altmis_layer.py [--check] [--plant]
Checks: H1 the files are the input with exactly our edits, and an edit of a scene changed one number of one line; H2 the scripts parse in the game's Lua;
H3 no height above the ceiling of its class - 50 m (the AI's orders are cut there), and no number that HEIGHT / OTHER does not name; H4 the climbs of ARRIVE;
H5 scene_validate.py finds no FAIL that the input did not have; H6 files.tsv; H7 a script that measures a distance in three dimensions (luaGetDistance3D: a
bomber 1350 m higher never comes "within 1000 m" of its nav point) is one whose module says in THREED why that still works. Plants for each.
The classes need the ceilings of the altitude group (stock: every plane sinks above 1500): the check says so when the data still has the old one."""
import csv, glob, importlib.util, os, re, subprocess, sys, tempfile

HERE = os.path.dirname(os.path.abspath(__file__)); STAGE = os.environ.get('BSP_STAGE_OUT') or HERE
GAME = os.environ.get('BSP_GAME') or r'C:\BSP\BSP_Source\out\game'
OUT, BEFORE, INPUT = (os.path.join(STAGE, d) for d in ('overlay', 'before', 'altmis_input')); LAYER = 'altmis'; TSV = 'altmis_changes.tsv'
REPO = next((r for r in (os.environ.get('BSP_ALTMIS_REPO'), os.path.dirname(os.path.dirname(HERE)), os.environ.get('BSP_REPO'))
             if r and os.path.isdir(os.path.join(r, 'tools', 'altitude', 'edits'))), None)
if not REPO: sys.exit('altmis_layer: no tools/altitude/edits')
PG = 'scripts/datatables/planeglobals.lua'
sys.path[:0] = [os.path.join(REPO, 'tools', 'newmis'), os.path.join(REPO, 'tools', 'checks')]
import scn

# class of the scenes (global.enums PlaneClasses) -> ceiling in metres: DESIGN.md section 1 of the altitude group, half of what the player reads
CEILING = {'FlyingFortress': 3250, 'Liberator': 3250, 'Superfortress': 3250, 'EnolaGay': 3250, 'Betty': 2750, 'Nell': 2750, 'Sally': 2750, 'Mitchell': 2250, 'Marauder': 2250, 'Zero': 3000, 'Oscar': 3000,
           'Wildcat': 3000, 'Warhawk': 2750, 'Buffalo': 3000, 'Hellcat': 3500, 'Bearcat': 3500, 'F2G': 3500, 'A8M': 3000, 'Corsair': 3500, 'Hayate': 3250, 'Raiden': 3500, 'Shiden': 3500, 'Lightning': 3750, 'Dakota': 2500}


def missions(only=None):
    out = {}
    for p in sorted(glob.glob(os.path.join(REPO, 'tools', 'altitude', 'edits', '*.py'))):
        n = os.path.basename(p)[:-3]
        if only and n not in only: continue
        s = importlib.util.spec_from_file_location('altmis_' + n, p); m = importlib.util.module_from_spec(s); s.loader.exec_module(m); out[n] = m
    return out


def rd(p): return open(p, 'rb').read().decode('latin-1')
def wr(p, t):
    os.makedirs(os.path.dirname(p), exist_ok=True); open(p, 'wb').write(t.encode('latin-1'))


def find(rel, dirs):
    """(path, the root it was found in): the first root that has the file, whatever the case of its letters"""
    for r in dirs:
        p = r
        for part in rel.split('/'):
            hit = [x for x in (os.listdir(p) if os.path.isdir(p) else []) if x.lower() == part.lower()]
            if not hit: break
            p = os.path.join(p, hit[0])
        else: return p, r
    raise ValueError('altmis_layer: no file %s' % rel)


def anchor(old): return re.compile(r'[ \t]*' + r'[ \t]*(?:\r?\n[ \t]*)+'.join(re.escape(l.strip()) for l in old.split('\n') if l.strip()) + r'(?=[ \t]*(?:--[^\n]*)?(?:\r?\n|$))')


def edit_lua(rel, t, pairs):
    nl = '\r\n' if '\r\n' in t else '\n'
    for old, new in pairs:
        hits = len(anchor(old).findall(t))
        if hits != 1: raise ValueError('altmis_layer: %s: "%s" stands %d times, wanted once' % (rel, old.strip().split('\n')[0], hits))
        t = anchor(old).sub(lambda m: new.strip('\n').replace('\n', nl), t)
    return t


def edit_scene(rel, t, ops):
    for name, was, y in ops:
        head, ents, tail = scn.blocks(t); at = [i for i, e in enumerate(ents) if e[0] == name]
        if len(at) != 1: raise ValueError('altmis_layer: %s: %d units named %s' % (rel, len(at), name))
        n, kind, b = ents[at[0]]; m = re.search(r'(?m)^([ \t]*localframe\s+(?:\S+\s+){13})(\S+)', b)
        if not m or abs(float(m[2]) - was) > 0.6: raise ValueError('altmis_layer: %s: %s stands at %s, wanted %s' % (rel, name, m and m[2], was))
        ents[at[0]] = (n, kind, b[:m.start(2)] + '%.6f' % y + b[m.end(2):]); t = head + ''.join(e[2] for e in ents) + tail
    return t


def files(ms): return {rel: (edit_lua if part == 'LUA' else edit_scene, e, n) for n, m in ms.items() for part in ('LUA', 'SCENE') for rel, e in getattr(m, part, {}).items()}


def lua_fault(text):
    import strike_targets
    vm = strike_targets.vm()
    if not vm: return 'no Lua VM'
    with tempfile.TemporaryDirectory(prefix='altmis_') as d:
        d = d.replace('\\', '/'); open(d + '/m.lua', 'wb').write(text.encode('latin-1')); open(d + '/r.lua', 'w').write('local f, e = loadfile("%s/m.lua")\nif not f then print("BAD " .. e) end\n' % d)
        r = subprocess.run([vm, d + '/r.lua'], capture_output=True, text=True, encoding='latin-1', timeout=60); o = r.stdout + r.stderr
    return o.strip() if r.returncode or 'BAD' in o else ''


def numbers(t): return {float(x) for x in re.findall(r'(?<![\w.])\d+(?:\.\d+)?(?![\w.])', re.sub(r'--[^\n]*|"[^"\n]*"', '', t)) if float(x) >= 100}


def height_faults(n, m, now):
    out = []; H = {float(k): v for k, v in m.HEIGHT.items()}; named = set(H) | {float(k) for k in getattr(m, 'OTHER', {})}
    for y, cls in H.items():
        if cls not in CEILING: out.append('H3 %s: no ceiling known for %s' % (n, cls))
        elif y > CEILING[cls] - 50: out.append('H3 %s: %s at %.0f m, its ceiling is %d' % (n, cls, y, CEILING[cls]))
    for rel, pairs in getattr(m, 'LUA', {}).items():
        for old, new in pairs:
            for v in sorted(numbers(new) - numbers(old) - named): out.append('H3 %s: %s brings in %g, which HEIGHT and OTHER do not name' % (n, rel, v))
    for rel, ops in getattr(m, 'SCENE', {}).items():
        _, ents, _ = scn.blocks(now[rel])
        for name, _, y in ops:
            b = next((e for e in ents if e[0] == name), None); cls = b and b[1] == 'PlaneSquadronGen' and scn.enum_of(b[2]); top = CEILING.get(cls or '', None)
            if y not in H and y not in named: out.append('H3 %s: %s at %g, which HEIGHT does not name' % (n, name, y))
            if cls and top is None and scn.prop(b[2], 'Type'): out.append('H3 %s: %s is a %s, no ceiling known' % (n, name, cls))
            if top and y > top - 50: out.append('H3 %s: %s (%s) at %.0f m, its ceiling is %d' % (n, name, cls, y, top))
    return out


def climb_faults(n, m):
    return ['H4 %s: %s needs %.0f s for %.0f m up, the way takes %.0f s (%s)' % (n, who, (y1 - y0) / up, y1 - y0, way / v, why)
            for who, way, v, y0, y1, up, why in getattr(m, 'ARRIVE', []) if (y1 - y0) / up > way / v]


def three_faults(n, m, now):
    return ['H7 %s: %s measures with luaGetDistance3D, the module has no THREED' % (n, rel) for rel in getattr(m, 'LUA', {})
            if re.search(r'(?<!Metric\()luaGetDistance3D\(', re.sub(r'--[^\n]*', '', now[rel])) and not getattr(m, 'THREED', '')]


def line_faults(rel, before, after, ops):
    a, b = before.split('\n'), after.split('\n'); diff = [i for i, (x, y) in enumerate(zip(a, b)) if x != y]
    if len(a) != len(b) or len(diff) != len(ops): return ['H1 %s: %d lines changed, %d planned' % (rel, len(diff) + abs(len(a) - len(b)), len(ops))]
    return ['H1 %s line %d: more than one number changed' % (rel, i + 1) for i in diff if sum(x != y for x, y in zip(a[i].split(), b[i].split())) != 1]


def scene_faults(rels, now, inputs, dirs):
    """what scene_validate.py calls FAIL with the layer and not without it"""
    import scene_validate as V
    if scene_faults.dirs != dirs: V.load(dirs[-1], dirs[:-1]); scene_faults.dirs = dirs
    data, out = V.DATA[0], []; keep = dict(data.over)
    try:
        for rel in rels:
            told = []
            for t in (inputs[rel], now[rel]): told.append({h[2:] for h in V.audit(rel, t, *V.DATA[:-1]) if h[0] == 'FAIL'})
            out += ['H5 %s: %s' % (rel, ' '.join(map(str, h))) for h in sorted(told[1] - told[0], key=str)]
    finally: data.over.clear(); data.over.update(keep)
    return out


scene_faults.dirs = None


def problems(ms, now, inputs, dirs, names=None, deep=True):
    out = []; F = files(ms)
    for rel, (f, e, n) in F.items():
        try: ok = now[rel] == f(rel, inputs[rel], e)
        except ValueError as x: ok = False; out.append('H1 %s' % x)
        if not ok: out.append('H1 %s: not the input with our edits' % rel)
        if f is edit_lua: bad = lua_fault(now[rel]); out += ['H2 %s: %s' % (rel, bad)] if bad else []
        else: out += line_faults(rel, inputs[rel], now[rel], e)
        if names is not None and rel.lower() not in names: out.append('H6 %s is not in files.tsv as %s' % (rel, LAYER))
    for n, m in ms.items():
        try: out += height_faults(n, m, now) + climb_faults(n, m) + three_faults(n, m, now)
        except (ValueError, TypeError) as x: out.append('H3 %s: %s' % (n, x))
    return out + (scene_faults([r for r in F if F[r][0] is edit_scene], now, inputs, dirs) if deep else [])


def report(ms, now, inputs, dirs, names, plant):
    bad = problems(ms, now, inputs, dirs, names); rc = 1 if bad else 0
    for b in bad: print('FAIL ' + b)
    print('altmis layer: %s (%d missions, %d files: %s)' % ('FAIL' if bad else 'PASS', len(ms), len(now), ' '.join(ms)))
    top = re.search(r'\["Ceiling"\]\s*=\s*([\d.]+)', rd(find(PG, dirs)[0]))
    if top and max(float(y) for m in ms.values() for y in m.HEIGHT) > float(top[1]): print('NOTE the data still has planeglobals Ceiling %s: planes sink above it unless the classes bring their own ceilings' % top[1])
    if plant and not rc:
        import types
        F = files(ms); lua = next(r for r in F if F[r][0] is edit_lua); sc = next(r for r in F if F[r][0] is edit_scene); op = F[sc][1][0]; one = ms[F[sc][2]]
        def but(m, **kw): c = types.SimpleNamespace(**{k: getattr(m, k) for k in dir(m) if not k.startswith('__')}); c.__dict__.update(kw); return c
        _, ents, _ = scn.blocks(now[sc]); b = next(e[2] for e in ents if e[0] == op[0]); high = b.replace('%.6f' % op[2], '9000.000000', 1)
        far = re.sub(r'(?m)^([ \t]*localframe\s+(?:\S+\s+){12})\S+', r'\g<1>990000.0', b, count=1)
        hot = re.sub(r'(?m)^[ \t]*Hidden = [^\n]*\n', '', far)
        cases = {'input_back': ('H1', ms, {lua: inputs[lua]}, names, False), 'open_function': ('H2', ms, {lua: now[lua] + '\nfunction x('}, names, False),
                 'second_number': ('H1', ms, {sc: now[sc].replace(b, far)}, names, False),
                 'above_ceiling': ('H3', {'X': but(one, HEIGHT={9000: 'FlyingFortress'})}, {}, None, False), 'unnamed_height': ('H3', {'X': but(one, HEIGHT={150: 'FlyingFortress'})}, {}, None, False),
                 'slow_climb': ('H4', {'X': but(one, ARRIVE=[('a Zero', 1000, 100, 0, 2000, 10, 'planted')])}, {}, None, False), 'off_the_map': ('H5', ms, {sc: now[sc].replace(b, hot)}, names, True)}
        far3 = next((n for n in ms if getattr(ms[n], 'THREED', '')), None)
        if far3: cases['three_dimensions'] = ('H7', {far3: but(ms[far3], THREED='')}, {}, None, False)
        if names is not None: cases['not_listed'] = ('H6', ms, {}, names - {lua.lower()}, False)
        for k, (tag, who, over, nm, deep) in cases.items():
            got = [g for g in problems(who, {**now, **over}, inputs, dirs, nm, deep) if g.startswith(tag)]; print('plant altmis %s: %s' % (k, 'caught: ' + got[0][:130] if got else 'MISSED')); rc |= not got
    return rc


def listed(): return {r['file'].lower() for r in csv.DictReader(open(os.path.join(STAGE, 'files.tsv'), encoding='utf-8'), delimiter='\t') if LAYER in (list(r.values())[1] or '').split('+')}


def changes(ms): return 'mission\twhat\thistory\n' + ''.join('%s\t%s\t%s\n' % (n, ' '.join(m.WHAT.split()), ' '.join(m.HISTORY.split())) for n, m in ms.items())


def apply():
    if listed(): sys.exit('altmis_layer: the overlay already has this layer')
    ms = missions(); F = files(ms); made = {rel: f(rel, rd(find(rel, (OUT, GAME))[0]), e) for rel, (f, e, _) in F.items()}           # all or nothing
    p = os.path.join(STAGE, 'files.tsv'); lines = open(p, encoding='utf-8', newline='').read().split('\n')
    for rel, new in made.items():
        src, root = find(rel, (OUT, GAME)); at = os.path.relpath(src, root).replace('\\', '/'); wr(os.path.join(INPUT, rel), rd(src))
        if root != OUT: wr(os.path.join(BEFORE, at), rd(src))
        wr(os.path.join(OUT, at), new)
        for i, l in enumerate(lines):
            c = l.rstrip('\r').split('\t')
            if c[0].lower() == rel.lower(): c[1] += '+' + LAYER; lines[i] = '\t'.join(c) + ('\r' if l.endswith('\r') else ''); break
        else: lines.insert(len(lines) - 1 if lines[-1] == '' else len(lines), '\t'.join((at, LAYER, 'True')))
    open(p, 'w', encoding='utf-8', newline='').write('\n'.join(lines)); open(os.path.join(STAGE, TSV), 'w', encoding='utf-8').write(changes(ms)); print('layer altmis: %d files, %s' % (len(made), ' '.join(ms)))


def run_checks(plant):
    ms = missions(); F = files(ms); return report(ms, {r: rd(find(r, (OUT, GAME))[0]) for r in F}, {r: rd(os.path.join(INPUT, r)) for r in F}, (OUT, GAME), listed(), plant)


if __name__ == '__main__':
    a = sys.argv[1:]
    if a[:1] in (['stage'], ['check']):
        plant = '--plant' in a; a = [x for x in a if x != '--plant']; only = None
        if '--only' in a: i = a.index('--only'); only = a[i + 1].split(','); del a[i:i + 2]
        dst, dirs = a[1], a[2:]; ms = missions(only); F = files(ms); inputs = {r: rd(find(r, dirs)[0]) for r in F}
        if a[0] == 'stage':
            made = {rel: f(rel, inputs[rel], e) for rel, (f, e, _) in F.items()}
            for rel, t in made.items(): src, root = find(rel, dirs); at = os.path.relpath(src, root).replace('\\', '/'); wr(os.path.join(dst, at), t); print('written %s' % at)
        sys.exit(report(ms, {r: rd(find(r, [dst])[0]) for r in F}, inputs, tuple([dst] + dirs), None, plant))
    if '--check' not in a: apply()
    sys.exit(run_checks('--plant' in a))
