"""layer.py - stage data layer 22 "loc": languages (Japanese, Traditional Chinese (Taiwan), Thai, Vietnamese) and polished English.

  python -B tools/loc/layer.py --src D:\\BSP_work\\b208\\data_menu --out D:\\BSP_work\\b208\\data_loc [--check] [--plant] [--samples]
--src: the newest stage folder (overlay\\ before\\ files.tsv ...); it is copied to --out (never changed) and this layer is added there.
--check: only the checks, on --out as built.  --plant: also the planted errors (each must be caught).  --samples: pictures per language.

Sources (in git): data/loc/strings_en.tsv (tools/loc/strings.py: every visible text), data/loc/<lang>.tsv (id, text: the translations),
data/loc/en_polish.tsv (id, en, reason). Fonts: Noto, see tools/loc/fonts.py.
Files this layer writes into overlay\\ (all new to the game except fonts\\arial18.*, viper19.*):
  lockit/bsp_<x>.lng        lanfile bsp_<x>, lockit_id FE.opt_bsp_<x>, voice_dir authentic (English voices), fontpath bsp_<x>\\
  lockit/bsp_<x>.lan        the translations (Thai: clusters as Private Use codes, '|' of the translator -> U+200B), the names of the languages.
  lockit/bsp_<x>.lan0       the English fallback: every key of the game's English tables (englishauthentic.lan, .lan0, .lan1 .. in the game's
                            order) that bsp_<x>.lan does not translate, with its final English text (+ the empty companion .lan0x).
                            Why (23/12, raw keys "globals.kilometer", "ijn01.dlg_25_frag1" on screen in bsp_ja / bsp_vi): only a change of
                            language in the menu reads English first (own/menu/localization_set_language.cpp); a language saved in the
                            profile is read at start by Localization_ReloadTables (own/generated_menu/haa06d0_01.cpp, the game's AA06D0):
                            <lanfile>.lan + its numbered files and nothing else. The language's own files must therefore hold every key.
  lockit/bsp_<x>.lanx       empty, as the game's own englishauthentic.lanx: the table parser opens <file>x after the main file and a
                            missing one was fatal (B20.8: a profile saved in bsp_ja / bsp_vi crashed at start; the engine now also copes).
  lockit/englishauthentic.lan0  read by the game after englishauthentic.lan: polished English (lockit keys and L.<hash> records of the mod's
                            literal mission texts, own/menu/localization_resolve_key.cpp) and the names of the languages.
  fonts/bsp_<x>/arial18.dat|tga, viper19.dat|tga   the game's glyphs + the ones of the language (fonts.py); OFL.txt (Noto's licence)
  fonts/arial18.*, viper19.*   English: the game's atlas + the glyphs of the language names (Options shows them in every language)
  loc_report/                missing_<lang>.tsv (keys that fall back to English), width_review_<lang>.tsv, atlas sizes; loc_samples/ pictures
Checks (each with a planted error that it must catch):
  G1 every character of a language's texts is in both of its atlases (Viper after upper case), none cut   plants drop_glyph, cut_glyph
  W1 no text overflows its interface box (widgets whose DefaultText is a key, main menu rows; 960 x 720 = 1280 x 720)  plant long_text
     + the menu widgets measured on real captures: title plaque, list rows, buttons, game options   plants long_title long_row long_button long_option
  F1 load order as the game: English + .lan0, then the language: every key shows a text, not the key        plant no_english
  R1 runtime resolution from the files on disk, both of the game's load paths: start (ReloadTables: <lanfile>.lan, .lan0 ..) and menu change
     (SetLanguage: English tables, then the language's): every English key resolves, an untranslated key shows exactly the English text
     the game has, both paths give the same table. Also alone on any overlay:  layer.py --resolve <overlay> [--plant]
                                                                plants no_fallback, drop_section, main_file_only
  T1 Thai marks: no mark on other ink or outside the cell; V1 Vietnamese: only precomposed letters, none cut  plant stack_off, decomposed
  S1 the new glyphs have the game's stroke width and body height (+-15 %, style.py)                    plant thin_font
  E1 every translation is of the stage's English: data/loc/<lang>.tsv column src = strings.src_hash of the English it was made from; a row
     whose English has changed since (another layer rewrote the key) is stale: not written (English shows) and E1 fails. Every key the
     other layers rewrite (englishauthentic.lan1.., the new texts of <stage>/objectives_text_changes.tsv) must have a fresh translation
     in every language                                                                                plants english_changed, layer20_untranslated
  P1 a translation has the places for values (%1, #Mission.x#) of its English text                     plant other_place
  H1 no script puts a text of the player together around a value (luaLocText does it)                 (planted in tools/checks/hardcoded_text.py)
  C1 no missing or English-identical text except reviewed id/language/text triples (english_allow.tsv)   plant english_copy
  L1 every .lan parses, ids are English ids (or L./language names), no NUL; every .lng names a lockit_id that exists   plant bad_id
  X1 companions: every lockit table the game opens has its <file>x (empty, as the game's englishauthentic.lanx): <lanfile>.lan of every
     .lng and englishauthentic, and every numbered <lanfile>.lanN (the B20.8 engine asked for <file>x of those too; a missing one is fatal
     in the game's file open). Also alone, on any overlay (the final data):  layer.py --companions <overlay> [--plant]   plant no_companion
"""
import argparse, os, shutil, sys, unicodedata
HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.dirname(os.path.dirname(HERE))
sys.path.insert(0, HERE)
import lan, fonts, layout, strings

GAME = os.environ.get('BSP_LOC_GAME') or r'C:\BSP\BSP_Source\out\game'
LAYER = 'loc'
LANGS = [   # (code of data/loc, lanfile, name of the language in itself)
    ('ja', 'bsp_ja', '日本語'),
    ('zh-TW', 'bsp_zh_tw', '繁體中文'),
    ('th', 'bsp_th', 'ภาษาไทย'),
    ('vi', 'bsp_vi', 'Tiếng Việt'),
]
FONT_FILES = ['arial18', 'viper19']
MAIN_ROW = 0.2475 * 960                                                   # px of a main menu row (interface/_common.lua MenuItem_Text)
MAIN_NOT_ROWS = ('_help', '_title', '_confirm', '_desc', '_loading', '_genre', '_lobby')
# menu widgets whose text is set by code, sizes measured on real captures (B20.7 menu flights, 1024 x 768 = 960 x 720 x 1.0667; tools/loc/real_sheets.py)
PLAQUE = 285            # title plaque (fe_frame_title title_Text, Viper19): the dark red bar between the wings is 304 px of 1024
ROW_HL = 469            # list rows (ViperTitle main / single player, Viper19 options): the highlight sizes itself to the widest row + ~17 px;
ROW_PAD = 17            #   it must stay within the span of the plaque's wings (500 px of 1024)
OPT_LABEL = 272         # game options: label column (Arial16) up to the left arrow (262..552 of 1024)
OPT_VALUE = 159         # game options: value between the arrows (575..745 of 1024)
BUTTON = 170            # bottom buttons (Viper19 drawn at ~0.85 width, frame = label + ~12 px): neighbours are 163 px apart; or the English width
PLAQUE_KEYS = ('FE.main_menu', 'FE.ijn_campaign', 'FE.usn_campaign', 'FE.main_ijn_campaign', 'FE.main_usn_campaign', 'FE.unitlib_title', 'FE.taclib_title')
BUTTON_KEYS = ('globals.select', 'globals.back', 'globals.accept', 'globals.cancel', 'globals.default', 'globals.exitgame', 'globals.confirm',
               'globals.continue', 'globals.ok', 'globals.yes', 'globals.no', 'globals.save', 'globals.retry', 'globals.quit', 'FE.start', 'FE.settings',
               'FE.opt_apply', 'FE.opt_cancel', 'FE_pc.cs_apply', 'FE_pc.cs_back', 'FE_pc.cs_launch')
OPT_ROWS = ('FE.opt_game', 'FE.opt_audio', 'FE.opt_video', 'FE.opt_controls', 'FE.opt_controllayout', 'FE.opt_clantext', 'FE.opt_downloaded_content')
OPT_VALUES = ('FE.opt_enabled', 'FE.opt_disabled', 'FE.opt_game_metric', 'FE.opt_game_imperial', 'FE.opt_pe_none', 'FE.opt_englishauthentic')
SKIP = {'FE.opt_russian'}                                                  # name of a language the mod does not ship, in its own letters


def data(name):
    return os.path.join(REPO, 'data', 'loc', name)


def lang_names():
    return {'FE.opt_' + lanfile: name for code, lanfile, name in LANGS}


def thai_breaks(text, english):
    """the translator's '|' between words -> U+200B; a '|' the English text has itself stays (at the end)"""
    # Direct score labels have a separator before their counter, sometimes supplied separately.
    if '| ' in english and text.count('|') == english.count('|'):
        return text
    keep = len(english) - len(english.rstrip('|'))
    body = text[:len(text) - keep] if keep and text.endswith('|' * keep) else text
    tail = text[len(body):]
    if ' | ' in english:                                                   # a separator of the English text (usn10.score03)
        return ' | '.join(part.replace('|', '\u200b') for part in body.split(' | ')) + tail
    return body.replace('|', '\u200b') + tail


EXTRA_ROWS = []   # B20.10: <stage>/*_loc_rows/ folders of other stage layers (newmis: newmis_loc_rows/<code>.tsv, id + text): set by build() / run_checks()


def set_extra_rows(stage):
    """the translations other layers hand to this one (B20.10, newmis runs before layer 22): every <stage>/<name>_loc_rows folder"""
    EXTRA_ROWS[:] = sorted(os.path.join(stage, d) for d in os.listdir(stage) if d.endswith('_loc_rows') and os.path.isdir(os.path.join(stage, d)))


def extra_rows(code):
    """[(id, text)] of the other layers' rows for a language (their English is the stage's: the layer wrote both)"""
    out = []
    for d in EXTRA_ROWS:
        p = os.path.join(d, code + '.tsv')
        if os.path.exists(p):
            out += [(r['id'], r['text']) for r in lan.read_tsv(p) if r.get('text')]
    return out


def texts_of(code, en, stale=None):
    """{id: final text} of a language (only the translated ids that English has, plus the language names); a row made from other English
    (src != the stage's English) is left out and listed in stale. B20.10: + the rows other layers hand over (extra_rows) for ids data/loc lacks"""
    out = {}
    for r in lan.read_tsv(data(code + '.tsv')):
        if r['id'] not in en:
            continue
        if r.get('src') != strings.src_hash(en[r['id']]):
            if stale is not None:
                stale.append(r['id'])
            continue
        t = unicodedata.normalize('NFC', r['text'])
        if t == en[r['id']] or r['id'] in SKIP:                            # same as English: the fallback shows it anyway
            continue
        if code == 'th':
            t = thai_breaks(t, en[r['id']])
        out[r['id']] = t
    for i, t in extra_rows(code):
        if i not in en or i in out or i in SKIP:
            continue
        t = unicodedata.normalize('NFC', t)
        if stale is not None and i in stale:
            stale.remove(i)                                                # the other layer changed this English and translated it again
        if t == en[i]:
            continue
        out[i] = thai_breaks(t, en[i]) if code == 'th' else t
    for i, t in ship_labels(code).items():
        out.setdefault(i, t)
    out.update(lang_names())
    return out


def ship_labels(code):
    """{L.<hash of the name>: its text}: scenes and scripts write GuiName "Ise", "Cargo1" as literals, the HUD looks them up like every other text.
    data/loc/shipnames.tsv: Japanese warships in kanji (ja, zh-TW); data/loc/labels.tsv: names that are words (Airfield, Transport), en = better English"""
    out = {strings.literal_id(r['name']): r[code] for r in lan.read_tsv(data('shipnames.tsv')) if r.get(code)}
    out.update({strings.literal_id(r['name']): thai_breaks(r[code], r['name']) if code == 'th' else r[code] for r in lan.read_tsv(data('labels.tsv')) if r.get(code)})
    return out


def english(src_overlay):
    """{id: English text} of the stage (englishauthentic.lan of the stage or the game) + the mod's literal texts"""
    rows = strings.build(src_overlay)
    return {r['id']: r['en'] for r in rows}, rows


def write(path, data_):
    os.makedirs(os.path.dirname(path), exist_ok=True)
    with open(path, 'wb') as f:
        f.write(data_)


# ---------------------------------------------------------------- build
def build(src, out, samples=False):
    if os.path.abspath(src) == os.path.abspath(out):
        raise SystemExit('--out must be a new folder, not the source stage')
    if os.path.exists(out):
        shutil.rmtree(out)
    print('copy %s -> %s' % (src, out))
    shutil.copytree(src, out)
    ov = os.path.join(out, 'overlay')
    set_extra_rows(src)
    en, rows = english(os.path.join(src, 'overlay'))
    polish = {r['id']: r['en'] for r in lan.read_tsv(data('en_polish.tsv')) if r['id'] in en}
    for i, t in strings.added_keys().items():                              # keys of scripts that no text file has
        if i in en:
            polish.setdefault(i, t)
    lan0 = [(i, t) for i, t in polish.items()] + sorted((i, t) for i, t in ship_labels('en').items() if i not in polish) + sorted(lang_names().items())
    write(os.path.join(ov, 'lockit', 'englishauthentic.lan0'), lan.lan_bytes(lan0))
    write(os.path.join(ov, 'lockit', 'englishauthentic.lan0x'), b'')       # X1: the companion (empty)
    game_fonts = os.path.join(src, 'overlay', 'fonts') if os.path.exists(os.path.join(src, 'overlay', 'fonts', 'arial18.dat')) else os.path.join(GAME, 'fonts')
    report = []
    new_files = ['lockit/englishauthentic.lan0', 'lockit/englishauthentic.lan0x']
    all_names = ''.join(lang_names().values())
    for code, lanfile, name in LANGS:
        stale = []
        texts = texts_of(code, en, stale)
        if stale:
            print('  %s: %d stale translations left out (English shows): %s' % (code, len(stale), ' '.join(stale[:6])))
        lan.write_tsv(os.path.join(out, 'loc_report', 'stale_%s.tsv' % code), ['id', 'en'], [{'id': i, 'en': en[i]} for i in stale])
        table = None
        if code == 'th':
            table = fonts.thai_table(texts.values())
            texts = {i: fonts.thai_encode(t, table) for i, t in texts.items()}
        write(os.path.join(ov, 'lockit', lanfile + '.lan'), lan.lan_bytes(sorted(texts.items())))
        lng = 'lanfile %s\r\nlockit_id FE.opt_%s\r\nvoice_dir authentic\r\nfontpath %s\\' % (lanfile, lanfile, lanfile)
        write(os.path.join(ov, 'lockit', lanfile + '.lng'), lng.encode('ascii'))
        write(os.path.join(ov, 'lockit', lanfile + '.lanx'), b'')          # the companion the game's parser opens (empty, as englishauthentic.lanx)
        new_files += ['lockit/%s.lan' % lanfile, 'lockit/%s.lanx' % lanfile, 'lockit/%s.lng' % lanfile]
        chars = set(''.join(texts.values())) | set(all_names)
        chars |= {chr(layout.upper_latin(ord(c))) for c in chars}
        for fname in FONT_FILES:
            dat, tga, rep = fonts.build(code, fname, game_fonts, chars, table)
            write(os.path.join(ov, 'fonts', lanfile, fname + '.dat'), dat)
            write(os.path.join(ov, 'fonts', lanfile, fname + '.tga'), tga)
            new_files += ['fonts/%s/%s.dat' % (lanfile, fname), 'fonts/%s/%s.tga' % (lanfile, fname)]
            report.append(rep)
        write(os.path.join(ov, 'fonts', lanfile, 'OFL.txt'), open(data('OFL.txt'), 'rb').read())   # the fonts' licence goes with them
        new_files.append('fonts/%s/OFL.txt' % lanfile)
        if table:
            lan.write_tsv(os.path.join(out, 'loc_report', 'thai_clusters.tsv'), ['code', 'cluster'],
                          [{'code': '%04X' % c, 'cluster': k} for k, c in sorted(table.items(), key=lambda kv: kv[1])])
    new_files += write_fallback(ov)                                       # R1: <lanfile>.lan0, the English fallback the start path needs
    # English fonts: the game's + the language names
    replaced = []
    for fname in FONT_FILES:
        dat, tga, rep = fonts.build('en', fname, game_fonts, set(all_names) | {chr(layout.upper_latin(ord(c))) for c in all_names}, None, width=512)
        for ext, b in (('.dat', dat), ('.tga', tga)):
            rel = 'fonts/%s%s' % (fname, ext)
            before = os.path.join(out, 'before', rel)
            if not os.path.exists(before) and not os.path.exists(os.path.join(src, 'overlay', rel)):
                os.makedirs(os.path.dirname(before), exist_ok=True)
                shutil.copy2(os.path.join(GAME, rel), before)
            write(os.path.join(ov, rel), b)
            replaced.append(rel)
        report.append(rep)
    # files.tsv
    with open(os.path.join(out, 'files.tsv'), encoding='utf-8') as f:
        lines = [l for l in f.read().split('\n') if l]
    have = {l.split('\t')[0]: n for n, l in enumerate(lines)}
    for rel, repl in [(r, False) for r in new_files] + [(r, True) for r in replaced]:
        if rel in have:
            c = lines[have[rel]].split('\t')
            c[1] = c[1] + '+' + LAYER
            lines[have[rel]] = '\t'.join(c)
        else:
            lines.append('%s\t%s\t%s' % (rel, LAYER, repl))
    with open(os.path.join(out, 'files.tsv'), 'w', encoding='utf-8', newline='\n') as f:
        f.write('\n'.join(lines) + '\n')
    lan.write_tsv(os.path.join(out, 'loc_report', 'atlases.tsv'), ['lang', 'font', 'size', 'added', 'missing', 'clipped'],
                  [dict(r, size='%dx%d' % r['size'], missing=' '.join('%04X' % c for c in r['missing']),
                        clipped=' '.join('%04X' % c for c in r['clipped'])) for r in report])
    for r in report:
        print('  atlas %-5s %-8s %4dx%-4d +%d glyphs%s' % (r['lang'], r['font'], r['size'][0], r['size'][1], r['added'],
                                                       ', missing %s' % ' '.join('%04X' % c for c in r['missing']) if r['missing'] else ''))
    if samples:
        import samples as S
        S.render_all(out)


# ---------------------------------------------------------------- checks
def read_stage(out):
    ov = os.path.join(out, 'overlay')
    st = {'ov': ov}
    st['en_lan'] = {i: t for i, (t, rel) in strings.english_records(ov).items()}      # .lan, then the other layers' .lan1 ..
    st['lan0'] = dict(lan.read_lan(os.path.join(ov, 'lockit', 'englishauthentic.lan0')))
    st['langs'] = {}
    for code, lanfile, name in LANGS:
        st['langs'][code] = dict(lan.read_lan(os.path.join(ov, 'lockit', lanfile + '.lan')))
    return st


def font_of(ov, lanfile, fname, scale=1.0, upper=False):
    base = os.path.join(ov, 'fonts', lanfile) if lanfile else os.path.join(ov, 'fonts')
    return layout.Font(os.path.join(base, fname + '.dat'), None, scale, upper)


def check_glyphs(st, plant=None):
    bad = []
    for code, lanfile, name in LANGS:
        texts = ''.join(st['langs'][code].values()) + ''.join(st['lan0'].values())
        for fname, upper in (('arial18', False), ('viper19', True)):
            f = font_of(st['ov'], lanfile, fname, 1.0, upper)
            if plant == 'drop_glyph' and code == 'ja' and fname == 'arial18':
                f.g.pop(ord('艦'), None)
            miss = f.missing_codes(texts)
            if miss:
                bad.append('G1 %s %s: %d codes missing: %s' % (code, fname, len(miss), ' '.join('%04X' % c for c in miss[:12])))
    for r in lan.read_tsv(os.path.join(st['out'], 'loc_report', 'atlases.tsv')):   # glyphs cut by the cell even 3 px smaller
        if r['clipped'] or (plant == 'cut_glyph' and r['lang'] == 'vi' and r['font'] == 'arial18'):
            bad.append('G1 %s %s: glyphs cut by the cell: %s' % (r['lang'], r['font'], r['clipped'] or 'planted'))
    for fname, upper in (('arial18', False), ('viper19', True)):            # English fonts: the language names
        f = font_of(st['ov'], None, fname, 1.0, upper)
        miss = f.missing_codes(''.join(lang_names().values()))
        if miss:
            bad.append('G1 en %s: language names lack %s' % (fname, ' '.join('%04X' % c for c in miss)))
    return bad


def check_style(st, plant=None):
    """S1: the new glyphs of every language atlas have the game's stroke width and body height (+-15 %, style.py)"""
    import style
    bad = []
    for code, lanfile, name in LANGS:
        for fname in ('arial18', 'viper19'):
            base = os.path.join(st['ov'], 'fonts', lanfile, fname)
            if plant == 'thin_font' and code == 'ja' and fname == 'arial18':     # the same atlas drawn at weight 100
                fonts.WEIGHT_PLANT = 100
                try:
                    chars = ''.join(chr(c) for cs in style.probe_codes(code, fname).values() for c in cs)
                    dat, tga, rep = fonts.build(code, fname, os.path.join(GAME, 'fonts'), chars)
                finally:
                    fonts.WEIGHT_PLANT = None
            else:
                dat, tga = base + '.dat', base + '.tga'
            bad += style.check(code, fname, dat, tga)
    return bad


def menu_widget_texts(en_text):
    """[(kind, key, font, limit)] of the menu widgets measured on the real captures"""
    out = []
    for k in en_text:
        if k in PLAQUE_KEYS or (k.endswith('_title') and k.startswith(('FE.main_', 'FE.taclib_'))) or k.startswith('FE.opt_title_'):
            out.append(('plaque', k, 'Viper19', PLAQUE))
        elif k.startswith('FE.main_') and not k.endswith(MAIN_NOT_ROWS):
            out.append(('row', k, 'ViperTitle', ROW_HL - ROW_PAD))
        elif k in OPT_ROWS:
            out.append(('row', k, 'Viper19', ROW_HL - ROW_PAD))
        elif k in BUTTON_KEYS:
            out.append(('button', k, 'Viper19', BUTTON))
        elif k in OPT_VALUES or k.startswith('FE.opt_bsp_'):
            out.append(('option value', k, 'Arial16', OPT_VALUE))
        elif k.startswith(('FE.opt_game_', 'FE.opt_vid_', 'FE.opt_av_', 'FE.opt_aud_')) and not k.endswith('_help') and len(en_text[k]) < 40:
            out.append(('option label', k, 'Arial16', OPT_LABEL))
    return out


MENU_PLANTS = {'long_title': 'plaque', 'long_row': 'row', 'long_button': 'button', 'long_option': 'option label'}


def check_menu_widgets(code, lanfile, texts, en_text, F, plant=None):
    """W1 for the menu widgets of the real captures: title plaque, list rows (their highlight), bottom buttons, game options rows"""
    bad = []
    planted = None
    for kind, k, fn, limit in menu_widget_texts(en_text):
        if k not in texts:
            continue
        t = texts[k]
        if plant in MENU_PLANTS and MENU_PLANTS[plant] == kind and code == 'vi' and planted is None:
            t = ' '.join([t] * 6)
            planted = k
        fe, fl = F(None, fn), F(lanfile, fn)
        we, wl = fe.width(en_text[k]), fl.width(t)
        lim = max(limit, we)
        if wl > lim + 1:
            bad.append('W1 %s %s %s: %d px > %d px (%s, English %d px)' % (code, kind, k, wl, lim, fn, we))
    return bad


def check_widths(st, out, plant=None):
    bad, review = [], {}
    widgets = layout.text_widgets(os.path.join(GAME, 'interface'))
    ovi = os.path.join(st['ov'], 'interface')
    if os.path.isdir(ovi):
        seen = {(w[0], w[1]) for w in widgets}
        widgets = [w for w in layout.text_widgets(ovi)] + [w for w in widgets if not os.path.exists(os.path.join(ovi, w[0]))]
    fonts_ = {}
    def F(lanfile, fn):
        if (lanfile, fn) not in fonts_:
            file, scale, upper = layout.FONTS[fn]
            fonts_[(lanfile, fn)] = font_of(st['ov'], lanfile, file, scale, upper)
        return fonts_[(lanfile, fn)]
    en_text = dict(st['en_lan']); en_text.update(st['lan0'])
    for code, lanfile, name in LANGS:
        texts = dict(st['langs'][code])
        if plant == 'long_text' and code == 'vi':                          # a single-line box whose English fits: its text repeated past the box
            for w in widgets:
                if w[2] in texts and w[2] in en_text and not w[6] and F(None, w[3]).width(en_text[w[2]]) <= w[4]:
                    texts[w[2]] = ' '.join([texts[w[2]]] * (int(w[4] // max(1, F(lanfile, w[3]).width(texts[w[2]]))) + 2))
                    break
        for file, wname, key, fn, room, height, multi in widgets:
            if key not in texts or key not in en_text:
                continue
            fe, fl = F(None, fn), F(lanfile, fn)
            if not multi:
                we, wl = fe.width(en_text[key]), fl.width(texts[key])
                if wl > room + 1 and we <= room + 1:
                    bad.append('W1 %s %s:%s %s: %d px > box %d px (English %d px)' % (code, file, wname, key, wl, room, we))
            else:
                step = (1 - 0.15) * fe.height
                ne, nl = len(layout.lines(fe, en_text[key], room)), len(layout.lines(fl, texts[key], room))
                if (nl - 1) * step + fl.height > height + 1 and (ne - 1) * step + fe.height <= height + 1:
                    bad.append('W1 %s %s:%s %s: %d lines do not fit %d px' % (code, file, wname, key, nl, height))
        # boxes made by code: the main menu rows (fe_main_listbox / _common MenuItem_Text: Viper19 in 0.2475 x 960 px)
        fe, fl = F(None, 'Viper19'), F(lanfile, 'Viper19')
        rows_ = [i for i in en_text if i.startswith('FE.main_') and not i.endswith(MAIN_NOT_ROWS)]
        limit = max([MAIN_ROW] + [fe.width(en_text[i]) for i in rows_])     # English itself reaches 253 px ("Naval Academy Tutorials")
        for i in rows_:
            if i in texts and fl.width(texts[i]) > limit + 1:
                bad.append('W1 %s main menu row %s: %d px > %d px' % (code, i, fl.width(texts[i]), limit))
        bad += check_menu_widgets(code, lanfile, texts, en_text, F, plant)
        # review list (no failure): single-line menu / HUD texts much wider than English (their box is set by code)
        rows = []
        fe, fl = F(None, 'Arial18'), F(lanfile, 'Arial18')
        for i, t in texts.items():
            if i not in en_text or '##' in en_text[i] or len(en_text[i]) > 60:
                continue
            we, wl = fe.width(en_text[i]), fl.width(t)
            if wl > max(we * 1.35, we + 30):
                rows.append({'id': i, 'en_px': we, 'px': wl, 'en': en_text[i], 'text': t})
        review[code] = rows
        lan.write_tsv(os.path.join(out, 'loc_report', 'width_review_%s.tsv' % code), ['id', 'en_px', 'px', 'en', 'text'],
                      sorted(rows, key=lambda r: r['en_px'] - r['px']))
    return bad, review, len(widgets)


def check_fallback(st, out, plant=None):
    """F1: the game's order: English .lan, .lan0, then the language; every English key must show a text, translated where we have one"""
    bad, missing = [], {}
    en_ids = set(st['en_lan']) | {i for i in st['lan0'] if i.startswith('L.') or i in strings.added_keys()}
    for code, lanfile, name in LANGS:
        table = {} if plant == 'no_english' else dict(st['en_lan'])
        if plant != 'no_english':
            table.update(st['lan0'])
        table.update(st['langs'][code])
        raw = [i for i in st['en_lan'] if i not in table]
        if raw:
            bad.append('F1 %s: %d keys would show as keys (no English fallback), e.g. %s' % (code, len(raw), raw[:3]))
        own = st['langs'][code]
        miss = sorted(i for i in st['en_lan'] if i not in own)
        missing[code] = miss
    return bad, missing


def check_marks(st, plant=None):
    bad = []
    fonts.STACK.clear()
    fonts.STACK_PLANT = plant == 'stack_off'
    th = st['langs']['th']
    clusters = set()
    for t in th.values():
        for ch in t:
            if fonts.PUA0 <= ord(ch) <= 0xF8FF:
                clusters.add(ch)
    import csv
    tab = {}
    p = os.path.join(st['out'], 'loc_report', 'thai_clusters.tsv')
    for r in lan.read_tsv(p):
        tab[chr(int(r['code'], 16))] = r['cluster']
    for fname in FONT_FILES:
        for ch in clusters:
            fonts.glyph_alpha('th', fname, ch, {ord(ch): tab[ch]})
    over = {k: v for k, v in fonts.STACK.items() if v > 2}
    fonts.STACK_PLANT = False
    if over:
        bad.append('T1 th: %d clusters with a mark on other ink / cut, e.g. %s' % (len(over), ' '.join(sorted(over)[:8])))
    vi = st['langs']['vi']
    texts = dict(vi)
    if plant == 'decomposed':
        k = next(iter(texts))
        texts[k] = unicodedata.normalize('NFD', 'Tiếng Việt ' + texts[k])
    comb = [i for i, t in texts.items() if any(0x300 <= ord(c) <= 0x36F for c in t)]
    if comb:
        bad.append('V1 vi: %d texts with combining marks (not precomposed), e.g. %s' % (len(comb), comb[:3]))
    return bad


def check_files(st, plant=None):
    bad = []
    en_ids = set(st['en_lan']) | set(lang_names()) | {i for i in strings.added_keys() if i in st['lan0']}     # keys the game never had stand in lan0
    lit = {i for i in st['lan0'] if i.startswith('L.')}
    for code, lanfile, name in LANGS:
        ids = set(st['langs'][code])
        if plant == 'bad_id' and code == 'zh-TW':
            ids.add('FE.no_such_key')
        odd = sorted(i for i in ids if i not in en_ids and not i.startswith('L.'))
        if odd:
            bad.append('L1 %s: ids English does not have: %s' % (code, odd[:5]))
        for i, t in st['langs'][code].items():
            if '\x00' in t:
                bad.append('L1 %s %s: NUL' % (code, i))
        lng = open(os.path.join(st['ov'], 'lockit', lanfile + '.lng'), encoding='ascii').read().split()
        lid = lng[lng.index('lockit_id') + 1].split('.', 1)
        if '.'.join(lid) not in st['lan0'] or '.'.join(lid) not in st['langs'][code]:
            bad.append('L1 %s: lockit_id %s has no text' % (code, '.'.join(lid)))
        if lng[lng.index('lanfile') + 1] != lanfile:
            bad.append('L1 %s: lanfile' % code)
    return bad


def companion_problems(ov, plant=None):
    """X1: the lockit tables of overlay ov (+ the game folder) whose companion <file>x is missing"""
    gone = {'lockit/bsp_vi.lanx'} if plant == 'no_companion' else set()      # the plant: the overlay without bsp_vi.lanx
    def there(rel):
        if rel in gone:
            return False
        return os.path.isfile(os.path.join(ov, rel)) or (os.path.isfile(os.path.join(GAME, rel)) and not os.path.exists(os.path.join(ov, rel + '.g64deleted')))
    lk = os.path.join(ov, 'lockit')
    names = {'englishauthentic'}
    for f in (os.listdir(lk) if os.path.isdir(lk) else []):
        if f.lower().endswith('.lng'):
            w = open(os.path.join(lk, f), encoding='latin-1').read().split()
            if 'lanfile' in w and w.index('lanfile') + 1 < len(w):
                names.add(w[w.index('lanfile') + 1])
    bad = []
    for n in sorted(names):
        for t in ['%s.lan' % n] + ['%s.lan%d' % (n, k) for k in range(99)]:
            if not there('lockit/' + t):
                if t == '%s.lan' % n:
                    bad.append('X1 lockit/%s: missing (a .lng names it)' % t)
                break                                                        # the first missing number ends the tables, as in the game
            if not there('lockit/' + t + 'x'):
                bad.append('X1 lockit/%s: no companion lockit/%sx (an empty file; the game opens it and a missing one is fatal)' % (t, t))
    return bad


def lockit_file(ov, rel, override=None):
    """bytes of lockit file rel as the game finds it: the overlay, else the game folder (unless the overlay deletes it); None = not there.
    override {rel: bytes or None} replaces what is on disk (the plants)"""
    if override and rel in override:
        return override[rel]
    p = os.path.join(ov, rel)
    if os.path.isfile(p):
        return open(p, 'rb').read()
    g = os.path.join(GAME, rel)
    if os.path.isfile(g) and not os.path.exists(p + '.g64deleted'):
        return open(g, 'rb').read()
    return None


def lockit_tables(ov, lanfile, override=None):
    """[(rel, records)] the game reads for one table name, in its order: <lanfile>.lan, then .lan0 .. .lan98 (the first missing number ends it)"""
    out = []
    for n in [''] + [str(k) for k in range(99)]:
        rel = 'lockit/%s.lan%s' % (lanfile, n)
        raw = lockit_file(ov, rel, override)
        if raw is None:
            if n == '':
                continue                                                     # no main file: the numbered ones are still asked for
            break
        out.append((rel, lan.read_lan(raw)))
    return out


def table_of(files):
    t = {}
    for rel, recs in files:
        t.update(recs)                                                       # a later record overwrites a key, as in the game
    return t


def english_table(ov, override=None):
    """{id: text} the game holds after reading English: englishauthentic.lan, .lan0, .lan1 .. (overlay over the game)"""
    return table_of(lockit_tables(ov, 'englishauthentic', override))


def fallback_rows(ov, lanfile, override=None):
    """[(id, English text)] for lockit/<lanfile>.lan0: every English key that <lanfile>.lan does not translate"""
    own = lockit_file(ov, 'lockit/%s.lan' % lanfile, override)
    have = set(dict(lan.read_lan(own))) if own is not None else set()
    return sorted((i, t) for i, t in english_table(ov, override).items() if i not in have)


def write_fallback(ov, to=None):
    """writes lockit/<lanfile>.lan0 (+ empty .lan0x) of every language of LANGS from overlay ov into overlay to (default ov); returns the rels"""
    to = to or ov
    rels = []
    for code, lanfile, name in LANGS:
        rows = fallback_rows(ov, lanfile)
        write(os.path.join(to, 'lockit', lanfile + '.lan0'), lan.lan_bytes(rows))
        write(os.path.join(to, 'lockit', lanfile + '.lan0x'), b'')
        rels += ['lockit/%s.lan0' % lanfile, 'lockit/%s.lan0x' % lanfile]
        print('  fallback %-10s %5d English keys it does not translate -> lockit/%s.lan0' % (lanfile, len(rows), lanfile))
    return rels


def resolve_problems(ov, plant=None):
    """R1: the tables of the game's two load paths, simulated from the files of overlay ov (+ the game folder):
    start = Localization_ReloadTables (AA06D0): <lanfile>.lan + numbered files only; menu = Localization_SetLanguage: English tables first.
    Every English key must resolve on both paths; a key <lanfile>.lan does not translate must show the English text exactly; same tables."""
    override = {}
    if plant == 'no_fallback':                                               # the B20.8 data: no bsp_vi.lan0
        override['lockit/bsp_vi.lan0'] = None
    elif plant == 'drop_section':                                            # the fallback of Japanese without the section globals
        raw = lockit_file(ov, 'lockit/bsp_ja.lan0')
        override['lockit/bsp_ja.lan0'] = lan.lan_bytes([r for r in lan.read_lan(raw or b'') if not r[0].startswith('globals.')])
    elif plant == 'main_file_only':                                         # a loader that reads <lanfile>.lan but not its numbered files
        for code, lanfile, name in LANGS:
            override.update({'lockit/%s.lan%d' % (lanfile, k): None for k in range(99)})
    en = english_table(ov)
    bad = []
    for code, lanfile, name in LANGS:
        own_raw = lockit_file(ov, 'lockit/%s.lan' % lanfile, override)
        if own_raw is None:
            bad.append('R1 %s: no lockit/%s.lan' % (code, lanfile))
            continue
        own = dict(lan.read_lan(own_raw))
        start = table_of(lockit_tables(ov, lanfile, override))
        menu = dict(en)
        menu.update(start)
        for path, table in (('start', start), ('menu', menu)):
            raw = sorted(i for i in en if i not in table)
            if raw:
                bad.append('R1 %s %s: %d English keys show as keys, e.g. %s' % (code, path, len(raw), raw[:3]))
            old = sorted(i for i in en if i in table and i not in own and table[i] != en[i])
            if old:
                bad.append('R1 %s %s: %d untranslated keys show other text than the game\'s English, e.g. %s' % (code, path, len(old), old[:3]))
        diff = sorted(i for i in set(start) | set(menu) if start.get(i) != menu.get(i))
        if diff:
            bad.append('R1 %s: start and menu change give other texts for %d keys, e.g. %s' % (code, len(diff), diff[:3]))
    return bad


def check_resolve(ov, plants=False):
    bad = resolve_problems(ov)
    for b in bad:
        print('FAIL', b)
    if not bad:
        print('R1 OK: every English key (%d) resolves in every language on both load paths of %s' % (len(english_table(ov)), ov))
    caught = True
    if plants:
        for p in ('no_fallback', 'drop_section', 'main_file_only'):
            new = [b for b in resolve_problems(ov, p) if b not in bad]
            print('  plant %-21s %s' % (p, ('caught: ' + new[0]) if new else 'NOT CAUGHT'))
            caught &= bool(new)
    return not bad and caught


def check_companions(ov, plants=False):
    bad = companion_problems(ov)
    for b in bad:
        print('FAIL', b)
    if not bad:
        print('X1 OK: every lockit table of %s has its companion' % ov)
    caught = True
    if plants:
        new = [b for b in companion_problems(ov, 'no_companion') if b not in bad]
        print('  plant no_companion %s' % (('caught: ' + new[0]) if new else 'NOT CAUGHT'))
        caught = bool(new)
    return not bad and caught


def layer_rewrites(out, en_rows):
    """ids whose English other stage layers rewrote: keys of englishauthentic.lan1 .. and the L. ids of the new texts of layer 20"""
    ids = {i for i, r in en_rows.items() if r['source'] != strings.ENGLISH and r['source'].startswith(strings.ENGLISH)}
    for r in lan.read_tsv(os.path.join(out, 'objectives_text_changes.tsv')):
        t = r.get('new', '')
        if t and not strings.KEY.match(t):
            ids.add(strings.literal_id(t))
    return {i for i in ids if i in en_rows}


def check_fresh(out, en_rows, plant=None):
    """E1: no stale translation (made from other English); every key the other layers rewrote has a fresh translation in every language"""
    bad = []
    en = {i: r['en'] for i, r in en_rows.items()}
    rewritten = layer_rewrites(out, en_rows)
    if plant == 'english_changed':                                         # one English key changed after it was translated
        k = sorted(i for i in rewritten if not i.startswith('L.'))[0]
        en[k] = en[k] + ' Now.'
    for code, lanfile, name in LANGS:
        stale = []
        texts = texts_of(code, en, stale)
        if plant == 'layer20_untranslated' and code == 'th':
            texts.pop(sorted(i for i in rewritten if i in texts)[0], None)
        if stale:
            bad.append('E1 %s: %d translations of English that has changed since, e.g. %s' % (code, len(stale), stale[:4]))
        miss = sorted(i for i in rewritten if i not in texts)
        if miss:
            bad.append('E1 %s: %d of %d texts other layers rewrote have no fresh translation, e.g. %s' % (code, len(miss), len(rewritten), miss[:4]))
    return bad, rewritten


def check_coverage(en, tables, effective, plant=None):
    """C1 checks actual language records before English fallback, including hashed Lua literals."""
    allowed = {(code, r['id'], r['en']) for r in lan.read_tsv(data('english_allow.tsv'))
               for code in r['langs'].split(',')}
    bad = []
    for code, _, _ in LANGS:
        own = tables[code]
        if plant == 'english_copy' and code == 'vi':
            own = own.copy()
            own['FE.briefing'] = en['FE.briefing']
        missing = []
        for key, source in en.items():
            text = own.get(key)
            english = effective.get(key, source)
            if text and text not in (source, english):
                continue
            if (code, key, english) not in allowed:
                missing.append(key)
        if missing:
            bad.append('C1 %s: %d missing or English texts, e.g. %s' % (code, len(missing), missing[:6]))
    return bad


def check_sources(stage, plants=False):
    """Check the inputs of the next build without rendering fonts or modifying the stage."""
    set_extra_rows(stage)
    ov = os.path.join(stage, 'overlay')
    en, rows = english(ov)
    by_id = {r['id']: r for r in rows}
    bad, rewritten = check_fresh(stage, by_id)
    tables = {code: texts_of(code, en) for code, _, _ in LANGS}
    effective = english_table(ov)
    bad += check_coverage(en, tables, effective)
    bad += strings.place_problems(en, tables) + strings.composed_problems(ov)
    if plants:
        for name in ('english_changed', 'layer20_untranslated', 'english_copy', 'other_place'):
            errors = (check_coverage(en, tables, effective, name) if name == 'english_copy'
                      else strings.place_problems(en, tables, name) if name == 'other_place'
                      else check_fresh(stage, by_id, name)[0])
            caught = any(error not in bad for error in errors)
            print('  plant %s: %s' % (name, 'caught' if caught else 'NOT CAUGHT'))
            if not caught:
                bad.append(name)
    for error in bad:
        print('FAIL', error)
    if not bad:
        print('E1 C1 P1 H1 OK: %d keys, %d rewritten, %d languages' % (len(en), len(rewritten), len(tables)))
    return not bad


def run_checks(out, plants=False):
    set_extra_rows(out)
    st = read_stage(out)
    st['out'] = out
    bad = []
    bad += check_glyphs(st)
    wbad, review, nw = check_widths(st, out)
    bad += wbad
    fbad, missing = check_fallback(st, out)
    bad += fbad
    bad += check_marks(st)
    bad += check_files(st)
    bad += check_style(st)
    bad += companion_problems(st['ov'])
    bad += resolve_problems(st['ov'])
    en_rows = {r['id']: r for r in strings.build(st['ov'])}
    ebad, rewritten = check_fresh(out, en_rows)
    bad += ebad
    source = {i: r['en'] for i, r in en_rows.items()}
    effective = english_table(st['ov'])
    bad += check_coverage(source, st['langs'], effective)
    sources = {code: texts_of(code, source) for code, _, _ in LANGS}         # as translated: st['langs'] has the Thai codes of the atlas
    bad += strings.place_problems(source, sources) + strings.composed_problems(st['ov'])
    print('checks: %d texts rewritten by other layers (E1)' % len(rewritten))
    for code, ids in missing.items():
        lan.write_tsv(os.path.join(out, 'loc_report', 'missing_%s.tsv' % code), ['id', 'context', 'tier'],
                      [{'id': i, 'context': en_rows.get(i, {}).get('context', ''), 'tier': en_rows.get(i, {}).get('tier', '')} for i in ids])
    print('checks: %d interface text widgets measured' % nw)
    for code, lanfile, name in LANGS:
        n = len(st['langs'][code])
        t1 = sum(1 for i in missing[code] if str(en_rows.get(i, {}).get('tier')) == '1')
        print('  %-5s %5d texts, %5d keys fall back to English (%d of tier 1), %d width review rows' % (code, n, len(missing[code]), t1, len(review[code])))
    for b in bad:
        print('FAIL', b)
    if not bad:
        print('checks OK (G1 W1 F1 R1 T1 V1 E1 C1 L1 S1 X1 P1 H1)')
    caught = True
    if plants:
        tests = [('drop_glyph', lambda: check_glyphs(st, 'drop_glyph')), ('cut_glyph', lambda: check_glyphs(st, 'cut_glyph')), ('long_text', lambda: check_widths(st, out, 'long_text')[0]),
                 ('no_english', lambda: check_fallback(st, out, 'no_english')[0]), ('stack_off', lambda: check_marks(st, 'stack_off')),
                 ('decomposed', lambda: check_marks(st, 'decomposed')), ('bad_id', lambda: check_files(st, 'bad_id')),
                 ('thin_font', lambda: check_style(st, 'thin_font')), ('no_companion', lambda: companion_problems(st['ov'], 'no_companion')),
                 ('no_fallback', lambda: resolve_problems(st['ov'], 'no_fallback')), ('drop_section', lambda: resolve_problems(st['ov'], 'drop_section')),
                 ('main_file_only', lambda: resolve_problems(st['ov'], 'main_file_only')),
                 ('other_place', lambda: strings.place_problems(source, sources, 'other_place')),
                 ('english_copy', lambda: check_coverage(source, st['langs'], effective, 'english_copy')),
                 ('english_changed', lambda: check_fresh(out, en_rows, 'english_changed')[0]),
                 ('layer20_untranslated', lambda: check_fresh(out, en_rows, 'layer20_untranslated')[0])] + [
                 (p, (lambda p=p: check_widths(st, out, p)[0])) for p in MENU_PLANTS]
        for name, fn in tests:
            got = fn()
            new = [b for b in got if b not in bad]
            print('  plant %-11s %s' % (name, ('caught: ' + new[0]) if new else 'NOT CAUGHT'))
            caught &= bool(new)
        check_widths(st, out)                                                # the review files of the real data again
    return not bad and caught


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--src', default=r'D:\BSP_work\b208\data_menu')
    ap.add_argument('--out', default=r'D:\BSP_work\b208\data_loc')
    ap.add_argument('--check', action='store_true')
    ap.add_argument('--plant', action='store_true')
    ap.add_argument('--samples', action='store_true')
    ap.add_argument('--coverage', metavar='STAGE', help='E1 and C1 on source translations for this stage, without rendering')
    ap.add_argument('--companions', metavar='OVERLAY', help='only X1 on this overlay (e.g. the final data), exit 1 when a companion is missing')
    ap.add_argument('--resolve', metavar='OVERLAY', help='only R1 on this overlay (e.g. the final data), exit 1 when a key would show as a key')
    ap.add_argument('--fallback', nargs=2, metavar=('OVERLAY', 'TO'), help='write lockit/bsp_<x>.lan0 (+ .lan0x) of OVERLAY into the overlay TO '
                    '(a fix overlay for data built before R1), then R1 on OVERLAY + TO')
    a = ap.parse_args()
    if a.coverage:
        sys.exit(0 if check_sources(a.coverage, a.plant) else 1)
    if a.fallback:
        src, to = a.fallback
        rels = write_fallback(src, to)
        merged = os.path.join(to, '..', '_r1_merged')                     # R1 on the data as the player gets it: OVERLAY, then TO over it
        if os.path.exists(merged):
            shutil.rmtree(merged)
        shutil.copytree(os.path.join(src, 'lockit'), os.path.join(merged, 'lockit'))
        for rel in rels:
            shutil.copy2(os.path.join(to, rel), os.path.join(merged, rel))
        ok = check_resolve(merged, a.plant)
        shutil.rmtree(merged)
        sys.exit(0 if ok else 1)
    if a.resolve:
        sys.exit(0 if check_resolve(a.resolve, a.plant) else 1)
    if a.companions:
        sys.exit(0 if check_companions(a.companions, a.plant) else 1)
    if not a.check:
        build(a.src, a.out)
    ok = run_checks(a.out, a.plant)
    if a.samples:
        import samples, real_sheets
        samples.render_all(a.out)
        if os.path.isdir(real_sheets.FRAMES):                                # real menu captures (outside git)
            real_sheets.render_all(a.out)
            real_sheets.render_content(a.out)
    sys.exit(0 if ok else 1)


if __name__ == '__main__':
    main()
