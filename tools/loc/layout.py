"""layout.py - the game's text layout, offline: width of a text in a font, its lines in a box, and a picture of it (same atlas, same rules).

The rules are those of src/x64/clean/own/menu/widgets/text_lines.cpp (findLine / writeLines / writeOneLine), loc breaks included:
  - the menus are made for 960 x 720; a widget's room = Size.x * 960 (pixels of that frame), a line = font height, the next line
    (LineDistance + 1 - 0.15) * height lower (LineDistance 0 unless set);
  - a glyph advances by its advance (the game scales advance and width by the font's scale_ratio when it loads the font, as u16);
  - space = line height / 4, '\\n' ends a line; '##' in lockit texts is a new line too (the game turns it into one);
  - a line breaks at the last space that fits; or after U+200B / between CJK characters (not before 、。」ー..., not after 「（...) when that
    comes later; a word longer than the line is cut where it no longer fits.
Interface layouts (interface/*.lua) are read with a small Lua table reader for the text widgets that have a lockit key as DefaultText.
"""
import os, re
import numpy as np

FONTS = {   # fonts.lua: name -> (file, scale_ratio, uppercase_only)
    'Arial20': ('arial18', 6 / 5, False), 'Arial18': ('arial18', 1.0, False), 'Arial16': ('arial18', 8 / 9, False),
    'Arial15': ('arial18', 5 / 6, False), 'Viper19': ('viper19', 1.0, True), 'ViperTitle': ('viper19', 1.2, True),
}
SCREEN_W, SCREEN_H = 960.0, 720.0
ZWSP = 0x200B


def is_cjk(c):
    return 0x2E80 <= c <= 0x9FFF or 0xAC00 <= c <= 0xD7AF or 0xF900 <= c <= 0xFAFF or 0xFF00 <= c <= 0xFFEF


NO_BREAK_BEFORE = {0x3001, 0x3002, 0xFF0C, 0xFF0E, 0xFF1A, 0xFF1B, 0xFF01, 0xFF1F, 0x300D, 0x300F, 0xFF09, 0x3011, 0x3009, 0x300B, 0x30FC, 0x30FB,
                   0x3005, 0x309D, 0x309E, 0x30FD, 0x30FE, 0x3041, 0x3043, 0x3045, 0x3047, 0x3049, 0x3063, 0x3083, 0x3085, 0x3087, 0x308E, 0x30A1,
                   0x30A3, 0x30A5, 0x30A7, 0x30A9, 0x30C3, 0x30E3, 0x30E5, 0x30E7, 0x30EE, 0x30F5, 0x30F6, 0xFF5E, 0x2026, 0x2025,
                   ord('!'), ord('?'), ord('.'), ord(','), ord(':'), ord(';'), ord(')'), ord(']'), ord('%'), ZWSP}
NO_BREAK_AFTER = {0x300C, 0x300E, 0xFF08, 0x3010, 0x3008, 0x300A, ord('('), ord('[')}


def may_break_between(a, b):
    if a == ZWSP:
        return b not in NO_BREAK_BEFORE
    if not is_cjk(a) and not is_cjk(b):
        return False
    if a == 32 or b == 32:
        return False
    return a not in NO_BREAK_AFTER and b not in NO_BREAK_BEFORE


def upper_latin(c):
    if 0xE0 <= c <= 0xFE and c != 0xF7:
        return c - 0x20
    if 0x100 <= c <= 0x12F or 0x132 <= c <= 0x137 or 0x14A <= c <= 0x177 or 0x1EA0 <= c <= 0x1EFF:
        return c & ~1
    if (0x139 <= c <= 0x148 or 0x179 <= c <= 0x17E) and c % 2 == 0:
        return c - 1
    if c in (0x1A1, 0x1B0):
        return c - 1
    if 0x61 <= c <= 0x7A:
        return c - 0x20
    return c


class Font:
    """a font of the game as loaded: glyphs {code: (u0, v0, u1, v1, before, advance, width)} scaled by scale_ratio, its atlas"""
    def __init__(self, dat, tga, scale=1.0, upper=False):
        import fonts as F
        line, glyphs = F.read_dat(dat)
        self.height = int(line * scale)
        self.upper = upper
        self.g = {}
        for g in glyphs:
            if g['code'] not in self.g:
                self.g[g['code']] = (g['u0'], g['v0'], g['u1'], g['v1'], g['x'], int(g['adv'] * scale), int(g['w'] * scale))
        self.space = int(self.height) // 4                                # Font_LoadGlyphDataAndTextures: (scaled) line height / 4
        self.atlas = F.read_tga(tga) if tga else None
        miss = [c for c in sorted(self.g) if c >= 145]
        self.missing = self.g[miss[0]] if miss else None

    def glyph(self, c):
        if c in (32, 10):
            return (0, 0, 0, 0, 0, self.space, self.space) if c == 32 else (0, 0, 0, 0, 0, 0, 0)
        return self.g.get(c, self.missing)

    def prepare(self, text):
        t = text.replace('##', '\n')
        if self.upper:
            t = ''.join(chr(upper_latin(ord(ch))) for ch in t)
        return t

    def width(self, text):
        """widest line of text (pixels of the 960 x 720 frame) when nothing wraps"""
        return max(sum(self.glyph(ord(ch))[5] for ch in line) for line in self.prepare(text).split('\n'))

    def missing_codes(self, text):
        return sorted({ord(ch) for ch in self.prepare(text) if ord(ch) not in (10, 32) and ord(ch) not in self.g})


def find_line(font, t, start, room):
    """(end, width, spaces) as text_lines.cpp findLine: end = first index of the next line"""
    n = len(t)
    ch = lambda i: t[i] if 0 <= i < n else '\0'
    c = start
    last_space = last_soft = None
    width = 0.0
    soft_w = soft_sp = 0
    spaces, line_w = 0, 0
    blank = True
    while ch(c) != '\0' and ch(c) != '\n':
        if c != start and may_break_between(ord(t[c - 1]), ord(t[c])):
            last_soft, soft_w, soft_sp = c - 1, width, spaces
        wider = font.glyph(ord(t[c]))[5] + width
        if wider > room:
            if last_soft is not None and (last_space is None or last_soft > last_space):
                return last_soft + 1, int(soft_w), soft_sp
            if t[c] == ' ':
                c -= 1
            break
        if t[c] == ' ':
            spaces += 1
            line_w = int(width)
            last_space = c
        else:
            blank = False
        width = wider
        c += 1
    if ch(start) != '\0' and not blank:
        while ch(c) == ' ':
            spaces -= 1
            line_w -= font.space
            c -= 1
    if ch(c) == '\0':
        end = c
    else:
        end = (last_space if spaces and ch(c) != '\n' and last_space is not None else c) + 1
    if not line_w or ch(c) in ('\0', '\n'):
        line_w = int(width)
    if ch(start) != '\0' and end <= start:
        end = start + 1
    return end, line_w, (-1 if ch(c) in ('\0', '\n') else spaces)


def lines(font, text, room):
    """[(text of the line, width)] as writeLines"""
    t = font.prepare(text)
    out, c = [], 0
    while c < len(t):
        if t[c] == ' ' and c != 0 and t[c - 1] != '\n':
            while c < len(t) and t[c] == ' ':
                c += 1
            if c >= len(t):
                break
        end, w, sp = find_line(font, t, c, room)
        out.append((t[c:end].rstrip('\n'), w))
        c = end
    return out


def draw(img, font, text, x, y, room, colour=(230, 220, 190), multiline=True, scale=1.0):
    """draws text into img (RGB uint8 array, pixels of the frame times scale) with its top left at x, y; returns the lines"""
    from PIL import Image
    ls = lines(font, text, room) if multiline else [(font.prepare(text).replace('\n', ' '), font.width(text))]
    step = (1 - 0.15) * font.height
    for i, (line, _) in enumerate(ls):
        pen = 0.0
        for ch in line:
            c = ord(ch)
            if c == 10:
                continue
            u0, v0, u1, v1, before, adv, w = font.glyph(c)
            if c != 32 and w > 0 and font.atlas is not None:
                H, W = font.atlas.shape[:2]
                src = font.atlas[int(round(v0 * H)):int(round(v1 * H)), int(round(u0 * W)):int(round(u1 * W))]
                if src.size:
                    dw, dh = max(1, int(round(w * scale))), max(1, int(round(font.height * scale)))
                    tile = np.array(Image.fromarray(src).resize((dw, dh), Image.BILINEAR)).astype(np.float32) / 255.0
                    px, py = int(round((x + pen + before) * scale)), int(round((y + i * step) * scale))
                    h2, w2 = min(dh, img.shape[0] - py), min(dw, img.shape[1] - px)
                    if h2 > 0 and w2 > 0 and px >= 0 and py >= 0:
                        a = tile[:h2, :w2, 3:4]
                        rgb = tile[:h2, :w2, :3] * np.array(colour, np.float32) / 255.0 * 255.0
                        region = img[py:py + h2, px:px + w2].astype(np.float32)
                        img[py:py + h2, px:px + w2] = (region * (1 - a) + rgb * a).astype(np.uint8)
            pen += adv
    return ls


# ---------------------------------------------------------------- interface layouts: text widgets with a lockit key
TOKEN = re.compile(r'--\[\[.*?\]\]|--[^\n]*|"(?:[^"\\]|\\.)*"|\[\s*"(?:[^"\\]|\\.)*"\s*\]|\[\s*\d+\s*\]|[{}=,;]|[-+]?\d+(?:\.\d*)?(?:[eE][-+]?\d+)?|[A-Za-z_][\w.]*(?:\[[^\]]*\])*', re.S)


def read_tables(text):
    """every table constructor of a layout file, flattened: [(name, {key: value})] where name is the key it was stored under"""
    toks = [t for t in TOKEN.findall(text) if not t.startswith('--')]
    out = []

    def value(i):
        t = toks[i]
        if t == '{':
            return table(i)
        if t.startswith('"'):
            return t[1:-1], i + 1
        try:
            return float(t), i + 1
        except ValueError:
            return ('true' if t == 'true' else None), i + 1

    def table(i, name=None):
        d, arr = {}, []
        i += 1
        while i < len(toks) and toks[i] != '}':
            t = toks[i]
            if t in (',', ';'):
                i += 1
                continue
            if t.startswith('[') and i + 1 < len(toks) and toks[i + 1] == '=':
                key = t.strip('[] ').strip('"')
                v, i = value(i + 2)
                if isinstance(v, tuple):
                    out.append((key, v[1]))
                d[key] = v
            else:
                v, i = value(i)
                arr.append(v)
        return (arr, d), i + 1

    i = 0
    while i < len(toks):
        if toks[i] == '{':
            (arr, d), i = table(i)
            continue
        i += 1
    return out


def text_widgets(folder):
    """[(file, widget name, key, font, room px, height px, multiline)] of interface/**/*.lua widgets whose DefaultText is a lockit key"""
    found = []
    for root, _, files in os.walk(folder):
        for f in files:
            if not f.lower().endswith('.lua'):
                continue
            path = os.path.join(root, f)
            try:
                text = open(path, encoding='latin-1').read()
            except OSError:
                continue
            for name, d in read_tables(text):
                key, size, fnt = d.get('DefaultText'), d.get('Size'), d.get('Font')
                if not isinstance(key, str) or not re.fullmatch(r'\^?\.?[A-Za-z0-9_]+\.[A-Za-z0-9_]+', key) or fnt not in FONTS:
                    continue
                if not (isinstance(size, tuple) and len(size[0]) >= 2):
                    continue
                w, h = size[0][0], size[0][1]
                if not isinstance(w, float) or not isinstance(h, float):
                    continue
                found.append((os.path.relpath(path, folder).replace('\\', '/'), name, key.lstrip('^').lstrip('.'), fnt, w * SCREEN_W, h * SCREEN_H,
                              d.get('Multiline') == 'true'))
    return found
