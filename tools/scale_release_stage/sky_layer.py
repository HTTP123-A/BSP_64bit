r"""sky_layer.py - layer "sky" of scale_release_stage (25.12, job ng2_sky): the missions of tools/sky/sky_missions.tsv get one of our three overcast skies. STAGED only: no install.
For each line of the table the scene is taken as the earlier layers left it, and ONLY these keys of its header change: what skylib.scene_values(step, HorizontalAngle of that
scene) names (light, fog colours, cloud light, Skybox, SkyboxLuminance, SkyboxRotate = HorizontalAngle - 180, Sun, ReflCubemap, the colour table of g_PostProcess) and LinFogDistStart / LinFogDistEnd of the table.
Every other byte stays. A key that is missing is added at the end of its block. A scene with g_Environment twice (usn_sibuyan) gets the same values in both; the game keeps the last.
If an earlier layer has set other fog distances than the table's fog_today, that layer's distances stay.
With the scenes go the three skies (models/textures/hdr_sky_20x_a/b/c.dds) and one pair of reflection cubes for each (step, angle) (effects/hdr_rcs_ng2_20x_<angle>*.dds).

  python -B sky_layer.py stage  OUT OVERLAY .. GAME [--textures DIR] [--jobs N]     writes scenes, skies, cubes into OUT (a layer over the overlays; the first folder wins)
  python -B sky_layer.py check  OUT OVERLAY .. GAME [--textures DIR]                the same folders as stage: every rule below; exit 1 if one is broken
  python -B sky_layer.py plants OUT OVERLAY .. GAME [--textures DIR]                one planted fault for each rule, all must be caught
  BSP_STAGE_OUT=<dir> python -B sky_layer.py [--check] [--plant]                    as a step of build_release.py: works in <dir>/overlay, keeps its input in <dir>/sky_input
Run after the last layer that writes a scene (scenefix). DIR: the folder that holds models/textures/hdr_sky_20x_*.dds (env BSP_SKY_TEXTURES, default D:/BSP_work/ng2_sky/sky/overlay).
BSP_DATA = data with models/sky/skybox.mmod (default the assets folder). Making a pair of cubes takes 5 to 20 s: finished ones are kept in BSP_SKY_CACHE (default <temp>/bsp_sky_cubes), in
a folder named after skylib.py and the textures they come from.
Rules: S1 the scene is there and is the one its mission loads  S2 only the allowed keys differ, and they have the values of the sky  S3 every sky, cube and ocean cube is in the layer
or the game and is the one made from this sky; a sky carries the renderer's mark (sky_mark.py), without which no drift and no light through clouds  S4 fog: end >= 85 % of before, and >= 10 km unless it was less before; the share of fog nowhere more than 0.01 above before (first flight: far islands gone)
S5 the sun stays: HorizontalAngle and VerticalAngle as before, SkyboxRotate = HorizontalAngle - 180, cube of the same angle  S6 braces balanced, as many entities as before
S7 the file is what staging makes again, byte for byte, also from the staged file  S8 no mission of CLEAR has an overcast sky, no scene outside the table was written
S9 the mission stays a day mission: horizon >= 0.18 (day_clock.h takes a scene without a sun and with a horizon under 0.15 for midnight), and it was a day mission before"""
import concurrent.futures, csv, functools, hashlib, os, re, struct, sys, tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
STAGE = os.environ.get('BSP_STAGE_OUT') or HERE
GAME = os.environ.get('BSP_GAME') or r'C:\BSP\BSP_Source\out\game'
OUT, BEFORE, INPUT = (os.path.join(STAGE, d) for d in ('overlay', 'before', 'sky_input'))
LAYER, TREE = 'sky', 'scripts/datatables/missiontree.lua'
ROOTS = ('g_Environment', 'g_Weather', 'g_PostProcess'); TABLE = ('g_PostProcess', 'Colorize', 'TextureName')
FOG = tuple(('g_Weather', 'Fog', 'LinFogDist' + k) for k in ('Start', 'End')); ANGLE = ('g_Environment', 'Lights', 'Angles')
# battles that were fought, or are remembered, under a clear or half clear sky
CLEAR = {'Pearl Harbor': 'IJN01 BSM01 USNRM01 IJN28 IJN29 IJN30', 'Force Z': 'IJN02 JM02 LOMP01 CHG06', 'Midway': 'BSM10 BSM11 IJN15 USN05 LOMP03 USNMD JM07 ESMP02', 'Tarawa': 'IJN21 PRCP03',
         'Truk': 'USN13', 'Philippine Sea': 'USN14 ESMP05', 'Cape Engano': 'USN17 ESMP08 PRCP06 IJN38', 'Iwo Jima': 'USN18 USNIJ', 'Okinawa landing': 'USN19', 'River Plate': 'WW2RPLT WW2RPLS'}


def repo():
    for r in (os.environ.get('BSP_SKY_REPO'), os.path.dirname(os.path.dirname(HERE)), os.environ.get('BSP_REPO')):
        if r and os.path.isfile(os.path.join(r, 'tools', 'sky', 'skylib.py')): return r
    sys.exit('sky_layer: no tools/sky/skylib.py')
SKY = os.path.join(repo(), 'tools', 'sky')
TEXTURES = os.environ.get('BSP_SKY_TEXTURES', 'D:/BSP_work/ng2_sky/sky/overlay'); JOBS = 1     # --jobs N; a job takes about 1 GB


@functools.lru_cache(1)
def lib():
    os.environ['BSP_SKY'] = os.path.join(TEXTURES, 'models', 'textures')
    if SKY not in sys.path: sys.path.insert(0, SKY)
    import skylib
    return skylib
def table():
    lines = [l for l in open(os.path.join(SKY, 'sky_missions.tsv'), encoding='utf-8').read().split('\n') if l and l[0] != '#']
    return list(csv.DictReader(lines, delimiter='\t', quoting=csv.QUOTE_NONE))
def rd(p):
    with open(p, 'rb') as f: return f.read().decode('latin-1')
def wr(p, t):
    os.makedirs(os.path.dirname(p), exist_ok=True)
    with open(p, 'wb') as f: f.write(t if isinstance(t, bytes) else t.encode('latin-1'))


def find(rel, dirs):
    """(folder, the file's own spelling) of the first folder that has it; the letters' case does not matter"""
    for base in dirs:
        cur = []
        for part in rel.split('/'):
            d = os.path.join(base, *cur)
            if os.path.exists(os.path.join(d, part)) and os.name != 'nt': cur.append(part); continue
            hit = [x for x in os.listdir(d) if x.lower() == part.lower()] if os.path.isdir(d) else []
            if not hit: break
            cur.append(hit[0])
        else: return base, '/'.join(cur)
    raise FileNotFoundError(rel)


# ---- the header of a scene
OPEN, KEY = re.compile(r'^(\s*)"?([^"={}]*?)"?\s*\{\s*$'), re.compile(r'^(\s*)"?([^"={}]+?)"? = (\w) (.*?) ;(\s*)$')
def header(t):
    """(the lines before the first entity, the rest as it is)"""
    m = re.search(r'(?m)^entity ', t); at = m.start() if m else len(t); return t[:at].split('\n'), t[at:]
def walk(lines):
    """(number, path from g_Environment / g_Weather, 'open' / 'close' / 'key', match) of every line inside these two blocks"""
    stack = []
    for i, l in enumerate(lines):
        s = l.strip(); inside = next((stack[k:] for k, n in enumerate(stack) if n in ROOTS), [])
        o = OPEN.match(l)
        if o:
            stack.append(o[2])
            if inside or o[2] in ROOTS: yield i, tuple(inside) + (o[2],), 'open', o
        elif s == '}':
            if inside: yield i, tuple(inside), 'close', None
            if stack: stack.pop()
        elif inside and s:
            k = KEY.match(l)
            if not k: raise ValueError('sky_layer: line %d of the header is no key: %r' % (i + 1, l))
            yield i, tuple(inside) + (k[2],), 'key', k
        else: stack += [''] * (l.count('{') - l.count('}'))
def keys(t):
    """{path: value as text}; a path that is there twice keeps the last, as the game does"""
    return {p: m[4] for _, p, kind, m in walk(header(t)[0]) if kind == 'key'}
def num(k, path): return float(k[path])
def horizon(k):
    c = [num(k, ('g_Weather', 'Fog', 'FogColor', x)) for x in 'RGBL']; return (.2126 * c[0] + .7152 * c[1] + .0722 * c[2]) * c[3]
def night(k): return not k.get(('g_Environment', 'Sun'), '""').strip('"') and horizon(k) < .15
def written(v, letter=None):
    if isinstance(v, bool): return 'B ' + ('true' if v else 'false')
    if isinstance(v, str): return 'S "%s"' % v
    return 'I %d' % round(v) if letter == 'I' else 'F %.4f' % v


@functools.lru_cache(64)
def look(step, h): return lib().scene_values(step, h)
def values(row, k):
    """({path: value} for this scene, a note or ''); k = its keys"""
    out = dict(look(row['step'], num(k, ANGLE + ('HorizontalAngle',)))); found = [num(k, p) for p in FOG]; today, new = ([float(x) for x in row[c].split()] for c in ('fog_today', 'fog'))
    ours = found in (today, new); out.update(zip(FOG, new if ours else found))
    if any(p[0] not in ROOTS for p in out): raise ValueError('sky_layer: skylib names a key outside of %s' % (ROOTS,))
    return out, '' if ours else 'an earlier layer has set the fog %g .. %g: it stays' % tuple(found)


def edit(t, want):
    """the scene with these values; everything else stays as it is"""
    lines, rest = header(t); out, seen, at, roots = [], set(), {}, set(); end = '\r' if lines[0].endswith('\r') else ''
    for i, path, kind, m in walk(lines): at[i] = (path, kind, m)
    def missing(path, pad):
        """the lines for what this block should hold and does not"""
        new = [pad + '%s = %s ;' % (p[-1], written(v)) + end for p, v in want.items() if p[:-1] == path and p not in seen]
        for child in dict.fromkeys(p[len(path)] for p in want if len(p) > len(path) + 1 and p[:len(path)] == path):
            if path + (child,) not in seen: new += [pad + '"%s" {' % child + end] + missing(path + (child,), pad + '  ') + [pad + '}' + end]
        return new
    for i, l in enumerate(lines):
        path, kind, m = at.get(i, ((), '', None))
        if kind == 'open':
            if len(path) == 1: seen -= {p for p in seen if p[0] == path[0]}; roots.add(path[0])                    # a second g_Environment starts anew
            seen.add(path)
        if kind == 'key' and path in want:
            seen.add(path); new = written(want[path], m[3]).split(' ', 1)[1]
            if m[4] != new: l = l[:m.start(4)] + new + l[m.end(4):]
        if kind == 'close': out += missing(path, re.match(r'\s*', l)[0] + '  ')
        out.append(l)
    if roots != set(ROOTS): raise ValueError('sky_layer: the scene has no %s' % ' / '.join(set(ROOTS) - roots))
    return '\n'.join(out) + rest


# ---- skies and cubes
def md5(*parts): return hashlib.md5(b''.join(p if isinstance(p, bytes) else open(p, 'rb').read() for p in parts)).hexdigest()
def sky_files(step): return ['models/textures/hdr_%s_%s.dds' % (lib().STEPS[step], c) for c in 'abc']
def cube_files(step, h): n = 'effects/hdr_' + lib().cube_name(step, h).lower(); return [n + '.dds', n + '_ocean.dds']
def cache(step):
    base = os.environ.get('BSP_SKY_CACHE') or os.path.join(tempfile.gettempdir(), 'bsp_sky_cubes')
    return os.path.join(base, md5(os.path.join(SKY, 'skylib.py'), *[os.path.join(TEXTURES, f) for f in sky_files(step)])[:16])
def one_cube(job):
    global TEXTURES
    step, h, TEXTURES, d = job; tmp = os.path.join(d, 'part_%s_%d' % (step, os.getpid())); lib().make_cube(step, h, tmp)
    for f in os.listdir(tmp): os.replace(os.path.join(tmp, f), os.path.join(d, f))
    os.rmdir(tmp)
def cubes(pairs):
    """{file: where the finished cube lies}; the ones that are not there yet are made"""
    out, jobs = {}, []
    for step, h in pairs:
        d = cache(step); mine = {f: os.path.join(d, os.path.basename(f)) for f in cube_files(step, h)}; out.update(mine)
        if not all(os.path.isfile(p) for p in mine.values()): os.makedirs(d, exist_ok=True); jobs.append((step, h, TEXTURES, d))
    if jobs:
        print('sky: making %d pairs of cubes' % len(jobs), flush=True); os.environ.setdefault('OPENBLAS_NUM_THREADS', '4')      # else every worker takes memory for every core
        with concurrent.futures.ProcessPoolExecutor(min(JOBS, len(jobs))) as ex: list(ex.map(one_cube, jobs))
    return out


# ---- staging
def plan(dirs):
    """[(row, folder, spelling, text before, text after, note)]; everything is tried before anything is written"""
    todo = []
    for row in table():
        base, at = find(row['scene'], dirs); src = rd(os.path.join(base, at)); want, note = values(row, keys(src)); todo.append((row, base, at, src, edit(src, want), note))
    return todo
def pairs_of(texts): return sorted({(row['step'], round(num(keys(t), ANGLE + ('HorizontalAngle',))) % 360) for row, t in texts})
def pictures(pairs):
    """{file in the layer: its bytes' place}"""
    out = {f: os.path.join(TEXTURES, f) for step in sorted({s for s, _ in pairs}) for f in sky_files(step)}
    gone = [p for p in out.values() if not os.path.isfile(p)]
    if gone: sys.exit('sky_layer: no %s (tools/sky/make_sky.py makes it; --textures names the folder)' % gone[0])
    for f, p in out.items():
        with open(p, 'rb') as h: why = unmarked(h.read(), f)
        if why: sys.exit('sky_layer: %s: %s' % (p, why))
    return {**out, **cubes(pairs)}
def stage(out, dirs):
    todo = plan(dirs); pics = pictures(pairs_of([(r, s) for r, _, _, s, _, _ in todo]))
    for row, _, at, _, new, note in todo:
        wr(os.path.join(out, at), new)
        if note: print('NOTE %s: %s' % (at, note))
    for f, src in pics.items():
        with open(src, 'rb') as h: wr(os.path.join(out, f), h.read())
    print('sky: %d scenes, %d pictures -> %s' % (len(todo), len(pics), out)); return 0


# ---- checks
def tree(dirs):
    """{mission id: the scene it loads, lower case}"""
    t = rd(os.path.join(*find(TREE, dirs))); t = re.sub(r'(?m)--(?!\[\[)[^"\n]*$', '', re.sub(r'--\[\[.*?\]\]', '', t, flags=re.S)); out = {}
    for part in re.split(r'\["id"\]\s*=\s*', t)[1:]:
        i = re.match(r'"?([^",\s]+)', part); s = re.search(r'\["sceneFile"\]\s*=\s*(sceneFilePath\s*\.\.\s*)?"([^"]+)"', part)
        if i and s: out.setdefault(i[1], (('universe/scenes/missions/' if s[1] else '') + s[2].strip()).lower())
    return out
def share(a, b, d): return max(0., min(1., (d - a) / (b - a))) if b > a else 1.
def bare(t, allowed):
    """the scene without the lines a sky may change (and without the blocks that hold nothing else)"""
    lines, rest = header(t); rows = list(walk(lines)); other = {p[:n] for _, p, kind, _ in rows if kind == 'key' and p not in allowed for n in range(len(p))}      # blocks with a key of somebody else
    mine = {p[:n] for p in allowed for n in range(2, len(p))} - other; drop = {i for i, p, kind, _ in rows if p in (allowed if kind == 'key' else mine)}; return '\n'.join(l for i, l in enumerate(lines) if i not in drop) + rest
def picture_fault(b, cube):
    if b[:4] != b'DDS ': return 'no DDS file'
    h, w = struct.unpack('<2I', b[12:20]); want = 128 + (6 * 8 * sum((128 >> i) ** 2 for i in range(8)) if cube else w * h * 4)
    return '' if len(b) == want else '%d bytes, wanted %d' % (len(b), want)


def unmarked(b, f):
    """'' when the sky picture f carries the mark of its step and face"""
    d = os.path.join(repo(), 'src', 'x64', 'clean', 'tests', 'sky_clouds')
    if d not in sys.path: sys.path.insert(0, d)
    import sky_mark, numpy as np
    m = re.search(r'sky_20([123])_([abc])\.dds$', f); got = sky_mark.read(np.frombuffer(b, np.uint8, 4 * sky_mark.N, 128).reshape(1, -1, 4)) if len(b) > 128 + 4 * sky_mark.N else (0, 0)
    return '' if got == (int(m[1]), ' abc'.index(m[2])) else 'the renderer does not know it: no mark (run sky_mark.py on it)'
def same_picture(b, p):
    """the finished picture; a cube made on another machine may differ in the last bits"""
    with open(p, 'rb') as f: a = f.read()
    if a == b: return True
    if 'rcs' not in os.path.basename(p) or len(a) != len(b): return False
    import numpy as np; x, y = (np.frombuffer(v[128:], np.float16).astype(np.float32) for v in (a, b)); return bool(np.allclose(x, y, rtol=.02, atol=1e-3))


class State:
    """what the rules look at; the plants change it"""
    def __init__(self, out, dirs, inputs=None, only=True):
        self.rows, self.dirs, self.out = table(), dirs, out; self.tree = tree([out, *dirs]); self.before, self.now, self.files = {}, {}, {}
        for r in self.rows:
            s = r['scene']
            for box, where in ((self.before, [inputs] if inputs else dirs), (self.now, [out])):
                try: box[s] = rd(os.path.join(*find(s, where)))
                except FileNotFoundError: pass
        self.scenes = {os.path.relpath(os.path.join(d, f), out).replace('\\', '/').lower() for d, _, fs in os.walk(os.path.join(out, 'universe')) for f in fs if f.lower().endswith('.scn')} if only else set()
        ids = {i for v in CLEAR.values() for i in v.split()}; self.clear = {}
        for i in sorted(ids & set(self.tree)):
            try: self.clear[i] = keys(rd(os.path.join(*find(self.tree[i], [out, *dirs])))).get(('g_Environment', 'Skybox'), '')
            except FileNotFoundError: self.clear[i] = 'none'
        self.lost = sorted(ids - set(self.tree)); self.pics = pictures(pairs_of([(r, self.before[r['scene']]) for r in self.rows if r['scene'] in self.before]))
    def picture(self, f):
        if f not in self.files:
            try: self.files[f] = open(os.path.join(*find(f, [self.out, *self.dirs])), 'rb').read()
            except FileNotFoundError: self.files[f] = None
        return self.files[f]


def problems(s, rows=None):
    """the broken rules; rows = only these lines of the table (the plants: one scene)"""
    out = []; ours = {'"%s"' % v for v in lib().STEPS.values()}
    for r in rows or s.rows:
        n = r['scene']; short = '/'.join(n.split('/')[-2:])
        def bad(rule, text): out.append('%s %s: %s' % (rule, short, text))
        for i in r['mission_ids'].split():
            if s.tree.get(i) != n.lower(): bad('S1', 'mission %s loads %s' % (i, s.tree.get(i, 'nothing: not in the mission tree')))
        if n not in s.before or n not in s.now: bad('S1', 'the scene is not there'); continue
        a, b = s.before[n], s.now[n]
        try: ka, kb = keys(a), keys(b); want, _ = values(r, ka); again, twice = edit(a, want), edit(b, values(r, kb)[0])
        except (ValueError, KeyError) as e: bad('S6', 'does not parse: %r' % e); continue
        allowed = set(want)
        if bare(a, allowed) != bare(b, allowed):
            odd = [p for p in {**ka, **kb} if p not in allowed and ka.get(p) != kb.get(p)]; bad('S2', 'changed outside of the keys of the sky%s' % (': ' + '.'.join(odd[0]) if odd else ''))
        for p, v in want.items():
            if p not in kb or p not in FOG and kb[p] not in (written(v)[2:], written(v, 'I')[2:] if isinstance(v, float) else ''): bad('S2', '%s is %s, the sky wants %s' % ('.'.join(p), kb.get(p), written(v)[2:])); break
        h = num(kb, ANGLE + ('HorizontalAngle',)); cube = kb.get(('g_Environment', 'ReflCubemap'), '').strip('"')
        if any(ka[ANGLE + (x,)] != kb.get(ANGLE + (x,)) for x in ('HorizontalAngle', 'VerticalAngle')): bad('S5', 'the sun has moved')
        if abs((num(kb, ('g_Environment', 'SkyboxRotate')) - h + 180 + 180) % 360 - 180) > .51: bad('S5', 'SkyboxRotate %s does not fit the sun at %g' % (kb['g_Environment', 'SkyboxRotate'], h))
        if not re.search(r'_%d\.dds$' % (round(h) % 360), cube): bad('S5', 'the cube %s is not turned to %g' % (cube, h))
        sky = kb['g_Environment', 'Skybox'].strip('"'); need = ['models/textures/hdr_%s_%s.dds' % (sky, c) for c in 'abc'] + ['effects/hdr_%s%s.dds' % (cube[:-4].lower(), o) for o in ('', '_ocean')]
        try: find('effects/' + kb.get(TABLE, '').strip('"').lower(), [s.out, *s.dirs])
        except FileNotFoundError: bad('S3', 'no colour table %s' % kb.get(TABLE))
        for f in need:
            p = s.picture(f)
            if p is None: bad('S3', 'no file %s' % f); continue
            why = picture_fault(p, f.startswith('effects/')) or (unmarked(p, f) if re.search(r'hdr_sky_20[123]_[abc]\.dds$', f) else '') or ('' if f in s.pics and same_picture(p, s.pics[f]) else 'not the picture that %s gives now' % TEXTURES)
            if why: bad('S3', '%s: %s' % (f, why))
        (a0, a1), (b0, b1) = ([num(k, p) for p in FOG] for k in (ka, kb)); more = max(share(b0, b1, d) - share(a0, a1, d) for d in range(0, 25001, 100))
        if b1 < .85 * a1 - .5 or b1 < min(10000, a1) or b1 <= b0: bad('S4', 'fog ends at %g, before at %g' % (b1, a1))
        elif more > .01: bad('S4', 'fog %g .. %g hides %.2f more than %g .. %g' % (b0, b1, more, a0, a1))
        if any(t.count('{') != t.count('}') for t in (a, b)): bad('S6', 'braces are not balanced')
        if len(re.findall(r'(?m)^entity ', a)) != len(re.findall(r'(?m)^entity ', b)): bad('S6', 'another number of entities')
        if b != again: bad('S7', 'not what staging makes from the input')
        elif twice != b: bad('S7', 'staging the staged scene changes it again')
        if night(ka): bad('S9', 'a night mission')
        if horizon(kb) < .18: bad('S9', 'horizon %.3f: near the 0.15 that the day clock takes for night' % horizon(kb))
    out += ['S8 %s is not in the table' % x for x in sorted(s.scenes - {r['scene'].lower() for r in s.rows})]
    out += ['S8 %s has %s: a battle under a clear sky' % (i, k) for i, k in s.clear.items() if k in ours] + ['S8 %s of CLEAR is not in the mission tree' % i for i in s.lost]
    return out


def report(s):
    bad = problems(s)
    for b in bad: print('FAIL ' + b)
    for f, p in s.pics.items():
        if f.endswith('_c.dds'):
            with open(p, 'rb') as h: wide = struct.unpack('<I', h.read(20)[16:])[0]
            if wide < 1024: print('NOTE %s is only %d texels wide: a stand-in, not the final picture' % (f, wide))
    print('sky layer: %s (%d scenes, %d pictures, %d clear missions)' % ('FAIL' if bad else 'PASS', len(s.rows), len(s.pics), len(s.clear))); return 1 if bad else 0


def plants(s):
    """each plant breaks one thing; its rule must speak"""
    r = next(x for x in s.rows if x['fog'] != x['fog_today'] and x['step'] == 'storm'); n = r['scene']; good = s.now[n]; k = keys(good); missed = len(problems(s, [r]))
    if missed: print('FAIL the scene is not clean before the plants: run check')
    def put(path, v): return lambda: s.now.__setitem__(n, edit(good, {**{p: x for p, x in values(r, keys(s.before[n]))[0].items()}, path: v}))
    def text(old, new): assert old in good, old; return lambda: s.now.__setitem__(n, good.replace(old, new, 1))
    def file(f, b): return lambda: s.files.__setitem__(f, b)
    cube = 'effects/hdr_' + k['g_Environment', 'ReflCubemap'].strip('"')[:-4].lower(); roof = 'models/textures/hdr_%s_a.dds' % k['g_Environment', 'Skybox'].strip('"')
    last = good.rindex('\nentity '); one = next(iter(s.clear))
    cases = [('S1', 'scene missing', lambda: s.now.pop(n)), ('S1', 'mission loads another scene', lambda: s.tree.__setitem__(r['mission_ids'].split()[0], 'universe/scenes/other.scn')),
             ('S2', 'a key that is not ours', text('ObjectRenderClip = F ', 'ObjectRenderClip = F 1')), ('S2', 'an entity moved', text('localframe 1', 'localframe 0')), ('S2', 'old sky name', put(('g_Environment', 'SkyboxLuminance'), 2.0)),
             ('S3', 'ocean cube missing', file(cube + '_ocean.dds', None)), ('S2', 'sepia colour table', put(TABLE, 'volume_IJN_01.dds')), ('S3', 'colour table missing', put(TABLE, 'volume_XX.dds')), ('S3', 'sky cut short', file(roof, s.picture(roof)[:-4])), ('S3', 'sky without the mark', file(roof, s.picture(roof)[:128] + s.picture(roof)[132:136] * 24 + s.picture(roof)[224:])), ('S3', 'cube of an older sky', file(cube + '.dds', s.picture(cube + '_ocean.dds'))),
             ('S4', 'fog end too near', put(FOG[1], 9500.0)), ('S4', 'fog start too near', put(FOG[0], -6000.0)), ('S5', 'sun moved', put(ANGLE + ('HorizontalAngle',), 77.0)), ('S5', 'sky turned', put(('g_Environment', 'SkyboxRotate'), 33.0)),
             ('S6', 'brace lost', lambda: s.now.__setitem__(n, good[:good.rindex('}')])), ('S6', 'entity lost', lambda: s.now.__setitem__(n, good[:last] + '\n' + good[last + 8:])),
             ('S7', 'line end changed', text('\r\n', '\n') if '\r\n' in good else text('\n', '\r\n')), ('S8', 'clear mission made grey', lambda: s.clear.__setitem__(one, '"sky_202"')), ('S8', 'scene outside of the table', lambda: s.scenes.add('universe/scenes/missions/x.scn')),
             ('S9', 'horizon as dark as night', put(('g_Weather', 'Fog', 'FogColor', 'L'), .1))]
    for rule, name, do in cases:
        keep = {a: dict(getattr(s, a)) for a in ('now', 'tree', 'files', 'clear')}; sc = set(s.scenes); do(); got = [p for p in problems(s, [r]) if p.startswith(rule) and ('no mark' in p or 'mark' not in name) and ('colour table' in p or 'colour table' not in name or rule == 'S2')]; missed += not got
        print('  plant %s %-30s %s' % (rule, name, 'caught: ' + got[0][:120] if got else 'NOT CAUGHT')); s.scenes = sc
        for a, v in keep.items(): setattr(s, a, v)
    print('sky layer: %d plants, %d not caught' % (len(cases), missed)); return 1 if missed else 0


# ---- as a step of build_release.py
def listed():
    with open(os.path.join(STAGE, 'files.tsv'), encoding='utf-8') as f: return {r['file'].lower() for r in csv.DictReader(f, delimiter='\t') if LAYER in (r['layer'] or '').split('+')}
def apply():
    if listed(): sys.exit('sky_layer: the overlay already has this layer')
    todo = plan((OUT, GAME)); pics = pictures(pairs_of([(r, s) for r, _, _, s, _, _ in todo])); p = os.path.join(STAGE, 'files.tsv'); lines = open(p, encoding='utf-8').read().rstrip('\n').split('\n')
    def note(at, old):
        for i, l in enumerate(lines):
            c = l.split('\t')
            if i and c[0].lower() == at.lower(): c[1] += '+' + LAYER; lines[i] = '\t'.join(c); return
        lines.append('\t'.join((at, LAYER, str(old))))
    for row, base, at, src, new, why in todo:
        wr(os.path.join(INPUT, at), src); wr(os.path.join(OUT, at), new); note(at, True)
        if base == GAME: wr(os.path.join(BEFORE, at), src)
        print('layer sky: %s: %s%s' % (at, row['step'], ' (%s)' % why if why else ''))
    for f, src in pics.items():
        with open(src, 'rb') as h: wr(os.path.join(OUT, f), h.read())
        note(f, False)
    with open(p, 'w', encoding='utf-8') as f: f.write('\n'.join(lines) + '\n')
    print('layer sky: %d scenes, %d pictures' % (len(todo), len(pics)))
def run_checks(plant):
    s = State(OUT, [GAME], INPUT, only=False); names = listed(); lost = [r['scene'] for r in s.rows if r['scene'].lower() not in names]
    for x in lost: print('FAIL %s is not in files.tsv as %s' % (x, LAYER))
    return (report(s) or bool(lost)) or (plants(s) if plant else 0)


if __name__ == '__main__':
    a = sys.argv[1:]
    for name in ('--textures', '--jobs'):
        if name in a:
            i = a.index(name); v = a[i + 1]; del a[i:i + 2]
            if name == '--jobs': JOBS = int(v)
            else: TEXTURES = os.path.abspath(v)
    if a and a[0] in ('stage', 'check', 'plants'):
        if len(a) < 3: sys.exit('sky_layer.py %s OUT OVERLAY .. GAME' % a[0])
        sys.exit(stage(a[1], a[2:]) if a[0] == 'stage' else report(State(a[1], a[2:])) if a[0] == 'check' else plants(State(a[1], a[2:])))
    if set(a) - {'--check', '--plant'}: sys.exit(__doc__)
    if '--check' not in a: apply()
    sys.exit(run_checks('--plant' in a))
