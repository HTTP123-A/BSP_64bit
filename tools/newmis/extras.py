"""extras.py - scene parts a mission may ask for beyond units, forts, paths and points (dunkirk, 25.12.2026). Used by layer.py; a mission without these
keys gets exactly the scene it got before.
  donor   = 'missions/multi/scene12'      sky, light, sea and haze (g_Environment, g_Ocean, g_PostProcess, g_Weather) of another stock scene
  effects = 'StukaSiren,...'              AffterEffects of the header (so spelled): effects the script starts that no unit brings
  forts   : dict(F(...), y=0.0, legs=10.4, deck=3.2)   a pier piece in the water: its legs reach the ground, its deck is above the sea
            dict(F(...), y=0.0, afloat=True)           a boat or buoy at the surface
            dict(F(...), prop=True)                    scenery: the light stationary prop the game's own scenes use for houses, trucks and buoys; without
                                                       it a full unit is made, which a script can name (GetEntity, SetInvincible, objective marker)
  command = [dict(name, cls, x, z, hdg, party, race)]  command buildings, nested in the landscape as the game has them
  men     = [dict(name, pts=[(x, z)], rows, columns, colgap, speed)]   soldiers who run along a path (scene block traffic), from its start to its end and again.
            The game sets their feet on the ground of the landscape whatever height the path has, so nobody can walk on a pier; and it spreads the
            rows over the whole path: gap = length / rows. The side of the nearest command building (1000 m at most) gives their uniform; none = the enemy's
The sides of the border zones (header BorderZone..) are not here: the game does not read them, every map gets the same pattern; a script sets them with
SetBorderZoneParty.
Checks (N9, with plants in PLANTS): see check()."""
import math, re
import scn

LOOK = ('g_Environment', 'g_Ocean', 'g_PostProcess', 'g_Weather')
MEN_CLASS, MEN_RUN = 'USMarine_shiptraffic', 'us_marine_run_gun'                 # as the 39 stock items with soldiers have them
MEN_RANGE = 1000.0                                                               # m from a point of their path to the command building that gives their side
MEN_GAP = 30.0                                                                   # m between two rows: wider, and the column is a few lost men
MEN_MAX = 120                                                                    # men of one mission


def _block(head, name):
    """(start, end) of the header block "name" { ... } with its line"""
    m = re.search(r'^[ \t]*"%s" \{' % name, head, re.M)
    if not m: raise ValueError('header has no "%s"' % name)
    depth, i = 0, m.end() - 1
    while True:
        depth += {'{': 1, '}': -1}.get(head[i], 0); i += 1
        if depth == 0: return m.start(), i


def header(m, head, read):
    """the header with the mission's look and effects; read(scene path) = text of another scene"""
    if m.get('donor'):
        donor = scn.blocks(read(m['donor']))[0]
        for n in LOOK:
            a, b = _block(head, n); c, d = _block(donor, n)
            head = head[:a] + donor[c:d] + head[b:]
    edits = [(r'(AffterEffects = S )"[^"]*"', r'\1"%s"' % m['effects'])] if m.get('effects') else []
    for pat, rep in edits:
        head, n = re.subn(pat, rep, head, count=1)
        if n != 1: raise ValueError('%s: header has no %s' % (m['id'], pat))
    return head


def nested_names(m): return [c['name'] for c in m.get('command', [])]


def _indent(t): return ''.join('  ' + l + '\r\n' for l in t.replace('\r\n', '\n').rstrip('\n').split('\n'))


def nest(m, block, ground):
    """the landscape block with the mission's command buildings and the paths of its men inside (places relative to the landscape)"""
    if not (m.get('command') or m.get('men')): return block
    ox, oy, oz = scn.pos(block); out = ''
    for c in m.get('command', []):
        out += _indent('\n'.join(['entity "%s" (CommandBuilding) {' % c['name'], '  ' + scn.localframe(c['x'] - ox, c['z'] - oz, c['hdg'], ground(c['x'], c['z']) - oy),
            '  template "Landforts\\CommandBuildings\\Headquarter" ;', '', '  properties (Common, LandFort, CommandBuilding)  {', '    CaptureValue = I 2000000 ;',
            '    InferiorRange = I 0 ;', '    LandingPointRange = I 0 ;', '    LandingRange = I 0 ;', '    "MultiType" {', '    }', '    Party = E Party : %s  ;' % c['party'],
            '    Race = E Races : %s  ;' % c['race'], '    RepairZoneArea = R "" ;', '    Stationary = B false ;', '    Type = E LandFortClasses : %s  ;' % c['cls'],
            '    __SnapToTerrain = B true ;', '  }', '}']))
    for q in m.get('men', []):
        x0, z0 = q['pts'][0][:2]
        lines = ['entity "%s" (Path) {' % q['name'], '  ' + scn.localframe(x0 - ox, z0 - oz, 0, -oy), '  template "Path" ;', '', '  properties (Common, Path)  {',
                 '    Party = E Party : Neutral  ;', '    "PathPoints" {']
        for i, p in enumerate(q['pts']):
            lines += ['      "Point%02d" {' % i, '        Pos = V3 %.4f %.4f %.4f ;' % (p[0] - x0, ground(p[0], p[1]), p[1] - z0), '      }']
        out += _indent('\n'.join(lines + ['    }', '  }', '}']))
    end = block.rstrip().rindex('}')
    return block[:end] + out + block[end:]


def length(pts): return sum(math.dist(a[:2], b[:2]) for a, b in zip(pts, pts[1:]))


def tail(m, plain):
    if not m.get('men'): return plain
    t = 'traffic {\r\n'
    for q in m['men']:
        t += '\r\n'.join(['  item "%s" {' % q['name'], '    path = "%s\\%s"' % (m.get('landscape', 'Landscape 01'), q['name']), '    properties {', '      HP = F 0.0000 ;', '      "anims" {',
            '        %s = F 1.0000 ;' % MEN_RUN, '      }', '      columnDev = F 1.0000 ;', '      columnGap = F %.4f ;' % q.get('colgap', 2.0), '      columns = I %d ;' % q.get('columns', 1),
            '      cyclic = B false ;', '      endPt = I %d ;' % (len(q['pts']) - 1), '      randomFactor = F 0.0100 ;', '      rowCount = I %d ;' % q['rows'], '      rowDev = F 3.0000 ;',
            '      rowGap = F %.4f ;' % (length(q['pts']) / q['rows']), '      speed = F %.4f ;' % q.get('speed', 3.0), '      startPt = I 0 ;', '      "templates" {', '        %s = F 1.0000 ;' % MEN_CLASS,
            '      }', '    }', '  }']) + '\r\n'
    return t + '}' + plain.split('}', 1)[1]


# ---------------------------------------------------------------- checks
def fort_place(m, name, x, y, z, height):
    """None = an ordinary fort (the caller's rule); else the faults of a pier piece or a floating thing"""
    f = next((f for f in m.get('forts', []) if f['name'] == name), None)
    if not f or 'y' not in f: return None
    bad = []
    if f.get('afloat'):
        h = height(x, z)
        if h > -1.0: bad.append('N9 %s %s: a floating thing at (%.0f, %.0f), the ground is at %.1f m' % (m['id'], name, x, z, h))
        if abs(y) > 0.5: bad.append('N9 %s %s: a floating thing at height %.1f m' % (m['id'], name, y))
        return bad
    h = height(x, z)
    if h < y - f['legs'] - 0.5: bad.append('N9 %s %s: pier legs end at %.1f m, the ground is at %.1f m: it hangs in the water' % (m['id'], name, y - f['legs'], h))
    if h > y + f['deck']: bad.append('N9 %s %s: the ground (%.1f m) is above the deck of the pier (%.1f m)' % (m['id'], name, h, y + f['deck']))
    if y + f['deck'] < 1.0: bad.append('N9 %s %s: the deck of the pier is at %.1f m, under the waves' % (m['id'], name, y + f['deck']))
    return bad


def check(m, text, height, classes_text):
    """N9 of one mission: the men have a path in the landscape, on the ground or a deck, close enough to be a column, and an own command building in reach"""
    bad = []
    if not (m.get('men') or m.get('command') or m.get('donor')): return bad
    head, ents, tl = scn.blocks(text)
    land = next((t for n, k, t in ents if k == 'Landscape'), '')
    ox, oy, oz = scn.pos(land)
    def nested(kind): return {a: b for a, b in re.findall(r'^  entity "([^"]*)" \(%s\) \{\s*\n(.*?)^  \}' % kind, land, re.M | re.S)}
    paths, cmds = nested('Path'), nested('CommandBuilding')
    def place(t): v = [float(q) for q in re.search(r'localframe ([^;]*);', t).group(1).split()]; return v[12] + ox, v[13] + oy, v[14] + oz
    hq = []
    for n, t in cmds.items():
        x, y, z = place(t); h = height(x, z); p = re.search(r'Party = E Party : (\w+)', t); hq.append((n, x, z, p and p.group(1)))
        if abs(y - h) > 1.5: bad.append('N9 %s %s: command building at %.1f m, the ground is at %.1f m' % (m['id'], n, y, h))
        if h < 2.0: bad.append('N9 %s %s: command building on ground %.1f m' % (m['id'], n, h))
    items = re.findall(r'^  item "([^"]*)" \{(.*?)^  \}', tl, re.M | re.S); total = 0
    if len(items) != len(m.get('men', [])): bad.append('N9 %s: %d traffic items in the scene, the mission has %d' % (m['id'], len(items), len(m.get('men', []))))
    side = {'allied': 'Allied', 'japanese': 'Japanese'}[m['side']]
    for n, t in items:
        ref = re.search(r'path = "([^"]*)"', t).group(1).split('\\'); num = lambda k: int(re.search(k + r' = I (\d+)', t).group(1))
        if ref[-1] not in paths: bad.append('N9 %s item %s: the landscape has no path %s (the game leaves the men out)' % (m['id'], n, ref[-1])); continue
        cl = re.search(r'"templates" \{\s*(\w+) =', t).group(1)
        if '["ClassName"] = "%s"' % cl not in classes_text: bad.append('N9 %s item %s: no soldier class %s' % (m['id'], n, cl))
        x0, y0, z0 = place(paths[ref[-1]])
        pts = [(x0 + float(a), y0 + float(b), z0 + float(c)) for a, b, c in re.findall(r'Pos = V3 ([-\d.]+) ([-\d.]+) ([-\d.]+)', paths[ref[-1]])]
        if num('endPt') != len(pts) - 1: bad.append('N9 %s item %s: endPt %d, the path has %d points' % (m['id'], n, num('endPt'), len(pts)))
        total += num('rowCount') * num('columns')
        way = length([(x, z) for x, _, z in pts]); gap = (way + (math.dist(pts[0][::2], pts[-1][::2]) if 'cyclic = B true' in t else 0)) / max(1, num('rowCount'))
        if gap > MEN_GAP: bad.append('N9 %s item %s: %d rows on %.0f m of path: %.0f m between two rows, at most %.0f' % (m['id'], n, num('rowCount'), way, gap, MEN_GAP))
        for i, ((ax, ay, az), (bx, by, bz)) in enumerate(zip(pts, pts[1:])):          # every 10 m of the way: dry ground under their feet, where the path says
            steps = max(1, int(math.hypot(bx - ax, bz - az) / 10)); f = 0
            for s in range(steps + 1):
                x, y, z = (a + (b - a) * s / steps for a, b in ((ax, bx), (ay, by), (az, bz)))
                h = height(x, z)
                if abs(y - h) > 1.2 or h < 0.2: bad.append('N9 %s item %s: the path is at %.1f m, the game sets the men on the ground: %.1f m at (%.0f, %.0f)' % (m['id'], n, y, h, x, z)); f = 1; break
            if f: break
        near = sorted((min(math.hypot(x - px, z - pz) for px, _, pz in pts), p, c) for c, x, z, p in hq)
        if not near or near[0][0] > MEN_RANGE: bad.append('N9 %s item %s: no command building within %.0f m: the men would wear the enemy\'s uniform' % (m['id'], n, MEN_RANGE))
        elif near[0][1] != side: bad.append('N9 %s item %s: the nearest command building (%s) is %s' % (m['id'], n, near[0][2], near[0][1]))
    if total > MEN_MAX: bad.append('N9 %s: %d men, at most %d' % (m['id'], total, MEN_MAX))
    if m.get('donor'):
        w = re.search(r'WaveHeight = F ([\d.]+)', head)
        if w and float(w.group(1)) > m.get('max_wave', 1e9): bad.append('N9 %s: WaveHeight %s, the mission wants a sea of at most %g' % (m['id'], w.group(1), m['max_wave']))
    return bad


# ---------------------------------------------------------------- planted faults: name -> (pattern, replacement) on the scene of the mission that has men
PLANTS = {'men_no_path': (r'(  path = "[^"]*\\)Men_East"', r'\1Men_Weat"'),
          'men_no_hq': (r'(entity "Bastion" \(CommandBuilding\).*?Party = E Party : )Allied', r'\g<1>Japanese'),
          'men_in_sea': (r'(entity "Men_Beach" \(Path\).*?"Point01" \{\s*Pos = V3 )([-\d.]+) ([-\d.]+) ([-\d.]+)', r'\g<1>-900.0000 \3 900.0000'),
          'pier_hangs': (r'(entity "Mole_05" \(LandFort\) \{\s*localframe (?:[-\d.]+ ){13})[-\d.]+ ', r'\g<1>9.0000 '),
          'men_on_deck': (r'(entity "Men_Beach" \(Path\).*?"Point01" \{\s*Pos = V3 [-\d.]+ )([-\d.]+)', lambda k: '%s%.4f' % (k.group(1), float(k.group(2)) + 3.3)),
          'men_thin': (r'(rowCount = I )\d+', r'\g<1>6'), 'men_loop': (r'cyclic = B false', 'cyclic = B true'), 'storm': (r'(\bWaveHeight = F )[\d.]+', r'\g<1>500.0000')}


def plant(name):
    pat, rep = PLANTS[name]
    def f(t):
        t2, n = re.subn(pat, rep, t, count=1, flags=re.S)
        if not n: raise SystemExit('plant not placed: %s' % name)
        return t2
    return f
