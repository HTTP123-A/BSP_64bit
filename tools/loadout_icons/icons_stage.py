# icons_stage.py - the symbols of the weapon sets on the support manager that the game's sheets lack: missile against planes, against ships, cruise
# missile (a missile over the sign of its target, as the stock bombs stand over their weight) and the nuclear bomb of the B-29, whose name in
# bulletclasses.lua was in no sheet. Drawn here, in the size and the silver of the stock payload pictures (55x55 _l, 40x40 _s). Names and rule:
# src/x64/clean/own/planes/loadout_symbol.h, kinds: loadout_kind.h. A sheet common_*.ats is a part of common.ats (scene/texture_atlas.cpp): it loads by itself.
#   python -B tools/loadout_icons/icons_stage.py [GAME] [OUT]      writes the data layer OUT/overlay/interface/textures/common_loadout_icons.{ats,dds}
#                                                                  (new files, nothing of the game is changed; the .dds is never committed)
#   python -B tools/loadout_icons/icons_stage.py --check [GAME] [OUT] [--plant]   every weapon set of every plane class shows a picture of the right kind
#                                                                  and every picture named is in a sheet; --plant: each planted fault must be caught
#   python -B tools/loadout_icons/icons_stage.py --sheet PNG [GAME] [OUT]         contact sheet: old and new at the size of the screen, 1080p and 4K
import os, re, sys
from PIL import Image, ImageDraw, ImageFilter, ImageFont
HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.dirname(os.path.dirname(HERE))
sys.path.insert(0, os.path.join(REPO, 'tools', 'airgroup'))
import lua_tables as L
GAME, OUT = r'C:\BSP\BSP_Source\out\game', os.path.join(REPO, 'out', 'loadout_icons')
NAME, PREFIX, TEX = 'common_loadout_icons', 'interface/textures/common/icons/payload/', os.path.join('interface', 'textures')
SHEET = (256, 128)
BIG, SMALL, S = 55, 40, 8                                                 # cells of the stock sheets; S = supersampling
PLANES = os.path.join(REPO, 'src', 'x64', 'clean', 'own', 'planes')

# ---- drawing. Every shape is a list of polygons in the 55x55 cell; the small picture is the same drawing at its own size, not a shrunk picture
LIGHT, DARK, RIM = (240, 243, 245), (132, 140, 146), (18, 20, 24)
def both(cy, pts): return [[(x, cy + y) for x, y in pts], [(x, cy - y) for x, y in pts]]
def slim(cy=13):                                                          # against planes: thin, sharp nose, small fins in front, large ones behind
    r = 2.4
    return [[(3, cy), (11, cy - r), (52, cy - r), (52, cy + r), (11, cy + r)]] + both(cy, [(15, r), (20, r), (20, r + 4)]) + both(cy, [(41, r), (52, r), (52, r + 6.5), (47, r + 6.5)])
def round_nose(x, cy, r): return [(x + r * 1.5 * (1 - (1 - (k / 8) ** 2) ** 0.5), cy + r * k / 8) for k in range(-8, 9)]
def fat(cy=13):                                                           # against ships: thick, round nose, four short wings and fins
    r = 4.6
    return [round_nose(4, cy, r) + [(47, cy + r), (47, cy - r)], [(46, cy - 3), (51, cy - 3), (51, cy + 3), (46, cy + 3)]] + \
        both(cy, [(23, r), (31, r), (33, r + 4.6), (29, r + 4.6)]) + both(cy, [(40, r), (47, r), (50, r + 4.6), (45, r + 4.6)])
def winged(cy=14):                                                        # cruise missile: a small aeroplane without a pilot, seen from above
    r = 3.2
    return [round_nose(4, cy, r) + [(50, cy + r * 0.8), (50, cy - r * 0.8)]] + both(cy, [(24, r), (30, r), (32, 13), (28.5, 13)]) + both(cy, [(44, r * 0.8), (49, r * 0.8), (52, 8), (48, 8)])
def bomb(cy=11):
    r = 5
    return [round_nose(10, cy, r) + [(33, cy + r), (39, cy + 2.4), (39, cy - 2.4), (33, cy - r)]] + both(cy, [(37, 2), (46, 2), (46, 6), (41, 6)])
def jet(cx=27.5, y=27):                                                   # the target signs, under the missile
    half = [(0, 0), (1.9, 4), (1.9, 9), (12.5, 17), (12.5, 19.5), (1.9, 17), (1.9, 21), (5.5, 24), (5.5, 26), (0, 24.6)]
    return [[(cx + x, y + v) for x, v in half] + [(cx - x, y + v) for x, v in reversed(half)]]
def ship(y=49):
    return [[(3, y - 9), (52, y - 9), (46, y), (8, y)], [(17, y - 9), (17, y - 14), (38, y - 14), (38, y - 9)], [(22, y - 14), (22, y - 18.5), (30, y - 18.5), (30, y - 14)],
            [(25, y - 18), (25, y - 23), (27, y - 23), (27, y - 18)], [(5, y - 13.5), (14, y - 12.5), (14, y - 9), (10, y - 9), (10, y - 11)], [(42, y - 9), (42, y - 12.5), (50, y - 13.5), (46, y - 11), (46, y - 9)]]
def town(y=51):                                                           # buildings and a chimney on the ground
    return [[(4, y - 3), (51, y - 3), (51, y), (4, y)], [(8, y - 3), (8, y - 13), (18, y - 13), (18, y - 3)], [(20, y - 3), (20, y - 20), (30, y - 20), (30, y - 3)],
            [(32, y - 3), (32, y - 10), (38, y - 14), (38, y - 10), (44, y - 14), (44, y - 3)], [(46, y - 3), (46, y - 19), (49, y - 19), (49, y - 3)]]
def trefoil(cx=27.5, cy=37, r=15):
    from math import cos, sin, pi
    arc = lambda a, q: (cx + q * cos(a), cy - q * sin(a))
    out = [[arc(k * pi / 12, 2.7) for k in range(24)]]
    for a in (0, 2 * pi / 3, 4 * pi / 3): out.append([arc(a + k * pi / 24, r) for k in range(9)] + [arc(a + k * pi / 24, 4.6) for k in range(8, -1, -1)])
    return out

def draw(parts, cell):
    """silver as the stock pictures: each part light on top, dark below, one dark rim of a pixel"""
    out, whole, z = Image.new('RGBA', (cell, cell), (0, 0, 0, 0)), Image.new('L', (cell, cell), 0), cell * S / BIG
    faces = []
    for part in parts:
        m = Image.new('L', (cell * S, cell * S), 0); d = ImageDraw.Draw(m)
        for poly in part: d.polygon([(x * z, y * z) for x, y in poly], fill=255)
        m = m.resize((cell, cell), Image.LANCZOS); box = m.getbbox(); face = Image.new('RGBA', (cell, cell))
        for y in range(box[1], box[3]):
            t = abs((y - box[1]) / max(1, box[3] - box[1] - 1) - 0.35) / 0.65
            ImageDraw.Draw(face).line([(0, y), (cell, y)], fill=tuple(int(LIGHT[i] + (DARK[i] - LIGHT[i]) * t * 0.75) for i in range(3)) + (255,))
        faces.append((face, m)); whole.paste(255, (0, 0), m)
    out.paste(Image.new('RGBA', (cell, cell), RIM + (255,)), (0, 0), whole.filter(ImageFilter.MaxFilter(3)))
    for face, m in faces: out.paste(face, (0, 0), m)
    return out
def placed(part, scale, middle):                                          # a part drawn smaller, the middle of its box at `middle`
    xs, ys = [x for q in part for x, _ in q], [y for q in part for _, y in q]
    cx, cy = (min(xs) + max(xs)) / 2, (min(ys) + max(ys)) / 2
    return [[(middle[0] + (x - cx) * scale, middle[1] + (y - cy) * scale) for x, y in q] for q in part]
def pair(weapon, sign, scale, size=0.74): return [placed(weapon, size, (27.5, 18)), placed(sign, scale, (27.5, 36))]
# the ring of the sets lays a picture on a round disc (frame_circle_s.tga: 46 pixels wide with its shadow for a picture of 36): nothing may stand out of it
DISC = 24.0                                                               # its radius in the 55x55 cell
ZOOM = 1.18                                                               # of the _l picture: it stands in the wide ring of the chosen set, without a disc
PICTURES = {'missile_air': lambda: pair(slim(), jet(), 0.75, 0.70), 'missile_ship': lambda: pair(fat(), ship(), 0.68), 'missile_land': lambda: pair(winged(), town(), 0.67),
            'nuclear_bomb': lambda: pair(bomb(), trefoil(), 0.72, 0.85)}
def outside(parts): return max(((x - 27.5) ** 2 + (y - 27.5) ** 2) ** 0.5 for part in parts for q in part for x, y in q) - DISC
def items():                                                              # (name, picture, left, top): cells begin on the 4-pixel blocks of DXT5
    out = []
    for i, (n, parts) in enumerate(PICTURES.items()):
        out += [(n + '_l.tga', draw([[[(27.5 + (x - 27.5) * ZOOM, 27.5 + (y - 27.5) * ZOOM) for x, y in q] for q in part] for part in parts()], BIG), i * 60, 0), (n + '_s.tga', draw(parts(), SMALL), i * 60, 60)]
    return out

def make(out):
    sheet, lines = Image.new('RGBA', SHEET, (0, 0, 0, 0)), ['TextureAtlas %s.dds' % NAME, '{']
    for name, img, x, y in items():
        sheet.paste(img, (x, y))
        u = [x / SHEET[0], y / SHEET[1], (x + img.width) / SHEET[0], (y + img.height) / SHEET[1]]
        lines += ['\tTextureItem ' + PREFIX + name, '\t{'] + ['\t\tParam %s %.7g' % p for p in zip(('U1', 'V1', 'U2', 'V2'), u)] + ['\t}']
    p = os.path.join(out, 'overlay', TEX); os.makedirs(p, exist_ok=True)
    open(os.path.join(p, NAME + '.ats'), 'w', encoding='ascii', newline='\r\n').write('\n'.join(lines + ['}']) + '\n')
    sheet.save(os.path.join(p, NAME + '.dds'), 'DDS', pixel_format='DXT5')
    print('icons_stage: %d pictures -> %s' % (len(items()), os.path.join(p, NAME + '.{ats,dds}')))

# ---- the sheets of the game and of the layer
def atlas(path):
    """(sheet, [(name, u1, v1, u2, v2)]) the way scene/texture_atlas.cpp takes the text"""
    sheet, out = None, []
    for w in (l.split() for l in open(path, encoding='latin-1')):
        if w[:1] == ['TextureAtlas']: sheet = w[1]
        elif w[:1] == ['TextureItem']: out.append([w[1], 0.0, 0.0, 0.0, 0.0])
        elif w[:1] == ['Param'] and out and w[1] in ('U1', 'V1', 'U2', 'V2'): out[-1][('U1', 'V1', 'U2', 'V2').index(w[1]) + 1] = float(w[2])
    return sheet, out
def key(name): return re.sub(r'\.[^./]*$', '', name.replace('\\', '/').lower().lstrip('/'))
class Sheets:
    """every payload picture of the common_* sheets by its short name (payload/x_l.tga)"""
    def __init__(self, game, out):
        self.at = {}
        for d in (os.path.join(game, TEX), os.path.join(out, 'overlay', TEX)):
            for f in sorted(os.listdir(d)) if os.path.isdir(d) else ():
                if not (f.lower().startswith('common_') and f.lower().endswith('.ats')): continue
                sheet, its = atlas(os.path.join(d, f)); path = os.path.join(d, sheet or '')
                if not os.path.isfile(path): continue
                for n, *uv in its: self.at.setdefault(key(n), []).append((path, uv))
        self.images = {}
    def drawn(self, name): return self.picture(name) is not None and self.picture(name).getchannel('A').getextrema()[1] > 0
    def picture(self, name):
        hit = self.at.get(key('interface/textures/' + name))
        if not hit: return None
        path, uv = hit[0]
        if path not in self.images: self.images[path] = Image.open(path).convert('RGBA')
        im = self.images[path]
        return im.crop((round(uv[0] * im.width), round(uv[1] * im.height), round(uv[2] * im.width), round(uv[3] * im.height)))

# ---- the rule, read from the C++ (one place for the numbers)
def rule():
    k, s, a = (open(p, encoding='utf-8').read() for p in (os.path.join(PLANES, 'loadout_kind.h'), os.path.join(PLANES, 'loadout_symbol.h'),
               os.path.join(PLANES, '..', 'weapons', 'missiles', 'aam_lock.h')))
    kinds = {int(v): n for v, n in re.findall(r'\{(\d+), Kind::(\w+)\}', k)}
    aam = re.search(r'kAirToAir\[\] = \{(.*?)\n\};', a, re.S).group(1)
    kinds.update({int(v): 'MissileAir' for v in re.findall(r'\{(\d+), "', aam)})
    return {'missiles': kinds, 'strength': {n: int(v) for n, v in re.findall(r'\{Kind::(\w+), (\d+)\}', s)},
            'pictures': {n: (x, y) for n, x, y in re.findall(r'\{Kind::(\w+), "([^"]+)", "([^"]+)"\}', s)}}
TYPE_KIND = {'Bomb': 'Bomb', 'Torpedo': 'Torpedo', 'Depthcharge': 'DepthCharge', 'Rocket': 'Rocket', 'Watermine': 'Mine', 'Bullet': 'Gun', 'Artillery': 'Gun', 'Flak': 'Gun',
             'Paratrooper': 'Other', 'Dummytarget': 'Other'}
MISSILE_TYPES = ('Dummykamikazeplane', 'Missile')
PILOTED = (156, 370)                                                      # Ohka, Funryu: they keep the Ohka of their Lua row
# what a picture shows, by its file name: the check compares it with the kind the DATA gives the weapon
SHOWS = [(r'missile_air_', 'MissileAir'), (r'missile_ship_', 'MissileShip'), (r'missile_land_', 'MissileLand'), (r'ohka_', 'Piloted'), (r'(torpedo|torpedo_homing)_[ls]\.', 'Torpedo'),
         (r'(\d+(lbs|kg)|nuclear|level)_?bomb_', 'Bomb'), (r'(rocket|tinytim)_', 'Rocket'), (r'dc_', 'DepthCharge'), (r'paratrooper_', 'Paratrooper')]
def shows(name):
    return next((k for p, k in SHOWS if re.match(p, name.replace('\\', '/').split('/')[-1])), None)

class Data:
    def __init__(self, game):
        t = os.path.join(game, 'scripts', 'datatables')
        read = lambda name, *p: L.read_tables(L.read_file(os.path.join(t, *p)), name)
        self.planes = {n: c for n, c in read('VehicleClass', 'autoload', 'vehicleclasses.lua').items() if isinstance(c.get('Equipments'), dict)}
        self.devices = read('ArcadeTable', 'classtables', 'arcade', 'deviceclasses.lua')
        self.bullets = read('ArcadeTable', 'classtables', 'arcade', 'bulletclasses.lua')
    def sets(self):
        for n, c in sorted(self.planes.items()):
            for k, s in c['Equipments'].items():
                if isinstance(s, dict): yield n, c.get('Name'), k, [d.get('Platform') for d in s.values() if isinstance(d, dict)]
    def bullet(self, platform):
        b = (self.devices.get(platform) or {}).get('Bullet')
        return self.bullets.get(b[1].get('Bullet')) if isinstance(b, dict) and isinstance(b.get(1), dict) else None

def weapon(b, r):
    """(kind by loadout_kind.h, what its picture must show, (small, big) picture as launch.cpp showAsMissile leaves it)"""
    kind, names = (b.get('Type') or '').capitalize(), (b.get('SmallPayloadIcon'), b.get('BigPayloadIcon'))
    if kind in MISSILE_TYPES:
        v = b.get('KamikazePlaneClass'); k = r['missiles'].get(v, 'Other')
        return (k, 'Piloted', names) if v in PILOTED else (k, k, r['pictures'].get(k, names))
    k = TYPE_KIND.get(kind)
    return k, 'Paratrooper' if kind == 'Paratrooper' else k, names
def symbol(platforms, data, r, first=False):
    """the bullet whose picture stands for the set: loadout_symbol.h symbolShot; first = the game's own rule"""
    best = None
    for p in platforms:
        b = data.bullet(p)
        if b is None: continue
        s = r['strength'].get(weapon(b, r)[0], 0)
        if best is None or (not first and s > best[0]): best = (s, b)
    return best and best[1]

ORDER = ['MissileLand', 'MissileShip', 'Torpedo', 'Bomb', 'Rocket', 'DepthCharge', 'MissileAir', 'Piloted', 'Paratrooper', 'Other', 'Gun']   # said by the check itself, not read from the C++
def faults(data, r, sheets, first=False):
    bad, count = [], {}
    for n, name, k, platforms in data.sets():
        where, carried = 'class %d %s set %s' % (n, name, k), []
        for p in dict.fromkeys(platforms):
            b = data.bullet(p)
            if b is None: bad.append('%s: platform %s has no weapon' % (where, p)); continue
            kind, want, _ = weapon(b, r)
            if kind is None or ((b.get('Type') or '').capitalize() in MISSILE_TYPES and kind == 'Other'): bad.append('%s: %s has no kind' % (where, b.get('Name'))); continue
            carried.append(want)
        if not carried: continue
        b = symbol(platforms, data, r, first)
        if (b.get('Type') or '').capitalize() == 'Dummytarget': count['no symbol (gunnery target)'] = count.get('no symbol (gunnery target)', 0) + 1; continue   # tow planes of a test, never offered
        want = min(carried, key=ORDER.index); names = weapon(b, r)[2]
        for pic in names:
            if not pic: bad.append('%s: %s names no picture' % (where, b.get('Name')))
            elif not sheets.drawn(pic): bad.append('%s: %s is in no sheet' % (where, pic))
            elif shows(pic) != want: bad.append('%s: shows %s (%s), its main weapon is %s' % (where, shows(pic), pic.split('/')[-1], want))
        count[want] = count.get(want, 0) + 1
    return bad, count
def sheet_faults(sheets):
    bad = ['%s stands %.1f out of the disc of the ring' % (n, outside(p())) for n, p in PICTURES.items() if outside(p()) > 0]
    for n in PICTURES:
        for s, cell in (('_l', BIG), ('_s', SMALL)):
            hits = sheets.at.get(key(PREFIX + n + s)) or []; pic = sheets.picture('common/icons/payload/' + n + s + '.tga')
            hits = {os.path.basename(h[0]).lower() for h in hits}   # the same sheet in both folders (the overlay is looked at twice) is one sheet
            if len(hits) != 1: bad.append('%s%s is in %d sheets' % (n, s, len(hits)))
            elif pic.size != (cell, cell): bad.append('%s%s is %dx%d, the stock pictures are %dx%d' % ((n, s) + pic.size + (cell, cell)))
    return bad

def check(game, out, plant):
    data, r, sheets = Data(game), rule(), Sheets(game, out)
    bad, count = faults(data, r, sheets); bad += sheet_faults(sheets)
    for b in bad: print('FAIL', b)
    print('icons_stage check: %d sets of %d plane classes: %s' % (sum(count.values()), len(data.planes), ', '.join('%s %d' % x for x in sorted(count.items()))))
    print('PASS' if not bad else '%d faults' % len(bad))
    if bad or not plant: return 1 if bad else 0
    import copy
    def without(name): s = copy.copy(sheets); s.at = {k: v for k, v in sheets.at.items() if not k.endswith(name)}; return faults(data, r, s)[0]
    def ruled(**w): return faults(data, dict(r, **w), sheets)[0]
    def new_missile():
        d = copy.copy(data); d.bullets = dict(data.bullets); d.bullets[200] = dict(data.bullets[200], KamikazePlaneClass=4711); return faults(d, r, sheets)[0]
    def wrong_name():
        d = copy.copy(data); d.bullets = dict(data.bullets); d.bullets[71] = dict(data.bullets[71], SmallPayloadIcon='common/icons/payload/torpedo_s.tga'); return faults(d, r, sheets)[0]
    def too_wide():
        kept = PICTURES['missile_ship']; PICTURES['missile_ship'] = lambda: [fat(), ship()]
        try: return sheet_faults(sheets)
        finally: PICTURES['missile_ship'] = kept
    p, q = r['pictures'], r['strength']
    plants = {'the first platform of the set, as the game took it': lambda: faults(data, r, sheets, first=True)[0], 'a picture is missing in the sheet': lambda: without('missile_land_s'),
              'the layer is not there': lambda: faults(data, r, Sheets(game, os.path.join(out, 'none')))[0], 'plane and ship picture swapped': lambda: ruled(pictures=dict(p, MissileAir=p['MissileShip'])),
              'the missile against planes counts most': lambda: ruled(strength=dict(q, MissileAir=9)), 'a missile nobody has sorted': new_missile, 'a bomb with the name of a torpedo picture': wrong_name,
              'a picture stands out of the disc': too_wide}
    missed = 0
    for name, run in plants.items():
        got = run(); missed += not got
        print('plant %-50s %s' % (name, 'caught (%d): %s' % (len(got), got[0]) if got else 'MISSED'))
    print('plants: %d of %d caught' % (len(plants) - missed, len(plants)))
    return 1 if missed else 0

# ---- to look at: the sizes gui_support_full.lua gives them (icon_s 0.0375 x 0.05, icon_L 0.05 x 0.0667 of the 4:3 screen)
def contact(png, game, out):
    sheets = Sheets(game, out); f = lambda n: ImageFont.truetype('arial.ttf', n)
    row = [('250kg_bomb', 'bomb'), ('torpedo', 'torpedo'), ('rocket', 'rocket'), ('dc', 'depth charge'), ('ohka', 'Ohka'), ('missile_sam', 'until now: AIM-9'), ('missile_asm', 'until now: Tomahawk'),
           ('missile_air', 'NEW against planes'), ('missile_ship', 'NEW against ships'), ('missile_land', 'NEW cruise missile'), ('nuclear_bomb', 'NEW nuclear bomb')]
    img = Image.new('RGBA', (60 + 170 * len(row), 700), (38, 50, 60, 255)); d = ImageDraw.Draw(img); y = 14
    for title, h in (('1080p', 1080), ('4K', 2160)):
        for part, suffix, size in (('ring of the sets', '_s', 0.05), ('chosen set', '_l', 0.066667)):
            n = round(h * size); d.text((10, y), '%s, %s: %d px' % (title, part, n), font=f(16), fill=(255, 220, 120)); y += 24
            for i, (name, text) in enumerate(row):
                pic = sheets.picture('common/icons/payload/%s%s.tga' % (name, suffix))
                x = 30 + 170 * i
                if pic: img.alpha_composite(pic.resize((n, n), Image.BILINEAR), (x, y))
                d.text((x - 10, y + n + 2), text, font=f(13), fill=(220, 220, 220))
            y += n + 28
    os.makedirs(os.path.dirname(os.path.abspath(png)), exist_ok=True); img.crop((0, 0, img.width, y)).save(png); print('icons_stage: contact sheet', png)

def main():
    a = sys.argv[1:]; png = a.pop(a.index('--sheet') + 1) if '--sheet' in a else None
    dirs = [x for x in a if not x.startswith('--')]; game, out = (dirs + [GAME, OUT][len(dirs):])[:2]
    if png: return contact(png, game, out)
    if '--check' in a: return check(game, out, '--plant' in a)
    make(out)
if __name__ == '__main__': sys.exit(main())
