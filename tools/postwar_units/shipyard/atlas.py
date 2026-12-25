"""atlas.py - the painted texture set of one ship: 4096 x 2048 colour, 2048 x 1024 normal (y down) and spec (R strength, G gloss), painted from a few colours; no photograph, no generator.
Strips repeat along u every 64 m (64 pixels a metre); sprites (doors, glass, louvres, hull number) have about 200 pixels a metre; colour fields for small parts.
  python3 atlas.py UNIT OUTDIR      (colours: PAINT[UNIT])"""
import os, struct, sys
import numpy as np

W, H, PPM = 4096, 2048, 64.0
STRIPS = {'hull': (8, 410, 6.4), 'red': (434, 128, 3.6), 'boot': (578, 32, 0.6), 'wall': (626, 208, 3.25), 'deck': (850, 360, 5.625), 'roof': (1226, 256, 4.0)}   # name: (top row, rows, metres)
FIELDS = ['grey', 'lgrey', 'dgrey', 'black', 'white', 'redpaint', 'green', 'wood', 'brass', 'canvas', 'rust', 'orange', 'steel', 'deck', 'rope', 'roof', 'boatgrey', 'tube', 'yellow', 'cap', 'radar', 'dred', 'blue', 'fender', 'gun', 'gundark']; FY, FH, FW = 1498, 64, 128
SY = 1580; SPRITES = {}; _x = [8]


def _spr(name, wm, hm, ppm): w, h = int(round(wm * ppm)), int(round(hm * ppm)); assert h <= 460, name; SPRITES[name] = (_x[0], SY, w, h, wm, hm); _x[0] += w + 10


for a in (('door', .82, 1.78, 220), ('door2', .82, 1.78, 220), ('glass', .84, .66, 220), ('port', .44, .44, 220), ('hatch', .95, .95, 200), ('louvre', 1.2, .95, 200), ('grille', .8, .6, 200), ('number', 4.2, 1.7, 120), ('panel', .7, .9, 200), ('marks', .42, 2.6, 160), ('capgrid', 1.6, 1.2, 150), ('locker', 1.3, .85, 200), ('fan', .7, .7, 200), ('star', .6, .6, 200), ('name', 2.6, .5, 160), ('sternname', 2.6, .5, 160)): _spr(*a)
assert _x[0] < W, _x[0]


def uv(mat, st):
    """metres (or pixels) -> UV0"""
    st = np.asarray(st, 'f8').reshape(-1, 2)
    if mat == 'px': return st / (W, H)
    if mat.startswith('c:'): return np.tile(((FIELDS.index(mat[2:]) + .5) * FW / W, (FY + FH / 2) / H), (len(st), 1))
    y, h, m = STRIPS[mat]; t = st[:, 1] - np.floor(st[:, 1].min() / m + 1e-3) * m; t = np.clip(t * min(1.0, m / max(t.max(), 1e-6)), 0, m); return np.c_[st[:, 0] / (W / PPM), (y + h - t / m * h) / H]


PAINT = {   # sRGB of the clean paint, a little lighter than the worn look aimed at (stock walls lie at 67..81)
    'petya': dict(hull=(104, 111, 114), wall=(108, 115, 118), deck=(92, 58, 46), roof=(74, 79, 82), red=(98, 34, 28), number='831', numcol=(205, 208, 206), numshadow=(24, 26, 28), marks='cyr', cap=(38, 39, 41), tube=(112, 119, 121)),
    'black_swan_v2': dict(hull=(112, 118, 120), wall=(116, 122, 124), deck=(66, 72, 70), roof=(70, 76, 77), red=(88, 36, 32), number='F57', numcol=(22, 24, 27), numshadow=None, marks='rn', cap=(26, 27, 29), tube=(110, 116, 118)),
    'pc461': dict(hull=(94, 102, 108), wall=(98, 106, 112), deck=(52, 60, 66), roof=(56, 64, 70), red=(92, 36, 30), number='1546', numcol=(214, 216, 214), numshadow=(20, 22, 24), marks='us', cap=(24, 25, 27), tube=(96, 104, 110)),
    'admirable_v2': dict(hull=(94, 102, 108), wall=(98, 106, 112), deck=(52, 60, 66), roof=(56, 64, 70), red=(92, 36, 30), number='275', numcol=(214, 216, 214), numshadow=(20, 22, 24), marks='us', cap=(24, 25, 27), tube=(96, 104, 110)),
}


def noise(sx, sy, seed, w=W, h=H):
    """periodic noise, mean 0, deviation 1; sx, sy = size of the grains in pixels"""
    g = np.random.RandomState(seed).normal(size=(h, w)); fx, fy = np.fft.rfftfreq(w), np.fft.fftfreq(h)[:, None]; r = np.fft.irfft2(np.fft.rfft2(g) * np.exp(-2 * (np.pi ** 2) * ((fx * sx) ** 2 + (fy * sy) ** 2)), (h, w)); return ((r - r.mean()) / r.std()).astype('f4')


class Paint:
    def __init__(p, C): p.C = C; p.col = np.zeros((H, W, 3), 'f4'); p.h = np.zeros((H, W), 'f4'); p.sp = np.zeros((H, W, 2), 'f4'); p.sp[:] = (62, 100); p.col[:] = C['wall']

    def mul(p, ys, xs, f): p.col[ys, xs] *= f

    def fill(p, x, y, w, h, col=None, z=None, sp=None, r=0, a=1.0):
        """filled (rounded) rectangle"""
        x, y, w, h = int(round(x)), int(round(y)), int(round(w)), int(round(h)); Y, X = np.mgrid[0:h, 0:w]; m = np.ones((h, w), bool)
        if r: dx, dy = np.maximum(np.maximum(r - X - .5, X + .5 - (w - r)), 0), np.maximum(np.maximum(r - Y - .5, Y + .5 - (h - r)), 0); m = dx * dx + dy * dy <= r * r
        s = np.s_[y:y + h, x:x + w]
        if col is not None: p.col[s][m] = p.col[s][m] * (1 - a) + np.array(col, 'f4') * a
        if z is not None: p.h[s][m] = z
        if sp is not None: p.sp[s][m] = sp

    def text(p, x, y, w, h, s, col, shadow=None, size=None):
        from PIL import Image, ImageDraw, ImageFont
        f = next((q for q in ('/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf', '/usr/share/fonts/truetype/liberation/LiberationSans-Bold.ttf', 'C:/Windows/Fonts/arialbd.ttf') if os.path.exists(q))); big = ImageFont.truetype(f, 400); b = big.getbbox(s); im = Image.new('L', (b[2] - b[0], b[3] - b[1])); ImageDraw.Draw(im).text((-b[0], -b[1]), s, fill=255, font=big); k = min(w / im.size[0], h / im.size[1]); m = np.zeros((int(h), int(w)), 'f4'); im = im.resize((max(1, int(im.size[0] * k)), max(1, int(im.size[1] * k))), Image.LANCZOS); ox, oy = (int(w) - im.size[0]) // 2, (int(h) - im.size[1]) // 2; m[oy:oy + im.size[1], ox:ox + im.size[0]] = np.asarray(im, 'f4') / 255; q = p.col[int(y):int(y) + int(h), int(x):int(x) + int(w)]
        if shadow is not None: d = max(2, int(h * .035)); t = np.zeros_like(m); t[d:, d:] = m[:-d, :-d]; q[:] = q * (1 - t[..., None]) + np.array(shadow, 'f4') * t[..., None]
        q[:] = q * (1 - m[..., None]) + np.array(col, 'f4') * m[..., None]


def plates(p, name, ph, pw, n1, n2, seam=.10, frames=0.0, dish=0.0, seed=1):
    """plating: strakes ph metres high, plates pw metres long, staggered; frames = distance of the ribs that show through"""
    y, h, m = STRIPS[name]; a, b = max(0, y - 8), min(H, y + h + 8); Y = np.arange(a, b); t = (y + h - Y) / h * m; x = np.arange(W) / PPM; row = np.floor(t / ph).astype(int); R = np.random.RandomState(seed); tone = R.normal(0, .016, (64, 256)); shift = (row % 2) * pw / 2; u = (x[None] + shift[:, None]) / pw; cell = np.floor(u).astype(int) % 256; f = tone[row[:, None] % 64, cell]; dv = np.minimum(t % ph, ph - t % ph) * h / m; du = np.minimum(u % 1, 1 - u % 1) * pw * PPM; s = np.maximum(np.exp(-(dv[:, None] / .9) ** 2), np.exp(-(du / .9) ** 2)); S = np.s_[a:b]
    g = 1 + f + .022 * n1[S] + .012 * n2[S] - seam * s; z = .55 * s
    if frames: q = np.abs(((x / frames) % 1) - .5) * 2; z = z + (dish * (1 - (1 - q) ** 2))[None] * (1 - np.exp(-(dv / 14) ** 2))[:, None]; g = g - .012 * np.exp(-((1 - q) * frames * PPM / 2 / 2.5) ** 2)[None]
    p.col[S] *= g[..., None]; p.h[S] += z


def paint(unit):
    C = PAINT[unit]; p = Paint(C); n1, n2, n3 = noise(40, 40, 1), noise(2.0, 2.0, 2), noise(1.6, 46, 3)
    for k in ('hull', 'wall', 'red', 'deck', 'roof'): y, h, m = STRIPS[k]; p.col[max(0, y - 8):y + h + 8] = C[k]
    y, h, m = STRIPS['boot']; p.col[y - 8:y + h + 8] = (27, 27, 29); plates(p, 'hull', 1.6, 6.4, n1, n2, .13, .64, .9, 1); plates(p, 'wall', 3.25, 4.0, n1, n2, .10, .8, .5, 2); plates(p, 'red', 1.8, 6.4, n1, n2, .12, .64, .5, 3); plates(p, 'deck', 1.875, 6.4, n1, n2, .22, 0, 0, 4); plates(p, 'roof', 2.0, 4.0, n1, n2, .16, 0, 0, 5)
    for k, a in (('hull', .035), ('wall', .025), ('red', .05)):   # fine runs down the plates
        y, h, m = STRIPS[k]; s = np.s_[y - 8:y + h + 8]; q = np.clip(n3[s] - .9, 0, 2.5); p.col[s] *= (1 - a * q)[..., None]; p.col[s] += q[..., None] * np.array((2.2, .6, -.6)) * (a / .035)
    for k in ('deck', 'roof'): y, h, m = STRIPS[k]; s = np.s_[y - 8:y + h + 8]; p.h[s] += .16 * n2[s]; p.col[s] *= (1 + .03 * noise(9, 9, 6)[s])[..., None]; p.sp[s] = (34, 48)
    y, h, m = STRIPS['red']; s = np.s_[y - 8:y + h + 8]; p.sp[s] = (44, 60); y, h, m = STRIPS['boot']; p.sp[y - 8:y + h + 8] = (56, 90); s = np.s_[:842]; p.sp[s] *= (1 + .10 * n1[s] + .05 * n2[s])[..., None]
    w = np.array(C['wall'], 'f4'); field = dict(grey=w, lgrey=w * 1.10, dgrey=w * .62, black=(24, 25, 27), white=(188, 190, 186), redpaint=(140, 34, 28), green=(38, 92, 62), wood=(96, 66, 44), brass=(140, 112, 62), canvas=(128, 124, 108), rust=(86, 52, 36), orange=(170, 84, 34), steel=(88, 90, 92), deck=C['deck'], rope=(130, 116, 88), roof=C['roof'], boatgrey=w * .92, tube=C['tube'], yellow=(170, 140, 50), cap=C['cap'], radar=w * .80, dred=(92, 34, 30), blue=(48, 66, 96), fender=(52, 46, 40), gun=w * .97, gundark=(52, 55, 58)); f2 = noise(5, 5, 7)
    for i, n in enumerate(FIELDS): s = np.s_[FY - 6:FY + FH + 6, i * FW:(i + 1) * FW]; p.col[s] = np.array(field[n], 'f4') * (1 + .02 * f2[s])[..., None]; p.sp[s] = dict(brass=(110, 150), black=(60, 100), canvas=(24, 30), wood=(30, 50), rope=(16, 20), steel=(80, 120), gundark=(76, 120), cap=(24, 40), white=(50, 90)).get(n, (56, 92))
    p.col[FY + FH + 8:] = w; p.h[FY + FH + 8:] = 0; p.sp[FY + FH + 8:] = (58, 96); p.col[FY + FH + 8:] *= (1 + .02 * n1[FY + FH + 8:] + .012 * n2[FY + FH + 8:])[..., None]
    for n, (x, y, sw, sh, mw, mh) in SPRITES.items(): SPR[n.rstrip('2') if n == 'door2' else n](p, x, y, sw, sh, C, n)
    return p


def _door(p, x, y, w, h, C, n):
    c = np.array(C['wall'], 'f4'); p.fill(x, y, w, h, c * .74, 0, r=0); p.fill(x + 7, y + 7, w - 14, h - 14, c * 1.03, 2.2, r=16); p.fill(x + 14, y + 14, w - 28, h - 28, c * .92, 1.4, r=12); p.fill(x + 17, y + 17, w - 34, h - 34, c * 1.0, 2.4, r=10)
    for f in (.36, .66) if n == 'door' else (.62,): p.fill(x + 17, y + h * f, w - 34, 3, c * .86, 1.6)
    if n == 'door2': p.fill(x + w / 2 - 25, y + h * .27 - 25, 50, 50, c * 1.05, 4, r=25); p.fill(x + w / 2 - 18, y + h * .27 - 18, 36, 36, (26, 34, 40), 1, (190, 225), r=18)
    for i in range(3):
        q = y + h * (.16 + .34 * i)
        for s in (0, 1): X = x + (6 if s == 0 else w - 32); p.fill(X, q - 5, 26, 11, c * .60, 4.5, r=4); p.fill(X + 3, q - 3, 20, 5, c * 1.1, 5, r=2)
    p.fill(x + w - 40, y + h * .5 - 3, 20, 7, (150, 138, 104), 5, (110, 150), r=3)


def _glass(p, x, y, w, h, C, n):
    p.fill(x, y, w, h, (20, 27, 32), 0, (205, 238)); g = np.linspace(0, 1, h)[:, None, None]; p.col[y:y + h, x:x + w] = np.array((40, 52, 60)) * (1 - g) + np.array((15, 20, 25)) * g; c = np.array(C['wall'], 'f4') * .7
    for a in ((x, y, w, 5), (x, y + h - 5, w, 5), (x, y, 5, h), (x + w - 5, y, 5, h)): p.fill(*a, c, 2, (50, 90))
    p.fill(x + w * .5, y + h * .62, 3, h * .3, (12, 13, 14), 1.5)


def _port(p, x, y, w, h, C, n): c = np.array(C['wall'], 'f4'); p.fill(x, y, w, h, c * .9, 0); p.fill(x + 2, y + 2, w - 4, h - 4, c * .7, 1, r=w / 2 - 2); p.fill(x + 9, y + 9, w - 18, h - 18, (22, 29, 34), 0, (205, 238), r=w / 2 - 9); p.fill(x + 20, y + 18, w * .3, h * .14, (62, 78, 88), None, r=5)


def _hatch(p, x, y, w, h, C, n):
    c = np.array(C['roof'], 'f4'); p.fill(x, y, w, h, c * .7, 0); p.fill(x + 6, y + 6, w - 12, h - 12, c * 1.12, 3, r=18); p.fill(x + 14, y + 14, w - 28, h - 28, c * .98, 2.4, r=14); p.fill(x + 17, y + 17, w - 34, h - 34, c * 1.08, 3.2, r=12); p.fill(x + w / 2 - 30, y + h / 2 - 30, 60, 60, c * .6, 5, r=30); p.fill(x + w / 2 - 22, y + h / 2 - 22, 44, 44, c * 1.05, 3.4, r=22); p.fill(x + w / 2 - 30, y + h / 2 - 3, 60, 6, c * .65, 5); p.fill(x + w / 2 - 3, y + h / 2 - 30, 6, 60, c * .65, 5)
    for a in (.22, .78):
        for q in (4, w - 20): p.fill(x + q, y + h * a - 6, 16, 12, c * .6, 5, r=3)


def _louvre(p, x, y, w, h, C, n):
    c = np.array(C['wall'], 'f4'); p.fill(x, y, w, h, c * .95, 3); m = 12; k = 7 if n == 'louvre' else 5; s = (h - 2 * m) / k; p.fill(x + m, y + m, w - 2 * m, h - 2 * m, c * .35, 0)
    for i in range(k): p.fill(x + m, y + m + i * s, w - 2 * m, s * .55, c * (.96 if i % 2 else .92), 3); p.fill(x + m, y + m + i * s + s * .55 - 3, w - 2 * m, 3, c * 1.1, 4)
    for a in (5, w - 9):
        for b in (5, h - 9): p.fill(x + a, y + b, 5, 5, c * .6, 4, r=2)


def _capgrid(p, x, y, w, h, C, n):
    p.fill(x, y, w, h, (14, 14, 15), 0, (12, 20))
    for i in range(1, 9): p.fill(x + i * w / 9 - 2, y, 4, h, (46, 45, 45), 3)
    for i in range(1, 7): p.fill(x, y + i * h / 7 - 2, w, 4, (46, 45, 45), 3)


def _number(p, x, y, w, h, C, n): p.fill(x, y, w, h, C['hull'], 0); p.text(x + 4, y + 6, w - 8, h - 14, C['number'], C['numcol'], C['numshadow'])


def _panel(p, x, y, w, h, C, n):
    c = np.array(C['wall'], 'f4'); p.fill(x, y, w, h, c * .75, 0); p.fill(x + 5, y + 5, w - 10, h - 10, c * 1.02, 3, r=6); p.fill(x + 5, y + h * .5, w - 10, 3, c * .7, 1); p.fill(x + w - 26, y + h * .24, 9, 22, c * .5, 5); p.fill(x + w - 26, y + h * .72, 9, 22, c * .5, 5); p.fill(x + 18, y + 18, w * .35, 16, (150, 146, 130), 3.4)


def _marks(p, x, y, w, h, C, n):
    p.fill(x, y, w, h, C['hull'], 0); k = 6
    for i in range(k): p.text(x + w * .30, y + h * (i + .1) / k, w * .62, h * .62 / k, str(8 - i) if C['marks'] == 'us' else str(2 * (k - i)), C['numcol'] if sum(C['numcol']) > 300 else (190, 192, 190))


def _locker(p, x, y, w, h, C, n):
    c = np.array(C['wall'], 'f4'); p.fill(x, y, w, h, c * .74, 0)
    for i in range(2): p.fill(x + 6 + i * w / 2 - i * 2, y + 6, w / 2 - 10, h - 12, c * 1.02, 3, r=5); p.fill(x + w / 2 - 22 + i * 30, y + h * .45, 10, 20, c * .5, 5)


def _fan(p, x, y, w, h, C, n):
    c = np.array(C['wall'], 'f4'); p.fill(x, y, w, h, c, 2); p.fill(x + 6, y + 6, w - 12, h - 12, c * .6, 1, r=w / 2 - 6); p.fill(x + 12, y + 12, w - 24, h - 24, (18, 19, 20), 0, (20, 30), r=w / 2 - 12)
    for i in range(5): p.fill(x + 12, y + 18 + i * (h - 30) / 5, w - 24, 4, c * .8, 2)


def _star(p, x, y, w, h, C, n):
    p.fill(x, y, w, h, C['wall'], 0); a = np.pi / 2 + np.arange(10) * np.pi / 5; r = np.where(np.arange(10) % 2, .19, .47) * w; q = np.c_[x + w / 2 + r * np.cos(a), y + h / 2 - r * np.sin(a)]; from_ = np.mgrid[y:y + h, x:x + w]; Y, X = from_[0] + .5, from_[1] + .5; ins = np.zeros(X.shape, bool)
    for i in range(10): (x0, y0), (x1, y1) = q[i], q[(i + 1) % 10]; c = (y0 > Y) != (y1 > Y); ins ^= c & (X < (x1 - x0) * (Y - y0) / (y1 - y0 + 1e-9) + x0)
    p.col[y:y + h, x:x + w][ins] = (150, 26, 22)


def _name(p, x, y, w, h, C, n): p.fill(x, y, w, h, C['hull'], 0)


SPR = dict(door=_door, glass=_glass, port=_port, hatch=_hatch, louvre=_louvre, grille=_louvre, number=_number, panel=_panel, marks=_marks, capgrid=_capgrid, locker=_locker, fan=_fan, star=_star, name=_name, sternname=_name)


def dds(im, path):
    """PIL image -> DXT1 with all mips"""
    import io
    from PIL import Image
    im = im.convert('RGB'); w, h = im.size; lv = 0; data = []
    def dxt1(i): b = io.BytesIO(); i.convert('RGBA').save(b, 'DDS', pixel_format='DXT1'); return b.getvalue()[128:]
    while True:
        a, b = max(w >> lv, 1), max(h >> lv, 1); l = im if lv == 0 else im.resize((a, b), Image.BOX if lv < 5 else Image.LANCZOS); data.append(dxt1(l.resize((max(a, 4), max(b, 4))) if a < 4 or b < 4 else l)); lv += 1
        if a == b == 1: break
    d = bytearray(128); d[:4] = b'DDS '; struct.pack_into('<7I', d, 4, 124, 0x1 | 0x2 | 0x4 | 0x1000 | 0x20000 | 0x80000, h, w, len(data[0]), 0, lv); struct.pack_into('<2I4s', d, 76, 32, 4, b'DXT1'); struct.pack_into('<I', d, 108, 0x401008); open(path, 'wb').write(bytes(d) + b''.join(data))


def write(unit, out, names=None):
    """-> OUT/pw_<unit>_c / _n / _s .dds and .png"""
    from PIL import Image
    p = paint(unit); os.makedirs(out, exist_ok=True); im = lambda a: Image.fromarray(np.clip(np.round(a), 0, 255).astype('u1')); u = 'pw_%s_' % unit; c = im(p.col); h = p.h * 1.0; gx = (np.roll(h, -1, 1) - np.roll(h, 1, 1)) / 2; gy = (np.roll(h, -1, 0) - np.roll(h, 1, 0)) / 2; n = np.dstack([-gx * .45, -gy * .45, np.ones_like(h)]); n /= np.linalg.norm(n, axis=2, keepdims=True); N = im((n + 1) / 2 * 255).resize((W // 2, H // 2), Image.BOX); S = im(np.dstack([p.sp, np.zeros((H, W))])).resize((W // 2, H // 2), Image.BOX)
    for k, i in (('c', c), ('n', N), ('s', S)): i.save(os.path.join(out, u + k + '.png'), compress_level=1); dds(i, os.path.join(out, u + k + '.dds'))


if __name__ == '__main__': write(sys.argv[1], sys.argv[2])
