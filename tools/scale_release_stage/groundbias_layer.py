r"""groundbias_layer.py - layer "groundbias" of scale_release_stage (25.12): runways, taxiways and roads no longer flicker. STAGED only: no install.
Fault (owner, BSM06): the paved layers of some maps lie 6 to 19 cm over the terrain as models of their own, with the material of a ship or a house. The depth of a vertex is wrong
by some steps of the 24-bit buffer (one step = distance^2 / 2^24 m along the ray: 6 cm at 1 km, 54 cm at 3 km), so from about 700 m on ground and road win in turns: at 3 km half
of all road pixels came or went from one frame to the next. The game's own runway material (airfield.mshd) has no such trouble: it is lifted by eye height / 200, is drawn straight
after the terrain and writes no depth, so nothing that stands on it can sink into it.
Cure: such a layer gets the material X_ground = X, drawn in the runway's place (RPID_BACKGROUND_3), no depth write, and BIAS towards the eye. The error is a constant number of
steps, so a constant bias holds at every distance: 8 steps were too few at 4K with FSR 2 (the road frayed in single frames, 2.9 %), 16 hold (0.09 %), 24 are no better. Ships and houses keep X. A layer that lies UNDER the ground in places is raised (whole item) to LIFT over it.
Under or over such a layer some maps have the same faces once more, item "..:Map" with an unlit material, for the map screen. The world draws that copy too, and only the depth of
the lit one hides it, to the last bit. With FSR 2 (a new sub-pixel shift each frame) the whole runway of BSM06 turned to the bright unlit copy for a frame and back. The copy gets X_map = X without its part for the world (RM_NORMAL).
Tulagi and Surigao have ONLY the copy: it is their runway and stays (0.9 m over the ground, steady to 5 km in flight).
What is a layer is measured, no list of maps: a flat subset of a terrain model, AREA m2 and more, SHARE of it within NEAR of the ground.
shaders.bin holds the compiled shaders in the order of shaderpreload.lua and the game reads it forwards only: a new material stands right behind its base in BOTH, else the
game stops at the start. The new records are the same bytes, so the renderer knows them and the Linux shader cache stays as it is.
  BSP_STAGE_OUT=<dir> python -B groundbias_layer.py [--check] [--plant]      python -B groundbias_layer.py stage|check OUT OVERLAY .. GAME [--plant]
  python -B groundbias_layer.py --selftest      check pool: the layer made in memory from GAME, checked, every plant caught; writes nothing
Rules: B1 every layer has a material that is held off the ground  B2 no layer more than 2 cm under the ground (airfield.mshd excepted: the game's own, as sold)
B3 shaders.bin has the records in the order of shaderpreload.lua  B4 X_ground is X but for the states, X_map is X without RM_NORMAL
B5 no copy for the map screen lies on lit faces, unless the world leaves it out"""
import csv, hashlib, os, re, struct, sys, warnings
import numpy as np

HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, os.path.join(os.path.dirname(HERE), 'mod', 'validate'))
import mmodio
STAGE = os.environ.get('BSP_STAGE_OUT') or HERE; GAME = os.environ.get('BSP_GAME') or 'C:/BSP/BSP_Source/out/game'; LAYER = 'groundbias'
STEP = 2.0 ** -24; BIAS = float(os.environ.get('BSP_GROUND_BIAS', -16)); LEAST = -12                 # steps of the depth buffer; LEAST: what rule B1 asks for
AREA, SHARE, NEAR, LIFT = 300.0, 0.6, 0.5, 0.05
TERRAIN = ('bterrain.mshd', 'bterrain2b.mshd', 'bterrain2c.mshd')
OTHER = ('foliage', 'tree', 'bush', 'shore', 'ocean', 'waterfall', 'coral', 'seaweed', 'skybox', 'invisible', 'bterrain')      # no layer on the ground
BIN, PRE = 'shaderfx/shaders.bin', 'shaderfx/shaderpreload.lua'; TAG, MAP = b'_ground', b'_map'; SAME = 0.02                              # m between a layer and its copy
warnings.filterwarnings('ignore', 'All-NaN')
mmodio.ALIASES.update(bterrain2='pf43nf43uf42uf42', airfield='pf43nf43uf42uf42', shore='pf43ccuf42')


# ---- files: the first folder that has one wins, the case of letters does not matter
class Files:
    def __init__(self, dirs):
        self.at = {}
        for d in dirs:
            for sub in ('shaderfx', 'models/terrain'):
                for p, _, fs in os.walk(os.path.join(d, sub)):
                    for f in fs: q = os.path.join(p, f); self.at.setdefault(os.path.relpath(q, d).replace('\\', '/').lower(), (q, os.path.relpath(q, d).replace('\\', '/')))
        self.new = {}                                                  # plants and the check of what is about to be written
    def read(self, rel):
        r = rel.lower()
        return self.new[r] if r in self.new else open(self.at[r][0], 'rb').read()
    def terrain(self): return [r for r in sorted(self.at) if r.startswith('models/terrain/') and r.endswith('.mmod')]
    def shader(self, name):                                            # ship.mshd -> its .shfx; the game looks in every folder of shaderfx
        want = '/' + name.lower().replace('.mshd', '.shfx'); hit = [r for r in {**self.at, **self.new} if r.startswith('shaderfx/') and r.endswith(want)]
        return hit[0] if hit else None


# ---- the layers of a model
def area(t): return np.linalg.norm(np.cross(t[:, 1] - t[:, 0], t[:, 2] - t[:, 0]), axis=1) / 2


def samples(t, step=4.0):
    r = np.random.default_rng(1); n = np.clip((area(t) / step ** 2).astype(int), 1, 200); k = np.repeat(np.arange(len(t)), n)
    u = r.random((len(k), 2)); o = u.sum(1) > 1; u[o] = 1 - u[o]
    if len(k) > 4000: pick = r.choice(len(k), 4000, replace=False); k, u = k[pick], u[pick]
    return t[k, 0] + u[:, :1] * (t[k, 1] - t[k, 0]) + u[:, 1:] * (t[k, 2] - t[k, 0])


def heights(ground, pts, cell=40.0):
    """height of every point over the ground under it (nan: none)"""
    lo, hi = ground.min(1), ground.max(1); a, b = (np.floor(v[:, [0, 2]] / cell).astype(int) for v in (lo, hi)); want = {}
    for i, c in enumerate(map(tuple, np.floor(pts[:, [0, 2]] / cell).astype(int))): want.setdefault(c, []).append(i)
    out = np.full(len(pts), np.nan)
    for (x, z), i in want.items():
        g = ground[(a[:, 0] <= x) & (b[:, 0] >= x) & (a[:, 1] <= z) & (b[:, 1] >= z)]
        if not len(g): continue
        A, B, C = g[:, 0], g[:, 1], g[:, 2]; q = pts[i]; px, pz = q[:, :1], q[:, 2:3]
        d = (B[:, 2] - C[:, 2]) * (A[:, 0] - C[:, 0]) + (C[:, 0] - B[:, 0]) * (A[:, 2] - C[:, 2]); d = np.where(np.abs(d) > 1e-9, d, np.inf)
        u = ((B[:, 2] - C[:, 2]) * (px - C[:, 0]) + (C[:, 0] - B[:, 0]) * (pz - C[:, 2])) / d; v = ((C[:, 2] - A[:, 2]) * (px - C[:, 0]) + (A[:, 0] - C[:, 0]) * (pz - C[:, 2])) / d
        in_ = np.isfinite(d) & (u >= -1e-6) & (v >= -1e-6) & (u + v <= 1 + 1e-6); y = q[:, 1:2] - (u * A[:, 1] + v * B[:, 1] + (1 - u - v) * C[:, 1]); y = np.where(in_, y, np.inf)
        best = y[np.arange(len(q)), np.abs(y).argmin(1)]; out[i] = np.where(np.isfinite(best), best, np.nan)
    return out


def subsets(model):
    for n, it in enumerate(model.items):
        for r in it['res']:
            c = model.resources[r]
            if c.name.lower() not in ('mesh', 'matrixindexedmesh'): continue
            streams, idx, subs, _, _ = mmodio.mesh_parts(c); place = {}
            for s in subs:
                if not s['tc'] or s['stream'] >= len(streams): continue
                if s['stream'] not in place: place[s['stream']] = mmodio.xf(mmodio.decode_stream(*streams[s['stream']])[1]['p'][:, :3], it['w'])[:, :3]
                p = place[s['stream']]; t = idx[s['i0']:s['i0'] + 3 * s['tc']].astype(np.int64).reshape(-1, 3); yield n, it, s, p[t[(t < len(p)).all(1)]]


def load(raw):
    m = mmodio.Model.__new__(mmodio.Model); real = mmodio.load; mmodio.load = lambda _: (mmodio.parse(raw)[0], raw)
    try: m.__init__('x.mmod')
    finally: mmodio.load = real
    return m


def copies(model):
    """subsets with the unlit material of the map screen that lie on the same faces with a lit material"""
    S = [x for x in subsets(model) if len(x[3])]; mine = [x for x in S if x[2]['shader'].lower() in ('mapmodel.mshd', 'mapmodel_map.mshd')]; out = []
    if mine:
        lit = [t for _, _, s, t in S if not s['shader'].lower().startswith(('mapmodel', *OTHER))]
        if lit:
            lit = np.concatenate(lit)
            for n, it, s, t in mine:
                if (np.abs(heights(lit, samples(t))) < SAME).mean() > 0.5: out.append((n, it, s))
    return out


def layers(model):
    """[item number, item, subset, m2, lowest 1 % over the ground, middle]"""
    S = list(subsets(model)); ground = [t for _, _, s, t in S if s['shader'].lower() in TERRAIN]; out = []
    if not ground: return out
    ground = np.concatenate(ground)
    for n, it, s, t in S:
        if s['shader'].lower().startswith(OTHER) or it.get('name', '').endswith(':Map') or not len(t): continue
        a = area(t); up = np.abs(np.cross(t[:, 1] - t[:, 0], t[:, 2] - t[:, 0])[:, 1]) / 2 > 0.9 * np.maximum(a, 1e-9)
        if a[up].sum() < AREA or a[up].sum() < SHARE * a.sum(): continue
        d = heights(ground, samples(t[up])); near = np.abs(d) < NEAR
        if near.mean() >= SHARE: out.append((n, it, s, a[up].sum(), np.percentile(d[near], 1), np.median(d[near])))
    return out


# ---- materials
def states(text):
    text = re.sub(rb'--[^\n]*', b'', text); m = re.search(rb'\["RenderStates"\]\s*=\s*\{([^{}]*)\}', text); d = dict(re.findall(rb'\["(\w+)"\]\s*=\s*([^,\s]+)', m[1])) if m else {}
    p = re.search(rb'\["Priority"\]\s*=\s*(\w+)', text); return d, p[1] if p else b''


def held(text):
    """why this material may fight with the ground, or None"""
    d, p = states(text)
    if re.search(rb'max\(\s*\w*[Ee]ye\w*(\.y|\[1\])\s*/\s*200', text) or b'/200' in text.replace(b' ', b''): return None          # airfield.shfx: lifted with the height of the eye
    if float(d.get(b'DEPTHBIAS', 0)) > LEAST * STEP * 0.999: return 'no lift and no depth bias'
    if d.get(b'ZWRITE') != b'0' or p != b'RPID_BACKGROUND_3': return 'biased, but writes depth or is drawn late: what stands on it sinks in'


def ground_material(text):
    nl = b'\r\n' if b'\r\n' in text else b'\n'; t, n = re.subn(rb'(\n[ \t]*\["Priority"\]\s*=\s*)RPID_\w+', rb'\1RPID_BACKGROUND_3', text); assert n == 1
    own = b'["DEPTHBIAS"]=%.10f,' % (BIAS * STEP) + b'["ZWRITE"]=0,'; m = re.search(rb'\["RenderStates"\]\s*=\s*\{', t)
    if m: assert b'ZWRITE' not in states(text)[0] and b'DEPTHBIAS' not in states(text)[0]; return t[:m.end()] + own + t[m.end():]
    i = re.search(rb'\["Samplers"\]\s*=', t).start(); return t[:i] + b'["RenderStates"]={' + own.rstrip(b',') + b'},' + nl + b'\t' + t[i:]


SEEN = {}
def measured(raw):
    """(layers, copies for the map screen) of a model file, measured once"""
    k = hashlib.sha1(raw).digest()
    if k not in SEEN:
        if b'mapmodel' not in raw.lower() and not any(t.encode() in raw.lower() for t in TERRAIN): SEEN[k] = [], []; return SEEN[k]
        m = load(raw); SEEN[k] = layers(m), copies(m)
    return SEEN[k]


def map_material(text):
    t, n = re.subn(rb'\n[ \t]*\{RM_NORMAL,[^}\n]*\},[^\n]*', b'', text); assert n == 1 and b'{RM_MAP,' in t; return t


def shader_name(chunk, new):
    k = struct.unpack_from('<I', chunk.head, 20)[0]; chunk.head = chunk.head[:20] + struct.pack('<I', len(new)) + new.encode() + chunk.head[24 + k:]
def plain(sh): return re.sub(r'\.mshd$', '', sh, flags=re.I)


def records(b):
    n = struct.unpack_from('<I', b)[0]; o = 4; out = []
    for _ in range(n):
        k = struct.unpack_from('<I', b, o)[0]; name = b[o + 4:o + 4 + k]; o += 4 + k; k = struct.unpack_from('<I', b, o)[0]; out.append((name, b[o + 4:o + 4 + k])); o += 4 + k
    assert o == len(b); return out
def packed(rs): return struct.pack('<I', len(rs)) + b''.join(struct.pack('<I', len(n)) + n + struct.pack('<I', len(b)) + b for n, b in rs)
def of(name, rs):                                                      # the records of one material: name + number of the combiner or "sha" + F/T + version
    p = re.compile(re.escape(name) + rb'(\d+|sha)[FT]\d\.[vp]so', re.I); return [i for i, (n, _) in enumerate(rs) if p.fullmatch(n)]
def preloaded(text): return re.findall(rb'"(\w+)\.mshd"', re.sub(rb'--[^\n]*', b'', text))


def renamed(base, tag, rs):
    """the records of X as those of X_ground, or of X_map (without combiner 0 = RM_NORMAL)"""
    return [(n[:len(base)] + tag + n[len(base):], b) for n, b in rs if tag != MAP or n[len(base):len(base) + 1] != b'0']
MAKE = {TAG: ground_material, MAP: map_material}


def build(files):
    """{path: bytes} of the layer"""
    out, used = {}, {}
    for rel in files.terrain():
        raw = files.read(rel)
        twins = [c for c in measured(raw)[1] if plain(c[2]['shader']).lower() == 'mapmodel']
        if not twins and not any(held(files.read(files.shader(l[2]['shader']))) for l in measured(raw)[0]): continue
        if twins: print('  %-22s %d copies for the map screen on lit faces leave the world: %s' % (os.path.basename(rel), len(twins), ', '.join(sorted({c[1]['name'] for c in twins}))))
        m = load(raw); hit = [(l, l[2]['shader']) for l in layers(m) if held(files.read(files.shader(l[2]['shader'])))]
        for _, _, c in [c for c in copies(m) if plain(c[2]['shader']).lower() == 'mapmodel']: used.setdefault(plain(c['shader']).lower(), set()).add(MAP); shader_name(c['chunk'], plain(c['shader']) + MAP.decode() + '.mshd')
        for l, sh in hit: used.setdefault(plain(sh).lower(), set()).add(TAG); shader_name(l[2]['chunk'], plain(sh) + TAG.decode() + '.mshd')
        for n in {l[0] for l, _ in hit}:
            low = min(l[4] for l, _ in hit if l[0] == n); mx = [k for k in m.items[n]['chunk'].kids if k.name.lower() == 'matrix']
            print('  %-22s %-28s %7.0f m2, %+.3f m over the ground (lowest %+.3f%s) %s' % (os.path.basename(rel), m.items[n]['name'], sum(l[3] for l, _ in hit if l[0] == n), np.median([l[5] for l, _ in hit if l[0] == n]), low, ', raised' if low < -0.02 else '', sorted({s for l, s in hit if l[0] == n})))
            if low < -0.02:
                assert mx and m.items[n]['parent'] < 1, 'item without a matrix of its own'; v = np.frombuffer(mx[0].data, '<f4').copy(); v[13] += LIFT - low; mx[0].data = v.tobytes()
        out[files.at[rel][1]] = mmodio.ser([m.root])
    if not used: return out
    rs = records(files.read(BIN)); pre = files.read(PRE); more = {}
    for base in used:
        b = base.encode(); p = files.shader(base + '.mshd'); real = files.at[p][1]; tags = sorted(used[base])
        i = of(b, rs); assert i and i == list(range(i[0], i[0] + len(i))), 'records of %s not in one piece' % base
        for tag in tags: out[real[:-5] + tag.decode() + real[-5:]] = MAKE[tag](files.read(p))
        more[i[-1]] = [x for tag in tags for x in renamed(b, tag, [rs[k] for k in i])]
        pre, n = re.subn(rb'(?im)^([^\n-]*"%s\.mshd",)' % re.escape(b), lambda m: m[1] + b''.join(b' "%s.mshd",' % (b + tag) for tag in tags), pre); assert n == 1, 'shaderpreload.lua: %d rows for %s' % (n, base)
    out[files.at[BIN][1]] = packed([r for i, one in enumerate(rs) for r in [one, *more.get(i, ())]]); out[files.at[PRE][1]] = pre
    return out


def check(files):
    bad = []; count = 0; own = set()
    for rel in files.terrain():
        found, twins = measured(files.read(rel))
        for n, it, s in twins:
            sh = s['shader'].lower(); p = files.shader(sh)
            if sh.endswith(MAP.decode() + '.mshd'): own.add((plain(sh), MAP))
            if not p or b'{RM_NORMAL' in re.sub(rb'--[^\n]*', b'', files.read(p)): bad.append('B5 %s %s (%s): the copy for the map screen is drawn over the lit layer in the world' % (os.path.basename(rel), it['name'], sh))
        for n, it, s, a, low, mid in found:
            count += 1; sh = s['shader'].lower(); p = files.shader(sh); why = held(files.read(p)) if p else 'no such material'; where = '%s %s (%s, %.0f m2, %.2f m over the ground)' % (os.path.basename(rel), it['name'], sh, a, mid)
            if why: bad.append('B1 %s: %s' % (where, why))
            if sh != 'airfield.mshd' and low < -0.02: bad.append('B2 %s: %.2f m under the ground in places' % (where, low))
            if sh.endswith(TAG.decode() + '.mshd'): own.add((sh[:-5], TAG))
    rs = records(files.read(BIN)); at = -1; order = preloaded(files.read(PRE)); low = [o.lower().decode() for o in order]
    for o in order:
        i = of(o, rs)
        if not i: continue                                             # a material without records of its own (its .mshd file is missing in the sold game too)
        if i[0] < at: bad.append('B3 %s: its records come before those of the material loaded before it' % o.decode())
        at = max(at, i[0])
    for g, tag in sorted(own):
        base = g[:-len(tag)]; a, b = files.shader(g + '.mshd'), files.shader(base + '.mshd'); have = [rs[i] for i in of(g.encode(), rs)]
        if g not in low or not have: bad.append('B3 %s is not in shaderpreload.lua or shaders.bin: the game stops at the start' % g)
        elif not 0 < low.index(g) - low.index(base) < 3 or have != renamed(base.encode(), tag, [rs[i] for i in of(base.encode(), rs)]): bad.append('B3 %s: not behind %s, or other shaders' % (g, base))
        if not a or files.read(a) != MAKE[tag](files.read(b)): bad.append('B4 %s is not %s with the change of a "%s" material' % (g, base, tag.decode()))
    return bad, count


def plants(files):
    """each must be found by its rule"""
    miss = 0; g = [r for r in {**files.at, **files.new} if r.endswith(TAG.decode() + '.shfx')]; assert g, 'nothing staged to plant in'
    def edit(rel, f): return {rel: f(files.read(rel))}
    model = next(r for r in files.terrain() if TAG in files.read(r)); own = re.search(rb'(\w+)_ground\.mshd', files.read(model))[1]
    def old(tag):
        def f(raw):
            m = load(raw)
            for _, _, s, _ in subsets(m): shader_name(s['chunk'], s['shader'].replace(tag + '.mshd', '.mshd'))
            return mmodio.ser([m.root])
        return f
    def sunk(raw):
        m = load(raw); n = next(n for n, _, s, _ in subsets(m) if s['shader'].endswith('_ground.mshd')); c = next(k for k in m.items[n]['chunk'].kids if k.name.lower() == 'matrix'); v = np.frombuffer(c.data, '<f4').copy(); v[13] -= 0.3; c.data = v.tobytes(); return mmodio.ser([m.root])
    def last(raw): rs = records(raw); i = set(of(own + TAG, rs)); return packed([r for k, r in enumerate(rs) if k not in i] + [rs[k] for k in sorted(i)])
    for name, rule, new in (('the layer with the material of a ship again', 'B1', edit(model, old('_ground'))), ('the copy for the map screen in the world again', 'B5', edit(model, old('_map'))), ('a ground material without its bias', 'B1', edit(g[0], lambda t: re.sub(rb'\["DEPTHBIAS"\]=[^,}]*,?', b'', t))),
                            ('a ground material that writes depth', 'B1', edit(g[0], lambda t: t.replace(b'["ZWRITE"]=0', b'["ZWRITE"]=1'))), ('a layer 30 cm lower', 'B2', edit(model, sunk)),
                            ('the new records at the end of shaders.bin (as first tried: no start)', 'B3', edit(BIN, last))):
        keep = dict(files.new); files.new.update(new); hit = [b for b in check(files)[0] if b.startswith(rule)]; files.new = keep; miss += not hit
        print('plant groundbias %s: %s' % (name, 'caught: ' + hit[0][:150] if hit else 'NOT CAUGHT'))
    return miss


def selftest():
    files = Files([GAME])
    if BIN not in files.at or not files.terrain(): print('groundbias layer: SKIP, no game data in %s' % GAME); return 0
    files.new.update({k.lower(): v for k, v in build(files).items()}); bad, count = check(files)
    for b in bad: print('groundbias_layer:', b)
    miss = 0 if bad else plants(files); print('groundbias layer selftest: %s (%d ground layers)' % ('FAIL' if bad or miss else 'PASS', count)); return int(bool(bad or miss))


def main(a):
    if a == ['--selftest']: return selftest()
    plant = '--plant' in a; only = '--check' in a; a = [x for x in a if x not in ('--plant', '--check')]; tsv = os.path.join(STAGE, 'files.tsv'); bad = []
    if a and a[0] in ('stage', 'check'): out, dirs = a[1], a[2:]; only = a[0] == 'check'
    elif a: raise SystemExit(__doc__)
    else: out, dirs = os.path.join(STAGE, 'overlay'), [os.path.join(STAGE, 'overlay'), GAME]
    made = [] if only else build(Files(dirs))
    for rel in made:
        p = os.path.join(out, rel); os.makedirs(os.path.dirname(p), exist_ok=True)
        if os.path.exists(p): os.remove(p)                             # the stage may hold a hard link into the game folder
        open(p, 'wb').write(made[rel]); print('written', rel)
    if not a and made:
        rows = list(csv.DictReader(open(tsv, encoding='utf-8', newline=''), delimiter='\t')); cols = list(rows[0])
        for rel in made:
            mine = [r for r in rows if r[cols[0]].replace('\\', '/').lower() == rel.lower()]
            if not mine: rows.append(dict({c: 'True' for c in cols}, **{cols[0]: rel, cols[1]: LAYER}))
            elif LAYER not in mine[0][cols[1]].split('+'): mine[0][cols[1]] += '+' + LAYER
        with open(tsv, 'w', encoding='utf-8', newline='') as f: w = csv.DictWriter(f, cols, delimiter='\t', lineterminator='\n'); w.writeheader(); w.writerows(rows)
    files = Files(([out] if out not in dirs else []) + dirs); more, count = check(files); bad += more
    for b in bad: print('groundbias_layer:', b)
    miss = plants(files) if plant and not bad else 0
    print('groundbias layer: %s (%d ground layers in %d terrain models)' % ('FAIL' if bad or miss else 'PASS', count, len(files.terrain()))); return int(bool(bad or miss))


def apply():                                                       # build_release.py: the step on the stage BSP_STAGE_OUT
    if main([]): sys.exit('groundbias_layer: check failed')
def run_checks(plant): return main(['--check'] + (['--plant'] if plant else []))


if __name__ == '__main__': sys.exit(main(sys.argv[1:]))
