# loadout_lines.py - the line that says what is in a weapon set of a plane (own/planes/loadout_text.h, drawn by own/menu/loadout_line.cpp):
# its names from the game's Lua tables, and every line of every plane class in every language, measured with the game's fonts. Offline, no game.
#   python -B tools/loadout/loadout_lines.py gen   [--tables T]      writes src/x64/clean/own/planes/loadout_weapons.inc (names only; the rules are in loadout_text.h)
#   python -B tools/loadout/loadout_lines.py check [--tables T] [--data GAME] [--plant] [--list]     exit 0 = all hold
#   python -B tools/loadout/loadout_lines.py dump OUT [--tables T]   the sets as "class set shotKind vehicle rounds shotName" and the lines this twin makes: tests/loadout_text compares
# T = scripts/datatables of a game folder (default assets\tables); GAME = a folder with fonts\ and its languages (default out\game)
# check: the .inc is what gen writes; every weapon of every set has a name, a use and a kind; no empty line; every name and use has a translation in
# every language (data/loc) or is a designation (data/loc/english_allow.tsv); every line is inside its box at the least scale without leaving a weapon out.
# --plant: each of these faults, put in, must be caught.
import os, re, sys
REPO = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
for d in ('airgroup', 'loc', 'loadout'): sys.path.insert(0, os.path.join(REPO, 'tools', d))
import lua_tables as L, airgroup_data as A
TABLES, GAME = A.TABLES, r'C:\BSP\BSP_Source\out\game'
OWN = os.path.join(REPO, 'src', 'x64', 'clean', 'own')
INC = os.path.join(OWN, 'planes', 'loadout_weapons.inc')
FONTS = {'en': '', 'vi': 'bsp_vi', 'ja': 'bsp_ja', 'th': 'bsp_th', 'zh-TW': 'bsp_zh_tw'}
ARIAL15 = 5.0 / 6.0
# Lua Type of a row in Bullets -> ShotClass+8 (own/planes/loadout_kind.h; births.cpp)
SHOT = {'Bomb': 9, 'Torpedo': 10, 'Depthcharge': 11, 'DummyTarget': 12, 'DummyKamikazePlane': 13, 'Paratrooper': 15, 'Flak': 16, 'Rocket': 18, 'WaterMine': 19, 'Missile': 20,
        'Machinegun': 1, 'Artillery': 4}
PLANES = {'Fighter', 'DiveBomber', 'LevelBomber', 'TorpedoBomber', 'SmallReconPlane', 'LargeReconPlane', 'Kamikaze'}
NO_SET = 'no bombs, torpedoes or rockets'                                    # noSetLine() of loadout_text.h
ORDER = ['MissileAir', 'MissileShip', 'MissileLand', 'Torpedo', 'Bomb', 'Rocket', 'DepthCharge', 'Mine', 'Gun', 'Other']

def read(*p): return open(os.path.join(*p), encoding='utf-8').read()

class Data:
    def __init__(self, tables):
        t = lambda *p: L.read_file(os.path.join(tables, *p))
        self.classes = L.read_tables(t('autoload', 'vehicleclasses.lua'), 'VehicleClass')
        self.devices = L.read_tables(t('classtables', 'arcade', 'deviceclasses.lua'), 'ArcadeTable')
        self.bullets = L.read_tables(t('classtables', 'arcade', 'bulletclasses.lua'), 'ArcadeTable')
    def planes(self): return {n: c for n, c in sorted(self.classes.items()) if c.get('Type') in PLANES}
    def shot(self, platform):
        """the row in Bullets the platform drops, or None"""
        d = self.devices.get(platform) or {}
        for v in d.values():
            if isinstance(v, dict) and isinstance(v.get(1), dict) and 'Bullet' in v[1]: return self.bullets.get(v[1]['Bullet'])
        return None
    def sets(self, c):
        """[(number, [(platform, rounds)])] as VehicleClass_ReadLuaFields takes them: numbered from 1 until one is missing"""
        e, out, k = c.get('Equipments') or {}, [], 1
        while isinstance(e.get(k), dict):
            rows = []
            for _, d in sorted(e[k].items(), key=lambda kv: str(kv[0])):
                if not isinstance(d, dict): rows.append((d, 1))
                elif 1 in d: rows.append((d[1], d.get(2, 0)))
                else: rows.append((d.get('Platform'), d.get('Ammo', 0)))
            out.append((k, rows)); k += 1
        return out

# ---- the names, by rule from the rows
def shown_name(bullet, comments):
    """bullet: its row in Bullets; comments: the Comments of the platforms that drop it, lowest number first"""
    name, kind = str(bullet.get('Name') or ''), bullet.get('Type')
    if kind == 'Bomb':
        pounds = [m.group(1) for c in comments for m in [re.search(r'(\d+)\s*lbs?\b', c)] if m]
        if name.startswith('US ') and pounds: return '%s lb bomb' % pounds[0]                       # a US bomb by its pounds, as the air group panel and the library
        m = re.search(r'(\d+)\s*kg', name, re.I)
        if m: return '%s kg%s bomb' % (m.group(1), ' HE' if re.search(r'\bHE\b', name) else '')
        return re.sub(r'^US ', '', name).lower()
    if kind == 'Torpedo': return re.sub(r' \(.*\)$', '', A.weapon(comments[0])[2]) if comments else name
    if kind == 'Depthcharge': return 'depth charge'
    if kind == 'Rocket':
        m = re.match(r"(\d+)'' (\w+)", name)
        return '%sin %s rocket' % m.groups() if m else re.sub(r' (AA|USSR)$', '', name) + ' rocket'
    if kind == 'Paratrooper': return 'paratroopers'
    if kind == 'DummyTarget': return re.sub(r' platform$', '', comments[0]).lower()
    return name

def missile_name(c, air):
    """of the missile's vehicle class: the designation is enough for a missile against planes"""
    name = str(c.get('Name') or '')
    if '.' in name.split(' ')[0]: name = str(c.get('ShortName') or '')                              # a key of the tables (Ohka)
    name = re.sub(r' \(air\)$', '', name)
    return name.split(' ')[0] if air else name

def missile_kinds():
    """{vehicle: kind} of loadout_kind.h and aam_lock.h"""
    out = {int(v): 'MissileAir' for v in re.findall(r'^\s*\{(\d+), "[^"]+", [\d.]+f', re.search(r'kAirToAir\[\] = \{(.*?)\n\};', read(OWN, 'weapons', 'missiles', 'aam_lock.h'), re.S).group(1), re.M)}
    out.update({int(v): k for v, k in re.findall(r'\{(\d+), Kind::(\w+)\}', read(OWN, 'planes', 'loadout_kind.h'))})
    return out

def used(data):
    """the shots of all sets: {row name: (bullet, [comments])}, {vehicle: class}"""
    platforms = sorted({p for c in data.planes().values() for _, rows in data.sets(c) for p, _ in rows if p is not None})
    shots, missiles = {}, {}
    for p in platforms:
        b = data.shot(p)
        if not b: continue
        v = b.get('KamikazePlaneClass')
        if v: missiles[v] = data.classes.get(v) or {}; continue
        shots.setdefault(b.get('Name'), (b, []))[1].append(str((data.devices.get(p) or {}).get('Comment') or ''))
    return shots, missiles

def render(data):
    shots, missiles = used(data)
    kinds = missile_kinds()
    q = lambda s: '"%s"' % s.replace('\\', '\\\\').replace('"', '\\"')
    out = ['// loadout_weapons.inc - WRITTEN BY tools/loadout/loadout_lines.py gen from the game\'s tables (Equipments -> DeviceClass -> Bullets); do not edit by hand.',
           '// The shots of the planes\' weapon sets: the Name of the row in Bullets and what the player reads; the missiles by the number of their vehicle.', '#ifdef LOADOUT_SHOT']
    out += ['LOADOUT_SHOT(%s, %s)' % (q(n), q(shown_name(*shots[n]))) for n in sorted(shots)]
    out += ['#endif', '#ifdef LOADOUT_MISSILE']
    out += ['LOADOUT_MISSILE(%d, %s)' % (v, q(missile_name(missiles[v], kinds.get(v) == 'MissileAir'))) for v in sorted(missiles)]
    return '\n'.join(out + ['#endif', ''])

# ---- the twin of loadout_text.h
def names(text):
    un = lambda s: s.replace('\\"', '"').replace('\\\\', '\\')
    return ({un(a): un(b) for a, b in re.findall(r'^LOADOUT_SHOT\("((?:[^"\\]|\\.)*)", "((?:[^"\\]|\\.)*)"\)', text, re.M)},
            {int(a): un(b) for a, b in re.findall(r'^LOADOUT_MISSILE\((\d+), "((?:[^"\\]|\\.)*)"\)', text, re.M)})

def kind_of(shot, vehicle, kinds):
    if 1 <= shot <= 7 or shot == 16: return 'Gun'
    if shot in (13, 20): return kinds.get(vehicle, 'Other')
    return {9: 'Bomb', 10: 'Torpedo', 11: 'DepthCharge', 18: 'Rocket', 19: 'Mine'}.get(shot, 'Other')

def use_of(kind, shot, row):
    if kind in ('Gun', 'MissileAir'): return 'planes'
    if kind == 'Rocket': return 'planes' if ' AA' in row else 'ships, ground'
    if kind in ('Bomb', 'MissileLand'): return 'ships, ground'
    if kind == 'Torpedo': return 'submarines' if 'homing' in row else 'ships'
    if kind in ('MissileShip', 'Mine'): return 'ships'
    if kind == 'DepthCharge': return 'submarines'
    return {15: 'capture bases', 12: 'practice'}.get(shot, 'other')

def weapon(data, platform):
    """(shot kind, vehicle, row name) as the game's classes give them"""
    b = data.shot(platform)
    return (SHOT.get(b.get('Type'), 0), int(b.get('KamikazePlaneClass') or 0), str(b.get('Name') or '')) if b else None

def parts(weapons, table, kinds):
    """[(kind, name, use, rounds)] of [(shot, vehicle, row, rounds)], in the order of the line"""
    shots, missiles = table
    got = {}
    for shot, vehicle, row, rounds in weapons:
        if rounds <= 0: continue
        k = kind_of(shot, vehicle, kinds)
        key = (missiles.get(vehicle) or shots.get(row) or row or 'weapon', use_of(k, shot, row))
        got[key] = (got[key][0], got[key][1] + rounds) if key in got else (k, rounds)
    return sorted(((k, n, u, r) for (n, u), (k, r) in got.items()), key=lambda p: (ORDER.index(p[0]), -p[3], p[1].encode()))

def line(ps, look=lambda s: s, most=3):
    out, shown = '', ps[:most]
    for i, (_, n, u, r) in enumerate(shown):
        last = i + 1 == len(shown)
        out += '%d x %s' % (r, look(n)) + (' + ' if not last and shown[i + 1][2] == u else ' (%s)' % look(u) + ('' if last else ', '))
    return out + (', ...' if len(ps) > most else '')

# ---- the check
def translations():
    """look(language) -> text or None, from data/loc"""
    import strings
    out = {}
    for l in FONTS:
        if l == 'en': out[l] = lambda s: s; continue
        rows = dict((r.split('\t')[0], r.split('\t')[2]) for r in read(REPO, 'data', 'loc', l + '.tsv').splitlines()[1:] if r.count('\t') >= 2)
        out[l] = lambda s, rows=rows: rows.get(strings.literal_id(s))
    return out

def is_designation(s): return not re.search(r'\b[a-z]{3,}', s)                    # AIM-9, Kh-55, AGM-109 Tomahawk, Ohka: written alike in every language

def least_scale(): return float(re.search(r'kLeastScale = ([\d.]+)f;', read(OWN, 'planes', 'loadout_text.h')).group(1))

def room():
    import layout_line
    return layout_line.TEXT_W * 960.0

THAI_MARKS = {0x0E31} | set(range(0x0E34, 0x0E3B)) | set(range(0x0E47, 0x0E4F))
def width_of(font, text):
    """as the game shows it: a Thai syllable with its marks is one glyph as wide as its letter (tools/loc/fonts.py thai_encode); a letter the installed
    atlas does not have yet (layer 22 draws the atlas from the texts) counts as wide as another of its script"""
    text = ''.join(c for c in text if ord(c) not in THAI_MARKS)
    return font.width(''.join(c if ord(c) in font.g or c == ' ' else '\u8266' if ord(c) >= 0x2E80 else '\u0e23' if 0xE00 <= ord(c) < 0xE80 else 'W' for c in text))

def problems(data, table, kinds, look, fonts, width, scale, inc=None, listed=None):
    bad = []
    if inc is not None and inc != render(data): bad.append('loadout_weapons.inc is not what the tables give now: run gen')
    count, missing = 0, set()
    for n, c in data.planes().items():
        for k, rows in data.sets(c):
            where = 'class %d (%s) set %d' % (n, c.get('Comment'), k)
            weapons = []
            for p, rounds in rows:
                w = weapon(data, p)
                if not w: bad.append('%s: platform %s drops no shot' % (where, p)); continue
                shot, vehicle, row = w
                if not isinstance(rounds, int) or rounds <= 0: bad.append('%s: platform %s with %r rounds' % (where, p, rounds)); continue
                if kind_of(shot, vehicle, kinds) == 'Other' and shot not in (12, 15): bad.append('%s: platform %s has no kind (shot %d, missile %d)' % (where, p, shot, vehicle))
                if not (table[1].get(vehicle) or table[0].get(row)): bad.append('%s: platform %s has no name ("%s", missile %d)' % (where, p, row, vehicle))
                weapons.append((shot, vehicle, row, rounds))
            ps = parts(weapons, table, kinds)
            if not ps: bad.append('%s: empty line' % where); continue
            if len(ps) > 3: bad.append('%s: %d weapons, the line holds 3' % (where, len(ps)))
            for l in FONTS:
                def text(s):
                    t = look[l](s)
                    if t is None and not is_designation(s): missing.add((l, s))
                    return (t or s).replace('|', '')
                t = line(ps, text)
                w = width_of(fonts[l], t); count += 1
                if listed is not None: listed.append((l, w, n, k, t))
                if w * scale > width: bad.append('%s: %s %.0f px wide, %.0f fit at %.2f: "%s"' % (where, l, w, width / scale, scale, t))
    for l in FONTS:
        if look[l](NO_SET) is None: missing.add((l, NO_SET))
        elif width_of(fonts[l], look[l](NO_SET).replace('|', '')) * scale > width: bad.append('%s: "%s" is too wide' % (l, NO_SET))
    bad += ['%s: no translation of "%s"' % m for m in sorted(missing)]
    return bad, count

def main():
    argv = sys.argv[1:]
    def option(name, usual):
        if name not in argv: return usual
        i = argv.index(name); v = argv[i + 1]; del argv[i:i + 2]; return v
    sys.stdout.reconfigure(encoding='utf-8')
    tables, game = option('--tables', TABLES), option('--data', GAME)
    data = Data(tables)
    if argv[:1] == ['gen']:
        open(INC, 'w', encoding='utf-8', newline='').write(render(data)); print('loadout_lines: wrote ' + INC); return 0
    kinds, inc = missile_kinds(), read(INC)
    table = names(inc)
    if argv[:1] == ['dump']:
        n = 0
        with open(argv[1], 'w', encoding='utf-8', newline='') as f:
            for c, row in data.planes().items():
                for k, rows in data.sets(row):
                    ws = [weapon(data, p) + (r,) for p, r in rows]
                    for shot, vehicle, name, r in ws: f.write('w\t%d\t%d\t%s\t%d\n' % (shot, vehicle, name, r))
                    f.write('=\t%d\t%d\t%s\t%s\n' % (c, k, line(parts(ws, table, kinds)), line(parts(ws, table, kinds), most=1))); n += 1
        print('loadout_lines: %d sets -> %s' % (n, argv[1])); return 0
    if argv[:1] != ['check']: sys.exit(__doc__ or 'gen | check | dump OUT')
    import layout, copy
    look = translations()
    fonts = {l: layout.Font(os.path.join(game, 'fonts', f, 'arial18.dat'), None, ARIAL15) for l, f in FONTS.items()}
    width, scale, listed = room(), least_scale(), []
    bad, count = problems(data, table, kinds, look, fonts, width, scale, inc, listed)
    if '--list' in argv:
        for l in FONTS:
            for x in sorted((x for x in listed if x[0] == l), key=lambda x: -x[1])[:4]: print('%-6s %4.0f px  scale %.2f  class %d set %d  %s' % (l, x[1], min(1.0, width / x[1]), *x[2:]))
    if bad: print('FAIL loadout_lines (%d):\n  ' % len(bad) + '\n  '.join(bad[:40])); return 1
    planes = data.planes()
    widest = max(listed, key=lambda x: x[1])
    print('loadout_lines: %d plane classes, %d with sets, %d sets, %d lines in %d languages; widest %.0f px (%s, class %d set %d) in %.0f, scale %.2f, least %.2f'
          % (len(planes), sum(1 for c in planes.values() if data.sets(c)), sum(len(data.sets(c)) for c in planes.values()), count, len(FONTS), widest[1], widest[0], widest[2], widest[3], width, min(1.0, width / widest[1]), scale))
    if '--plant' not in argv: return 0
    first = next(n for n, c in planes.items() if data.sets(c))
    def changed(f): d = copy.copy(data); d.classes = dict(data.classes); d.classes[first] = f(copy.deepcopy(data.classes[first])); return d
    def one(c, rows): c['Equipments'] = {1: rows}; return c
    run = lambda d=data, t=table, k=kinds, lk=look, w=width, s=scale, i=inc: problems(d, t, k, lk, fonts, w, s, i)[0]
    no_word = dict(look, vi=lambda s: None if s == 'submarines' else look['vi'](s))
    plants = {
        'a stale .inc': (run(i=inc.replace('LOADOUT_SHOT(', '//', 1)), 'run gen'),
        'a weapon without a name': (run(t=({n: s for n, s in table[0].items() if s != '1000 lb bomb'}, table[1])), 'has no name'),
        'a missile without a kind': (run(k={v: x for v, x in kinds.items() if v != 1026}), 'has no kind'),
        'an empty set': (run(d=changed(lambda c: one(c, {}))), 'empty line'),
        'a set without rounds': (run(d=changed(lambda c: one(c, {1: {'Platform': 78, 'Ammo': 0}}))), 'rounds'),
        'a platform that is no rack': (run(d=changed(lambda c: one(c, {1: {'Platform': 99999, 'Ammo': 1}}))), 'drops no shot'),
        'four weapons in a set': (run(d=changed(lambda c: one(c, {i: {'Platform': p, 'Ammo': 1} for i, p in enumerate((78, 75, 77, 775))}))), 'the line holds 3'),
        'a missing translation': (run(lk=no_word), 'no translation of "submarines"'),
        'a narrow box': (run(w=width * 0.7), 'px wide'),
        'no smaller letters': (run(s=1.0), 'px wide'),
    }
    missed = 0
    for name, (got, want) in plants.items():
        hit = next((b for b in got if want in b), None)
        print('plant %-28s -> %s' % (name, 'caught: ' + hit[:150] if hit else 'NOT CAUGHT')); missed += not hit
    return 1 if missed else 0

if __name__ == '__main__':
    sys.exit(main())
