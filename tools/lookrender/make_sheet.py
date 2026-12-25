"""make_sheet.py - side-by-side sheet of the lookrender flights.

  python -B make_sheet.py [MACHINE=win4060] [--cols high,off] [--all-clocks] [--runs D:/BSP_work/lookrender/runs] [--out FILE.png] [--w 640] [--scene day|night]

One row per mission: reference render (D:/BSP_work/newmis_pics/<M>_2x.png) | stock shot (D:/BSP_work/b208/newmis_shots, the clock the reference
was built on: WW2SAVO 5812, WW2RPLT 600, PW02 4809 = closest by eye, PW02's reference has its own camera) | runs/<machine>/<col>/<M>_clock<c>.png
for each --cols entry (default high, then off; a column whose run is missing is drawn empty with "not flown"). --all-clocks adds rows for the
other target clocks (no reference cell). Every picture: centre crop to 16:9, then LANCZOS to --w x (--w*9/16): the same crop and scale for all.
--scene (24.12): the fixed scene of fly_look.sh LOOK_SCENE: only its mission (day PW02, night WW2SAVO), one row per camera pose, only the --cols, no reference and stock cells; exit 1 when a cell is empty.
Writes D:/BSP_work/lookrender/sheet_<machine>.png (or --out).
"""
import argparse, os, sys
if '--scene' in sys.argv: os.environ['LOOK_SCENE'] = sys.argv[sys.argv.index('--scene') + 1]   # look_lib reads it: the scene's clocks
from PIL import Image, ImageDraw, ImageFont
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import look_lib as L

BG, FG, DIM, HEAD = (24, 26, 30), (230, 230, 230), (150, 150, 150), (255, 220, 140)


def font(n):
    for f in ('C:/Windows/Fonts/segoeui.ttf', '/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf'):
        try: return ImageFont.truetype(f, n)
        except OSError: pass
    return ImageFont.load_default()


def fit(path, w, h):
    im = Image.open(path).convert('RGB'); iw, ih = im.size
    if iw * h > ih * w: cw, ch = ih * w // h, ih          # wider than 16:9: cut the sides
    else: cw, ch = iw, iw * h // w                         # taller (1024x768): cut top and bottom
    x, y = (iw - cw) // 2, (ih - ch) // 2
    return im.crop((x, y, x + cw, y + ch)).resize((w, h), Image.LANCZOS)


def main():
    ap = argparse.ArgumentParser(); ap.add_argument('machine', nargs='?', default='win4060'); ap.add_argument('--cols', default='high,off')
    ap.add_argument('--all-clocks', action='store_true'); ap.add_argument('--runs', default=L.RUNS); ap.add_argument('--out'); ap.add_argument('--w', type=int, default=640); ap.add_argument('--scene', choices=('day', 'night'))
    a = ap.parse_args(); W = a.w; H = W * 9 // 16; M = 12; T = 22; C = 18
    cols = [c for c in a.cols.split(',') if c]
    heads = ['reference render (menu picture)', 'stock shot (b208 newmis_shots)'] + ['new build: %s (%s)' % (c, a.machine) for c in cols]
    if a.scene: heads = ['%s (%s)' % (c, a.machine) for c in cols]
    rows, empty = [], 0
    for m in ((L.SCENE_M,) if a.scene else L.ORDER):
        mi = L.MISSIONS[m]; clocks = [mi['ref']] + ([c for c in mi['targets'] if c != mi['ref']] if a.all_clocks or a.scene else [])
        for c in clocks: rows.append((m, c, c == mi['ref']))
    F, FS = font(15), font(12)
    S = Image.new('RGB', (M + len(heads) * (W + M), 40 + T + len(rows) * (H + C + T + M)), BG); d = ImageDraw.Draw(S)
    d.text((M, 8), 'lookrender sheet - %s - same flight (NEWMIS auto-play, clock x4, shot every 20 s), same clock per row; centre crop 16:9, scaled to %dx%d' % (a.machine, W, H) if not a.scene else
           'lookrender scene %s - %s - fixed camera, clock x4, one row per camera pose; %dx%d' % (a.scene, a.machine, W, H), font=FS, fill=DIM)
    for i, h in enumerate(heads): d.text((M + i * (W + M), 40), h, font=F, fill=HEAD)
    y = 40 + T
    for m, c, isref in rows:
        d.text((M, y), '%s  clock %.1f s%s' % (m, c / 10, '' if a.scene else '  (the reference was built on this stock shot)' if isref and m != 'PW02' else
                                                   '  (reference has its own camera; closest stock shot)' if isref else ''), font=F, fill=FG)
        cells = [] if a.scene else [os.path.join(L.REF_DIR, '%s_2x.png' % m) if isref else None, L.stock_shot(m, c)]
        cells += [L.find_run_shot(os.path.join(a.runs, a.machine, col), m, c) for col in cols]
        for i, p in enumerate(cells):
            x = M + i * (W + M); yy = y + T
            if p and os.path.exists(p):
                S.paste(fit(p, W, H), (x, yy)); d.text((x, yy + H + 2), os.path.basename(p), font=FS, fill=DIM)
            else:
                empty += 1; d.rectangle((x, yy, x + W - 1, yy + H - 1), outline=(70, 70, 70))
                d.text((x + 10, yy + H // 2 - 8), '-' if i == 0 and not a.scene else 'not flown / no shot', font=F, fill=DIM)
        y += H + C + T + M
    out = a.out or os.path.join(os.path.dirname(a.runs.rstrip('/\\')), 'sheet_%s.png' % a.machine)
    S.save(out); print('written', out, S.size, '%d empty cells' % empty if a.scene else ''); return 1 if a.scene and empty else 0


if __name__ == '__main__':
    sys.exit(main())
