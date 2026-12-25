"""ijnwin_layer.py - layer "ijnwin" of scale_release_stage (24.12, NG2 F-balance): Japanese missions the balance report flags get historical support, so
that they can be won. STAGED only: no install. Owner rule: history first; the enemy is not made weaker than history.
One module per mission, tools/balance/edits/<ID>.py, with HISTORY (what was there, sources), WHAT (one line), and
  LUA   = {script file: [(lines that stand there once, the lines that take their place)]}      blank lines and indents between lines do not matter
  SCENE = {scene file: [op ..]}      ops, each with its reason as the last item:
          ('clone', source, new name, x, z, {property: value}, why)   copy of a ship of the scene; the value is written as in the scene ('E ShipClasses : Kuma ',
                                     'B true '); None takes the property out; 'heading': degrees (0 = +z north, 90 = +x east), default as the source; 'follow': name
          ('move', name, x, z, [heading,] why)     a new start; ('set', name, property, value, why)   one property the block has once
Run after nightbal, sweepdata, scenefix and mislogic (IJN11 needs mislogic's text; the last step that writes a mission script or scene, before loctext), or alone:
  python -B ijnwin_layer.py stage OUT [--only ID,ID] OVERLAY .. GAME     only the changed files go into OUT; the first overlay wins
  python -B ijnwin_layer.py check OUT [--only ID,ID] OVERLAY .. GAME [--plant]
  BSP_STAGE_OUT=<dir> python -B ijnwin_layer.py [--check] [--plant]
Checks: J1 the files are the input with exactly our edits; J2 every clone / Type is a ship class of the game (global.enums + VehicleClass row), names are
unique; J3 new and moved ships float (6 m of water, submarines 20 m at the start), inside the border, 150 m clear of others; J4 the scripts parse in the
game's Lua; J5 every new unit has a place in the script or follows the player's fleet (GuiName), J6 files.tsv;
J7 every class an added SpawnNew asks for has its PrepareClass in the script (without it SpawnNew fails and is tried again for ever); J8 the script does not
read unit.TorpedoStock (always nil in this engine, so 'out of torpedoes' never came): GetProperty(unit, "TorpedoStock"); J9 no script sets a
flag and leaves at once because that flag is set (two layers had each guarded the end of CHG09: out of torpedoes, the mission never ended). Plants for each."""
import csv, glob, importlib.util, math, os, re, subprocess, sys, tempfile

HERE = os.path.dirname(os.path.abspath(__file__)); STAGE = os.environ.get('BSP_STAGE_OUT') or HERE
GAME = os.environ.get('BSP_GAME') or r'C:\BSP\BSP_Source\out\game'
OUT, BEFORE, INPUT = (os.path.join(STAGE, d) for d in ('overlay', 'before', 'ijnwin_input')); LAYER = 'ijnwin'; TSV = 'ijnwin_changes.tsv'
REPO = next((r for r in (os.environ.get('BSP_IJNWIN_REPO'), os.path.dirname(os.path.dirname(HERE)), os.environ.get('BSP_REPO'), r'C:\BSP\w\ng2_balance')
             if r and os.path.isdir(os.path.join(r, 'tools', 'balance', 'edits'))), None)
if not REPO: sys.exit('ijnwin_layer: no tools/balance/edits')
WORLD = os.environ.get('BSP_WORLD') or r'C:\BSP\Battlestation Pacifics\MOD\docs\proposals\scale_ranges\world'
VC = 'scripts/datatables/autoload/vehicleclasses.lua'
# at the END of the path: tools/newmis has a layer.py too, and in front it became the 'layer' of missionkit (tools/loc) when build_release.py loads all steps in one process (25.12)
sys.path += [os.path.join(REPO, 'tools', 'newmis'), os.path.join(REPO, 'tools', 'checks'), WORLD]
import scn


def missions(only=None):
    out = {}
    for p in sorted(glob.glob(os.path.join(REPO, 'tools', 'balance', 'edits', '*.py'))):
        n = os.path.basename(p)[:-3]
        if n.startswith('_') or only and n not in only: continue
        s = importlib.util.spec_from_file_location('ijnwin_' + n, p); m = importlib.util.module_from_spec(s); s.loader.exec_module(m); out[n] = m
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
    raise ValueError('ijnwin_layer: no file %s' % rel)


def anchor(old): return re.compile(r'[ \t]*' + r'[ \t]*(?:\r?\n[ \t]*)+'.join(re.escape(l.strip()) for l in old.split('\n') if l.strip()) + r'(?=[ \t]*(?:--[^\n]*)?(?:\r?\n|$))')


def edit_lua(rel, t, pairs):
    nl = '\r\n' if '\r\n' in t else '\n'
    for old, new in pairs:
        hits = len(anchor(old).findall(t))
        if hits != 1: raise ValueError('ijnwin_layer: %s: "%s" stands %d times, wanted once' % (rel, old.strip().split('\n')[0], hits))
        t = anchor(old).sub(lambda m: new.strip('\n').replace('\n', nl), t)
    return t


def place(block, x, z, heading=None):
    f = scn.frame(block); m = re.search(r'(localframe\s+)([^;]*);', block)
    f = list(f)
    if heading is not None:
        a = math.radians(heading); f[:12] = [math.cos(a), 0, -math.sin(a), 0, 0, 1, 0, 0, math.sin(a), 0, math.cos(a), 0]
    f[12], f[14] = x, z
    return block[:m.start(2)] + ' '.join('%.6g' % v if i not in (12, 14) else '%.2f' % v for i, v in enumerate(f)) + ' ' + block[m.end(2):]


def set_prop(block, key, value, must=True):
    rx = re.compile(r'(?m)^([ \t]*%s = )[^\n]*?;([ \t]*\r?)$' % re.escape(key)); n = len(rx.findall(block))
    if value is None: return re.sub(r'(?m)^[ \t]*%s = [^\n]*;[ \t]*\r?\n' % re.escape(key), '', block)
    if n == 1: return rx.sub(lambda m: m[1] + value.strip() + ' ;' + m[2], block)
    if n or must: raise ValueError('ijnwin_layer: property %s stands %d times' % (key, n))
    m = re.search(r'(?m)^([ \t]*)properties[^\n]*\{[ \t]*(\r?\n)', block); return block[:m.end()] + m[1] + '  ' + key + ' = ' + value.strip() + ' ;' + m[2] + block[m.end():]


def edit_scene(rel, t, ops):
    for op in ops:
        head, ents, tail = scn.blocks(t); name = op[1]; at = [i for i, e in enumerate(ents) if e[0] == name]
        if len(at) != 1: raise ValueError('ijnwin_layer: %s: %d units named %s' % (rel, len(at), name))
        i = at[0]; b = ents[i][2]
        if op[0] == 'move': b = place(b, op[2], op[3], op[4] if len(op) == 6 else None); ents[i] = (name, ents[i][1], b)
        elif op[0] == 'set': b = set_prop(b, op[2], op[3]); ents[i] = (name, ents[i][1], b)
        elif op[0] == 'clone':
            _, _, new, x, z, props, _ = op; props = dict(props)
            if any(e[0].lower() == new.lower() for e in ents): raise ValueError('ijnwin_layer: %s: %s is there already' % (rel, new))
            b = place(re.sub(r'^entity "[^"]*"', lambda m: 'entity "%s"' % new, b), x, z, props.pop('heading', None)); follow = props.pop('follow', None)
            b = re.sub(r'(?ms)^[ \t]*"Command"[ \t]*\{.*?^[ \t]*\}[ \t]*\r?\n', '', b); b = set_prop(b, 'SceneGroupNum', None)
            for k, v in props.items(): b = set_prop(b, k, v, False)
            if follow:
                m = re.search(r'(?m)^([ \t]*)properties[^\n]*\{[ \t]*(\r?\n)', b); n = m[2]; s = m[1] + '  '
                b = b[:m.end()] + s + '"Command" {' + n + s + '  Command = E CommandType : Follow  ;' + n + s + '  CommandTarget = R "%s" ;' % follow + n + s + '}' + n + b[m.end():]
            ents.insert(i + 1, (new, ents[i][1], b))
        else: raise ValueError('ijnwin_layer: unknown op %s' % op[0])
        t = head + ''.join(e[2] for e in ents) + tail
    return t


def files(ms): return {rel: (edit_lua if part == 'LUA' else edit_scene, e, n) for n, m in ms.items() for part in ('LUA', 'SCENE') for rel, e in getattr(m, part, {}).items()}


def lua_fault(text):
    import strike_targets
    vm = strike_targets.vm()
    if not vm: return 'no Lua VM'
    with tempfile.TemporaryDirectory(prefix='ijnwin_') as d:
        d = d.replace('\\', '/'); open(d + '/m.lua', 'wb').write(text.encode('latin-1')); open(d + '/r.lua', 'w').write('local f, e = loadfile("%s/m.lua")\nif not f then print("BAD " .. e) end\n' % d)
        r = subprocess.run([vm, d + '/r.lua'], capture_output=True, text=True, encoding='latin-1', timeout=60); o = r.stdout + r.stderr
    return o.strip() if r.returncode or 'BAD' in o else ''


def spawn_faults(rel, text, pairs):
    code = re.sub(r'--\[\[.*?\]\]|--[^\n]*', '', text, flags=re.S); ready = set(re.findall(r'PrepareClass\(\s*(\d+)\s*\)', code)); out = []
    for _, new in pairs:
        if '["Type"]' not in new: continue
        for line in re.findall(r'\["Type"\]\s*=\s*([^\n]*)', re.sub(r'--[^\n]*', '', new)):
            loop = re.search(r'for\s+\w+\s*,\s*%s\s+in\s+ipairs\(\{([^{}]*)\}\)' % re.escape(line.strip(' ,\t\r')), new)           # ["Type"] = class: the classes of the loop around it
            if loop: line = loop[1]
            for c in re.findall(r'(?<![<>=] )(?<![\w.\[])\b(\d+)\b', re.sub(r'\([^()]*\)', '', line)):
                if c not in ready: out.append('J7 %s: class %s is spawned without PrepareClass(%s)' % (rel, c, c))
    n = len(re.findall(r'(?<!["\w])\w[\w.\[\]]*\.TorpedoStock\b', code))
    return out + (['J8 %s: reads .TorpedoStock %d times: always nil, use GetProperty' % (rel, n)] if n else [])


def dead_guards(rel, text):
    """a flag set to true, and the next statement leaves the function when it is true: what follows never runs"""
    code = re.sub(r'--\[\[.*?\]\]|--[^\n]*', '', text, flags=re.S)
    hits = re.finditer(r'(?<![\w.])((?:Mission|this)\.\w+)[ \t]*=[ \t]*true\s+if\s+([^\n]*?)\s+then\s+return\b', code)
    return ['J9 %s: %s is set and the next line leaves because of it' % (rel, m[1]) for m in hits if m[1] in re.split(r'\s+or\s+', m[2].strip(' ()'))]


def scene_faults(rel, path, text, ops, lua, enums, classes):
    import wlib
    out = []; new = {op[2]: op for op in ops if op[0] == 'clone'}; moved = {op[1] for op in ops if op[0] == 'move'}; _, ents, _ = scn.blocks(text)
    names = [e[0].lower() for e in ents]; wd = None; ships = [(n, k, b, scn.frame(b)) for n, k, b in ents if k.endswith('Gen') and scn.frame(b) and 'ShipClasses' in b]
    lim = [float(re.search(r'BorderSize%s = F ([\d.]+)' % a, text)[1]) / 2 for a in 'XY']
    for n in new:
        if names.count(n.lower()) != 1: out.append('J2 %s: name %s %d times' % (rel, n, names.count(n.lower())))
    for n, k, b, f in ships:
        if n not in new and n not in moved: continue
        cls = scn.enum_of(b); num = enums.get(cls)
        if num is None or num not in classes: out.append('J2 %s: %s has class %s, not in the game' % (rel, n, cls))
        wd = wd or wlib.World(wlib.parse_scene(path, text)); need = -20 if 'Submarine' in k or 'SS' == k else -6
        for d in (-90, 0, 90):
            h = float(wd.height([f[12] + f[8] * d], [f[14] + f[10] * d])[0])
            if h > need: out.append('J3 %s: %s stands where the ground is at %.0f m' % (rel, n, h)); break
        if abs(f[12]) > lim[0] - 200 or abs(f[14]) > lim[1] - 200: out.append('J3 %s: %s outside the border' % (rel, n))
        for n2, k2, b2, f2 in ships:
            if n2 != n and math.hypot(f[12] - f2[12], f[14] - f2[14]) < 150: out.append('J3 %s: %s and %s closer than 150 m' % (rel, n, n2)); break
        if n in new and '"%s"' % n not in lua and not new[n][5].get('follow'): out.append('J5 %s: %s is in no script and follows nobody' % (rel, n))
    return out


def tables(dirs):
    enum = rd(find('universe/library/global.enums', dirs)[0]); a = enum.index('enum ShipClasses'); enum = enum[a:enum.index('}', a)]
    ids = {k.strip().strip('"').strip(): int(v) for k, v in re.findall(r'(?m)^\s*([^=\n]+?)\s*=\s*(\d+)', enum)}
    return ids, {int(x) for x in re.findall(r'(?m)^\s*VehicleClass\[\s*(\d+)\s*\]\s*=', rd(find(VC, dirs)[0]))}


def problems(ms, now, inputs, dirs, names=None):
    out = []; F = files(ms); enums, classes = tables(dirs)
    for rel, (f, e, n) in F.items():
        try: ok = now[rel] == f(rel, inputs[rel], e)
        except ValueError as x: ok = False; out.append('J1 %s' % x)
        if not ok: out.append('J1 %s: not the input with our edits' % rel)
        if f is edit_lua: bad = lua_fault(now[rel]); out += (['J4 %s: %s' % (rel, bad)] if bad else []) + spawn_faults(rel, now[rel], e) + dead_guards(rel, now[rel])
        else: out += scene_faults(rel, find(rel, dirs)[0], now[rel], e, ''.join(now[r] for r in getattr(ms[n], 'LUA', {})), enums, classes)
        if names is not None and rel.lower() not in names: out.append('J6 %s is not in files.tsv as %s' % (rel, LAYER))
    return out


def report(ms, now, inputs, dirs, names, plant):
    bad = problems(ms, now, inputs, dirs, names); rc = 1 if bad else 0
    for b in bad: print('FAIL ' + b)
    print('ijnwin layer: %s (%d missions, %d files: %s)' % ('FAIL' if bad else 'PASS', len(ms), len(now), ' '.join(ms)))
    if plant and not rc:
        F = files(ms); lua = next(r for r in F if F[r][0] is edit_lua); cl = next(((r, op) for r in F if F[r][0] is edit_scene for op in F[r][1] if op[0] == 'clone'), None)
        cases = {'input_back': ('J1', {lua: inputs[lua]}, names), 'open_function': ('J4', {lua: now[lua] + '\nfunction x('}, names)}
        sp = next((r for r in F if F[r][0] is edit_lua and any('["Type"]' in new and 'PrepareClass(' in ''.join(n for _, n in F[r][1]) for _, new in F[r][1])), None)
        if sp: cases['not_prepared'] = ('J7', {sp: re.sub(r'PrepareClass\(\d+\)([^\n]*ijnwin)', r'\1', now[sp], count=1)}, names)
        cases['torpedo_stock'] = ('J8', {lua: now[lua] + '\nif Mission.PlayerSub.TorpedoStock == 0 then end\n'}, names)
        cases['guard_twice'] = ('J9', {lua: now[lua] + '\nfunction luaPlant()\n\tMission.GameOver = true\n\tif Mission.GameOver or Mission.Enterprise.Dead then\n\t\treturn\n\tend\nend\n'}, names)
        if cl:
            r, op = cl; _, ents, _ = scn.blocks(now[r]); b = next(e[2] for e in ents if e[0] == op[2]); other = next(scn.frame(e[2]) for e in ents if e[0] == op[1])
            cases['unknown_class'] = ('J2', {r: now[r].replace(b, set_prop(b, 'Type', 'E ShipClasses : Kuma1938'))}, names)
            cases['on_top'] = ('J3', {r: now[r].replace(b, place(b, other[12] + 20, other[14]))}, names)
            cases['twice'] = ('J2', {r: now[r].replace(b, b + b)}, names)
        if names is not None: cases['not_listed'] = ('J6', {}, names - {lua.lower()})
        for k, (tag, over, nm) in cases.items():
            got = [g for g in problems(ms, {**now, **over}, inputs, dirs, nm) if g.startswith(tag)]; print('plant ijnwin %s: %s' % (k, 'caught: ' + got[0][:120] if got else 'MISSED')); rc |= not got
    return rc


def listed(): return {r['file'].lower() for r in csv.DictReader(open(os.path.join(STAGE, 'files.tsv'), encoding='utf-8'), delimiter='\t') if LAYER in (list(r.values())[1] or '').split('+')}


def changes(ms): return 'mission\twhat\thistory\n' + ''.join('%s\t%s\t%s\n' % (n, ' '.join(m.WHAT.split()), ' '.join(m.HISTORY.split())) for n, m in ms.items())


def apply():
    if listed(): sys.exit('ijnwin_layer: the overlay already has this layer')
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
    open(p, 'w', encoding='utf-8', newline='').write('\n'.join(lines)); open(os.path.join(STAGE, TSV), 'w', encoding='utf-8').write(changes(ms)); print('layer ijnwin: %d files, %s' % (len(made), ' '.join(ms)))


def run_checks(plant):
    ms = missions(); F = files(ms); return report(ms, {r: rd(find(r, (OUT, GAME))[0]) for r in F}, {r: rd(os.path.join(INPUT, r)) for r in F}, (OUT, GAME), listed(), plant)


if __name__ == '__main__':
    a = sys.argv[1:]
    if a[:1] in (['stage'], ['check']):
        plant = '--plant' in a; a = [x for x in a if x != '--plant']; only = None
        if '--only' in a: i = a.index('--only'); only = a[i + 1].split(','); del a[i:i + 2]
        dst, dirs = a[1], a[2:]; ms = missions(only); F = files(ms); inputs = {r: rd(find(r, dirs)[0]) for r in F}
        if a[0] == 'stage':
            for rel, (f, e, _) in F.items(): src, root = find(rel, dirs); at = os.path.relpath(src, root).replace('\\', '/'); wr(os.path.join(dst, at), f(rel, inputs[rel], e)); print('written %s' % at)
        sys.exit(report(ms, {r: rd(find(r, [dst])[0]) for r in F}, inputs, [dst] + dirs, None, plant))
    if '--check' not in a: apply()
    sys.exit(run_checks('--plant' in a))
