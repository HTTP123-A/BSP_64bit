# hardcoded_text.py - no text of the player outside the tables of data/loc: the C++ sources, the repo's Lua and the texts loctext_patch.py writes.
#   python -B tools/checks/hardcoded_text.py [--selftest]        exit 0 = clean (--selftest: and every planted fault is caught)
# The scripts of the game are not in the repo: tools/loc/layer.py (E1 C1 P1 H1 G1) looks at them in the stage of a release, with the same functions.
#   H1 a text that reaches a draw call (tools/loc/cpp_shown.py, lua_shown.py) is in strings_en.tsv, or in hardcoded_allow.tsv with its file and a reason
#   H2 a row of strings_en.tsv that comes from a C++ file and still stands there as a literal is seen by the tracer: the stage's tables are built from
#      what the tracer sees, so a text it takes for a name or a path has its translations here and is English in the game all the same
#   C1 such a text has its translation, made from this English, in every language, or a row in english_allow.tsv
#   P1 the translation has the places for values (%1, #Mission.x#) of the English text
#   G1 the fonts the atlases are drawn from have every character of these translations
#   W2 the help of a row of our option pages has no more lines in a language than the page keeps free under its rows (video_layout.h kMaxHelpLines,
#      kWrapChars: a third line stands on the last row). The page counts the lines of the English text (helpLines), so a longer translation is a fault here
# The names of the mod's keys (Controls menu) are written into keyboardsetup.lua by tools/keys/keys_patch.py: its ROWS are read as texts of the player.
#   A1 every row of hardcoded_allow.tsv has a reason, names files (no patterns) and, for a source of the repo, is still needed
import ctypes, os, re, subprocess, sys, unicodedata
if os.name == 'nt': ctypes.windll.kernel32.SetErrorMode(3)
REPO = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))).replace('\\', '/')
sys.path.insert(0, REPO + '/tools/loc')
import cpp_shown, lan, loctext_patch, lua_shown, strings
LANGS = ('ja', 'zh-TW', 'th', 'vi')
NOT_GAME = re.compile(r'/flights/|/linux/|/proto/|/test_')                 # Lua of the test flights and probes: never in a release


def lua_files():
    names = subprocess.run(['git', 'ls-files', '*.lua'], cwd=REPO, capture_output=True, text=True, check=True).stdout.split('\n')
    out = {n: open(REPO + '/' + n, 'rb').read().decode('latin-1') for n in names if n and not NOT_GAME.search('/' + n)}
    for rel, edits in loctext_patch.EDITS.items():                          # what the patch writes into the game's scripts
        out['loctext_patch:' + rel] = '\n'.join('MissionNarrative(%s)' % new for _, new in edits if new.startswith('luaLocText('))
    return out


_kept = {}                                                                 # (file, its text): what it shows; a plant changes one file only


def kept(rel, text, trace):
    if (rel, text) not in _kept:
        _kept[rel, text] = trace({rel: text})
    return _kept[rel, text]


def shown(cpp, lua):
    """[(file, line, text, is it put together)]"""
    out = [(x.file, x.line, x.text, False) for f, t in cpp.items() for x in kept(f, t, lambda one: cpp_shown.shown(REPO, one))]
    for x in (x for f, t in lua.items() for x in kept(f, t, lua_shown.shown)):
        for part in ''.join(v if k == 'text' else strings.VALUE for k, v in x.parts).split('|'):
            out.append((x.file, x.line, part.lstrip('^').replace(strings.VALUE, '%'), strings.VALUE in part))
    return [x for x in out if strings.is_words(x[2])]


KEYS, HELPS, LAYOUT = 'tools/keys/keys_patch.py', 'src/x64/clean/own/menu/options/video_model.h', 'src/x64/clean/own/menu/options/video_layout.h'


def key_rows(source):
    """[(file, line, label, False)] of ROWS in keys_patch.py: ('Fleet merge', 'IC_FLEET_MERGE', 'KC_PGUP', 201)"""
    return [(KEYS, source.count('\n', 0, m.start()) + 1, m.group(1), False) for m in re.finditer(r"^\s*\('([^']+)', 'IC_\w+', 'KC_\w+', \d+\)", source, re.M)]


def option_helps(model):
    """the help of every row of video_model.h: {"rt", kGraphics, kRowChoice, "label", "help", and the other texts of the help line (kHelp..[] = "..")"""
    return [cpp_shown.unescape(h) for h in re.findall(r'^constexpr char kHelp\w+\[\] = "((?:[^"\\]|\\.)*)";', model, re.M) + re.findall(r'^\s*\{"\w+",\s*k(?:Graphics|Realism|Sea),\s*k\w+,\s*"(?:[^"\\]|\\.)*",\s*"((?:[^"\\]|\\.)*)"', model, re.M)]


def help_lines(text, wrap):
    """lines in the help box: helpLines of video_layout.h for every script: a wide character counts two, a mark over a letter none, a line may
    break at a space, at the '|' between Thai words and on both sides of a wide character"""
    pieces = re.findall(r'[^ |\u2E80-\uFFEF]+|[ |\u2E80-\uFFEF]', text); lines, used, gap = 1, 0, 0
    for p in pieces:
        if p in ' |':
            gap = max(gap, int(p == ' '))
            continue
        n = sum(0 if unicodedata.category(c) in ('Mn', 'Me', 'Cf') else 2 if unicodedata.east_asian_width(c) in 'WF' else 1 for c in p)
        if used and used + gap + n > wrap:
            lines, used = lines + 1, n
        else:
            used += (gap if used else 0) + n
        gap = 0
    return lines


class Data:
    def __init__(self):
        d = REPO + '/data/loc/'
        self.keys, self.layout = (open(REPO + '/' + f, encoding='utf-8').read() for f in (KEYS, LAYOUT))
        self.cpp, self.lua = cpp_shown.sources(REPO), lua_files()
        self.allow = strings.hardcoded_allow()
        self.english = {(r['id'], c) for r in lan.read_tsv(d + 'english_allow.tsv') for c in r['langs'].split(',')}
        rows = lan.read_tsv(d + 'strings_en.tsv')
        self.en = {r['id']: r['en'] for r in rows}
        self.from_cpp = [(r['id'], r['en'], r['source']) for r in rows if r['source'].startswith('src/')]
        self.rows = {c: {r['id']: (r['src'], r['text']) for r in lan.read_tsv(d + c + '.tsv')} for c in LANGS}


_glyph = {}


def no_glyph(texts):
    """{language: characters its font lacks}, or None where the fonts are not on this machine"""
    try:
        import fonts
    except ImportError:
        return None
    if not all(os.path.isfile(os.path.join(fonts.FONT_DIR, f)) for f in fonts.FILES.values()):
        return None
    out = {}
    for code, text in texts.items():
        main = fonts.font(code if code in fonts.FILES else 'sans', 18)
        latin = fonts.font('sans', 18)
        for c in set(text) - set('|\n\r\t'):
            if (code, c) not in _glyph:
                _glyph[code, c] = fonts.has_glyph(main, c) or fonts.has_glyph(latin, c)
        out[code] = sorted(c for c in set(text) - set('|\n\r\t') if not _glyph[code, c])
    return out


def check(d):
    bad, used, mine = [], set(), {}
    allowed = {(f, r['text']): r for r in d.allow for f in r['file'].split(';')}
    keys = key_rows(d.keys)
    if len(keys) < 10:
        bad.append('H1 %s: ROWS (the names of the keys) not found, %d rows' % (KEYS, len(keys)))
    for file, line, text, made in shown(d.cpp, d.lua) + keys:
        if (file, text) in allowed:
            used.add((file, text))
            continue
        key = strings.literal_id(text)
        if made:
            bad.append('H1 %s:%d puts a text together that no table can hold: "%s"' % (file, line, text[:80]))
        elif key not in d.en:
            bad.append('H1 %s:%d: "%s" is in no table (tools/loc/strings.py, then the four translations)' % (file, line, text[:80]))
        else:
            mine[key] = '%s:%d "%s"' % (file, line, text[:60])
    bad += ['H2 %s:%d: "%s" has its translations, but the tracer does not see it: the game shows it in English' % (f, n, t[:80]) for f, n, t in not_traced(d)]
    for key, where in mine.items():
        for c in LANGS:
            src, text = d.rows[c].get(key, ('', ''))
            if (key, c) in d.english:
                continue
            if not text or text == d.en[key]:
                bad.append('C1 %s: no translation of %s (%s)' % (c, where, key))
            elif src != strings.src_hash(d.en[key]):
                bad.append('C1 %s: the translation of %s is of another English text (%s)' % (c, where, key))
    texts = {c: {k: d.rows[c][k][1] for k in mine if k in d.rows[c]} for c in LANGS}
    most, wrap = (int(re.search(r'constexpr int %s = (\d+);' % n, d.layout).group(1)) for n in ('kMaxHelpLines', 'kWrapChars'))
    helps = option_helps(d.cpp[HELPS])
    if len(helps) < 30:
        bad.append('W2 %s: the rows of the option pages not found, %d helps' % (HELPS, len(helps)))
    for h in helps:
        for c, t in [('en', h)] + [(c, texts[c].get(strings.literal_id(h), '')) for c in LANGS]:
            t = t.replace('%1', '2560x1440 -> 3840x2160')                   # the only value of a help line: the sizes of the Upscaler row
            if help_lines(t, wrap) > most:
                bad.append('W2 %s: the help "%s" takes %d lines, %d fit under the rows' % (c, h[:60], help_lines(t, wrap), most))
    bad += strings.place_problems(d.en, texts)
    lacks = no_glyph({c: ''.join(t.values()) for c, t in texts.items()})
    for c, chars in (lacks or {}).items():
        if chars:
            bad.append('G1 %s: the font has no glyph for %s' % (c, ' '.join('U+%04X' % ord(x) for x in chars)))
    for r in d.allow:
        if len(r['reason']) < 8 or re.search(r'[*?]', r['file']):
            bad.append('A1 hardcoded_allow.tsv: a reason and exact files, please: "%s"' % r['text'][:60])
        for f in r['file'].split(';'):
            if f.startswith(('src/', 'tools/')) and (f, r['text']) not in used:
                bad.append('A1 hardcoded_allow.tsv: not needed any more: %s "%s"' % (f, r['text'][:60]))
    return bad, len(mine), lacks is not None


def not_traced(d):
    """H2: [(file, line, text)] that data/loc has from a C++ file, still a literal there, and cpp_shown does not see any more"""
    seen, stands = {strings.literal_id(x[2]) for x in shown(d.cpp, {})}, {}
    for f, t in d.cpp.items():
        for line, text, _ in cpp_shown.literals(t):
            for part in text.split('|'):
                stands.setdefault(part.lstrip('^'), (f, line))
    return [stands[en] + (en,) for key, en, _ in d.from_cpp if key not in seen and en in stands]


def plants(d):
    """each fault put into the real sources and tables, one at a time"""
    cpp = 'src/x64/clean/own/menu/hud_readouts.cpp'
    lua = 'tools/newmis/lua/ww2_savo_island.lua'
    key = next(k for k in (strings.literal_id(x[2]) for x in shown(d.cpp, {})) if k in d.rows['th'] and k in d.rows['vi'] and (k, 'th') not in d.english)
    fmt = next(k for k, t in d.en.items() if '%1' in t and k in d.rows['ja'] and any(t == x[2] for x in shown(d.cpp, d.lua)))
    helped = strings.literal_id(option_helps(d.cpp[HELPS])[0])
    keep, is_text = d.keys, cpp_shown.is_text
    old = d.cpp[cpp], d.lua[lua], dict(d.rows['th']), dict(d.rows['ja']), dict(d.rows['vi']), list(d.allow)

    def restore():
        d.keys = keep
        if cpp_shown.is_text is not is_text:
            cpp_shown.is_text = is_text
            _kept.clear()
        d.cpp[cpp], d.lua[lua], d.rows['th'], d.rows['ja'], d.rows['vi'], d.allow = old[0], old[1], dict(old[2]), dict(old[3]), dict(old[4]), list(old[5])

    def cpp_text(): d.cpp[cpp] += '\nvoid planted(gui* g) { widget::setText(g, "Planted readout"); }\n'
    def cpp_printf(): d.cpp[cpp] += '\nvoid planted(char* b) { std::snprintf(b, 40, "Planted time %d", 3); }\n'
    def lua_text(): d.lua[lua] += '\nfunction planted() MissionNarrative("Planted narrative") end\n'
    def lua_made(): d.lua[lua] += '\nfunction planted(n) MissionNarrative("Planted count: "..tostring(n)) end\n'
    def key_missing(): del d.rows['th'][key]
    def other_place(): d.rows['ja'][fmt] = (d.rows['ja'][fmt][0], d.rows['ja'][fmt][1].replace('%1', '%8'))
    def no_glyph_char(): d.rows['vi'][key] = (d.rows['vi'][key][0], d.rows['vi'][key][1] + '\U000E0041')
    def stale_allow(): d.allow.append({'file': cpp, 'text': 'Not there', 'reason': 'planted for the test'})
    def key_name(): d.keys = d.keys.replace("ROWS = [\n", "ROWS = [\n    ('Planted key', 'IC_PLANTED', 'KC_P', 1),\n", 1)
    def long_help(): d.rows['vi'][helped] = (d.rows['vi'][helped][0], d.rows['vi'][helped][1] + ' và thêm một dòng thứ ba dài quá chỗ')
    def text_as_path():                                                    # the tracer of 24.12: anything with two slashes in its first word was a path
        cpp_shown.is_text = lambda t: is_text(t) and not cpp_shown.NAME.search(t)
        _kept.clear()
    ok = True
    for fault, rule in ((text_as_path, 'H2'), (cpp_text, 'H1'), (cpp_printf, 'H1'), (lua_text, 'H1'), (lua_made, 'H1'), (key_missing, 'C1 th'), (other_place, 'P1 ja'), (no_glyph_char, 'G1 vi'), (stale_allow, 'A1'), (key_name, 'H1 tools/keys'), (long_help, 'W2 vi')):
        fault()
        bad, _, glyphs = check(d)
        restore()
        if fault is no_glyph_char and not glyphs:
            print('  plant no_glyph_char NOT RUN: the fonts are not on this machine')
            continue
        hit = [b for b in bad if b.startswith(rule)]
        print('  plant %-13s %s' % (fault.__name__, 'caught: ' + ascii(hit[0])[1:150] if hit else 'NOT CAUGHT'))
        ok &= bool(hit)
    return ok


def main():
    d = Data()
    bad, n, glyphs = check(d)
    for b in bad:
        print('FAIL', ascii(b)[1:-1])
    if not bad:
        print('hardcoded_text OK: %d texts of the C++ and the repo\'s Lua in the tables of %d languages, %d allowed%s'
              % (n, len(LANGS), len(d.allow), '' if glyphs else '; glyphs NOT CHECKED (fonts not on this machine)'))
    return 0 if not bad and ('--selftest' not in sys.argv or plants(d)) else 1


if __name__ == '__main__':
    sys.exit(main())
