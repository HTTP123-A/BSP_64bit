# make_mock.py - the two missile icons of MISSILE_GROUPS_5_6.md 8.2.4 (approved 17/12; the game gets them through ../icons/make_atlas.py) in the style of the game's
# payload icons (54x54, silver gradient, dark rim, nose to the left) and class icons (32x32, ring + top view), plus a HUD selector line and
# tactical map symbols. Big thick missile = anti-ship / land attack (group 6), slim = SAM / AAM (group 7).
#   python -B tools/msl_groups/icon_mock/make_mock.py [assets dir]   -> tools/msl_groups/icon_mock/*.png (sheet: mock_sheet.png)
import os, re, sys
from PIL import Image, ImageDraw, ImageFilter, ImageFont
HERE = os.path.dirname(os.path.abspath(__file__))
ASSETS = sys.argv[1] if len(sys.argv) > 1 else r'C:\BSP\BSP_Source\assets'
S = 8                                                                  # supersampling

def metal(mask, size, light=(236, 240, 242), dark=(120, 128, 134), rim=(18, 20, 24)):
    """silver like the game's icons: light top, dark bottom, a 1 px dark rim around the shape"""
    m = mask.resize(size, Image.LANCZOS)
    grad = Image.new('RGBA', size)
    for y in range(size[1]):
        t = y / max(1, size[1] - 1)
        c = tuple(int(light[i] + (dark[i] - light[i]) * (0.15 + 0.85 * abs(t - 0.38) / 0.62)) for i in range(3))
        ImageDraw.Draw(grad).line([(0, y), (size[0], y)], fill=c + (255,))
    out = Image.new('RGBA', size, (0, 0, 0, 0))
    edge = m.filter(ImageFilter.MaxFilter(3))
    out.paste(Image.new('RGBA', size, rim + (255,)), (0, 0), edge)
    out.paste(grad, (0, 0), m)
    return out

def side_view(thick):
    """payload icon 54x54, side view, nose left (as rocket_l / torpedo_l)"""
    W = H = 54 * S
    mask = Image.new('L', (W, H), 0); d = ImageDraw.Draw(mask)
    cy = 22 * S
    if thick:   # Harpoon / Tomahawk: fat body, round nose, small stubby wings, cross tail, motor
        r = 6.0 * S; x0, x1 = 6 * S, 46 * S
        d.rectangle([x0 + 6 * S, cy - r, x1, cy + r], fill=255)
        d.pieslice([x0, cy - r, x0 + 12 * S, cy + r], 90, 270, fill=255)
        for sgn in (1, -1):
            d.polygon([(24 * S, cy + sgn * r), (31 * S, cy + sgn * r), (32 * S, cy + sgn * (r + 3.5 * S)), (29 * S, cy + sgn * (r + 3.5 * S))], fill=255)   # wing
            d.polygon([(40 * S, cy + sgn * r), (46 * S, cy + sgn * r), (47.5 * S, cy + sgn * (r + 4.5 * S)), (44.5 * S, cy + sgn * (r + 4.5 * S))], fill=255)  # tail
        d.rectangle([x1 - 1 * S, cy - r * 0.65, x1 + 3 * S, cy + r * 0.65], fill=255)                                   # motor
    else:       # Standard / AIM: long and thin, pointed nose, small canards, larger tail fins
        r = 2.4 * S; x0, x1 = 5 * S, 49 * S
        d.rectangle([x0 + 7 * S, cy - r, x1, cy + r], fill=255)
        d.polygon([(x0, cy), (x0 + 7 * S, cy - r), (x0 + 7 * S, cy + r)], fill=255)
        for sgn in (1, -1):
            d.polygon([(19 * S, cy + sgn * r), (23 * S, cy + sgn * r), (23 * S, cy + sgn * (r + 3 * S))], fill=255)         # canards
            d.polygon([(40 * S, cy + sgn * r), (49 * S, cy + sgn * r), (49 * S, cy + sgn * (r + 6 * S)), (45 * S, cy + sgn * (r + 6 * S))], fill=255)
    return metal(mask, (54, 54))

def label(img, text):
    d = ImageDraw.Draw(img)
    try: f = ImageFont.truetype('arialbd.ttf', 13)
    except OSError: f = ImageFont.load_default()
    w = d.textlength(text, font=f); x = (img.size[0] - w) / 2; y = 32
    for dx in (-1, 0, 1):
        for dy in (-1, 0, 1): d.text((x + dx, y + dy), text, font=f, fill=(18, 20, 24, 255))
    d.text((x, y), text, font=f, fill=(236, 240, 242, 255))
    return img

def map_symbol(thick, tint=None):
    """class / map icon 32x32: a ring and the missile from above, nose up (as dd_s / ohka_s)"""
    W = H = 32 * S
    mask = Image.new('L', (W, H), 0); d = ImageDraw.Draw(mask)
    d.ellipse([1 * S, 1 * S, 31 * S, 31 * S], fill=255); d.ellipse([3 * S, 3 * S, 29 * S, 29 * S], fill=0)
    cx = 16 * S
    if thick:
        r = 3.0 * S
        d.rectangle([cx - r, 9 * S, cx + r, 24 * S], fill=255); d.pieslice([cx - r, 6 * S, cx + r, 12 * S], 180, 360, fill=255)
        for sgn in (1, -1):
            d.polygon([(cx + sgn * r, 14 * S), (cx + sgn * (r + 3 * S), 17 * S), (cx + sgn * (r + 3 * S), 18 * S), (cx + sgn * r, 18 * S)], fill=255)   # stub wings
            d.polygon([(cx + sgn * r, 21 * S), (cx + sgn * (r + 3 * S), 24.5 * S), (cx + sgn * (r + 3 * S), 25.5 * S), (cx + sgn * r, 24 * S)], fill=255)  # tail
    else:
        r = 1.3 * S
        d.rectangle([cx - r, 9 * S, cx + r, 25 * S], fill=255); d.polygon([(cx, 5 * S), (cx - r, 9 * S), (cx + r, 9 * S)], fill=255)
        d.polygon([(cx - r, 12 * S), (cx - 3.5 * S, 14.5 * S), (cx + 3.5 * S, 14.5 * S), (cx + r, 12 * S)], fill=255)
        d.polygon([(cx - r, 20 * S), (cx - 6 * S, 25.5 * S), (cx + 6 * S, 25.5 * S), (cx + r, 20 * S)], fill=255)
    if tint: return metal(mask, (32, 32), light=tint, dark=tuple(int(c * 0.6) for c in tint))
    return metal(mask, (32, 32))

def game_icon(name):
    """a game icon from the atlases, for the side-by-side row"""
    for ats in sorted(os.listdir(os.path.join(ASSETS, 'interface', 'textures'))):
        t = open(os.path.join(ASSETS, 'interface', 'textures', ats), encoding='latin1').read()
        dds = re.match(r'TextureAtlas (\S+)', t).group(1)
        for n, *b in re.findall(r'TextureItem (\S+)\s*\{\s*Param U1 ([\d.]+)\s*Param V1 ([\d.]+)\s*Param U2 ([\d.]+)\s*Param V2 ([\d.]+)', t):
            if n.endswith(name):
                im = Image.open(os.path.join(ASSETS, 'textures', 'interface', 'textures', dds)).convert('RGBA'); W, H = im.size
                u1, v1, u2, v2 = map(float, b)
                return im.crop((int(u1 * W), int(v1 * H), int(u2 * W), int(v2 * H)))
    return Image.new('RGBA', (54, 54))

def main():
    asm, sam = side_view(True), side_view(False)
    asm.save(os.path.join(HERE, 'missile_asm_l.png')); sam.save(os.path.join(HERE, 'missile_sam_l.png'))
    map_symbol(True).save(os.path.join(HERE, 'missile_asm_s.png')); map_symbol(False).save(os.path.join(HERE, 'missile_sam_s.png'))
    Z = 3
    sheet = Image.new('RGBA', (1240, 600), (34, 41, 48, 255)); d = ImageDraw.Draw(sheet)
    try: f, fb = ImageFont.truetype('arial.ttf', 16), ImageFont.truetype('arialbd.ttf', 20)
    except OSError: f = fb = ImageFont.load_default()
    def put(img, x, y, z=Z): sheet.alpha_composite(img.resize((img.size[0] * z, img.size[1] * z), Image.NEAREST), (x, y))
    d.text((20, 12), 'MOCK - missile icons (not wired). x3, beside the game\'s own icons', font=fb, fill=(230, 230, 230))
    d.text((20, 44), 'payload icons 54x54', font=f, fill=(200, 200, 200))
    x = 20
    for img, cap in ((game_icon('payload/rocket_l.tga'), 'game: rocket_l'), (game_icon('payload/torpedo_l.tga'), 'game: torpedo_l'),
                     (label(side_view(True), 'ASM'), 'NEW: anti-ship / land (6)'), (label(side_view(False), 'SAM'), 'NEW: SAM / AAM (7)'),
                     (asm, 'NEW: thick, no label'), (sam, 'NEW: slim, no label')):
        put(img, x, 70); d.text((x, 70 + 54 * Z + 4), cap, font=f, fill=(200, 200, 200)); x += 54 * Z + 40
    y = 70 + 54 * Z + 40
    d.text((20, y), 'class / tactical map 32x32 (white = selector, blue = ours, red = enemy in flight)', font=f, fill=(200, 200, 200)); y += 26
    x = 20
    for img, cap in ((game_icon('class/dd_s.tga'), 'game: dd_s'), (game_icon('class/ohka_s.tga'), 'game: ohka_s'),
                     (map_symbol(True), 'NEW thick'), (map_symbol(False), 'NEW slim'),
                     (map_symbol(True, (120, 170, 255)), 'ours'), (map_symbol(True, (255, 110, 100)), 'enemy ASM'), (map_symbol(False, (255, 110, 100)), 'enemy SAM')):
        put(img, x, y); d.text((x, y + 32 * Z + 4), cap, font=f, fill=(200, 200, 200)); x += 32 * Z + 34
    y += 32 * Z + 40
    d.text((20, y), 'HUD weapon selector (bottom left), 1:1 and x2', font=f, fill=(200, 200, 200)); y += 26
    for row, (icon, text) in enumerate(((asm, 'ANTI-SHIP   RGM-84 Harpoon   2/2   [G] next type'), (sam, 'SAM   SM-2 Standard   8/8'))):
        bar = Image.new('RGBA', (420, 40), (12, 16, 20, 200)); bd = ImageDraw.Draw(bar)
        bar.alpha_composite(icon.crop((0, 8, 54, 38)), (6, 5)); bd.text((66, 11), text, font=f, fill=(236, 240, 242))
        sheet.alpha_composite(bar, (20, y + row * 48))
        sheet.alpha_composite(bar.resize((840, 80), Image.NEAREST).crop((0, 0, 760, 80)), (460, y - 10 + row * 0) if row == 0 else (460, y + 74))
    sheet.save(os.path.join(HERE, 'mock_sheet.png'))
    print('wrote', HERE)
if __name__ == '__main__':
    main()
