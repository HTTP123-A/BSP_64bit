"""beach.py - what a landing needs in a scene (WW2NORM, Normandy): command buildings, landing points with the soldiers' paths, roads and columns of vehicles,
and the light of another scene. layer.py calls entities() / look() when a mission has these keys, check() with the N checks, PLANTS with the plants.
  MISSION['hqs']      [HQ(...)]            CommandBuilding: craft of the other side land at the points that belong to it
  MISSION['landing']  [(name, x, z, hdg)]  LandingPoint on the waterline, hdg = the way inland; one craft per point
  MISSION['roads']    {name: [(x, z), ..]} Path on the ground, a point at least every 40 m, each at the height of the ground
  MISSION['columns']  [COLUMN(...)]        LandConvoy on such a road, hidden until the script calls GenerateObject
  MISSION['sky_of']   (scene, {key: value})  sky, light, sea and weather blocks of another stock scene, single values changed
Rules (all from the game's own landings, Okinawa / Tarawa, and own/ships/landing_ship.cpp):
  a point: ground within -0.8..1.8 m, 3 m of water 100 m out, no land up to 400 m out, 30 m from the next one; one point per craft and side of the beach
  a command building: on land, its points within LandingPointRange, no fort within InferiorRange (those are built anew when it changes its level)
  a road: every point on land and at the height of the ground (1.5 m), no leg steeper than 25 %; a column: its road and its vehicle classes exist"""
import math, re
import scn

BLOCKS = ('g_Environment', 'g_Ocean', 'g_PostProcess', 'g_Weather')
FAR = 1.5
# range of a fort's gun in engine m after the scale and realism layers (shell class of its device; the same numbers as the ships that carry the gun: missionkit/data/gun_new.json)
GUNS = {'coastal_gun_jap': 4619, 'newbunker-small': 5158, 'newbunker-med2': 5158, 'weakbunker-med1': 5158, 'weakbunker-med2': 5158, 'heavy_aa_jap': 2294, 'light_aa_jap': 620, 'bunker-med': 370}
WATER_100, POINT_GAP, STEEP = -3.0, 30.0, 0.25


def HQ(name, cls, vid, x, z, hdg, party, race, point_range, range_, inferior=40, capture=2000000):
    return dict(name=name, cls=cls, vid=vid, x=float(x), z=float(z), hdg=float(hdg), party=party, race=race, point_range=point_range, range=range_, inferior=inferior, capture=capture)


def COLUMN(name, road, types, party, race, speed, gap=25.0):
    """types = up to four LandVehicleClasses names, one behind the other"""
    return dict(name=name, road=road, types=list(types), party=party, race=race, speed=float(speed), gap=float(gap))


def _ent(name, kind, frame, template, groups, lines):
    return '\r\n'.join(['entity "%s" (%s) {' % (name, kind), '  ' + frame, '  template "%s" ;' % template, '', '  properties (%s)  {' % groups] + ['    ' + l for l in lines] + ['  }', '}']) + '\r\n'


def hq_entity(h, ground):
    return _ent(h['name'], 'CommandBuilding', scn.localframe(h['x'], h['z'], h['hdg'], ground(h['x'], h['z'])), 'Landforts\\CommandBuildings\\Command Station', 'Common, LandFort, CommandBuilding',
                ['CaptureRange = I 100 ;', 'CaptureValue = I %d ;' % h['capture'], 'InferiorRange = I %d ;' % h['inferior'], 'LandingPointRange = I %d ;' % h['point_range'],
                 'LandingRange = I %d ;' % h['range'], 'LevelUpSeconds = I 600 ;', '"MultiType" {', '}', 'OwnerPlayer = E Players :"AI control" ;', 'Party = E Party : %s  ;' % h['party'],
                 'Race = E Races : %s  ;' % h['race'], 'RepairZoneArea = RPath "" ;', 'Stationary = B false ;', 'Type = E LandFortClasses : %s  ;' % h['cls'], '__SnapToTerrain = B true ;'])


def ground_path(name, pts, ground):
    x0, z0 = pts[0]; y0 = ground(x0, z0); lines = ['Party = E Party : Neutral  ;', '"PathPoints" {']
    for i, (x, z) in enumerate(pts): lines += ['  "Point%02d" {' % i, '    Pos = V3 %.4f %.4f %.4f ;' % (x - x0, ground(x, z) - y0, z - z0), '  }']
    return _ent(name, 'Path', scn.localframe(x0, z0, 0, y0), 'Path', 'Common, Path', lines + ['}'])


def landing_entities(p, ground):
    """a landing point and the way of its men: up the beach, then round a small square behind the dunes"""
    name, x, z, hdg = p; h = math.radians(hdg); fx, fz = math.sin(h), math.cos(h); at = lambda d, side=0.0: (x + fx * d + fz * side, z + fz * d - fx * side)
    way, end = name + '_Way', name + '_End'
    none = ['  Path = RPath "" ;', '  PathEndZ = RPath "" ;', '  PathEnemy = RPath "" ;', '  PathEnemyEndZ = RPath "" ;', '}']
    lp = _ent(name, 'LandingPoint', scn.localframe(x, z, hdg, 2.0), 'LandingPoint', 'Common, MultiEntity',
              ['LandingTroopType = I 1 ;', '"MultiType" {', '}', 'Party = E Party : Neutral  ;', 'Path1 = R "" ;', 'Path2 = R "" ;', 'Path3 = R "" ;', '"Paths1" {', '  Path = RPath "%s" ;' % way,
               '  PathEndZ = RPath "%s" ;' % end, '  PathEnemy = RPath "" ;', '  PathEnemyEndZ = RPath "" ;', '}', '"Paths2" {'] + none + ['"Paths3" {'] + none)
    return lp + ground_path(way, [at(12), at(45, 6), at(90, -6), at(140)], ground) + ground_path(end, [at(140), at(170, 12), at(185), at(170, -12), at(141)], ground)


def nest_ways(m, text):
    """the ways of the men of a landing, the columns and their roads go INTO the landscape, as in every scene of the game: at the top of the scene they have no parent, and the game reads it unasked.
    A way: it stopped at the first craft on the beach (flights WW2NORM a1 and a3, 25.12: LandingTroops_Construct, the pose of PathObject_GetEntity(way) = null). A column: it stopped when the first one was
    made (d1 and d2, 25.12: LandConvoy_CacheParentAndPlacementLaw 742C10 hangs the vehicles under parent + 3D0)"""
    names = {p[0] + e for p in m.get('landing', []) for e in ('_Way', '_End')} | set(m.get('roads', {})) | {c['name'] for c in m.get('columns', [])}
    if not names: return text
    head, ents, tail = scn.blocks(text); i = next(j for j, (n, k, t) in enumerate(ents) if k == 'Landscape'); land, _, block = ents[i]; ox, oy, oz = scn.pos(block); inside = ''; rest = []
    for n, k, t in ents:
        if k not in ('Path', 'LandConvoy') or n not in names: rest.append((n, k, t)); continue
        x, y, z = scn.pos(t); t = re.sub(r'(localframe (?:\S+ ){12})\S+ \S+ \S+', lambda q: '%s%.4f %.4f %.4f' % (q.group(1), x - ox, y - oy, z - oz), t, count=1)
        inside += ''.join('  ' + l + '\r\n' if l.strip() else '\r\n' for l in t.replace('\r\n', '\n').rstrip().split('\n'))
    end = block.rstrip().rindex('}'); out = ''.join(block[:end] + inside + block[end:] if t is block else t for n, k, t in rest)
    for n in names: out = out.replace('RPath "%s"' % n, 'RPath "%s/%s"' % (land, n)).replace('Path = R "%s"' % n, 'Path = R "%s\\%s"' % (land, n))
    return head + out + tail


def fine(pts, step=40.0):
    """a road with a point at least every `step` metres"""
    out = [pts[0]]
    for (ax, az), (bx, bz) in zip(pts, pts[1:]):
        n = max(1, int(math.ceil(math.hypot(bx - ax, bz - az) / step)))
        out += [(ax + (bx - ax) * i / n, az + (bz - az) * i / n) for i in range(1, n + 1)]
    return out


def column_entity(c, start, ground):
    lines = ['Hidden = B true ;', '"MultiType" {', '}', 'Party = E Party : %s  ;' % c['party'], 'Path = R "%s" ;' % c['road'], 'Race = E Races : %s  ;' % c['race'],
             'RowGap = F %.4f ;' % c['gap'], 'Rows = I %d ;' % len(c['types']), 'Speed = F %.4f ;' % c['speed']]
    for i, t in enumerate(c['types']):
        lines += ['"Type%d" {' % (i + 1)] + (['  Position1 = I %d ;' % i] if i else []) + ['  Type = E LandVehicleClasses : %s  ;' % t, '}']
    return _ent(c['name'], 'LandConvoy', scn.localframe(start[0], start[1], 0, ground(*start)), 'Entities\\LandConvoy', 'Common, LandConvoy, MultiEntity', lines)


def has(m): return any(m.get(k) for k in ('hqs', 'landing', 'roads', 'columns'))


def entities(m, ground):
    roads = {n: fine(p) for n, p in m.get('roads', {}).items()}
    return ''.join([hq_entity(h, ground) for h in m.get('hqs', [])] + [landing_entities(p, ground) for p in m.get('landing', [])] +
                   [ground_path(n, p, ground) for n, p in roads.items()] + [column_entity(c, roads[c['road']][0], ground) for c in m.get('columns', [])])


def land_paths(m): return set(m.get('land_points', ())) | {p[0] + e for p in m.get('landing', []) for e in ('_Way', '_End')} | set(m.get('roads', {}))   # N4 asks for water under every other path and point


# ---------------------------------------------------------------- the light of another scene
def _block(head, name):
    a = re.search(r'^    "%s" \{\r?\n' % name, head, re.M); b = re.compile(r'^    \}\r?\n', re.M).search(head, a.end()) if a else None
    if not b: raise ValueError('header has no block %s' % name)
    return a.start(), b.end()


def look(head, other, values):
    for n in BLOCKS:
        a, b = _block(head, n); c, d = _block(other, n); head = head[:a] + other[c:d] + head[b:]
    for k, v in values.items():                                # the type letter of the header stays: a second one in the value and the game finds no number
        if re.match(r'[A-Z]\d? ', v): raise ValueError('look: %s = %s has a type letter of its own' % (k, v))
        head, n = re.subn(r'^(\s*%s = \w )[^;]*;' % re.escape(k), lambda x: '%s%s ;' % (x.group(1), v), head, flags=re.M)
        if n != 1: raise ValueError('look: %s is %d times in the header' % (k, n))
    return head


# ---------------------------------------------------------------- the checks (N9)
def _points(tx):
    f = scn.frame(tx); return [(f[12] + float(a), f[13] + float(b), f[14] + float(c)) for a, b, c in re.findall(r'Pos = V3 ([-\d.]+) ([-\d.]+) ([-\d.]+)', tx)]


def inside(ents):
    """{name: (kind, text)} of the entities of the landscapes, their text as it would be at the top of the scene"""
    out = {}
    for n, k, tx in ents:
        for t in re.findall(r'(?ms)^  entity "[^"]+" \(\w+\) \{.*?^  \}', tx) if k == 'Landscape' else ():
            t = re.sub('(?m)^  ', '', t); a, b = scn.pos(tx), scn.pos(t); h = re.match(r'entity "([^"]+)" \((\w+)\)', t)
            out[h[1]] = h[2], re.sub(r'(localframe (?:\S+ ){12})\S+ \S+ \S+', lambda q: '%s%.4f %.4f %.4f' % (q[1], a[0] + b[0], a[1] + b[1], a[2] + b[2]), t, count=1), n
    return out


def _int(tx, k): return float(scn.prop(tx, k) or 0)


def check(m, text, height, gun_of, enum_ids, vc):
    """height(x, z) = ground; gun_of(LandFortClasses name) = range of its gun in m; vc = text of the class table"""
    if not has(m): return []
    bad = []; say = lambda s: bad.append('N9 %s: %s' % (m['id'], s)); _, ents, _ = scn.blocks(text); by = {n: (k, tx) for n, k, tx in ents}; low = inside(ents); ways = {'%s/%s' % (v[2], n) for n, v in low.items() if v[0] == 'Path'}
    hqs = [(n, scn.pos(tx), tx) for n, k, tx in ents if k == 'CommandBuilding']; lps = [(n, scn.frame(tx), tx) for n, k, tx in ents if k == 'LandingPoint']
    craft = [(n, scn.pos(tx), scn.prop(tx, 'Party')) for n, k, tx in ents if k == 'LandingShipGen' and scn.enum_of(tx) in ('Higgins', 'LST')]
    d2 = lambda a, b: math.hypot(a[0] - b[0], a[2] - b[2])
    if len(hqs) != len(m.get('hqs', [])) or len(lps) != len(m.get('landing', [])): say('%d command buildings and %d landing points in the scene, want %d and %d' % (len(hqs), len(lps), len(m.get('hqs', [])), len(m.get('landing', []))))
    room = {n: 0 for n, _, _ in hqs}
    for n, f, tx in lps:
        x, z, fx, fz = f[12], f[14], f[8], f[10]; g = height(x, z)
        if not -0.8 <= g <= 1.8: say('landing point %s: ground %.1f m, not on the waterline' % (n, g))
        if height(x - fx * 100, z - fz * 100) > WATER_100: say('landing point %s: only %.1f m of water 100 m out, a craft runs aground on the reef' % (n, -height(x - fx * 100, z - fz * 100)))
        elif max(height(x - fx * d, z - fz * d) for d in range(25, 401, 25)) > 0.2: say('landing point %s: land in the way of the craft' % n)
        if height(x + fx * 60, z + fz * 60) < 1.0: say('landing point %s: no land 60 m ahead, it faces the wrong way' % n)
        own = [(d2((x, 0, z), p), h) for h, p, t in hqs if d2((x, 0, z), p) <= _int(t, 'LandingPointRange')]
        if len(own) != 1: say('landing point %s belongs to %d command buildings, want one' % (n, len(own)))
        else: room[own[0][1]] += 1
        for k in ('Path', 'PathEndZ'):
            r = re.search(r'\b%s = RPath "([^"]+)"' % k, tx)
            if not r or r.group(1) not in ways: say('landing point %s: its %s is not a path inside the landscape' % (n, k))   # at the top of the scene it has no parent: the game stops
    for i, a in enumerate(lps):
        for b in lps[i + 1:]:
            d = math.hypot(a[1][12] - b[1][12], a[1][14] - b[1][14])
            if d < POINT_GAP: say('landing points %s and %s only %.0f m apart' % (a[0], b[0], d))
    want = {n: 0 for n in room}
    for n, p, side in craft:
        near = min(hqs, key=lambda h: d2(p, h[1]))[0] if hqs else None; r = [h for h, q, t in hqs if d2(p, q) <= _int(t, 'LandingRange')]
        if r and r != [near]: say('craft %s is within LandingRange of %s already at its start: it can go to the wrong beach' % (n, ', '.join(r)))
        if near: want[near] += 1
    for n in room:
        if want[n] > room[n]: say('%s has %d landing points for %d craft' % (n, room[n], want[n]))
    for n, p, tx in hqs:
        g = height(p[0], p[2]); ty = scn.enum_of(tx); ids = enum_ids('LandFortClasses')
        if g < 3 or abs(p[1] - g) > FAR: say('command building %s: at %.1f m, the ground is at %.1f m' % (n, p[1], g))
        if ty not in ids or not re.search(r'^VehicleClass\[%d\]\s*=' % ids[ty], vc, re.M): say('command building %s: class %s is not in the game' % (n, ty))
        for fn, k, t2 in ents:
            if k == 'LandFort' and d2(scn.pos(t2), p) <= _int(tx, 'InferiorRange'): say('%s stands within InferiorRange of %s: destroyed, it is built anew' % (fn, n))
    for n in m.get('roads', {}):
        if low.get(n, (0,))[0] != 'Path': say('road %s is not in the landscape' % n); continue
        pts = _points(low[n][1])
        for a, b in zip(pts, pts[1:]):
            if abs(b[1] - a[1]) > STEEP * max(1.0, d2(a, b)): say('road %s: %.0f %% steep at (%.0f, %.0f)' % (n, 100 * abs(b[1] - a[1]) / d2(a, b), a[0], a[2])); break
        for x, y, z in pts:
            g = height(x, z)
            if g < 1.0 or abs(y - g) > FAR: say('road %s: (%.0f, %.0f) at %.1f m, the ground is at %.1f m' % (n, x, z, y, g)); break
    for c in m.get('columns', []):
        k, tx = low.get(c['name'], (None, ''))[:2]
        if k != 'LandConvoy': say('column %s is not in the landscape' % c['name']); continue      # at the top of the scene it has no parent: the game stops
        r = re.search(r'\bPath = R "([^"]*)"', tx).group(1)
        if r.replace('\\', '/') not in ways: say('column %s: its road "%s" is not in the scene' % (c['name'], r))
        types = re.findall(r'Type = E LandVehicleClasses : (\w+)', tx); ids = enum_ids('LandVehicleClasses')
        if len(types) != len(c['types']): say('column %s has %d vehicles, want %d' % (c['name'], len(types), len(c['types'])))
        for t in types:
            if t not in ids or not re.search(r'^VehicleClass\[%d\]\s*=' % ids[t], vc, re.M): say('column %s: vehicle class %s is not in the game' % (c['name'], t))
    # nobody can be shot at by the shore before the player has done anything
    for fn, k, tx in ents:
        if k != 'LandFort' or scn.prop(tx, 'Party') == 'Party : Neutral' or scn.prop(tx, 'Hidden'): continue
        r = gun_of(scn.enum_of(tx)) or 0; p = scn.pos(tx)
        for u in m['units']:
            if u['hidden'] or u.get('wing') or u['party'] in (scn.prop(tx, 'Party') or ''): continue
            d = d2(scn.pos(by[u['name']][1]), p)
            if d < r: say('%s can hit %s at the start (%.0f m < %.0f m)' % (fn, u['name'], d, r)); break
    return bad


# ---------------------------------------------------------------- the plants: (what is changed in the scene's text)
def _put(t, name, x=None, z=None, y=None, turn=None):
    h, ents, tail = scn.blocks(t); out = ''; hit = 0
    if re.search(r'(?m)^  entity "%s" ' % name, t):                                  # inside a landscape at height 0: only its height can be planted
        return _sub(t, r'(\n  entity "%s" \([^\n]*\n *localframe (?:\S+ ){13})\S+' % name, r'\g<1>%.4f' % y)
    for n, k, tx in ents:
        if n == name:
            hit += 1; f = scn.frame(tx); hd = math.degrees(math.atan2(f[8], f[10])) + (turn or 0)
            tx = re.sub(r'^  localframe [^;]*;', '  ' + scn.localframe(f[12] if x is None else x, f[14] if z is None else z, hd, f[13] if y is None else y), tx, count=1, flags=re.M)
        out += tx
    if hit != 1: raise SystemExit('plant not placed: %s' % name)
    return h + out + tail


def _sub(t, a, b):
    s = re.sub(a, b, t, count=1, flags=re.S)
    if s == t: raise SystemExit('plant not placed: %s' % a)
    return s


def _top(t, name):
    """an entity of a landscape goes to the top of the scene, as the generator had it until 25.12"""
    x = re.search(r'(?ms)^  entity "%s" \(.*?^  \}\r?\n' % name, t); h, ents, tail = scn.blocks(t[:x.start()] + t[x.end():])
    return h + ''.join(e[2] for e in ents) + re.sub('(?m)^  ', '', x[0]) + tail


def plants(m):
    lp, hq, col, road = m['landing'], m['hqs'], m['columns'], sorted(m['roads'])
    reef = m['plant_reef']; fort = m['forts'][0]['name']
    return {'lp_on_reef': lambda t: _put(t, lp[0][0], *reef), 'lp_wrong_way': lambda t: _put(t, lp[0][0], turn=180), 'lp_inland': lambda t: _put(t, lp[0][0], hq[0]['x'], hq[0]['z']),
            'lp_crowded': lambda t: _put(t, lp[1][0], lp[0][1] + 5, lp[0][2] - 4), 'lp_way_on_top': lambda t: t.replace('RPath "Landscape 01/%s_Way"' % lp[2][0], 'RPath "%s_Way"' % lp[2][0]), 'lp_no_way': lambda t: _sub(t, r'entity "%s_Way"' % lp[2][0], 'entity "Way_lost"'),
            'lp_gone': lambda t: _sub(t, r'entity "%s" \(LandingPoint\)' % lp[3][0], 'entity "%s" (NavPoint)' % lp[3][0]),
            'hq_far': lambda t: _sub(t, r'LandingPointRange = I \d+', 'LandingPointRange = I 300'), 'hq_both': lambda t: _sub(t, r'LandingRange = I \d+', 'LandingRange = I 9000'),
            'hq_repairs': lambda t: _put(t, hq[0]['name'], m['forts'][0]['x'] + 20, m['forts'][0]['z'] + 10), 'hq_class': lambda t: _sub(t, r'(\(CommandBuilding\).*?LandFortClasses : )\w+', r'\1CommandPost44'),
            'road_in_air': lambda t: _put(t, road[0], y=250.0), 'road_steep': lambda t: _sub(t, r'(entity "%s" \(Path\).*?"Point03" \{\s*Pos = V3 [-\d.]+ )[-\d.]+' % road[0], r'\g<1>90.0'),
            'column_on_top': lambda t: _top(t, col[0]['name']), 'column_no_road': lambda t: _sub(t, r'(\(LandConvoy\).*?Path = R ")[^"]*', r'\1NoRoad'), 'column_class': lambda t: _sub(t, r'LandVehicleClasses : \w+', 'LandVehicleClasses : Panther'),
            'column_short': lambda t: _sub(t, r'LandVehicleClasses : \w+', 'LandFortClasses : watchtower'), 'fleet_too_near': lambda t: _put(t, m['plant_near'][0], *m['plant_near'][1:])}
