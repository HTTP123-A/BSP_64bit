"""style.py - the look of the game's own letters, given to the glyphs drawn from Noto (fonts.py), and its check (S1).

The game's two pictures (fonts/arial18.tga, fonts/viper19.tga; white letters in alpha, the colour comes from the widget):
  arial18  hinted Arial: stems on whole pixels, one soft column at an edge (alpha ~150), 26-px line, x-height 10, caps 13.
           Noto Sans Regular hinted at 18 px matches it (stroke width 1.92 both); a gentle contrast curve gives its softness.
  viper19  condensed bold capitals (caps 16 rows, 'H' 9 px wide), a hard core with a worn print grain (a quarter of the core
           pixels 150..237) and a 1-px halo around it (alpha ~0.47 of the core beside, ~0.27 at the corners); no AA of its own.
           Noto Sans Condensed SemiBold, cut at alpha 128 to a hard core, the same grain (a fixed noise matched to the game's
           core values) and the same halo.
The CJK and Thai fonts get the same treatment, at weights whose stroke width is the game's (S1).

S1 (layer.py): per language atlas, the mean stroke width (the thinner of the horizontal / vertical run at each ink pixel) and the body height of the new glyphs
are within +-15 % of the game's: stroke width of the same script class against the game's letters; height of Latin small letters
against the game's x-height (Arial) or of capitals against its cap height (Viper); Thai consonants against the x-height (Arial)
or 0.65 of the cap height (Viper: Thai needs the rows above for two stacked marks in the 26-row cell); CJK against the game's cap
height + descender (Arial: top of 'H' to the bottom of 'g') or cap height (Viper).
Plant thin_font: one atlas drawn at weight 100 -> caught.
"""
import os
import numpy as np

GAME_FONTS = r'C:\BSP\BSP_Source\out\game\fonts'
HALO_EDGE, HALO_CORNER = 0.47, 0.27
CUT = 128                                                                  # Viper: the core is alpha >= CUT of the Noto drawing


def _game_cells(fname, chars, folder=GAME_FONTS):
    import fonts
    line, gl = fonts.read_dat(os.path.join(folder, fname + '.dat'))
    pic = fonts.read_tga(os.path.join(folder, fname + '.tga'))
    H, W = pic.shape[:2]
    g = {x['code']: x for x in gl}
    out = {}
    for c in chars:
        x = g.get(ord(c))
        if x:
            out[c] = pic[round(x['v0'] * H):round(x['v1'] * H), round(x['u0'] * W):round(x['u1'] * W), 3]
    return out


# ---------------------------------------------------------------- measures
def _runs(f, axis):
    """for every pixel: the coverage summed over the run of ink (alpha >= 0.5) it belongs to, with the soft pixels at both ends"""
    g = f if axis == 1 else f.T
    out = np.zeros_like(g)
    for i, row in enumerate(g):
        m = row >= 0.5
        j = 0
        while j < len(row):
            if m[j]:
                k = j
                while k < len(row) and m[k]:
                    k += 1
                lo, hi = max(0, j - 1), min(len(row), k + 1)
                out[i, j:k] = row[lo:hi].sum()
                j = k
            else:
                j += 1
    return out if axis == 1 else out.T


def stroke_width(cells):
    """mean stroke width in px: at every ink pixel the thinner of its horizontal and vertical run (coverage summed, soft ends
    included), the median over all ink pixels; works for Latin, Thai and dense CJK alike"""
    t = []
    for a in cells:
        f = a.astype(float) / 255
        h, v = _runs(f, 1), _runs(f, 0)
        m = f >= 0.5
        t.append(np.minimum(h, v)[m])
    t = np.concatenate(t) if t else np.zeros(0)
    return float(np.mean(t)) if len(t) else 0.0


def body_height(cells, cut=128):
    """median height in rows of the ink (alpha >= cut) of the cells"""
    hs = []
    for a in cells:
        r = np.nonzero(a.max(1) >= cut)[0]
        if len(r):
            hs.append(r[-1] - r[0] + 1)
    return float(np.median(hs)) if hs else 0.0


LOWER = 'acemnorsuvwxz'                                                    # Latin small letters without ascenders / descenders / dots
UPPER = 'ABCDEFGHIJKLMNOPQRSTUVWXYZ'
THAI_BODY = 'กขคงจฉชซณดตถทธนพภมยรลวสหอฮ'                                   # Thai consonants without ascender / descender
CJK_PROBE = '艦隊戰鬥機航空母艦爆擊敵軍艇速度'                                      # dense ideographs (in both TC and JP)


_game = {}


def game_metrics(fname):
    if fname not in _game:
        cells = _game_cells(fname, UPPER + 'abcdefghijklmnopqrstuvwxyz' + 'gpqy')
        up = [cells[c] for c in UPPER if c in cells]
        low = [cells[c] for c in LOWER if c in cells]
        m = dict(sw=stroke_width(up + low), cap=body_height(up), x=body_height(low) if low else 0.0)
        g = cells.get('g')
        if g is not None:                                                  # cap height + descender: top of 'H' to the bottom of 'g'
            rh = np.nonzero(cells['H'].max(1) >= 128)[0]
            rg = np.nonzero(g.max(1) >= 128)[0]
            m['full'] = float(rg[-1] - rh[0] + 1)
        else:
            m['full'] = m['cap']
        _game[fname] = m
    return _game[fname]


def target(fname, kind):
    """(stroke width, body height) the new glyphs of a script class should have"""
    m = game_metrics(fname)
    if fname == 'viper19':
        h = {'latin': m['cap'], 'thai': 0.65 * m['cap'], 'cjk': m['cap']}[kind]
    else:
        h = {'latin': m['x'], 'thai': m['x'], 'cjk': m['full']}[kind]
    return m['sw'], h


# ---------------------------------------------------------------- the look
_grain = {}


def grain(shape, seed):
    """a fixed worn-print grain: values of the game's Viper core (5 % 204, 10 % 215, 25 % 237, half 255), lightly clumped"""
    key = (shape, seed)
    if key not in _grain:
        rng = np.random.default_rng(seed)
        n = rng.random((shape[0] + 2, shape[1] + 2))
        n = (n[:-2, 1:-1] + n[2:, 1:-1] + n[1:-1, :-2] + n[1:-1, 2:] + 2 * n[1:-1, 1:-1]) / 6       # clumps of 2-3 px
        q = n.argsort(axis=None).argsort().reshape(n.shape) / n.size                        # rank 0..1
        v = np.interp(q, [0, 0.05, 0.10, 0.25, 0.5, 1], [190, 204, 215, 237, 255, 255])
        _grain[key] = v
    return _grain[key]


def halo(core):
    """the game's Viper halo: HALO_EDGE of the strongest 4-neighbour, HALO_CORNER of the strongest diagonal one"""
    p = np.pad(core.astype(float), 1)
    n4 = np.maximum.reduce([p[:-2, 1:-1], p[2:, 1:-1], p[1:-1, :-2], p[1:-1, 2:]])
    d4 = np.maximum.reduce([p[:-2, :-2], p[:-2, 2:], p[2:, :-2], p[2:, 2:]])
    return np.maximum(HALO_EDGE * n4, HALO_CORNER * d4)


def arial(a):
    """Noto at 18 px to the game's Arial: a gentle contrast (its edges are a little harder than FreeType's)"""
    f = a.astype(float) / 255
    f = np.clip((f - 0.08) / 0.84, 0, 1)
    return (f * 255 + 0.5).astype(np.uint8)


def viper(a, seed=0):
    """Noto to the game's Viper: hard core with the print grain, 1-px halo"""
    core = (a >= CUT).astype(float)
    g = grain(a.shape, seed)
    c = core * g
    h = halo(core * 255)
    out = np.where(core > 0, c, h)
    return np.clip(out, 0, 255).astype(np.uint8)


def apply(fname, a, code=0):
    if fname == 'viper19':
        return viper(a, seed=code)
    return arial(a)


def kind_of(code):
    if 0x0E00 <= code <= 0x0E7F or 0xE000 <= code <= 0xF8FF:
        return 'thai'
    if 0x2E80 <= code <= 0x9FFF or 0xF900 <= code <= 0xFAFF or 0xFF00 <= code <= 0xFFEF:
        return 'cjk'
    return 'latin'


def measure_atlas(dat, tga, codes_by_kind):
    """{kind: (stroke width, body height, n)} of the given codes in a built atlas (.dat / .tga bytes or paths)"""
    import io, struct, fonts
    from PIL import Image
    d = dat if isinstance(dat, bytes) else open(dat, 'rb').read()
    n, line = struct.unpack_from('<IH', d, 0)
    g = {}
    for i in range(n):
        code, v0, u0, v1, u1, x, adv, w = struct.unpack_from('<H4fhHH', d, 6 + 24 * i)
        g[code] = (v0, u0, v1, u1)
    pic = np.array(Image.open(io.BytesIO(tga) if isinstance(tga, bytes) else tga).convert('RGBA'))[..., 3]
    H, W = pic.shape
    out = {}
    for kind, codes in codes_by_kind.items():
        cells = []
        for c in codes:
            if c in g:
                v0, u0, v1, u1 = g[c]
                cells.append(pic[round(v0 * H):round(v1 * H), round(u0 * W):round(u1 * W)])
        if cells:
            out[kind] = (stroke_width(cells), body_height(cells), len(cells))
    return out


def probe_codes(lang, fname):
    """the codes S1 measures in an atlas of a language: the script classes it draws itself"""
    if lang in ('ja', 'zh-TW'):
        return {'cjk': [ord(c) for c in CJK_PROBE]}
    if lang == 'th':
        return {'thai': [ord(c) for c in THAI_BODY]}
    if lang == 'vi':
        return {'latin': [ord(c) for c in (UPPER if fname == 'viper19' else LOWER)]}
    return {}


def check(lang, fname, dat, tga, tol=0.15):
    """S1 failures of one atlas"""
    bad = []
    for kind, (sw, h, n) in measure_atlas(dat, tga, probe_codes(lang, fname)).items():
        tsw, th = target(fname, kind)
        if abs(sw / tsw - 1) > tol:
            bad.append('S1 %s %s %s: stroke width %.2f px, the game %.2f (%+.0f %%)' % (lang, fname, kind, sw, tsw, 100 * (sw / tsw - 1)))
        if abs(h / th - 1) > tol:
            bad.append('S1 %s %s %s: body height %.1f rows, the game %.1f (%+.0f %%)' % (lang, fname, kind, h, th, 100 * (h / th - 1)))
    return bad
