r"""bombsight_layer.py - layer "bombsight" of scale_release_stage (25.12): art and layout of the level bombers' sight. STAGED only: no install.
  interface/gui_plane.lua                    the game's file, unchanged, + the widgets bomb_sight_* behind it, hidden until own/weapons/bomb_sight.cpp shows them
  interface/gui_selector.lua                 the line of the weapon just chosen ("20x Bomb") a little higher: at 0.40 it lay on the name of the ship under the cross
  interface/textures/game_bomb_sight.dds/.ats   mask (the round window, dark around it), plain dark side, ring, mark of the ship aimed at, arrow of a fighter
No words: the one text line is numbers. bomb_sight.cpp places every widget from the middle of the picture, so one layout serves 4:3 up to 32:9.
Run after the last layer that writes interface/gui_plane.lua (the HUD layouts), or alone:
  python -B bombsight_layer.py stage OUT OVERLAY .. GAME     only the four files go into OUT (a data layer over the overlays; the first folder wins)
  BSP_STAGE_OUT=<dir> python -B bombsight_layer.py [--check] [--plant]
Checks: B1 gui_plane.lua is its input with exactly the widgets behind it; B2 the widgets are the names bomb_sight.cpp asks for; B3 every picture of a widget
is in the atlas list, inside the atlas; B4 the window in the picture has the size of kFramePart (bomb_sight.h) and is clear, the dark is closed around it on
4:3, 16:9, 21:9 and 32:9, the frame fits into 4:3; B5 files.tsv lists the files; B6 the chosen weapon's line ends above the name of the ship aimed at."""
import csv, os, re, sys

from PIL import Image, ImageDraw

HERE = os.path.dirname(os.path.abspath(__file__)); REPO = os.environ.get('BSP_REPO') or os.path.dirname(os.path.dirname(HERE))
STAGE = os.environ.get('BSP_STAGE_OUT') or HERE
GAME = os.environ.get('BSP_GAME') or r'C:\BSP\BSP_Source\out\game'
OUT, BEFORE, INPUT = (os.path.join(STAGE, d) for d in ('overlay', 'before', 'bombsight_input'))
LAYER = 'bombsight'
LUA, DDS, ATS = 'interface/gui_plane.lua', 'interface/textures/game_bomb_sight.dds', 'interface/textures/game_bomb_sight.ats'
PICKED = 'interface/gui_selector.lua'
FILES = (LUA, DDS, ATS, PICKED)
PICKED_AT, PICKED_TO = 0.400, 0.358                                   # middle of the line "20x Bomb" (its text is up to 0.030 high)
NAME_TOP = 0.394                                                      # top of the ship's name and class sign beside the cross (measured on 1920x1080: 432 px of 1080 less the shadow)
CODE = os.path.join(REPO, 'src', 'x64', 'clean', 'own', 'weapons')
FRAME = 0.80                                                          # diameter of the window / height of the picture = kFramePart of bomb_sight.h
SIDE_MIDDLE, SIDE_WIDE = 0.875, 1.0                                   # of a side panel, in page units (4/3 of the height) = kSideMiddle of bomb_sight.cpp
DARK, CLEAR, LINE, WHITE = (6, 8, 10, 190), (6, 8, 10, 0), (235, 235, 220, 150), (255, 255, 255, 255)
ATLAS = (2048, 1024)


# ---- the pictures: drawn larger, then made small
def canvas(n, times, fill=(255, 255, 255, 0)):
    im = Image.new('RGBA', (n * times, n * times), fill); return im, ImageDraw.Draw(im)
def mask(n=1024, s=2):
    im, d = canvas(n, s, DARK); c, r = n * s / 2, n * s * FRAME / 2
    d.ellipse([c - r, c - r, c + r, c + r], fill=CLEAR)
    for rr, w, col in ((r + 14 * s, 14, (28, 30, 32, 255)), (r + 2 * s, 3, (150, 150, 140, 255))): d.ellipse([c - rr, c - rr, c + rr, c + rr], outline=col, width=w * s)
    for a, b in ((-r, -r * .12), (r * .12, r)):                       # flight line and cross line, open in the middle
        d.line([c, c + a, c, c + b], fill=LINE, width=2 * s); d.line([c + a, c, c + b, c], fill=LINE, width=2 * s)
    for k in range(-4, 5):
        if k: p = c + r * k / 5; d.line([c - 8 * s, p, c + 8 * s, p], fill=LINE, width=2 * s); d.line([p, c - 8 * s, p, c + 8 * s], fill=LINE, width=2 * s)
    d.polygon([(c, c - r + 6 * s), (c - 12 * s, c - r + 30 * s), (c + 12 * s, c - r + 30 * s)], fill=(235, 235, 220, 220))   # the way ahead
    return im.resize((n, n), Image.LANCZOS)
def ring(n=256):                                                      # the circle fills 0.92 of the picture = kRingFills of bomb_sight.h
    im, d = canvas(n, 4); m = n * 4; e = m * .04
    d.ellipse([e, e, m - e, m - e], outline=WHITE, width=int(m * .022)); d.ellipse([m * .48, m * .48, m * .52, m * .52], fill=WHITE)
    return im.resize((n, n), Image.LANCZOS)
def lead(n=64):
    im, d = canvas(n, 4); m = n * 4; c = m / 2
    d.line([(c, 20), (m - 20, c), (c, m - 20), (20, c), (c, 20)], fill=WHITE, width=20, joint='curve')
    return im.resize((n, n), Image.LANCZOS)
def arrow(n=64):                                                      # points up; dark rim, so that it shows on any sky
    im, d = canvas(n, 4); m = n * 4
    d.polygon([(m * .5, m * .06), (m * .92, m * .9), (m * .5, m * .7), (m * .08, m * .9)], fill=(0, 0, 0, 200))
    d.polygon([(m * .5, m * .17), (m * .82, m * .81), (m * .5, m * .64), (m * .18, m * .81)], fill=WHITE)
    return im.resize((n, n), Image.LANCZOS)


def atlas():
    """(picture, {name: box})"""
    im, boxes = Image.new('RGBA', ATLAS, (0, 0, 0, 0)), {}
    for name, part, x, y, edge in (('mask', mask(), 0, 0, 0), ('ring', ring(), 1040, 8, 0), ('lead', lead(), 1040, 280, 0), ('arrow', arrow(), 1040, 360, 0),
                                   ('side', Image.new('RGBA', (64, 64), DARK), 1040, 440, 8)):
        im.paste(part, (x, y)); boxes['bomb_sight_' + name] = (x + edge, y + edge, x + part.width - edge, y + part.height - edge)
    return im, boxes
def ats(boxes):
    out = ['TextureAtlas game_bomb_sight.dds', '{']
    for name, (x0, y0, x1, y1) in boxes.items():
        out += ['\tTextureItem interface/textures/gui/hud/%s.tga' % name, '\t{'] + ['\t\tParam %s %.7f' % (k, v) for k, v in (('U1', x0 / ATLAS[0]), ('V1', y0 / ATLAS[1]), ('U2', x1 / ATLAS[0]), ('V2', y1 / ATLAS[1]))] + ['\t}']
    return '\n'.join(out + ['}']) + '\n'


# ---- the widgets
def icon(name, picture, w, h, z, order):
    return ('    GuiScreen["bomb_sight_%s_Icon"] = {\n\t    ["Pos"] = { 0.500000, 0.500000, %.6f },\n\t    ["Size"] = { %.6f, %.6f },\n\t    ["Pivot"] = { 0.500000, 0.500000 },\n'
            '\t    ["Visible"] = false,\n\t    ["geOrder"] = %d,\n\t    ["States"] = {\n\t\t    [1] = {\n\t\t\t    ["Texture"] = "gui/hud/bomb_sight_%s.tga",\n\t\t\t},\n        }\n\t}\n') % (name, z, w, h, order, picture)
def widgets():
    high = lambda h: (h * .75, h)                                     # a square on the 4:3 page
    return ('    -- the bomb sight of the level bombers (tools/scale_release_stage/bombsight_layer.py): shown and placed by own/weapons/bomb_sight.cpp\n' +
            icon('mask', 'mask', *high(1.0), 40, 0) + ''.join(icon(s, 'side', SIDE_WIDE, 1.0, 40, 0) for s in ('left', 'right')) +
            icon('ring', 'ring', *high(.05), 30, 1) + icon('lead', 'lead', *high(.035), 29, 2) + icon('arrow', 'arrow', *high(.05), 28, 2) +
            '    GuiScreen["bomb_sight_info_Text"] = {\n\t    ["Pos"] = { 0.500000, 0.940000, 28.000000 },\n\t    ["Size"] = { 0.300000, 0.030000 },\n\t    ["Pivot"] = { 0.500000, 0.500000 },\n'
            '\t    ["Visible"] = false,\n\t    ["Color"] = { 1.000000, 0.980000, 0.920000, 1.000000 },\n\t    ["geOrder"] = 3,\n\t    ["Font"] = "Arial16",\n\t    ["Align"] = "Center",\n'
            '\t    ["VerticalAlign"] = "Center",\n\t    ["DefaultShadow"] = 1,\n\t}\n')
def picked(t):
    row = re.compile(r'(GuiScreen\["WeaponInfo_Text"\] = \{\s*\["Pos"\] = \{ 0\.500000, )%.6f(?=,)' % PICKED_AT)
    if len(row.findall(t)) != 1: raise SystemExit('bombsight_layer: gui_selector.lua has no line WeaponInfo_Text at %.3f' % PICKED_AT)
    return row.sub(lambda m: m[1] + '%.6f' % PICKED_TO, t)
def edited(t):
    if 'bomb_sight_' in t: raise SystemExit('bombsight_layer: gui_plane.lua already has the widgets')
    nl = '\r\n' if '\r\n' in t else '\n'
    return t + ('' if t.endswith('\n') else nl) + widgets().replace('\n', nl)


# ---- files
def rd(p): return open(p, 'rb').read().decode('latin-1')
def wr(p, t):
    os.makedirs(os.path.dirname(p), exist_ok=True); open(p, 'wb').write(t.encode('latin-1'))
def find(rel, dirs):
    """(folder, path) of the first folder that has it; the letters' case does not matter"""
    for base in dirs:
        cur = base
        for part in rel.split('/'):
            hit = [x for x in os.listdir(cur) if x.lower() == part.lower()] if os.path.isdir(cur) else []
            if not hit: break
            cur = os.path.join(cur, hit[0])
        else: return base, cur
    raise FileNotFoundError(rel)
def rows():
    with open(os.path.join(STAGE, 'files.tsv'), encoding='utf-8') as f: return list(csv.DictReader(f, delimiter='\t'))
def listed(): return {r['file'].lower() for r in rows() if LAYER in r['layer'].split('+')}
def note(rel, was):
    p = os.path.join(STAGE, 'files.tsv'); lines = open(p, encoding='utf-8').read().rstrip('\n').split('\n')
    for i, l in enumerate(lines):
        c = l.split('\t')
        if i and c[0].lower() == rel: c[1] += '+' + LAYER; lines[i] = '\t'.join(c); break
    else: lines.append('\t'.join((rel, LAYER, str(was))))
    open(p, 'w', encoding='utf-8', newline='\n').write('\n'.join(lines) + '\n')
def write(out, src, chosen):
    wr(os.path.join(out, PICKED), picked(chosen))
    im, boxes = atlas(); wr(os.path.join(out, LUA), edited(src)); wr(os.path.join(out, ATS), ats(boxes)); im.save(os.path.join(out, DDS), pixel_format='DXT5')


def apply():
    if listed(): sys.exit('bombsight_layer: the overlay already has this layer')
    base, p = find(LUA, (OUT, GAME)); src = rd(p); wr(os.path.join(INPUT, LUA), src)
    if base == GAME: wr(os.path.join(BEFORE, LUA), src)
    base, p = find(PICKED, (OUT, GAME)); chosen = rd(p); wr(os.path.join(INPUT, PICKED), chosen)
    if base == GAME: wr(os.path.join(BEFORE, PICKED), chosen)
    write(OUT, src, chosen)
    for rel in FILES: note(rel, rel in (LUA, PICKED))
    print('layer bombsight: 7 widgets, 5 pictures')


# ---- checks
def problems(o):
    """o: input, lua, ats (texts), picture (the atlas), code, rules (bomb_sight.cpp / .h), listed (None = not asked)"""
    out = []; names = re.findall(r'GuiScreen\["(bomb_sight_\w+)"\]', o['lua'])
    if o['lua'] != edited(o['input']): out.append('B1 gui_plane.lua is not its input with the widgets')
    asked = set(re.findall(r'"(bomb_sight_\w+_(?:Icon|Text))"', o['code']))
    if set(names) != asked or len(names) != len(set(names)): out.append('B2 layout and bomb_sight.cpp differ: %s' % sorted(set(names) ^ asked))
    boxes = {m[0]: [float(x) for x in m[1:]] for m in re.findall(r'gui/hud/(\w+)\.tga\s*\{\s*Param U1 (\S+)\s*Param V1 (\S+)\s*Param U2 (\S+)\s*Param V2 (\S+)', o['ats'])}
    for pic in re.findall(r'gui/hud/(bomb_sight_\w+)\.tga', o['lua']):
        b = boxes.get(pic)
        if not b or not (0 <= b[0] < b[2] <= 1 and 0 <= b[1] < b[3] <= 1): out.append('B3 no picture %s in the atlas' % pic)
    number = lambda text, name: float(re.search(r'\b%s = ([0-9.]+)f' % name, text).group(1))
    part, middle = number(o['rules'], 'kFramePart'), number(o['code'], 'kSideMiddle')
    a = o['picture'].getchannel('A'); n = 1024; row = [a.getpixel((x, 300)) for x in range(n)]      # a row away from the cross lines and their marks
    clear = [x for x in range(n) if row[x] < 40]; half = ((n * part / 2) ** 2 - (n / 2 - 300) ** 2) ** .5
    if not clear or abs((clear[-1] - clear[0]) / 2 - half) > 6 or max(row[clear[0]:clear[-1] + 1]) > 200: out.append('B4 the window is not %.2f of the height' % part)
    size = {m[0]: float(m[1]) for m in re.findall(r'"bomb_sight_(\w+)_Icon"\] = \{\s*\["Pos"\][^\n]*\s*\["Size"\] = \{ ([0-9.]+)', o['lua'])}
    if middle - size['left'] / 2 > size['mask'] / 2 + 1e-6 or size['left'] != size['right']: out.append('B4 a gap between the mask and a side')
    for w, h in ((4, 3), (16, 9), (21, 9), (32, 9)):
        if middle + size['left'] / 2 < w / h * .75 / 2: out.append('B4 the dark ends inside a %d:%d picture' % (w, h))
    if part > 1.0 or size['mask'] > 1.0: out.append('B4 the frame does not fit into 4:3')
    line = re.search(r'"WeaponInfo_Text"\] = \{\s*\["Pos"\] = \{ [0-9.]+, ([0-9.]+),', o['picked'])
    if o['picked'] != picked(o['chosen']): out.append('B6 gui_selector.lua is not its input with the line moved')
    if not line or float(line[1]) + .015 > NAME_TOP: out.append('B6 the line of the chosen weapon lies on the name of the ship aimed at')
    if o['listed'] is not None: out += ['B5 %s is not in files.tsv' % rel for rel in FILES if rel not in o['listed']]
    return out
def load(out, src, chosen, names): return {'input': src, 'chosen': chosen, 'picked': rd(find(PICKED, (out,))[1]), 'lua': rd(find(LUA, (out,))[1]), 'ats': rd(find(ATS, (out,))[1]), 'picture': Image.open(find(DDS, (out,))[1]).convert('RGBA'),
                                   'code': rd(os.path.join(CODE, 'bomb_sight.cpp')), 'rules': rd(os.path.join(CODE, 'bomb_sight.h')), 'listed': names}
def check(o, plant):
    bad = problems(o)
    for b in bad: print('FAIL ' + b)
    print('bombsight layer: %s' % ('FAIL' if bad else 'B1-B5 PASS'))
    if bad or not plant: return 1 if bad else 0
    dark = o['picture'].copy(); dark.paste(Image.new('RGBA', (1024, 1024), DARK), (0, 0))
    cases = {'other edit': ('B1', {'lua': o['lua'].replace('muhorizont_dr_Icon', 'muhorizont_xx_Icon', 1)}), 'widget lost': ('B2', {'lua': o['lua'].replace('bomb_sight_arrow_Icon', 'bomb_sight_arow_Icon')}),
             'picture lost': ('B3', {'ats': o['ats'].replace('bomb_sight_arrow.tga', 'x.tga')}), 'box outside': ('B3', {'ats': o['ats'].replace('U2 0.5000000', 'U2 1.5000000', 1)}),
             'other window': ('B4', {'rules': o['rules'].replace('kFramePart = 0.80f', 'kFramePart = 0.70f')}), 'no window': ('B4', {'picture': dark}),
             'gap': ('B4', {'code': o['code'].replace('kSideMiddle = 0.875f', 'kSideMiddle = 0.950f')}), 'narrow sides': ('B4', {'code': o['code'].replace('kSideMiddle = 0.875f', 'kSideMiddle = 0.700f')}),
             'old line': ('B6 the line', {'picked': o['chosen']})}
    if o['listed'] is not None: cases['not listed'] = ('B5', {'listed': o['listed'] - {ATS}})
    missed = 0
    for name, (want, change) in cases.items():
        same = all(o[k] is v or o[k] == v for k, v in change.items()); ok = not same and any(p.startswith(want) for p in problems({**o, **change}))
        print('  plant %-14s %s' % (name, 'caught' if ok else 'NOT CAUGHT')); missed += not ok
    return 1 if missed else 0
def run_checks(plant): return check(load(OUT, rd(find(LUA, (INPUT,))[1]), rd(find(PICKED, (INPUT,))[1]), listed()), plant)
def stage(out, dirs, plant):
    src, chosen = rd(find(LUA, dirs)[1]), rd(find(PICKED, dirs)[1]); write(out, src, chosen); return check(load(out, src, chosen, None), plant)


if __name__ == '__main__':
    args = [a for a in sys.argv[1:] if not a.startswith('--')]
    if args[:1] == ['stage']: sys.exit(stage(args[1], args[2:], '--plant' in sys.argv))
    if '--check' not in sys.argv: apply()
    sys.exit(run_checks('--plant' in sys.argv))
