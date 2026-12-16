# mock.py - draws the draw lists of picker_test (obj/picker/work/*.uil) over the game's title screen, with the game's own textures, as the renderer
# will (ui_layer.h mapping). Offline picture for review, no game run.   python -B tests/picker/mock.py [game folder] [width height]
import os, sys, re
from PIL import Image, ImageChops
H0 = os.path.normpath(os.path.dirname(os.path.abspath(__file__)) + '/../..')
GAME = sys.argv[1] if len(sys.argv) > 1 else r'C:\BSP\BSP_Source\out\game'
W, H = (int(sys.argv[2]), int(sys.argv[3])) if len(sys.argv) > 3 else (1920, 1080)
WORK = os.path.join(H0, 'obj', 'picker', 'work'); OUT = os.path.join(H0, 'obj', 'picker')
S = min(H, W * 3 / 4)
def px(x, y): return W / 2 + (x - 0.5) * S * 4 / 3, H / 2 + (y - 0.5) * S
_tex = {}
def tex(rel):
    if rel not in _tex: _tex[rel] = Image.open(os.path.join(GAME, rel.replace('/', os.sep))).convert('RGBA')
    return _tex[rel]
def quad(c, im, x0, y0, x1, y1, u0, v0, u1, v1, rgba):
    X0, Y0 = px(x0, y0); X1, Y1 = px(x1, y1); w, h = round(X1) - round(X0), round(Y1) - round(Y0)
    if w <= 0 or h <= 0: return
    if im is None: part = Image.new('RGBA', (1, 1), (255, 255, 255, 255))
    else:
        tw, th = im.size; a, b, cc, d = u0 * tw, v0 * th, u1 * tw, v1 * th
        if cc - a < 1: a, cc = a - 0.5, a + 0.5
        if d - b < 1: b, d = b - 0.5, b + 0.5
        part = im.transform((max(1, round(cc - a)), max(1, round(d - b))), Image.EXTENT, (a, b, cc, d), Image.BILINEAR)
    part = part.resize((w, h), Image.BILINEAR)
    col = Image.new('RGBA', part.size, (rgba & 255, rgba >> 8 & 255, rgba >> 16 & 255, rgba >> 24 & 255))
    c.alpha_composite(ImageChops.multiply(part, col), (round(X0), round(Y0)))
# the title screen behind (interface/fe_initial.lua), atlas items found in interface/textures/*.ats
items = {}
for f in os.listdir(os.path.join(GAME, 'interface', 'textures')):
    if f.endswith('.ats'):
        t = open(os.path.join(GAME, 'interface', 'textures', f), errors='replace').read(); dds = re.search(r'TextureAtlas\s+(\S+)', t).group(1).lower()
        for m in re.finditer(r'TextureItem\s+(\S+)\s*\{\s*Param U1 ([\d.]+)\s*Param V1 ([\d.]+)\s*Param U2 ([\d.]+)\s*Param V2 ([\d.]+)', t):
            items[m.group(1).lower().replace('\\', '/')] = ('interface/textures/' + dds, *map(float, m.groups()[1:]))
def icon(c, name, pos, size, pivot=(0.5, 0.5)):
    d, u0, v0, u1, v1 = items['interface/textures/' + name]; x0, y0 = pos[0] - size[0] * pivot[0], pos[1] - size[1] * pivot[1]
    quad(c, tex(d), x0, y0, x0 + size[0], y0 + size[1], u0, v0, u1, v1, 0xFFFFFFFF)
def background():
    c = Image.new('RGBA', (W, H), (0, 0, 0, 255))
    icon(c, 'fe/bg/pic_4.tga', (0.5, 0.5), (1.333333, 0.683333)); icon(c, 'fe/logo_bsp.tga', (0.5, 0.169444), (0.533333, 0.177778))
    return c
def draw(name):
    c = background(); texs = {}
    for l in open(os.path.join(WORK, name + '.uil')):
        p = l.split()
        if p[0] == 'tex': texs[int(p[1])] = tex(p[2])
        else:
            x0, y0, x1, y1, u0, v0, u1, v1 = map(float, p[1:9]); rgba, t = int(p[9]), int(p[10])
            quad(c, texs.get(t), x0, y0, x1, y1, u0, v0, u1, v1, rgba)
    o = os.path.join(OUT, 'mock_%s_%dx%d.png' % (name, W, H)); c.convert('RGB').save(o); print(o)
for n in sorted(f[:-4] for f in os.listdir(WORK) if f.endswith('.uil')): draw(n)
