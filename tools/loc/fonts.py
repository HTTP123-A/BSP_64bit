"""fonts.py - font atlases of the languages (Fonts\\<folder>\\arial18.* and viper19.*) and the Thai cluster code.

The game's font (fonts/fonts.lua: Arial15..20 = arial18, Viper19 / ViperTitle = viper19): <name>.dat + <name>.tga.
  .dat: u32 glyphs, u16 line height (26), then 24 bytes a glyph: u16 UCS-2 code, f32 v0, u0, v1, u1 (0..1 of the .tga, v from the top),
        s16 x offset (before), u16 advance, u16 width (of the quad). A glyph is a cell of the full line height; the game draws it at pen + x offset.
  .tga: 32-bit, origin bottom left, white letters in alpha (+ coloured pad button icons).
  One text widget binds the picture of its first glyph, so a font is one atlas (fonts.lua reads datafiles[1] only).
  A code the font lacks shows the glyph of the first code >= 145. Space and new line are the game's own (space = line height / 4).
Each atlas keeps the game's 512 x 256 picture as it is (its glyphs, icons and UVs: English looks the same) and adds the glyphs a language needs,
rendered here from Noto (OFL, C:\\BSP\\BSP_Source\\assets\\loc_fonts, see THIRD_PARTY_NOTICES.md), packed in rows of 26 below it.
Vietnamese replaces the Latin letters of both fonts with Noto Sans (the marks of Vietnamese must match the letters; Viper has no room above
its capitals for two marks): Noto Sans at Arial's stroke for Arial, Noto Sans SemiBold condensed for Viper.
Every new glyph gets the look of the game's letters (style.py: Arial's hard hinted edge; Viper's hard core, print grain and 1-px halo).

Thai: the game has no text shaping. Every Thai syllable with marks above or below (consonant + vowel / tone marks, also with SARA AM) becomes one
glyph of its own, drawn here with the marks stacked (upper vowel, then the tone mark above it; a tone mark alone sits low; marks under the
consonant below the line; marks of the tall consonants shifted left), and gets a code of the Private Use Area (U+E000..). thai_encode() turns
the texts into these codes; the table is deterministic (sorted clusters). Words are split by U+200B (zero width space, an empty glyph of
advance 0) where the translation marks them with '|'.
"""
import os, struct, unicodedata
import numpy as np
import style

FONT_DIR = os.environ.get('BSP_LOC_FONTS', r'C:\BSP\BSP_Source\assets\loc_fonts\download')
CELL = 26
BASE = {'arial18': 20, 'viper19': 21}                                  # baseline row of new glyphs (the game's Arial 'H' ends on row 19, Viper's core on row 20)
BASE_LANG = {'vi': 21}                                                   # Vietnamese: ink from 20 rows above to 3 below the line (Noto 18 px)
PUA0 = 0xE000
ZWSP = 0x200B
FILES = {'sans': 'NotoSans[wdth,wght].ttf', 'ja': 'NotoSansJP[wght].ttf', 'zh-TW': 'NotoSansTC[wght].ttf', 'th': 'NotoSansThai[wdth,wght].ttf'}

# ---------------------------------------------------------------- .dat / .tga
def read_dat(path):
    d = open(path, 'rb').read()
    n, line = struct.unpack_from('<IH', d, 0)
    glyphs = []
    for i in range(n):
        code, v0, u0, v1, u1, x, adv, w = struct.unpack_from('<H4fhHH', d, 6 + 24 * i)
        glyphs.append(dict(code=code, v0=v0, u0=u0, v1=v1, u1=u1, x=x, adv=adv, w=w))
    return line, glyphs


def dat_bytes(line, glyphs):
    out = [struct.pack('<IH', len(glyphs), line)]
    for g in glyphs:
        out.append(struct.pack('<H4fhHH', g['code'], g['v0'], g['u0'], g['v1'], g['u1'], g['x'], g['adv'], g['w']))
    return b''.join(out)


def read_tga(path):
    from PIL import Image
    return np.array(Image.open(path).convert('RGBA'))


def tga_bytes(rgba):
    """uncompressed 32-bit TGA, origin bottom left (as the game's own font pictures)"""
    h, w = rgba.shape[:2]
    head = struct.pack('<BBBHHBHHHHBB', 0, 0, 2, 0, 0, 0, 0, 0, w, h, 32, 8)
    bgra = rgba[::-1, :, [2, 1, 0, 3]]
    return head + np.ascontiguousarray(bgra).tobytes()


# ---------------------------------------------------------------- rendering
_fonts = {}


def font(name, size, weight=400, width=100):
    key = (name, size, weight, width)
    if key not in _fonts:
        from PIL import ImageFont
        f = ImageFont.truetype(os.path.join(FONT_DIR, FILES[name]), size)
        axes = f.get_variation_axes()
        vals = []
        for a in axes:
            n = a['name'].decode() if isinstance(a['name'], bytes) else a['name']
            vals.append(weight if n.lower().startswith('weight') else width if n.lower().startswith('width') else a['default'])
        f.set_variation_by_axes(vals)
        _fonts[key] = f
    return _fonts[key]


_notdef = {}


def has_glyph(f, ch):
    """the font has its own glyph for ch (not the empty box it draws for a code it lacks)"""
    if ch.isspace():
        return True
    if id(f) not in _notdef:
        m = f.getmask('\U0010FFFD')
        _notdef[id(f)] = (m.size, bytes(m))
    try:
        m = f.getmask(ch)
    except Exception:
        return False
    return m.getbbox() is not None and (m.size, bytes(m)) != _notdef[id(f)]


PAD = 24


MARGIN = 10
OUTSIDE = [0]                                                             # ink pixels of the last raster() above or below the cell


def raster(f, text, baseline):
    """alpha (CELL x W) of text drawn with its pen at x = PAD, and its advance; OUTSIDE[0] = ink that fell outside the cell"""
    w = PAD * 2 + int(f.getlength(text)) + f.size * 2
    from PIL import Image, ImageDraw
    im = Image.new('L', (w, CELL + 2 * MARGIN), 0)
    ImageDraw.Draw(im).text((PAD, baseline + MARGIN), text, font=f, fill=255, anchor='ls')
    full = np.array(im)
    OUTSIDE[0] = int((full[:MARGIN] > 64).sum() + (full[MARGIN + CELL:] > 64).sum())
    return full[MARGIN:MARGIN + CELL], f.getlength(text)


def ink(a):
    cols = np.nonzero(a.max(0) > 0)[0]
    rows = np.nonzero(a.max(1) > 0)[0]
    if not len(cols):
        return None
    return cols[0], rows[0], cols[-1] + 1, rows[-1] + 1


def cell_of(a, advance):
    """(alpha cell, x offset, advance, width): the cell spans the ink and the advance"""
    adv = int(round(advance))
    box = ink(a)
    left, right = PAD, PAD + adv
    if box:
        left, right = min(left, box[0]), max(right, box[2])
    return a[:, left:right], left - PAD, adv, right - left


# ---- Thai
THAI_ABOVE1 = {0x0E31, 0x0E34, 0x0E35, 0x0E36, 0x0E37, 0x0E47, 0x0E4D, 0x0E4E}     # upper vowels, maitaikhu, nikhahit, yamakkan
THAI_TONE = {0x0E48, 0x0E49, 0x0E4A, 0x0E4B, 0x0E4C}                                # tone marks, thanthakhat
THAI_BELOW = {0x0E38, 0x0E39, 0x0E3A}
THAI_MARKS = THAI_ABOVE1 | THAI_TONE | THAI_BELOW
SARA_AM = 0x0E33
TALL = {0x0E1B, 0x0E1D, 0x0E1F, 0x0E2C}
DESCENDER = {0x0E0E, 0x0E0F}


def is_thai_base(c):
    return 0x0E01 <= c <= 0x0E2F or c in (0x0E30, 0x0E32, 0x0E45)


def thai_clusters(text):
    """[(piece, is_cluster)]: a base followed by marks and/or SARA AM is one cluster"""
    out, i = [], 0
    while i < len(text):
        c = ord(text[i])
        if is_thai_base(c):
            j = i + 1
            while j < len(text) and (ord(text[j]) in THAI_MARKS or ord(text[j]) == SARA_AM):
                j += 1
                if ord(text[j - 1]) == SARA_AM:
                    break
            if j > i + 1:
                out.append((text[i:j], True))
                i = j
                continue
        out.append((text[i], False))
        i += 1
    return out


def thai_table(texts):
    """{cluster: PUA code} of every cluster in texts, codes in sorted order of the clusters"""
    found = set()
    for t in texts:
        for piece, cl in thai_clusters(t):
            if cl:
                found.add(piece)
    table = {c: PUA0 + i for i, c in enumerate(sorted(found))}
    if len(table) > 0xF8FF - PUA0:
        raise SystemExit('too many Thai clusters: %d' % len(table))
    return table


def thai_encode(text, table):
    return ''.join(chr(table[p]) if cl else p for p, cl in thai_clusters(text))


STACK = {}                                                                # cluster -> pixels of a mark on other ink or outside the cell
STACK_PLANT = False                                                       # check plant: every above mark at the first level (no stacking)


def thai_cluster_alpha(f, cluster, baseline):
    """alpha + advance of a Thai cluster with stacked marks"""
    base = cluster[0]
    marks = [ord(c) for c in cluster[1:]]
    tail = ''
    if SARA_AM in marks:                                                   # SARA AM = NIKHAHIT over the consonant + SARA AA after it
        marks = [m for m in marks if m != SARA_AM] + [0x0E4D]
        tail = '\u0E32'
    a, adv = raster(f, base, baseline)
    a = a.astype(np.int32)
    bx = ink(a) or (PAD, baseline - 8, PAD + int(adv), baseline)
    xh_top = ink(raster(f, '\u0E01', baseline)[0])[1]                     # the top of a normal consonant (KO KAI)
    right = bx[2]
    if ord(base) in TALL:                                                  # marks go left of the ascender (ink above the top of KO KAI)
        stem = np.nonzero(a[:max(0, xh_top - 1)].max(0) > 0)[0]
        if len(stem):
            right = int(stem[0]) - 1
    above1 = [m for m in marks if m in THAI_ABOVE1]
    order = sorted(marks, key=lambda m: (m not in THAI_BELOW, m in THAI_TONE))
    top = xh_top
    for m in order:
        ma, _ = raster(f, chr(m), baseline)
        mb = ink(ma)
        if not mb:
            continue
        dx = right - mb[2]
        if m in THAI_BELOW:
            target_top = (bx[3] + 1) if ord(base) in DESCENDER else baseline + 1
            dy = target_top - mb[1]
        else:                                                               # above: 1 px over the consonant, a second mark right on the first
            dy = (top - (1 if top == xh_top else 0)) - mb[3]
            if not STACK_PLANT:
                top = mb[1] + dy
        shifted = np.zeros_like(a)
        h, w = ma.shape
        ys, xs = slice(max(0, dy), min(CELL, h + dy)), slice(max(0, dx), min(a.shape[1], w + dx))
        shifted[ys, xs] = ma[max(0, -dy):max(0, -dy) + (ys.stop - ys.start), max(0, -dx):max(0, -dx) + (xs.stop - xs.start)]
        hit = int(((shifted > 96) & (a > 96)).sum())                        # pixels of this mark on ink already there (check T1)
        lost = int((ma > 96).sum()) - int((shifted > 96).sum())             # pixels pushed out of the cell
        STACK[cluster] = max(STACK.get(cluster, 0), hit + max(0, lost))
        a = np.maximum(a, shifted)
    if tail:
        ta, tadv = raster(f, tail, baseline)
        shift = int(round(adv))
        shifted = np.zeros_like(a)
        shifted[:, shift:] = ta[:, :a.shape[1] - shift]
        a = np.maximum(a, shifted)
        adv += tadv
    return a.astype(np.uint8), adv


# ---------------------------------------------------------------- one atlas
SPEC = {   # tried in this order; zh-TW ends with the Japanese font: names of Japanese ships have signs the Chinese font lacks (Asanagi, Yunagi, Sakawa; 24.12)   # (language, font) -> [(font name, size, weight, width)] in order of preference; the last ones only for the names of the other languages
    # weights / sizes chosen so that stroke width and body height match the game's letters (style.py, check S1)
    ('ja', 'arial18'): [('ja', 18, 430, 100), ('sans', 18, 470, 100), ('th', 18, 480, 100)],
    ('ja', 'viper19'): [('ja', 18, 455, 100), ('sans', 21, 500, 62.5), ('th', 18, 550, 100)],
    ('zh-TW', 'arial18'): [('zh-TW', 18, 430, 100), ('sans', 18, 470, 100), ('th', 18, 480, 100), ('ja', 18, 430, 100)],
    ('zh-TW', 'viper19'): [('zh-TW', 18, 455, 100), ('sans', 21, 500, 62.5), ('th', 18, 550, 100), ('ja', 18, 455, 100)],
    ('th', 'arial18'): [('th', 18, 480, 100), ('sans', 18, 470, 100), ('ja', 18, 430, 100), ('zh-TW', 18, 430, 100)],
    ('th', 'viper19'): [('th', 18, 550, 100), ('sans', 21, 500, 62.5), ('ja', 18, 455, 100), ('zh-TW', 18, 455, 100)],
    ('vi', 'arial18'): [('sans', 18, 470, 100), ('ja', 18, 430, 100), ('zh-TW', 18, 430, 100), ('th', 18, 480, 100)],
    ('vi', 'viper19'): [('sans', 19, 520, 62.5), ('ja', 18, 455, 100), ('zh-TW', 18, 455, 100), ('th', 18, 550, 100)],
    ('en', 'arial18'): [('sans', 18, 470, 100), ('ja', 18, 430, 100), ('zh-TW', 18, 430, 100), ('th', 18, 480, 100)],
    ('en', 'viper19'): [('sans', 21, 500, 62.5), ('ja', 18, 455, 100), ('zh-TW', 18, 455, 100), ('th', 18, 550, 100)],
}
WEIGHT_PLANT = None                                                        # check S1's plant thin_font: every glyph at this weight
REPLACE_LATIN = {'vi'}                                                     # these redraw the letters the game's font has


def latin_letter(c):
    return (0x41 <= c <= 0x5A) or (0x61 <= c <= 0x7A) or (0xC0 <= c <= 0x24F and c not in (0xD7, 0xF7)) or (0x1E00 <= c <= 0x1EFF)


def fits(a):
    return OUTSIDE[0] == 0


def glyph_alpha(lang, fname, ch, thai_rev):
    """(alpha, advance) of one code of a language font, or None when no font of the spec has it.
    A glyph whose ink would fall outside the cell is drawn up to 3 px smaller."""
    baseline = BASE_LANG.get(lang, BASE[fname])
    code = ord(ch)
    if code == ZWSP:
        return np.zeros((CELL, PAD * 2), np.uint8), 0.0
    for name, size, weight, width in SPEC[(lang, fname)]:
        weight = WEIGHT_PLANT or weight
        if code in thai_rev and name != 'th':
            continue
        if code not in thai_rev and not has_glyph(font(name, size, weight, width), ch):
            continue
        for s in range(size, size - 4, -1):
            f = font(name, s, weight, width)
            if code in thai_rev:
                r = thai_cluster_alpha(f, thai_rev[code], baseline)
                OUTSIDE[0] = 0                                              # the cluster's own check: STACK (T1)
            else:
                r = raster(f, ch, baseline)
            if fits(r[0]):
                break
        out = OUTSIDE[0]
        a = style.apply(fname, r[0], code)
        OUTSIDE[0] = out
        return a, r[1]
    return None


def build(lang, fname, game_fonts, chars, thai_table_=None, width=1024):
    """(dat bytes, tga bytes, report) of a language atlas: the game's glyphs + the codes in chars it lacks (or all letters for REPLACE_LATIN)"""
    line, old = read_dat(os.path.join(game_fonts, fname + '.dat'))
    pic = read_tga(os.path.join(game_fonts, fname + '.tga'))
    oh, ow = pic.shape[:2]
    thai_rev = {v: k for k, v in (thai_table_ or {}).items()}
    have = {g['code'] for g in old}
    replace = lang in REPLACE_LATIN
    todo = sorted(c for c in {ord(ch) for ch in chars} | ({g['code'] for g in old if latin_letter(g['code'])} if replace else set())
                  if c > 0x20 and c != 0x0A and (c not in have or (replace and latin_letter(c))))
    cells, missing, clipped = {}, [], []
    for c in todo:
        r = glyph_alpha(lang, fname, chr(c), thai_rev)
        if r is None:
            missing.append(c)
            continue
        a, adv = r
        if OUTSIDE[0] and c not in thai_rev:                               # still cut at 3 px smaller
            clipped.append(c)
        cells[c] = cell_of(a, adv)
    # pack: the game's picture stays at the top left; new cells in rows of CELL + 1 from the first row the game's glyphs leave free
    W = max(width, ow)
    used = np.nonzero(pic[..., 3].max(1) > 0)[0]
    x, y = 0, (int(used[-1]) + 2 if len(used) else 0)
    places = {}
    for c in sorted(cells, key=lambda c: c):
        w = cells[c][3]
        if x + w + 1 > W:
            x, y = 0, y + CELL + 1
        places[c] = (x, y)
        x += w + 1
    H = max(oh, y + CELL + 1)
    H = 1 << (H - 1).bit_length()                                           # power of two
    atlas = np.zeros((H, W, 4), np.uint8)
    atlas[:oh, :ow] = pic
    glyphs = []
    for g in old:
        if g['code'] in cells:
            continue                                                        # redrawn (REPLACE_LATIN)
        g = dict(g)
        g['u0'] *= ow / W; g['u1'] *= ow / W; g['v0'] *= oh / H; g['v1'] *= oh / H
        glyphs.append(g)
    for c, (x, y) in places.items():
        a, before, adv, w = cells[c]
        atlas[y:y + CELL, x:x + w, :3] = 255
        atlas[y:y + CELL, x:x + w, 3] = a
        glyphs.append(dict(code=c, v0=y / H, u0=x / W, v1=(y + CELL) / H, u1=(x + w) / W, x=before, adv=adv, w=w))
    glyphs.sort(key=lambda g: g['code'])
    report = dict(lang=lang, font=fname, size=(W, H), added=len(cells), missing=missing, clipped=clipped)
    return dat_bytes(line, glyphs), tga_bytes(atlas), report


def glyph_codes(dat):
    """set of the codes of a .dat (bytes or path)"""
    d = dat if isinstance(dat, bytes) else open(dat, 'rb').read()
    n = struct.unpack_from('<I', d, 0)[0]
    return {struct.unpack_from('<H', d, 6 + 24 * i)[0] for i in range(n)}
