# hud_layout.py - the game's HUD layouts (interface/gui_*.lua) as rectangles on a screen of any size, and a picture of them.
# Used by hud_layout_check.py (the readout plates stay inside their frame at every aspect) and by preview (offline crops before/after).
# Placement model (own/generated_menu/xmenuaa5b40e_01.cpp + calibrated on real frames 1024x768 / 1920x1080):
#   the layout space is 4:3: x 1.0 = H x 4/3 pixels, y 1.0 = H pixels, centred on the screen; a "Right" screen or widget moves +0.14166668 in x
#   when the screen is wider than 4:3 (the game's widescreen flag), "Left" -0.14166668. An icon without Size is its texture at H/720 pixels per texel.
#   Text: font Arial15 = arial18.dat x 5/6, at H/720.
#   python -B tools/hud/hud_layout.py preview GAME OVERLAY OUT.png W H [ship|sub|plane]   (a picture of the HUD with sample values)
import os, re, struct, math

WIDE_SHIFT = 0.14166668
SPACE = 6
FONT_SCALE = {'Arial15': 5.0 / 6.0, 'Arial16': 8.0 / 9.0, 'Arial18': 1.0, 'Arial20': 1.2}
SAMPLE = {}                                                                  # widget -> sample text / digits, set by preview()


def screen_of(path):
    """GuiScreen of a flat layout file: {'pos': (x, y), 'align': str, 'widgets': {name: dict}} (order kept)"""
    s = open(path, 'rb').read().decode('latin-1')
    num = r'(-?[0-9.]+)'
    def vec(block, key, n):
        m = re.search(r'\["%s"\] = \{ %s' % (key, ', '.join([num] * n)), block)
        return tuple(float(m.group(i + 1)) for i in range(n)) if m else None
    pos = re.search(r'GuiScreen\["Pos"\] = \{ %s, %s' % (num, num), s)
    align = re.search(r'GuiScreen\["WideScreenAlign"\] = "(\w+)"', s)
    out = {'pos': (float(pos.group(1)), float(pos.group(2))) if pos else (0.0, 0.0), 'align': align.group(1) if align else '', 'widgets': {}}
    for m in re.finditer(r'GuiScreen\["(\w+)"\] = \{(.*?)\r?\n(?:\t|    )\}', s, re.S):
        b = m.group(2)
        w = {'pos': vec(b, 'Pos', 3), 'size': vec(b, 'Size', 2), 'pivot': vec(b, 'Pivot', 2) or (0.0, 0.0), 'color': vec(b, 'Color', 4) or (1, 1, 1, 1)}
        r = re.search(r'\["Rotate"\] = %s' % num, b); w['rotate'] = float(r.group(1)) if r else 0.0
        w['textures'] = [t.replace('\\\\', '/').replace('\\', '/').lower() for t in re.findall(r'\["Texture"\] = "([^"]+)"', b)]
        a = re.search(r'\["WideScreenAlign"\] = "(\w+)"', b); w['align'] = a.group(1) if a else ''
        a = re.search(r'\["Align"\] = "(\w+)"', b); w['talign'] = a.group(1) if a else 'Left'
        a = re.search(r'\["VerticalAlign"\] = "(\w+)"', b); w['valign'] = a.group(1) if a else 'Top'
        a = re.search(r'\["Font"\] = "(\w+)"', b); w['font'] = a.group(1) if a else None
        if w['pos'] is None: continue
        if m.group(1).endswith('_Group'):                                    # a group: its children at group Pos - Pivot x Size + their Pos
            gx = w['pos'][0] - w['pivot'][0] * (w['size'] or (0, 0))[0]; gy = w['pos'][1] - w['pivot'][1] * (w['size'] or (0, 0))[1]
            for c in re.finditer(r'\["(\w+)"\] = \{(.*?)\r?\n        \}', b, re.S):
                cb = c.group(2)
                cw = {'pos': vec(cb, 'Pos', 3), 'size': vec(cb, 'Size', 2), 'pivot': vec(cb, 'Pivot', 2) or (0.0, 0.0), 'color': vec(cb, 'Color', 4) or (1, 1, 1, 1),
                      'rotate': 0.0, 'align': w['align'], 'talign': 'Left', 'valign': 'Top', 'font': None,
                      'textures': [t.replace('\\', '/').lower() for t in re.findall(r'\["Texture"\] = "([^"]+)"', cb)]}
                if cw['pos'] is None: continue
                cw['pos'] = (gx + cw['pos'][0], gy + cw['pos'][1], cw['pos'][2])
                out['widgets'][c.group(1)] = cw
            continue
        out['widgets'][m.group(1)] = w
    return out


class Atlas:
    """every TextureItem of interface/textures/*.ats: name -> (dds file, u1, v1, u2, v2); pictures loaded when drawn"""
    def __init__(self, *roots):
        self.items, self.sheets, self.roots = {}, {}, roots
        for root in roots:
            d = os.path.join(root, 'interface', 'textures')
            if not os.path.isdir(d): continue
            for f in os.listdir(d):
                if not f.lower().endswith('.ats'): continue
                t = open(os.path.join(d, f), encoding='latin-1').read()
                dds = re.search(r'TextureAtlas\s+(\S+)', t).group(1)
                for n, u1, v1, u2, v2 in re.findall(r'TextureItem\s+(\S+)\s*\{\s*Param U1 (\S+)\s*Param V1 (\S+)\s*Param U2 (\S+)\s*Param V2 (\S+)', t):
                    self.items[n.replace('\\', '/').lower()] = (os.path.join(d, dds), float(u1), float(v1), float(u2), float(v2))
    def find(self, tex):
        return self.items.get('interface/textures/' + tex)
    def texels(self, tex):
        """(w, h) of the texture in texels, None when no atlas has it"""
        it = self.find(tex)
        if not it: return None
        W, H = self.sheet_size(it[0])
        return (round((it[3] - it[1]) * W), round((it[4] - it[2]) * H))
    def sheet_size(self, dds):
        if dds not in self.sheets:
            real = [f for f in os.listdir(os.path.dirname(dds)) if f.lower() == os.path.basename(dds).lower()]
            with open(os.path.join(os.path.dirname(dds), real[0]), 'rb') as f: hdr = f.read(20)
            self.sheets[dds] = (None, struct.unpack('<II', hdr[12:20])[::-1], os.path.join(os.path.dirname(dds), real[0]))
        return self.sheets[dds][1]
    def picture(self, tex):
        from PIL import Image
        it = self.find(tex)
        if not it: return None
        self.sheet_size(it[0])
        im, size, real = self.sheets[it[0]]
        if im is None:
            im = Image.open(real).convert('RGBA'); self.sheets[it[0]] = (im, size, real)
        W, H = im.size
        return im.crop((round(it[1] * W), round(it[2] * H), round(it[3] * W), round(it[4] * H)))


class Font:
    """arial18.dat: u32 count, u16 height, count x {u16 char, f32 top, left, bottom, right, s16 before, u16 advance, u16 width}"""
    def __init__(self, game, scale=5.0 / 6.0):
        b = open(os.path.join(game, 'fonts', 'arial18.dat'), 'rb').read()
        n, self.height = struct.unpack_from('<IH', b, 0)
        self.glyphs, self.scale, self.game = {}, scale, game
        for i in range(n):
            c, top, left, bottom, right, before, adv, width = struct.unpack_from('<HffffhHH', b, 6 + 24 * i)
            self.glyphs[chr(c)] = (top, left, bottom, right, before, adv, width)
        self.glyphs.setdefault(' ', (0.0, 0.0, 0.0, 0.0, 0, SPACE, 0))      # the dat has no space; Arial 0.278 em (measured on frames: 5-7)
        self.sheet = None
    def width(self, text, px):
        """width in pixels of `text` on a screen H pixels high: px = H / 720"""
        return sum(self.glyphs.get(ch, self.glyphs.get('?'))[5] for ch in text) * self.scale * px
    def line_height(self, px): return self.height * self.scale * px
    def draw(self, img, text, x, y, px, colour):
        from PIL import Image
        if self.sheet is None: self.sheet = Image.open(os.path.join(self.game, 'fonts', 'arial18.tga')).convert('RGBA')
        W, H = self.sheet.size
        for ch in text:
            g = self.glyphs.get(ch) or self.glyphs['?']
            top, left, bottom, right, before, adv, width = g
            if right > left:
                cell = self.sheet.crop((round(left * W), round(top * H), round(right * W), round(bottom * H)))
                cw, chh = max(1, round(cell.size[0] * self.scale * px)), max(1, round(cell.size[1] * self.scale * px))
                cell = cell.resize((cw, chh), Image.LANCZOS)
                tint = Image.new('RGBA', cell.size, tuple(int(255 * c) for c in colour[:3]) + (255,))
                a = cell.getchannel('A').point(lambda v: int(v * colour[3]))
                # the font sheet keeps the letter in alpha (white letters)
                tint.putalpha(a)
                img.alpha_composite(tint, (round(x + before * self.scale * px), round(y)))
            x += adv * self.scale * px


class Screen:
    """the pixel frame of one screen size (menu/widgets/widget_update.cpp setFlatProjection: the GUI is laid out for 4:3, or for 16:9 when the
    display is wide; a wide display of another shape gets the 16:9 frame fitted to its width, y scaled by 16:9 / aspect).
    anchor: where that frame sits on a screen of another height ('center' or 'top'; not known from the code, the check tries both)"""
    def __init__(self, W, H, anchor='center'):
        self.W, self.H = W, H
        self.wide = W * 3 > H * 4 + 1
        self.fh = W * 9.0 / 16.0 if self.wide else float(H)                  # height of the GUI frame in pixels
        self.top = 0.0 if (not self.wide or anchor == 'top') else (H - self.fh) / 2.0
        self.unit = self.fh * 4.0 / 3.0
        self.left = (W - self.unit) / 2.0
        self.px = self.fh / 720.0
        self.Hf = self.fh
    def shift(self, align):
        if not self.wide: return 0.0
        return WIDE_SHIFT if align == 'Right' else (-WIDE_SHIFT if align == 'Left' else 0.0)
    def point(self, scr, w, x, y):
        sx = scr['pos'][0] + x + self.shift(w.get('align') or scr['align'])
        sy = scr['pos'][1] + y
        return (self.left + sx * self.unit, self.top + sy * self.fh)


def widget_box(scr, w, sc, atlas, font=None, text=None):
    """(x0, y0, x1, y1) pixels of a widget (before rotation); a text: the box of its written text (or of its Size when no text)"""
    px, py = sc.point(scr, w, w['pos'][0], w['pos'][1])
    if w['font'] and font is not None: font.scale = FONT_SCALE.get(w['font'], 5.0 / 6.0)
    if w['font']:
        bw, bh = w['size'][0] * sc.unit, w['size'][1] * sc.fh
        x0, y0 = px - w['pivot'][0] * bw, py - w['pivot'][1] * bh
        if text is None or font is None: return (x0, y0, x0 + bw, y0 + bh)
        tw, th = font.width(text, sc.px), font.line_height(sc.px)
        tx = x0 if w['talign'] == 'Left' else (x0 + bw - tw if w['talign'] == 'Right' else x0 + (bw - tw) / 2)
        ty = y0 if w['valign'] == 'Top' else (y0 + bh - th if w['valign'] == 'Bottom' else y0 + (bh - th) / 2)
        return (tx, ty, tx + tw, ty + th)
    if w['size']: bw, bh = w['size'][0] * sc.unit, w['size'][1] * sc.fh
    else:
        t = atlas.texels(w['textures'][0]) if w['textures'] else None
        if not t: return None
        bw, bh = t[0] * sc.px, t[1] * sc.px
    x0, y0 = px - w['pivot'][0] * bw, py - w['pivot'][1] * bh
    return (x0, y0, x0 + bw, y0 + bh)


def wrap(font, text, room, px):
    """the lines the game writes in a box `room` pixels wide (text_lines.cpp findLine: break at the last space that fits)"""
    out, words, line = [], text.split(' '), ''
    for wd in words:
        trial = (line + ' ' + wd) if line else wd
        if line and font.width(trial, px) > room: out.append(line); line = wd
        else: line = trial
    return out + [line]


def render(img, scr, sc, atlas, font, values, hidden=(), only=None):
    """draw the screen's icons and texts in geOrder-free file order (back to front by Pos z: larger z further back)"""
    from PIL import Image
    ws = [(n, w) for n, w in scr['widgets'].items() if (only is None or n in only) and n not in hidden]
    ws.sort(key=lambda nw: -nw[1]['pos'][2])
    for n, w in ws:
        col = values.get(n + '#colour', w['color'])
        if col[3] <= 0.0 and n not in values: continue
        if n in values and isinstance(values[n], tuple) and values[n][0] == 'alpha': col = col[:3] + (values[n][1],)
        if w['font']:
            t = values.get(n)
            if not t or isinstance(t, tuple): continue
            font.scale = FONT_SCALE.get(w['font'], 5.0 / 6.0)
            lines = wrap(font, t, w['size'][0] * sc.unit, sc.px)
            for k, part in enumerate(lines):
                x0, y0, x1, y1 = widget_box(scr, w, sc, atlas, font, part)
                y0 += (k - (len(lines) - 1) / 2.0) * font.line_height(sc.px) * 0.85 if w['valign'] == 'Center' else k * font.line_height(sc.px) * 0.85
                font.draw(img, part, x0, y0, sc.px, values.get(n + '#colour', col))
            continue
        if not w['textures']: continue
        frame = values.get(n + '#frame', 0)
        tex = w['textures'][min(frame, len(w['textures']) - 1)]
        pic = atlas.picture(tex)
        if pic is None: continue
        box = widget_box(scr, w, sc, atlas)
        if box is None: continue
        if tex.endswith('speed_num.tga'):                                    # a digit of a HudDigitGauge: one cell of the strip 0..9
            d = values.get(n)
            if d is None or isinstance(d, tuple): continue
            cell = pic.size[1] * 12.0 / 142.0                               # the strip reads 0 9 8 .. 1 0 from the top, 12 texels a digit
            k = (10 - int(d)) % 10 if int(d) else 0
            pic = pic.crop((0, round(k * cell), pic.size[0], round((k + 1) * cell)))
        bw, bh = max(1, round(box[2] - box[0])), max(1, round(box[3] - box[1]))
        pic = pic.resize((bw, bh), Image.LANCZOS)
        if col != (1, 1, 1, 1):
            r, g, b, a = pic.split()
            r = r.point(lambda v: int(v * col[0])); g = g.point(lambda v: int(v * col[1])); b = b.point(lambda v: int(v * col[2]))
            a = a.point(lambda v: int(v * col[3]))
            pic = Image.merge('RGBA', (r, g, b, a))
        rot = values.get(n + '#rotate', w['rotate'])
        if rot:
            # turn round the pivot: pad so the pivot is the middle
            pxp, pyp = sc.point(scr, w, w['pos'][0], w['pos'][1])
            ox, oy = pxp - box[0], pyp - box[1]
            R = int(math.ceil(max(math.hypot(ox, oy), math.hypot(bw - ox, oy), math.hypot(ox, bh - oy), math.hypot(bw - ox, bh - oy)))) + 2
            pad = Image.new('RGBA', (2 * R, 2 * R), (0, 0, 0, 0)); pad.alpha_composite(pic, (int(R - ox), int(R - oy)))
            pad = pad.rotate(-math.degrees(rot), resample=Image.BICUBIC)
            img.alpha_composite(pad, (int(pxp - R), int(pyp - R)))
        else:
            img.alpha_composite(pic, (int(round(box[0])), int(round(box[1]))))
