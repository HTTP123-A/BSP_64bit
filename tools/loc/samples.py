"""samples.py - pictures of the languages, drawn offline with the stage's atlases and the game's layout rules (layout.py).

  python -B tools/loc/samples.py [--out D:\\BSP_work\\b208\\data_loc]
Writes <out>\\loc_samples\\compare_<lang>.png (the game's English beside the language, same widgets / fonts / colours on the
dark glass panel of the menus: Viper titles, menu rows, objectives, HUD labels; the right half again at 3x to see the letters),
<out>\\loc_samples\\<lang>_menu.png (1280 x 720: the 960 x 720 frame of the menus in the middle, as at 1280 x 720; red frames = the
boxes the texts must fit) and marks_th.png / marks_vi.png (Thai clusters and Vietnamese letters with two marks, 4x, both fonts).
"""
import argparse, os, sys
import numpy as np
from PIL import Image
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import lan, layout, layer

GOLD, WHITE, GREY, RED = (214, 173, 118), (229, 229, 229), (160, 160, 160), (200, 60, 50)
MENU = ['FE.main_ijn_campaign', 'FE.main_multiplayer', 'FE.main_navalacademy', 'FE.main_options', 'FE.main_credits', 'FE.main_leaderboards']
OPTIONS = ['FE.opt_game_lang', 'FE.opt_game_subtitles', 'FE.opt_game_hints', 'FE.opt_game_impmetric', 'FE.opt_game_targetindicator', 'FE.opt_game_perfoverlay']
HUD = ['ingame.warning_own_submarine_exitzone_dispatcher2', 'usn01.obj_p1', 'globals.unitcat_torpedobomber', 'ingame.shipnames_haverfield']
PARAGRAPH = 'FE.mtree_usn04_helpline'


def texts(st, code):
    t = dict(st['en_lan'])
    t.update(st['lan0'])
    if code != 'en':
        t.update(st['langs'][code])
    return t


def first_literal(st):
    return next((i for i in st['lan0'] if i.startswith('L.')), None)


def frame(img, x, y, w, h, colour=RED):
    x0, y0, x1, y1 = int(x), int(y), int(x + w), int(y + h)
    img[max(0, y0), x0:x1] = colour
    img[min(img.shape[0] - 1, y1), x0:x1] = colour
    img[y0:y1, max(0, x0)] = colour
    img[y0:y1, min(img.shape[1] - 1, x1)] = colour


def font(ov, lanfile, name):
    file, scale, upper = layout.FONTS[name]
    base = os.path.join(ov, 'fonts', lanfile) if lanfile else os.path.join(ov, 'fonts')
    return layout.Font(os.path.join(base, file + '.dat'), os.path.join(base, file + '.tga'), scale, upper)


def menu_picture(st, code, lanfile, path):
    ov = st['ov']
    T = texts(st, code)
    img = np.zeros((720, 1280, 3), np.uint8)
    img[:] = (26, 30, 48)
    X = 160                                                                # the 4:3 frame in the middle of 16:9
    img[:, X:X + 960] = (34, 40, 62)
    title, viper, a18, a16, a15 = (font(ov, lanfile, n) for n in ('ViperTitle', 'Viper19', 'Arial18', 'Arial16', 'Arial15'))
    layout.draw(img, title, T['FE.main_menu'], X + 40, 24, 600, GOLD, False)
    y = 80
    for k in MENU:                                                         # main menu rows: Viper19 in 0.2475 x 960 = 238 px (fe_main_listbox)
        frame(img, X + 40, y, 238, 26)
        layout.draw(img, viper, T[k], X + 40, y, 238, WHITE, False)
        y += 34
    layout.draw(img, a15, T.get('FE.main_ijn_campaign_help', ''), X + 40, y + 6, 420, GREY, True)
    y = 80
    names = [n for c, lf, n in layer.LANGS]
    for i, k in enumerate(OPTIONS):                                        # options rows: label left, value right
        frame(img, X + 520, y, 240, 22)
        layout.draw(img, a16, T[k], X + 520, y, 240, WHITE, False)
        val = T['FE.opt_' + lanfile] if (k == 'FE.opt_game_lang' and lanfile) else (T.get('FE.opt_enabled', 'Enabled') if i else T.get('FE.opt_englishauthentic', 'English'))
        layout.draw(img, a16, val, X + 780, y, 160, GOLD, False)
        y += 28
    y += 10
    for k in HUD + [first_literal(st)]:                                     # HUD messages / objectives
        if not k or k not in T:
            continue
        ls = layout.draw(img, a18, T[k], X + 520, y, 420, GOLD if k.startswith('usn') or k.startswith('L.') else WHITE, True)
        y += 23 * len(ls) + 8
    frame(img, X + 40, 420, 420, 280)                                       # a paragraph in a box: line breaking (CJK, Thai)
    layout.draw(img, a16, T[PARAGRAPH], X + 44, 424, 412, WHITE, True)
    langs = '   '.join(T.get('FE.opt_' + lf, n) for c, lf, n in layer.LANGS)
    layout.draw(img, a16, langs, X + 520, 680, 430, GREY, False)
    Image.fromarray(img).save(path)


def marks_picture(st, code, lanfile, samples, path, zoom=4):
    ov = st['ov']
    rows = []
    for name in ('Arial18', 'Viper19'):
        f = font(ov, lanfile, name)
        img = np.zeros((30, 900, 3), np.uint8)
        img[:] = (20, 22, 30)
        layout.draw(img, f, samples, 4, 2, 890, WHITE, False)
        rows.append(img)
    pic = np.concatenate(rows, 0)
    Image.fromarray(pic).resize((pic.shape[1] * zoom, pic.shape[0] * zoom), Image.NEAREST).save(path)


WARM = (236, 226, 204)
COMPARE = [   # (section, font, key, colour, multiline, box width)
    ('Viper title', 'ViperTitle', 'FE.main_menu', GOLD, False, 400),
    ('Viper title', 'ViperTitle', 'FE.scoring_objectives', GOLD, False, 400),
    ('menu row', 'Viper19', 'FE.main_ijn_campaign', WARM, False, 238),
    ('menu row', 'Viper19', 'FE.main_navalacademy', WARM, False, 238),
    ('menu row', 'Viper19', 'FE.main_options', WARM, False, 238),
    ('objectives', 'Arial18', 'globals.obj_pri', GOLD, False, 400),
    ('objectives', 'Arial18', 'usn01.obj_p1', WARM, True, 400),
    ('objectives', 'Arial18', 'globals.obj_sec', GOLD, False, 400),
    ('HUD label', 'Arial16', 'globals.unitcat_fighter', WARM, False, 200),
    ('HUD label', 'Arial16', 'globals.unitcat_torpedobomber', WARM, False, 200),
    ('HUD label', 'Arial15', 'globals.unitcat_destroyer', WARM, False, 200),
    ('HUD label', 'Arial15', 'FE_pc.cs_repair', WARM, False, 200),
    ('options row', 'Arial16', 'FE.opt_game_subtitles', WARM, False, 240),
]


def glass(img, x, y, w, h):
    """the menus' dark glass panel: darkened, blue-grey tint, a light rim and a gold hairline at the top"""
    r = img[y:y + h, x:x + w].astype(np.float32)
    img[y:y + h, x:x + w] = (r * 0.35 + np.array((14, 20, 30), np.float32) * 0.65).astype(np.uint8)
    img[y, x:x + w] = (150, 128, 88)
    img[y + h - 1, x:x + w] = (70, 80, 96)
    img[y:y + h, x] = (70, 80, 96)
    img[y:y + h, x + w - 1] = (70, 80, 96)


def compare_picture(st, code, lanfile, path, zoom=3):
    ov = st['ov']
    T_en, T = texts(st, 'en'), texts(st, code)
    W, rowh = 1100, 30
    rows = []
    for sec, fname, key, col, multi, room in COMPARE:
        f = font(ov, lanfile, fname)
        n = max(len(layout.lines(f, T.get(key, ''), room)) if multi else 1, len(layout.lines(font(ov, None, fname), T_en.get(key, ''), room)) if multi else 1)
        rows.append((sec, fname, key, col, multi, room, max(rowh, int(f.height * 0.85 * n) + 10)))
    H = 40 + sum(r[-1] for r in rows) + 20
    img = np.zeros((H, W, 3), np.uint8)
    yy = np.linspace(0, 1, H)[:, None, None]
    img[:] = ((1 - yy) * np.array((46, 70, 96)) + yy * np.array((18, 30, 44))).astype(np.uint8)       # sea-sky backdrop of the menus
    small = font(ov, None, 'Arial15')
    layout.draw(img, small, 'GAME (ENGLISH)', 150, 8, 400, GREY, False)
    layout.draw(img, small, code.upper() + ' (NEW GLYPHS)', 600, 8, 400, GREY, False)
    glass(img, 140, 32, 440, H - 44)
    glass(img, 590, 32, 500, H - 44)
    y = 40
    for sec, fname, key, col, multi, room, h in rows:
        layout.draw(img, small, sec, 6, y + 4, 130, GREY, False)
        layout.draw(img, font(ov, None, fname), T_en.get(key, key), 150, y, min(room, 420), col, multi)
        layout.draw(img, font(ov, lanfile, fname), T.get(key, key), 600, y, min(room, 480), col, multi)
        y += h
    Image.fromarray(img).save(path)
    crop = img[32:H - 12, 140:1090]
    Image.fromarray(crop).resize((crop.shape[1] * zoom // 2, crop.shape[0] * zoom // 2), Image.NEAREST).save(path.replace('.png', '_zoom.png'))


def render_all(out):
    st = layer.read_stage(out)
    st['out'] = out
    os.makedirs(os.path.join(out, 'loc_samples'), exist_ok=True)
    menu_picture(st, 'en', None, os.path.join(out, 'loc_samples', 'en_menu.png'))
    for code, lanfile, name in layer.LANGS:
        compare_picture(st, code, lanfile, os.path.join(out, 'loc_samples', 'compare_%s.png' % code))
    for code, lanfile, name in layer.LANGS:
        menu_picture(st, code, lanfile, os.path.join(out, 'loc_samples', '%s_menu.png' % code))
    tab = {r['cluster']: chr(int(r['code'], 16)) for r in lan.read_tsv(os.path.join(out, 'loc_report', 'thai_clusters.tsv'))}
    import fonts
    th = 'กี่ ที่ น้ำ ปี่ ฟ้า กุ้ง สั้น ญุ ฎุ ป่า ปั้น ก็ ทำ ผู้ ปู่ ฝั่ง ฟื้น'
    table = {k: ord(v) for k, v in tab.items()}
    th = ' '.join(w for w in th.split() if all(not cl or p in table for p, cl in fonts.thai_clusters(w)))   # clusters of the atlas only
    th_enc = fonts.thai_encode(th, table)
    marks_picture(st, 'th', 'bsp_th', th_enc, os.path.join(out, 'loc_samples', 'marks_th.png'))
    marks_picture(st, 'vi', 'bsp_vi', 'Tiếng Việt: Ấn Định Ẩn Ỗ Ở Ặ Ừ Ữ Ự đặt hạm đội tàu khu trục', os.path.join(out, 'loc_samples', 'marks_vi.png'))
    print('pictures in', os.path.join(out, 'loc_samples'))


if __name__ == '__main__':
    ap = argparse.ArgumentParser()
    ap.add_argument('--out', default=r'D:\BSP_work\b208\data_loc')
    render_all(ap.parse_args().out)
