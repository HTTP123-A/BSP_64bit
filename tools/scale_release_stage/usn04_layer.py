"""usn04_layer.py - layer of scale_release_stage (24.12, crash2): USN04 (Coral Sea) keeps its fleets inside the map. STAGED only: no install.
The scene's border is x +-16000 (Map/BorderSizeX 32000) and every Japanese ship is placed at x -13806 +-500. usn_19_coralus.lua then moves a whole fleet by a
fixed +-11000: the move west ends at x -24806, outside, and the border rule removes the fleet within a second ("exitzone").
  luaMoveShohoFleetRandomly   draw 2 lost the Shoho group: the game stopped at 0000001C in Objectives_Add (L20.11b, L20.12), or phase 2.5 hung with the C++ fix
  luaMoveMainFleetRandomly    after draw 1 the carriers were lost, after draw 2 the transports
Now a fleet goes to x +11000 or -11000 by the place of its first ship: opposite sides, 5000 m inside the border, east with CarrierPath3 (x 9000), west with
CarrierPath2 (x -9000) as luaShohoManager sends it; the places inside the fleet stay. The scene has no land.
  luaShohoDeadMovie           a Shoho that dies before the first luaShohoManager: DeleteScript(nil) ended the function, phase 3 never came
Looked at and left: the +40000 in z of luaRetreatShohoFleet and of the ending (lines 1246-1294, 1685): SetDeadMeat follows, the fleets are meant to leave; the carriers of
the player stay inside with it (z -20000 + 40000). SpawnNew refPos: Lexington or Yorktown + at most 6500 / 8000 on their paths, inside. Line 964 DeleteScript(IJNFleetManager):
the manager is made in the same tick that completes the objective, never nil there.
Run on a built stage: BSP_STAGE_OUT=<dir> [BSP_GAME=<game>] python -B usn04_layer.py [--check] [--plant] | --revert
Checks: C1 output = input + exactly EDITS; C2 with the places of the scene every ship of the three fleets is inside the border with 2000 m to spare after both draws, and
the two fleets of one phase lie on opposite sides; C3 no DeleteScript of a ShohoManager that may be nil; C4 files.tsv / before\\."""
import hashlib, os, re, shutil, sys

HERE = os.path.dirname(os.path.abspath(__file__))
STAGE = os.environ.get('BSP_STAGE_OUT') or HERE
GAME = os.environ.get('BSP_GAME') or r'C:\BSP\BSP_Source\out\game'
OUT, BEFORE, INPUT = (os.path.join(STAGE, d) for d in ('overlay', 'before', 'usn04_input'))
LAYER = 'usn04'
REL = 'scripts/missions/usn/usn_19_coralus.lua'
SCENE = 'universe/Scenes/missions/usn/usn_19_coralus.scn'
MADE_FROM = '6c8b26f51b9d37cc43008d30fe82e9e0'                              # md5 of the script in B20.11 (L20.11b, L20.12); another input is taken when every EDIT fits once
MARGIN = 2000


def move(cond, tab, fleet, sign):
    """the head of one loop: a fixed step -> the way of the first ship to x +-11000"""
    head = '%s\r\n' % cond
    loop = ('%sfor idx,unit in pairs(Mission.%s) do\r\n%s\tif unit and not unit.Dead then\r\n%s\tlocal unitpos = GetPosition(unit)\r\n' % (tab, fleet, tab, tab))
    old = head + loop + '%s\tunitpos.x = unitpos.x %s 11000\r\n' % (tab, sign)
    new = head + '%slocal way = %s11000 - GetPosition(Mission.%s[1]).x\r\n' % (tab, '-' if sign == '-' else '', fleet) + loop + '%s\tunitpos.x = unitpos.x + way\r\n' % tab
    return old, new
def second(fleet, sign):
    """the transports' loop follows the carriers' in the same branch: found by the end of that one"""
    return move('\t\t\tPutTo(unit, unitpos)\r\n\t\t\tend\r\n\t\tend', '\t\t', fleet, sign)
EDITS = [
    move('\t\tif spawnvalue == 1 then', '\t\t\t', 'IJNShohoFleet', '+'),
    move('\t\telseif spawnvalue == 2 then', '\t\t\t', 'IJNShohoFleet', '-'),
    move('\tif Mission.SpawnStat == 1 then', '\t\t', 'IJNMainFleet', '-'),
    second('IJNTransportFleet', '+'),
    move('\telseif Mission.SpawnStat == 2 then', '\t\t', 'IJNMainFleet', '+'),
    second('IJNTransportFleet', '-'),
    ('\t\tDeleteScript(Mission.ShohoManager)\r\n', '\t\tif Mission.ShohoManager then DeleteScript(Mission.ShohoManager) end\r\n'),
]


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


def edit(t):
    for old, new in EDITS:
        if t.count(old) != 1: sys.exit('usn04_layer: %d places instead of 1 for: %s' % (t.count(old), old.strip().replace('\r\n', ' / ')))
        t = t.replace(old, new)
    return t


def read_tsv():
    ft = os.path.join(STAGE, 'files.tsv'); return ft, open(ft, encoding='utf-8').read().rstrip('\n').split('\n')
def apply():
    ft, lines = read_tsv()
    row = next((i for i, l in enumerate(lines) if i and l.split('\t')[0].lower() == REL), None)
    if row is not None and LAYER in lines[row].split('\t')[1].split('+'): sys.exit('usn04_layer: the overlay already has this layer (--revert first)')
    src = find(OUT, REL); inov = src is not None; src = src or find(GAME, REL)
    t = rd(src); m = hashlib.md5(t.encode('latin-1')).hexdigest(); new = edit(t)
    print('input %s md5 %s%s' % (src, m, '' if m == MADE_FROM else ' (NOT the file this layer was made from, every edit fits)'))
    if inov:
        rel = os.path.relpath(src, OUT).replace('\\', '/')
        if row is None: sys.exit('usn04_layer: %s is in the overlay but not in files.tsv' % rel)
        f = lines[row].split('\t'); f[1] += '+' + LAYER; lines[row] = '\t'.join(f)
    else:
        rel = os.path.relpath(src, GAME).replace('\\', '/'); wr(os.path.join(BEFORE, rel), t); lines.append('%s\t%s\tTrue' % (rel, LAYER))
    wr(os.path.join(INPUT, rel), t); wr(os.path.join(OUT, rel), new)
    open(ft, 'w', encoding='utf-8', newline='\n').write('\n'.join(lines) + '\n')
    print('layer usn04: %d edits in %s, md5 %s' % (len(EDITS), rel, hashlib.md5(new.encode('latin-1')).hexdigest()))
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
    open(ft, 'w', encoding='utf-8', newline='\n').write('\n'.join(keep) + '\n'); shutil.rmtree(INPUT, ignore_errors=True); print('layer usn04 reverted')


# ---- the moves, read out of the script itself (not out of EDITS) and done with the places of the scene
FLEETS = {'IJNShohoFleet': ['Zuiho-class01', 'Takao-class01', 'Mogami-class01', 'Agano-class01'],
          'IJNMainFleet': ['Zuikaku-class01', 'Shokaku-class01', 'Takao-class02', 'Mogami-class02'] + ['Fubuki-class0%d' % i for i in range(2, 8)],
          'IJNTransportFleet': ['Trans1', 'Trans2', 'Trans3', 'Trans4', 'Kuma-class01', 'Trans5', 'Trans6'] + ['Minekaze-class0%d' % i for i in range(1, 6)]}
def places(scn):
    out = {}
    for n, frame in re.findall(r'^entity "([^"]*)" \(\w+\) \{\s*\n\s*localframe ([^;]*);', scn, re.M): v = [float(x) for x in frame.split()]; out[n] = (v[12], v[14])
    return out
LOOP = re.compile(r'(?:local way = (-?\d+) - GetPosition\(Mission\.(\w+)\[1\]\)\.x\r\n\s*)?for idx,unit in pairs\(Mission\.(\w+)\) do\r\n(.*?)PutTo\(unit, unitpos\)', re.S)
def moves(t):
    """{(fleet, draw): x of a ship -> new x}"""
    out = {}
    for fn in ('luaMoveShohoFleetRandomly', 'luaMoveMainFleetRandomly'):
        body = t[t.index('function %s()' % fn):]; body = body[:body.index('\r\nend\r\n')]
        cut = re.search(r'elseif \S+ == 2 then', body).start()
        for draw, part in ((1, body[:cut]), (2, body[cut:])):
            for to, lead, fleet, inner in LOOP.findall(part):
                step = re.search(r'unitpos\.x = unitpos\.x ([+-]) (\w+)', inner)
                out[fleet, draw] = (step.group(1) + step.group(2), int(to) if to else None, lead)
    return out
def checks(o):
    bad = []; t = o['out']
    if t != o['want']: bad.append('C1 the overlay script is not input + the %d edits' % len(EDITS))
    bx, bz = (float(re.search(r'BorderSize%s = F ([\d.]+)' % k, o['scn']).group(1)) / 2 for k in 'XY'); at = places(o['scn']); mv = moves(t); side = {}
    for fleet, names in FLEETS.items():
        for draw in (1, 2):
            if (fleet, draw) not in mv: bad.append('C2 %s has no move for draw %d' % (fleet, draw)); continue
            step, to, lead = mv[fleet, draw]
            way = to - at[names[0]][0] if step == '+way' and lead == fleet else float(step) if 'way' not in step else 1e9
            xs = [at[n][0] + way for n in names]; side[fleet, draw] = xs[0]
            for n, x in zip(names, xs):
                if abs(x) > bx - MARGIN: bad.append('C2 %s draw %d: %s goes to x %.0f, the border is %.0f, %d m to spare wanted' % (fleet, draw, n, x, bx, MARGIN))
                if abs(at[n][1]) > bz: bad.append('C2 %s stands at z %.0f, the border is %.0f' % (n, at[n][1], bz))
    for a, b in ((('IJNShohoFleet', 1), ('IJNShohoFleet', 2)), (('IJNMainFleet', 1), ('IJNTransportFleet', 1)), (('IJNMainFleet', 2), ('IJNTransportFleet', 2)), (('IJNMainFleet', 1), ('IJNMainFleet', 2))):
        if side.get(a, 0) * side.get(b, 0) >= 0: bad.append('C2 %s and %s are not on opposite sides' % (a, b))
    if side.get(('IJNShohoFleet', 1), 0) < 0 or side.get(('IJNMainFleet', 1), 0) > 0: bad.append('C2 a fleet starts on the other side than its CarrierPath')
    for m in re.finditer(r'[^\r\n]*DeleteScript\(Mission\.ShohoManager\)', t):
        if 'if Mission.ShohoManager then' not in m.group(0): bad.append('C3 DeleteScript(Mission.ShohoManager) without a look whether there is one')
    f = next((l.split('\t') for l in o['tsv'][1:] if l.split('\t')[0].lower() == REL), None)
    if not f or LAYER not in f[1].split('+'): bad.append('C4 files.tsv does not list the script for ' + LAYER)
    elif f[2] == 'True' and not os.path.exists(os.path.join(BEFORE, f[0])): bad.append('C4 before\\%s missing' % f[0])
    return bad
def _sub(a, b, n=1):
    def f(o):
        assert a in o['out'], a
        o['out'] = o['want'] = o['out'].replace(a, b, n)                    # C1 is kept quiet: the other checks must see it by themselves
    return f
PLANTS = {
    'not applied': lambda o: o.update(out=o['in'], want=o['in']), 'one more edit': lambda o: o.update(out=o['out'] + ' '),
    'Shoho west by a step': _sub(EDITS[1][1], EDITS[1][0]), 'transports west by a step': _sub(EDITS[5][1], EDITS[5][0]),
    'too near the border': _sub('local way = 11000', 'local way = 15000'), 'both draws east': _sub('local way = -11000 - GetPosition(Mission.IJNShohoFleet', 'local way = 11000 - GetPosition(Mission.IJNShohoFleet'),
    'the wrong leader': _sub('GetPosition(Mission.IJNMainFleet[1])', 'GetPosition(Mission.IJNShohoFleet[1])'),
    'the sides changed': lambda o: o.update(out=o['out'].replace('way = 11000', 'way = @').replace('way = -11000', 'way = 11000').replace('way = @', 'way = -11000'), want=None) or o.update(want=o['out']),
    'manager not looked at': _sub(EDITS[6][1], EDITS[6][0]), 'a smaller map': lambda o: o.update(scn=o['scn'].replace('BorderSizeX = F 32000', 'BorderSizeX = F 24000')),
    'not listed': lambda o: o.update(tsv=[l.replace(LAYER, 'world') for l in o['tsv']])}
def run_checks(plant):
    ov = find(OUT, REL)
    if not ov or not find(INPUT, REL): print('FAIL C1 the layer is not on this stage'); return 1
    o = {'in': rd(find(INPUT, REL)), 'out': rd(ov), 'scn': rd(find(OUT, SCENE) or find(GAME, SCENE)), 'tsv': read_tsv()[1]}; o['want'] = edit(o['in'])
    bad = checks(o)
    for b in bad: print('FAIL', b)
    if bad: return 1
    print('layer usn04 checks: C1 input + %d edits, C2 %d ships inside the map after both draws, C3 the missing manager, C4 files.tsv: PASS' % (len(EDITS), sum(map(len, FLEETS.values()))))
    if plant:
        missed = []
        for n, f in PLANTS.items():
            p = dict(o); f(p); b = checks(p); print('  plant %-26s %s' % (n, 'caught: ' + b[0] if b else 'MISSED'))
            if not b: missed.append(n)
        print('layer usn04 plants: %d of %d caught' % (len(PLANTS) - len(missed), len(PLANTS)))
        if missed: return 1
    return 0


if __name__ == '__main__':
    if '--revert' in sys.argv: revert(); sys.exit(0)
    if '--check' not in sys.argv: apply()
    sys.exit(run_checks('--plant' in sys.argv))
