"""mapedge_layer.py - layer of scale_release_stage (24.12, ultra H2): what the mission scripts place lies on the map. STAGED only: no install.
The world layer moved the fleets apart and drew each border 1500 m beyond the ships of the SCENE; the metres a SCRIPT adds to a place were not counted, so
nine places that lay inside the original game's map lay outside ours. map_edge.py finds them; flown before / after on Linux (ops/ultra/h2_mapedge/REPORT.md).
  SCENES   the border by the world layer's own rule, now with the script's place counted: max(old, 2 * (place + 1500) rounded up to 1000), at most 100 km.
           The ships stand where they stood, so way, direction and arrival time do not change. The .nav already covers the new border (check C3)
  SCRIPTS  SpawnNew looks for a place 200..2450 m from refPos towards lookAt where the whole group is on the map; when there is none the request waits for ever
    ijn_28_prelude luaAirStrike   the carriers stand 2000 m from the corner of a map of 100 km, the largest there is: 14500 m east of them is 12493 m outside. 9 squadrons
                                  (45 planes) and hidden objective 1 never came
    real_prelude luaCorsairs      the same corner, 4000 / 8000 m from the transports: 3 squadrons never came, and no later wave either (it waits for the first)
           Both: the same distance, so the same arrival time, but turned along the border as far as needed. Nothing changes while the first place is on the map
    shogo_one luaSpawnRightAtkWave   5000..6500 m east of Yashima; the original game has this one too: one draw in two the right wave (15 squadrons) never came.
           refPos stops 1000 m inside; luaRightAtkSpawned puts the squadrons to their own places anyway
Looked at and left (map_edge_allow.tsv says why): planes that are put outside with an order against a unit; they fly in, as in the original game.
Run on a built stage, after usn04: BSP_STAGE_OUT=<dir> [BSP_GAME=<game>] python -B mapedge_layer.py [--check] [--plant] | --revert
Checks: C1 output = input + exactly the edits; C2 map_edge.py finds no place outside in these missions; C3 border: rule, cap, never smaller than the input's, covered by the
.nav; C4 the two air strikes keep their distance (the script's own sums, for a target anywhere on the map); C5 files.tsv / before\\."""
import hashlib, math, os, re, shutil, struct, sys

HERE = os.path.dirname(os.path.abspath(__file__))
STAGE = os.environ.get('BSP_STAGE_OUT') or HERE
GAME = os.environ.get('BSP_GAME') or r'C:\BSP\BSP_Source\out\game'
REPO = os.environ.get('BSP_REPO') or os.path.dirname(os.path.dirname(HERE))
OUT, BEFORE, INPUT = (os.path.join(STAGE, d) for d in ('overlay', 'before', 'mapedge_input'))
LAYER = 'mapedge'
GAP, STEP, CAP, INSIDE = 1500, 1000, 100000, 500                             # GAP, STEP, CAP: apply() of scale_ranges/world/world_far.py

M = 'universe/Scenes/missions/'
SCENES = {  # scene: (farthest place its script gives a ship, |x|, |z|; script line it comes from)
    M + 'ijn/ESMP/05_philippine_sea.scn': (24992, 13655, 'luaInitMission x + 2000'),
    M + 'ijn/ijn_27_kantai.scn': (48951, 10508, 'luaSpawnVangaurds x + 3000'),
    M + 'ijn/ijn_9_coral.scn': (22904, 31679, 'luaSpawnIowa, the transport - 5000'),
    M + 'usn/LOMP/02_holding_ceylon.scn': (22823, 33289, 'luaInitLOMP02 x +- 3000, z - 2000 .. + 5000'),
    M + 'usn/usn_14_phil_sea.scn': (48888, 7658, 'luaInit x - 1900'),
    M + 'usn/usn_17_engano.scn': (37718, 1063, 'luaInit x - 2000'),
}


def turned(var, dx, dz, room, tab):
    """the place dx east and dz north of the target; near the east border it goes less far east and further north: the same distance, unchanged where there is room"""
    far = '%d' % (dx * dx + dz * dz)                                         # room: half the width of the group (2.5 x formationHorizontal + 5 m), it must lie on the map as well
    return '\n'.join(tab + l for l in (
        '-- the map ends at 50000 and nothing spawns outside: near the border the same distance from the target, turned along it',
        'local way = math.min(%d, %d - %s.x)' % (dx, 50000 - room, var), '%s.x = %s.x + way' % (var, var), '%s.z = %s.z + math.sqrt(%s - way * way)' % (var, var, far))) + '\n'


S = 'scripts/missions/'
SCRIPTS = {
    S + 'ijn/ijn_28_prelude.lua': [('\t\tPlaneSpawn.x = PlaneSpawn.x + 14500\n', turned('PlaneSpawn', 14500, 0, 2000, '\t\t'))],
    S + 'ijn/real_prelude.lua': [('\tSpawnCoord.x = SpawnCoord.x + 4000\n\t\n\tSpawnCoord.z = SpawnCoord.z + 8000\n', turned('SpawnCoord', 4000, 8000, 1500, '\t'))],
    S + 'COTP-IJN/shogo_one.lua': [('\tlocal SpawnCoord = GetPosition(Mission.Yashima)\n\n\tif pos == 1 then\n\n\t\tSpawnCoord.x = SpawnCoord.x + dist\n',
                                    '\tlocal SpawnCoord = GetPosition(Mission.Yashima)\n\n\tif pos == 1 then\n\n\t\tSpawnCoord.x = math.min(SpawnCoord.x + dist, 11000)   -- the map ends at 12000: nothing spawns outside\n')],
}
STRIKES = {S + 'ijn/ijn_28_prelude.lua': ('luaAirStrike', 'PlaneSpawn', 14500, 0, 2000), S + 'ijn/real_prelude.lua': ('luaCorsairs', 'SpawnCoord', 4000, 8000, 1500)}
FILES = list(SCENES) + list(SCRIPTS)


def rd(p): return open(p, 'rb').read().decode('latin-1')
def wr(p, t):
    os.makedirs(os.path.dirname(p), exist_ok=True)
    if os.path.exists(p): os.remove(p)                                       # never through a hard link
    open(p, 'wb').write(t.encode('latin-1'))
def find(base, rel):
    """the file whatever the case of its path (the game's data and the overlay write it differently)"""
    d = base
    for part in rel.split('/'):
        hit = [x for x in (os.listdir(d) if os.path.isdir(d) else []) if x.lower() == part.lower()]
        if not hit: return None
        d = os.path.join(d, hit[0])
    return d


def size(t): return [float(re.search(r'BorderSize%s = F ([\d.]+) ;' % k, t).group(1)) for k in 'XY']
def rule(old, place): return min(CAP, max(old, math.ceil(2 * (place + GAP) / STEP) * STEP))
def edit(rel, t):
    if rel in SCENES:
        for k, old, place in zip('XY', size(t), SCENES[rel]):
            t, n = re.subn(r'BorderSize%s = F [\d.]+ ;' % k, 'BorderSize%s = F %.4f ;' % (k, rule(old, place)), t)
            if n != 1: sys.exit('mapedge_layer: %d BorderSize%s in %s' % (n, k, rel))
    for old, new in SCRIPTS.get(rel, []):
        hit = list(re.finditer(re.escape(old).replace('\\\n', '\r?\n').replace('\n', '\r?\n').replace('\r?\r?', '\r?'), t))       # real_prelude.lua has both kinds of line ends: only these lines change
        if len(hit) != 1: sys.exit('mapedge_layer: %d places instead of 1 in %s for: %s' % (len(hit), rel, old.strip().replace('\n', ' / ')))
        a, b = hit[0].span(); t = t[:a] + new.replace('\n', '\r\n' if '\r\n' in t[a:b] else '\n') + t[b:]
    return t


def read_tsv():
    ft = os.path.join(STAGE, 'files.tsv'); return ft, open(ft, encoding='utf-8').read().rstrip('\n').split('\n')
def row_of(lines, rel): return next((i for i, l in enumerate(lines) if i and l.split('\t')[0].lower() == rel.lower()), None)
def apply():
    ft, lines = read_tsv(); todo = []
    for rel in FILES:                                                        # look at everything first: nothing is written when one edit does not fit
        i = row_of(lines, rel)
        if i is not None and LAYER in lines[i].split('\t')[1].split('+'): sys.exit('mapedge_layer: %s already has this layer (--revert first)' % rel)
        src = find(OUT, rel); inov = src is not None; src = src or find(GAME, rel)
        if not src: sys.exit('mapedge_layer: %s is nowhere' % rel)
        if inov and i is None: sys.exit('mapedge_layer: %s is in the overlay but not in files.tsv' % rel)
        t = rd(src); todo.append((rel, i, inov, src, t, edit(rel, t)))
    for rel, i, inov, src, t, new in todo:
        real = os.path.relpath(src, OUT if inov else GAME).replace('\\', '/')
        if i is not None: f = lines[i].split('\t'); f[1] += '+' + LAYER; lines[i] = '\t'.join(f)
        else: wr(os.path.join(BEFORE, real), t); lines.append('%s\t%s\tTrue' % (real, LAYER))
        wr(os.path.join(INPUT, real), t); wr(os.path.join(OUT, real), new)
        print('  %-48s %s' % (rel.split('missions/')[-1], 'border %.0f x %.0f -> %.0f x %.0f (%s)' % (*size(t), *size(new), SCENES[rel][2]) if rel in SCENES else '%d edit(s)' % len(SCRIPTS[rel])))
    open(ft, 'w', encoding='utf-8', newline='\n').write('\n'.join(lines) + '\n')
    print('layer mapedge: %d scenes, %d scripts' % (len(SCENES), len(SCRIPTS)))
def revert():
    ft, lines = read_tsv(); keep = [lines[0]]
    for l in lines[1:]:
        f = l.split('\t'); parts = f[1].split('+')
        if LAYER not in parts: keep.append(l); continue
        if parts == [LAYER]:
            for d in (OUT, BEFORE):
                q = os.path.join(d, f[0])
                if os.path.exists(q): os.remove(q)
            continue
        wr(os.path.join(OUT, f[0]), rd(os.path.join(INPUT, f[0]))); keep.append('\t'.join([f[0], '+'.join(x for x in parts if x != LAYER)] + f[2:]))
    open(ft, 'w', encoding='utf-8', newline='\n').write('\n'.join(keep) + '\n'); shutil.rmtree(INPUT, ignore_errors=True); print('layer mapedge reverted')


# ---- checks
def nav_half(p):
    """half the side of the grid the planes read (its first layer)"""
    b = open(p, 'rb').read(64); n = struct.unpack_from('<I', b)[0]; m = struct.unpack_from('<I', b, 8 + n)[0]
    return struct.unpack_from('<f', b, 12 + n + m)[0]
def places_outside(o):
    """the FAIL lines of map_edge.py for the missions of this layer, on the texts of o"""
    tool = os.path.join(REPO, 'tools', 'checks'); sys.path.insert(0, tool)
    import map_edge
    if map_edge.mk is None: map_edge.load_repo(REPO)
    from pathlib import Path
    allow = map_edge.read_allow(Path(tool) / 'map_edge_allow.tsv'); lines = []
    names = {r.split('/')[-1][:-4] for r in SCRIPTS} | set(o['scripts'])
    files = {rel.lower(): t for rel, t in o['out'].items()}
    for rel, t in o['others'].items(): files.setdefault(rel, t)
    map_edge.check(map_edge.enums.Data([], files), allow, only='', say=lambda *a: lines.append(' '.join(map(str, a))))
    return [l for l in lines if l.startswith('FAIL') and l.split(':')[0].split('/')[-1][:-4] in names]
def strike(t, fn, var, x, z):
    """refPos of the air strike for a target at (x, z), worked out from the script's own lines"""
    body = t.replace('\r\n', '\n').split('function %s()\n' % fn)[1].split('SpawnNew(')[0]
    at = {'x': float(x), 'z': float(z), 'y': 0.0}; loc = {}; about = {'math': math, 'min': min, 'at': at, '__builtins__': {}}
    for l in re.findall(r'^\s*(local way|%s\.[xz]) = ([^\n]*?)(?:\s+--.*)?$' % var, body, re.M):
        v = eval(re.sub(r'\b%s\.([xz])\b' % var, r'at["\1"]', l[1]).replace('math.min', 'min'), about, loc)
        if l[0] == 'local way': loc['way'] = v
        else: at[l[0][-1]] = v
    return at['x'], at['z']
def checks(o):
    bad = []
    for rel in FILES:
        if o['out'][rel] != o['want'][rel]: bad.append('C1 %s is not input + the edits of this layer' % rel)
    bad += ['C2 ' + l[:260] for l in places_outside(o)]
    for rel, (px, pz, _) in SCENES.items():
        old, new = size(o['in'][rel]), size(o['out'][rel])
        for k, a, b, p in zip('XY', old, new, (px, pz)):
            if b < a: bad.append('C3 %s: BorderSize%s %.0f is smaller than before (%.0f)' % (rel, k, b, a))
            if b > CAP: bad.append('C3 %s: BorderSize%s %.0f, the largest map is %d' % (rel, k, b, CAP))
            if b / 2 < min(CAP / 2, p + INSIDE): bad.append('C3 %s: BorderSize%s %.0f, a ship comes to %d: less than %d m to spare' % (rel, k, b, p, INSIDE))
        if o['nav'][rel] < max(new) / 2: bad.append('C3 %s: the .nav covers %.0f m, the border is %.0f m from the middle' % (rel, o['nav'][rel], max(new) / 2))
    for rel, (fn, var, dx, dz, room) in STRIKES.items():
        for x in (-20000, 0, 30000, 44000, 47734, 48234, 49400):
            for z in (-49000, -47743, -46981, -20000, 0, 35000):
                rx, rz = strike(o['out'][rel], fn, var, x, z); far = math.hypot(rx - x, rz - z); same = math.hypot(dx, dz)
                if abs(far - same) > 1: bad.append('C4 %s: %.0f m from a target at (%d, %d), the design is %.0f' % (rel, far, x, z, same)); break
                if rx > 50000 - room or rz > 50000: bad.append('C4 %s: (%.0f, %.0f) for a target at (%d, %d) is outside' % (rel, rx, rz, x, z)); break
                if x + dx <= 50000 - room and math.hypot(rx - x - dx, rz - z - dz) > 0.1: bad.append('C4 %s: a place on the map was changed, target (%d, %d)' % (rel, x, z)); break
            else: continue
            break
    for rel in FILES:
        i = row_of(o['tsv'], rel); f = o['tsv'][i].split('\t') if i is not None else None
        if not f or f[1].split('+')[-1:] != [LAYER] and LAYER not in f[1].split('+'): bad.append('C5 files.tsv does not list %s for %s' % (rel, LAYER))
        elif f[2] == 'True' and not os.path.exists(os.path.join(BEFORE, f[0])): bad.append('C5 before\\%s missing' % f[0])
    return bad


def _sub(rel, a, b):
    def f(o):
        assert a in o['out'][rel], a
        o['out'] = dict(o['out'], **{rel: o['out'][rel].replace(a, b, 1)}); o['want'] = o['out']      # C1 is kept quiet: the other checks must see it by themselves
    return f
def _back(rel): return lambda o: o.update(out=dict(o['out'], **{rel: o['in'][rel]}), want=dict(o['out'], **{rel: o['in'][rel]}))
IJN28, IJN14, SHOGO = SCRIPTS
PLANTS = {
    'one more edit': ('C1', lambda o: o.update(out=dict(o['out'], **{IJN28: o['out'][IJN28] + ' '}))),
    **{'without ' + r.split('/')[-1]: ('C2', _back(r)) for r in FILES},
    'a border of 120 km': ('C3', _sub(M + 'usn/usn_14_phil_sea.scn', 'BorderSizeX = F 100000', 'BorderSizeX = F 120000')),
    'a border made smaller': ('C3', _sub(M + 'ijn/ijn_9_coral.scn', 'BorderSizeY = F 79000', 'BorderSizeY = F 70000')),
    'the old .nav of 12 km': ('C3', lambda o: o.update(nav=dict(o['nav'], **{M + 'usn/usn_17_engano.scn': 12000.0}))),
    'strike put at the border': ('C4', _sub(IJN28, 'math.sqrt(210250000 - way * way)', '0')), 'strike outside': ('C4', _sub(IJN28, 'math.min(14500, 48000 - PlaneSpawn.x)', '14500')),
    'no room for the wings': ('C2', _sub(IJN28, '48000 - PlaneSpawn.x', '49500 - PlaneSpawn.x')),
    'corsairs too far': ('C4', _sub(IJN14, '80000000 - way', '180000000 - way')),
    'strike always turned': ('C4', _sub(IJN28, '48000 - PlaneSpawn.x', '9500 - PlaneSpawn.x')),
    'not listed': ('C5', lambda o: o.update(tsv=[l.replace('+' + LAYER, '').replace(LAYER, 'world') for l in o['tsv']])),
}
def run_checks(plant):
    got = {rel: (find(OUT, rel), find(INPUT, rel)) for rel in FILES}
    lost = [rel for rel, p in got.items() if not all(p)]
    if lost: print('FAIL C1 the layer is not on this stage:', ', '.join(lost)); return 1
    o = {'in': {r: rd(p[1]) for r, p in got.items()}, 'out': {r: rd(p[0]) for r, p in got.items()}, 'tsv': read_tsv()[1], 'nav': {}, 'others': {}}
    o['want'] = {r: edit(r, t) for r, t in o['in'].items()}
    for rel in SCENES:                                                       # the script of each scene and the grid of the planes
        nav = find(OUT, rel[:-4] + '.nav') or find(GAME, rel[:-4] + '.nav'); o['nav'][rel] = nav_half(nav) if nav else 0.0
        for v in set(re.findall(r'StageScript\w*\s*=\s*\w+\s+"([^"\n]+)"', o['out'][rel])):
            s = S + re.sub(r'[\\/]+', '/', v).removesuffix('.lua') + '.lua'; p = find(OUT, s) or find(GAME, s)
            if p: o['others'][s.lower()] = rd(p)
    for rel in SCRIPTS:
        scn = next(M + os.path.relpath(os.path.join(r, f), b).replace('\\', '/') for b in (find(OUT, M[:-1]), find(GAME, M[:-1])) if b for r, _, fs in os.walk(b) for f in fs
                   if f.lower() == rel.split('/')[-1][:-4].lower() + '.scn')
        o['others'][scn.lower()] = rd(find(OUT, scn) or find(GAME, scn))
    glob = find(OUT, 'scripts/global') or ''; base = find(GAME, 'scripts/global')
    for d in (base, glob):
        for f in (os.listdir(d) if d else []):
            if f.lower().endswith('.lua'): o['others']['scripts/global/' + f.lower()] = rd(os.path.join(d, f))
    o['scripts'] = [r.split('/')[-1][:-4] for r in o['others'] if r.startswith(S)]
    bad = checks(o)
    for b in bad: print('FAIL', b)
    if bad: return 1
    print('layer mapedge checks: C1 %d files = input + edits, C2 no place outside in %d missions, C3 %d borders, C4 the distance of 2 air strikes, C5 files.tsv: PASS' % (len(FILES), len(FILES), len(SCENES)))
    if plant:
        missed = []
        for n, (want, f) in PLANTS.items():
            p = dict(o); f(p); b = [x for x in checks(p) if x.startswith(want)]
            print('  plant %-34s %s' % (n, 'caught: ' + b[0][:150] if b else 'MISSED'))
            if not b: missed.append(n)
        print('layer mapedge plants: %d of %d caught' % (len(PLANTS) - len(missed), len(PLANTS)))
        if missed: return 1
    return 0


if __name__ == '__main__':
    if '--revert' in sys.argv: revert(); sys.exit(0)
    if '--check' not in sys.argv: apply()
    sys.exit(run_checks('--plant' in sys.argv))
