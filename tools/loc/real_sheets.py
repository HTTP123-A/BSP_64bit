"""real_sheets.py - the languages drawn into REAL menu captures (hidden menu flights of B20.7 on the test laptop), beside the capture.

  python -B tools/loc/real_sheets.py [--out D:\\BSP_work\\b208\\data_loc] [--frames C:\\BSP\\BSP_Source\\assets\\loc_menu_frames]
Writes <out>\\loc_samples\\real_<lang>.png: per screen the capture as the game drew it (English) and the same capture with the English
text taken out and the language drawn in by the stage's atlases and the game's layout rules (layout.py), at the capture's size
(1024 x 768 = the 960 x 720 menu frame x 1.0667). Widgets that size themselves to their text (row highlight, buttons, the mission
name plate) are stretched to the new text; fixed ones (title plaque, option rows, briefing panel) stay as they are, so a text that
does not fit shows as it would in the game. Red outline = over its box (W1 fails on it too).

The captures (outside git, C:\\BSP\\BSP_Source\\assets\\loc_menu_frames, copied from out\\w4060\\MENU_MOUSE and LOC_MENU shots):
  main.png (main menu), single.png (single player), usn.png (US campaign screen: mission plate + briefing panel),
  options.png (options), gameopt.png (game options), quit.png (quit box).
Content sheets <out>\\loc_samples\\real_content_<lang>.png (loc pass 2): a briefing (usn.png: the mission plate and the panel of the
mission the capture shows, "New - The Final Battle", its missiontree texts by L.<hash>), a subtitle (subtitle.png: B2053F_jm05 frame_4862,
ijn05.dlg_intro_1c_frag2: Arial15 x 1.0667, centred, wrapped at ~300 px of 960 as measured on the capture: the English breaks after
"expects", 266 px, and "expects nothing" would be 322) and a library page: there is no capture of the Tactical Library yet, so the
Fletcher unit text is drawn in the briefing panel of usn.png (same Arial16 panel, narrower than the library box content_main_Text,
590 px): a stricter test of length, not a picture of the library screen.
The B20.7 single player list and campaign briefing are the KK mod's own literal rows; b208's menu (data_menu, step 2b) has other
rows, so those screens show b208's rows (FE.main_*) and the briefing of usn01 in the same widgets.
"""
import argparse, os, sys
import numpy as np
from PIL import Image
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import layout, layer, samples

FRAMES = r'C:\BSP\BSP_Source\assets\loc_menu_frames'
S = 1024 / 960.0
RED = (220, 40, 40)

# (kind, key, font, box x0 y0 x1 y1 in the capture, align, room px of 960 for multi-line / None, mask)
#   kind: text | row (+ highlight box) | button | plate (auto-sized plate behind the text); mask: gold | white | grey
SCREENS = {
    'main': [
        ('text', 'FE.main_menu', 'Viper19', (380, 112, 646, 140), 'c', None, 'onbar'),
        ('row', 'FE.main_singleplayer', 'ViperTitle', (300, 288, 660, 318), 'c', None, 'gold'),
        ('row', 'FE.main_tacticallibrary', 'ViperTitle', (300, 322, 660, 352), 'c', None, 'gold'),
        ('row', 'FE.main_options', 'ViperTitle', (300, 356, 660, 386), 'c', None, 'gold'),
        ('row*', 'FE_pc.main_quit', 'ViperTitle', (300, 390, 660, 420), 'c', None, 'gold'),
        ('hl', None, None, (366, 386, 592, 421), 'c', None, None),
        ('button', 'globals.select', 'Viper19', (116, 675, 194, 713), 'c', None, 'cream'),
    ],
    'single': [
        ('text', 'FE.main_singleplayer_title', 'Viper19', (380, 112, 646, 140), 'c', None, 'onbar'),
        ('row*', 'FE.main_ijn_campaign', 'ViperTitle', (300, 252, 820, 284), 'c', None, 'gold'),
        ('row', 'FE.main_usn_campaign', 'ViperTitle', (300, 287, 820, 317), 'c', None, 'gold'),
        ('row', 'FE.main_ijn_dlc', 'ViperTitle', (300, 321, 820, 352), 'c', None, 'gold'),
        ('row', 'FE.main_usn_dlc', 'ViperTitle', (300, 355, 820, 386), 'c', None, 'gold'),
        ('row', 'FE.main_training_grounds', 'ViperTitle', (300, 390, 820, 420), 'c', None, 'gold'),
        ('row', 'FE.main_skirmish', 'ViperTitle', (300, 424, 820, 454), 'c', None, 'gold'),
        ('hl', None, None, (366, 250, 755, 284), 'c', None, None),
        ('text', 'FE.main_ijn_campaign_help', 'Arial16', (84, 578, 300, 618), 'l', 200, 'grey'),
        ('button', 'globals.select', 'Viper19', (116, 675, 194, 713), 'c', None, 'cream'),
        ('button', 'globals.back', 'Viper19', (841, 675, 908, 713), 'c', None, 'cream'),
    ],
    'usn': [
        ('text', 'FE.main_usn_campaign', 'Viper19', (380, 112, 646, 140), 'c', None, 'onbar'),
        ('plate', 'FE.mtree_usn01_name', 'Viper19', (104, 446, 360, 476), 'l', None, 'gold'),
        ('panel', 'FE.mtree_usn01_background', 'Arial16', (64, 498, 518, 624), 'l', 420, 'white'),
        ('button', 'globals.select', 'Viper19', (116, 675, 194, 713), 'c', None, 'cream'),
        ('button', 'globals.back', 'Viper19', (841, 675, 908, 713), 'c', None, 'cream'),
    ],
    'options': [
        ('text', 'FE.opt_title_main', 'Viper19', (380, 112, 646, 140), 'c', None, 'onbar'),
        ('row*', 'FE.opt_game', 'Viper19', (80, 256, 500, 282), 'l', None, 'gold'),
        ('row', 'FE.opt_audio', 'Viper19', (80, 285, 500, 310), 'l', None, 'gold'),
        ('row', 'FE.opt_video', 'Viper19', (80, 313, 500, 338), 'l', None, 'gold'),
        ('row', 'FE.opt_controls', 'Viper19', (80, 341, 500, 367), 'l', None, 'gold'),
        ('row', 'FE.opt_controllayout', 'Viper19', (80, 370, 500, 395), 'l', None, 'dis'),
        ('row', 'FE.opt_clantext', 'Viper19', (80, 398, 500, 424), 'l', None, 'gold'),
        ('row', 'FE.opt_downloaded_content', 'Viper19', (80, 427, 500, 452), 'l', None, 'dis'),
        ('hl', None, None, (74, 254, 341, 282), 'l', None, None),
        ('text', 'FE.opt_game_help', 'Arial16', (84, 596, 400, 618), 'l', None, 'grey'),
        ('button', 'globals.select', 'Viper19', (116, 675, 194, 713), 'c', None, 'cream'),
        ('button', 'globals.back', 'Viper19', (841, 675, 908, 713), 'c', None, 'cream'),
    ],
    'gameopt': [
        ('text', 'FE.opt_title_game', 'Viper19', (380, 112, 646, 140), 'c', None, 'onbar'),
    ] + [('label', k, 'Arial16', (258, y - 10, 552, y + 11), 'l', None, 'gold') for k, y in (
        ('FE.opt_game_lang', 253), ('FE.opt_game_impmetric', 274), ('FE.opt_game_subtitles', 296), ('FE.opt_game_hints', 317),
        ('FE.opt_game_camerashake', 338), ('FE.opt_vid_camdrops', 360), ('FE.opt_game_markeralpha', 381), ('FE.opt_game_targetindicator', 403),
        ('FE.opt_game_cockpitmode', 424), ('FE.opt_game_perfoverlay', 445))] + [
        ('value', k, 'Arial16', (575, y - 10, 745, y + 11), 'c', None, 'gold') for k, y in (
        ('LANG', 253), ('FE.opt_game_metric', 274), ('FE.opt_enabled', 296), ('FE.opt_pe_none', 317), ('FE.opt_enabled', 338),
        ('FE.opt_enabled', 360), ('FE.opt_enabled', 403), ('FE.opt_enabled', 424), ('FE.opt_disabled', 445))] + [
        ('text', 'FE.opt_game_lang_help', 'Arial16', (282, 535, 600, 558), 'l', None, 'grey'),
        ('button', 'globals.accept', 'Viper19', (114, 675, 196, 713), 'c', None, 'cream'),
        ('button', 'globals.default', 'Viper19', (245, 675, 413, 713), 'c', None, 'cream'),
        ('button', 'globals.cancel', 'Viper19', (832, 675, 909, 713), 'c', None, 'cream'),
    ],
    'quit': [
        ('text', 'FE.main_menu', 'Viper19', (380, 112, 646, 140), 'c', None, 'grey'),
        ('quitbox', 'FE_pc.main_quit_confirm', 'Viper19', (420, 306, 604, 384), 'c', None, 'white'),
        ('text', 'globals.exitgame', 'Viper19', (356, 500, 476, 530), 'c', None, 'gold'),
        ('button', 'globals.back', 'Viper19', (598, 499, 674, 529), 'c', None, 'white'),
    ],
}
import strings as _strings
SUB_FLAG = (336, 696, 366, 719)          # the flag beside the subtitle in subtitle.png
SUB_ROOM = 300                           # subtitle wrap width (px of 960), measured on subtitle.png
CONTENT = {
    'briefing': ('usn.png', [
        ('text', 'FE.main_usn_campaign', 'Viper19', (380, 112, 646, 140), 'c', None, 'onbar'),
        ('plate', _strings.literal_id('New - The Final Battle'), 'Viper19', (104, 446, 360, 476), 'l', None, 'gold'),
        ('panel', 'MTREE_HELPLINE', 'Arial16', (64, 498, 518, 624), 'l', 420, 'white'),
    ]),
    'subtitle': ('subtitle.png', [
        ('subtitle', 'ijn05.dlg_intro_1c_frag2', 'Arial15', (368, 690, 662, 732), 'c', SUB_ROOM, 'white'),
    ]),
    'library': ('usn.png', [
        ('text', 'FE.main_usn_campaign', 'Viper19', (380, 112, 646, 140), 'c', None, 'onbar'),
        ('plate', 'FE.unitlib_fletcher', 'Viper19', (104, 446, 360, 476), 'l', None, 'gold'),
        ('panel', 'FE.unitlib_fletcher_d3', 'Arial16', (64, 498, 518, 624), 'l', 420, 'white'),
    ]),
}
MTREE_HELPLINE = ('Warning - Inconsistent Stability - Original by Random Guy (Some changes made by the KK Team in current version)\n\n'
                  'BONUS - Take part in an alternate ending to the IJN campaign and destroy the Japanese Fleet that are located in Hawaii!')
BUTTON_X = 0.85                          # button labels are drawn narrower than Viper19 (measured: ACCEPT 59 px for 66, RESET TO DEFAULTS 141 for 174)


def text_mask(a, mode, inner=0):
    """pixels of the English text in a crop (RGB int); inner: px of a frame border to leave out"""
    if inner:
        m = np.zeros(a.shape[:2], bool)
        m[inner:-inner, inner:-inner] = text_mask(a[inner:-inner, inner:-inner], mode)
        return m
    r, g, b = a[..., 0], a[..., 1], a[..., 2]
    if mode == 'dis':
        m = (np.abs(r - 120) < 22) & (np.abs(g - 120) < 22) & (np.abs(b - 120) < 22)
    elif mode == 'onbar':                                                  # any text on a dark bar: clearly brighter than the bar
        lum = r + g + b
        m = lum > np.median(lum) + 70
    elif mode == 'cream':
        m = (r > 205) & (g > 175) & (b > 100)
    elif mode == 'gold':
        m = (r > 140) & (r - b > 45) & (g > 90)
    elif mode == 'white':
        m = (r > 175) & (g > 160) & (b > 120)
    else:
        m = (r > 120) & (np.abs(r - b) < 70) & (r + g + b > 330)
        m |= (r > 140) & (r - b > 45) & (g > 90)
    return m


INNER = {'button': 5, 'plate': 5}
COLOUR = {'onbar': (249, 219, 153), 'grey': (222, 214, 196), 'dis': (120, 120, 120)}                                        # help lines: light grey-beige (sampling them on the photos picks the clouds)


def border(shape, n):
    b = np.zeros(shape[:2], bool)
    if n:
        b[:n] = b[-n:] = True
        b[:, :n] = b[:, -n:] = True
    return b


def dilate(m, n=1):
    for _ in range(n):
        p = np.pad(m, 1)
        m = p[1:-1, 1:-1] | p[:-2, 1:-1] | p[2:, 1:-1] | p[1:-1, :-2] | p[1:-1, 2:] | p[:-2, :-2] | p[2:, 2:] | p[:-2, 2:] | p[2:, :-2]
    return m


def box_blur(x, r):
    c = np.cumsum(np.cumsum(np.pad(x, ((r + 1, r), (r + 1, r)) + ((0, 0),) * (x.ndim - 2)), 0), 1)
    k = 2 * r + 1
    return c[k:, k:] - c[:-k, k:] - c[k:, :-k] + c[:-k, :-k]


def inpaint(img, mask):
    """fills the masked pixels from their surroundings (normalised box blur, fine to coarse)"""
    out = img.astype(np.float64)
    known = (~mask).astype(np.float64)
    fill = np.zeros_like(out)
    got = np.zeros(mask.shape, bool)
    for r in (1, 2, 3, 5, 8, 13, 21):
        w = box_blur(known, r)
        v = np.stack([box_blur(out[..., i] * known, r) for i in range(3)], -1)
        ok = (w > 0.5) & mask & ~got
        fill[ok] = v[ok] / w[ok][:, None]
        got |= ok
    out[mask] = fill[mask]
    return out.astype(np.uint8)


def ink_rows(m):
    rows = m.sum(1)
    if rows.max() == 0:
        return None
    dense = np.nonzero(rows >= 0.25 * rows.max())[0]
    return dense[0], dense[-1]


def stretch(crop, w):
    """a frame-box widget crop stretched to width w: 10-px ends kept, the middle resized"""
    e = min(10, crop.shape[1] // 3)
    mid = np.array(Image.fromarray(crop[:, e:-e]).resize((max(1, w - 2 * e), crop.shape[0]), Image.BILINEAR))
    return np.concatenate([crop[:, :e], mid, crop[:, -e:]], 1)


def outline(img, x0, y0, x1, y1):
    x0, y0, x1, y1 = int(x0), int(y0), int(x1), int(y1)
    img[y0, x0:x1] = RED; img[y1, x0:x1] = RED; img[y0:y1, x0] = RED; img[y0:y1, x1] = RED


def render(frame, items, T, fonts, limits):
    """frame (RGB uint8) with the English text taken out and T's texts drawn in; returns the picture and its W1 notes"""
    img = frame.copy()
    a = frame.astype(int)
    notes = []
    # 1 take the English out
    full = np.zeros(frame.shape[:2], bool)
    geo = {}
    for i, (kind, key, fn, (x0, y0, x1, y1), align, room, mode) in enumerate(items):
        if kind == 'hl':
            continue
        m = text_mask(a[y0:y1, x0:x1], mode, INNER.get(kind, 0))
        rows = ink_rows(m)
        cols = np.nonzero(m.any(0))[0]
        geo[i] = (rows, cols)
        full[y0:y1, x0:x1] |= dilate(m, 3) & ~border(m.shape, INNER.get(kind, 0))
    img = inpaint(img, full)
    for kind, key, fn, (x0, y0, x1, y1), align, room, mode in items:      # a text panel: its flat ground (dim English lines leave no trace)
        if kind == 'panel':
            m = text_mask(a[y0:y1, x0:x1], 'white') | text_mask(a[y0:y1, x0:x1], 'grey')
            img[y0:y1, x0:x1] = np.median(frame[y0:y1, x0:x1][~dilate(m, 2)], axis=0).astype(np.uint8)
    # 2 auto-sized widgets: the highlight of the widest row, the buttons, the mission plate
    rows_ = [(i, it) for i, it in enumerate(items) if it[0] in ('row', 'row*')]
    hl = [it for it in items if it[0] == 'hl']
    if hl and rows_:
        _, _, _, (hx0, hy0, hx1, hy1), halign, _, _ = hl[0]
        f = fonts[rows_[0][1][2]]
        en_w = max((geo[i][1][-1] - geo[i][1][0] + 1) for i, _ in rows_ if geo[i][0] is not None)          # widest English row of the capture
        new_w = max(f.width(T['lang'].get(it[1], '')) for _, it in rows_) * S
        pad = (hx1 - hx0) - en_w
        nw = int(round(new_w + pad))
        crop = frame[hy0:hy1, hx0:hx1].copy()
        sel = [it for _, it in rows_ if it[0] == 'row*'][0]
        sx0, sy0, sx1, sy1 = sel[3]
        cm = dilate(text_mask(crop.astype(int), 'gold', 4) | text_mask(crop.astype(int), 'white', 4), 3) & ~border(crop.shape[:2], 4)
        crop = inpaint(crop, cm)
        old = np.zeros(frame.shape[:2], bool)
        old[hy0:hy1, hx0:hx1] = True
        img = inpaint(img, old)
        nx0 = int(round((hx0 + hx1) / 2 - nw / 2)) if halign == 'c' else hx0
        img[hy0:hy1, nx0:nx0 + nw] = stretch(crop, nw)[:, :max(0, min(nw, img.shape[1] - nx0))]
        lim = limits.get('row_' + rows_[0][1][2])
        if lim and new_w / S + pad / S > lim + 1:
            outline(img, nx0, hy0, nx0 + nw, hy1)
            notes.append('row highlight %d px > %d' % (new_w / S + pad / S, lim))
    # 3 the texts
    for i, (kind, key, fn, (x0, y0, x1, y1), align, room, mode) in enumerate(items):
        if kind == 'hl':
            continue
        rows, cols = geo[i]
        if rows is None or not len(cols):
            continue
        f, fe = fonts[fn], fonts['en:' + fn]
        text = T['lang'].get(key, T['en'].get(key, key)) if key != 'LANG' else T['langname']
        en = T['en'].get(key, key) if key != 'LANG' else T['enname']
        colour = COLOUR.get(mode) or tuple(int(v) for v in np.percentile(a[y0:y1, x0:x1][text_mask(a[y0:y1, x0:x1], mode, INNER.get(kind, 0))], 85, axis=0))
        file, fscale, upper = layout.FONTS[fn]
        base_row = 21 if file == 'viper19' else 20
        if kind == 'quitbox':                                               # two centred lines: QUIT, ARE YOU SURE?
            parts = [p for p in text.replace('####', '\n').split('\n') if p.strip()]
            for j, p in enumerate(parts[:2]):
                yy = (y0 + 2 + j * 46) / S
                w = f.width(p)
                layout.draw(img, f, p, (x0 + x1) / 2 / S - w / 2, yy, 2000, colour, False, S)
            continue
        top = (y0 + rows[1] + 1) / S - base_row * fscale
        if kind == 'subtitle':                                              # centred lines, wrapped at room (the game's subtitle)
            step = 16.5                                                     # line pitch of the capture: 17.6 px of 1024
            n_en = len(layout.lines(fe, en, room))
            y = (y0 + rows[1] + 1) / S - base_row * fscale - (n_en - 1) * step
            ls = layout.lines(f, text, room)
            fx0, fy0, fx1, fy1 = SUB_FLAG                                   # the side's flag sits left of the widest line: move it
            flag = frame[fy0:fy1, fx0:fx1].copy()
            old = np.zeros(frame.shape[:2], bool); old[fy0:fy1, fx0:fx1] = True
            img = inpaint(img, old)
            nx = int(round(((x0 + x1) / 2 / S - max(w_ for _, w_ in ls) / 2) * S)) - (fx1 - fx0) - 10
            img[fy0:fy1, nx:nx + fx1 - fx0] = flag
            for ln, w_ in ls:
                layout.draw(img, f, ln, (x0 + x1) / 2 / S - w_ / 2, y, 2000, colour, False, S)
                y += step
            continue
        if kind == 'panel':
            sub = img[y0:y1, x0:x1].copy()
            big = np.zeros((y1 - y0 + 400, x1 - x0, 3), np.uint8)
            big[:y1 - y0] = sub
            layout.draw(big, f, text, 4 / S, 0, room, colour, True, S)
            img[y0:y1, x0:x1] = big[:y1 - y0]                                 # the panel scrolls: what is below its edge is not drawn
            continue
        w = f.width(text)
        if kind == 'button':
            wb = w * BUTTON_X
            en_wb = fe.width(en) * BUTTON_X
            pad = (x1 - x0) - (cols[-1] - cols[0] + 1)
            nw = int(round(wb * S + pad))
            crop = inpaint(frame[y0:y1, x0:x1].copy(), dilate(text_mask(frame[y0:y1, x0:x1].astype(int), mode, 5), 3) & ~border((y1 - y0, x1 - x0), 5))
            old = np.zeros(frame.shape[:2], bool); old[y0:y1, x0:x1] = True
            img = inpaint(img, old)
            cx = (x0 + x1) / 2
            nx0 = int(round(cx - nw / 2))
            img[y0:y1, nx0:nx0 + nw] = stretch(crop, nw)
            tile = np.zeros((y1 - y0 + 20, int(nw / BUTTON_X) + 40, 3), np.uint8)
            msk = np.zeros_like(tile)
            layout.draw(msk, f, text, 20 / S, 4 / S, 2000, (255, 255, 255), False, S)
            sq = np.array(Image.fromarray(msk).resize((int(msk.shape[1] * BUTTON_X), msk.shape[0]), Image.BILINEAR)).astype(float) / 255
            cols_ = np.nonzero(sq[..., 0].max(0) > 0.1)[0]
            if len(cols_):
                sq = sq[:, cols_[0]:cols_[-1] + 1]
                tx = int(round(cx - sq.shape[1] / 2))
                ty = y0 + rows[1] + 1 - int(round(base_row * fscale * S)) - 4
                for dx, dy, col in ((2, 2, (20, 14, 8)), (0, 0, colour)):
                    hh, ww = min(sq.shape[0], img.shape[0] - ty - dy), min(sq.shape[1], img.shape[1] - tx - dx)
                    al = sq[:hh, :ww, :1] * (0.8 if dx else 1.0)
                    reg = img[ty + dy:ty + dy + hh, tx + dx:tx + dx + ww].astype(float)
                    img[ty + dy:ty + dy + hh, tx + dx:tx + dx + ww] = (reg * (1 - al) + np.array(col) * al).astype(np.uint8)
            lim = limits.get('button')
            if lim and w > max(lim, fe.width(en)) + 1:
                outline(img, nx0, y0, nx0 + nw, y1)
                notes.append('button %s %d px > %d' % (key, w, max(lim, fe.width(en))))
            continue
        if kind == 'plate':
            pad = (x1 - x0) - (cols[-1] - cols[0] + 1)
            nw = int(round(w * S + pad))
            crop = inpaint(frame[y0:y1, x0:x1].copy(), dilate(text_mask(frame[y0:y1, x0:x1].astype(int), mode, 5), 3) & ~border((y1 - y0, x1 - x0), 5))
            old = np.zeros(frame.shape[:2], bool); old[y0:y1, x0:x1] = True
            img = inpaint(img, old)
            img[y0:y1, x0:x0 + nw] = stretch(crop, nw)[:, :max(0, min(nw, img.shape[1] - x0))]
            x = x0 / S + (pad / 2) / S
            layout.draw(img, f, text, x, top, 2000, colour, False, S)
            continue
        if align == 'c':
            x = (x0 + x1) / 2 / S - w / 2
        else:
            x = (x0 + cols[0]) / S
        if room:
            layout.draw(img, f, text, x, top, room, colour, True, S)
            continue
        layout.draw(img, f, text, x, top, 2000, colour, False, S)
        box = limits.get((kind, fn))
        if box and w > box + 1:
            outline(img, x * S - 2, y0, (x + w) * S + 2, y1)
            notes.append('%s %s %d px > %d' % (kind, key, w, box))
    return img, notes


def render_content(out, frames=FRAMES):
    """real_content_<lang>.png: briefing, subtitle and library texts of the stage drawn into real captures, English capture on the left"""
    st = layer.read_stage(out)
    en = samples.texts(st, 'en')
    hl = _strings.literal_id(MTREE_HELPLINE)
    limits = {('text', 'Viper19'): layer.PLAQUE}
    paths = []
    for code, lanfile, name in layer.LANGS:
        lang = samples.texts(st, code)
        T = {'en': dict(en, MTREE_HELPLINE=en.get(hl, MTREE_HELPLINE)), 'lang': dict(lang, MTREE_HELPLINE=lang.get(hl, MTREE_HELPLINE)),
             'langname': name, 'enname': 'English'}
        fonts = fonts_for(st['ov'], lanfile)
        rows = []
        for scr, (fname, items) in CONTENT.items():
            p = os.path.join(frames, fname)
            if not os.path.exists(p):
                continue
            frame = np.array(Image.open(p).convert('RGB'))
            pic, n = render(frame, items, T, fonts, limits)
            if scr == 'library':                                            # the English side drawn the same way (the capture shows a briefing)
                frame, _ = render(frame, items, {'en': T['en'], 'lang': T['en'], 'langname': 'English', 'enname': 'English'},
                                  fonts_for(st['ov'], None), limits)
            gap = np.full((frame.shape[0], 12, 3), 255, np.uint8)
            rows.append(np.concatenate([frame, gap, pic], 1))
        sheet = np.concatenate([np.concatenate([r, np.full((12, r.shape[1], 3), 255, np.uint8)], 0) for r in rows], 0)
        os.makedirs(os.path.join(out, 'loc_samples'), exist_ok=True)
        path = os.path.join(out, 'loc_samples', 'real_content_%s.png' % code)
        Image.fromarray(sheet).save(path)
        Image.fromarray(sheet).resize((sheet.shape[1] // 2, sheet.shape[0] // 2), Image.LANCZOS).save(path.replace('.png', '_half.png'))
        paths.append(path)
        print(path)
    return paths


def fonts_for(ov, lanfile):
    d = {}
    for name in ('Viper19', 'ViperTitle', 'Arial16', 'Arial15', 'Arial18'):
        d[name] = samples.font(ov, lanfile, name)
        d['en:' + name] = samples.font(ov, None, name)
    return d


def render_all(out, frames=FRAMES):
    st = layer.read_stage(out)
    en = samples.texts(st, 'en')
    limits = {('text', 'Viper19'): layer.PLAQUE, ('label', 'Arial16'): layer.OPT_LABEL, ('value', 'Arial16'): layer.OPT_VALUE,
              'button': layer.BUTTON, 'row_ViperTitle': layer.ROW_HL, 'row_Viper19': layer.ROW_HL}
    paths = []
    for code, lanfile, name in layer.LANGS:
        T = {'en': en, 'lang': samples.texts(st, code), 'langname': samples.texts(st, code).get('FE.opt_' + lanfile, name),
             'enname': en.get('FE.opt_englishauthentic', 'English')}
        fonts = fonts_for(st['ov'], lanfile)
        rows, notes = [], []
        for scr, items in SCREENS.items():
            p = os.path.join(frames, scr + '.png')
            if not os.path.exists(p):
                continue
            frame = np.array(Image.open(p).convert('RGB'))
            pic, n = render(frame, items, T, fonts, limits)
            notes += ['%s: %s' % (scr, x) for x in n]
            gap = np.full((frame.shape[0], 12, 3), 255, np.uint8)
            rows.append(np.concatenate([frame, gap, pic], 1))
        sheet = np.concatenate([np.concatenate([r, np.full((12, r.shape[1], 3), 255, np.uint8)], 0) for r in rows], 0)
        os.makedirs(os.path.join(out, 'loc_samples'), exist_ok=True)
        path = os.path.join(out, 'loc_samples', 'real_%s.png' % code)
        Image.fromarray(sheet).save(path)
        small = Image.fromarray(sheet).resize((sheet.shape[1] // 2, sheet.shape[0] // 2), Image.LANCZOS)
        small.save(path.replace('.png', '_half.png'))
        paths.append(path)
        print('%s %s' % (path, ('| over: ' + '; '.join(notes)) if notes else '| all fit'))
    return paths


if __name__ == '__main__':
    ap = argparse.ArgumentParser()
    ap.add_argument('--out', default=r'D:\BSP_work\b208\data_loc')
    ap.add_argument('--frames', default=FRAMES)
    a = ap.parse_args()
    render_all(a.out, a.frames)
    render_content(a.out, a.frames)
