"""text_checks.py - every text a mission shows, checked in five languages against the script (24.12). Runs in about 20 s on Windows and Linux.

  python -B tools/loc/text_checks.py --data <stage overlay or whole game data> [--game <clean game>] [--plant] [--only K3 K7] [--list K7]
Run it on the stage after the layers newmis, mistext, brief and loctext; the texts are those of the next build (tools/loc/mission_texts.py).

  K1 no raw key and no maker's text ("Placeholder", "pls fill") on screen                               plants raw_key, maker_text
  K2 every text in all five languages: objectives, hints, briefings, tips of the loading screen, texts shown while the mission runs,
     and the rest of the table: menus, HUD, units, dialogue, multiplayer (not credits, Xbox, installer; not the names of data/loc/english_allow.tsv,
     which stay English on purpose: the same list as C1 of layer.py, tied to language, key and English)
                                                                                                        plants no_vi, no_tip, no_menu
  K3 the number of an objective / hint = the number of the script (data/loc/objective_numbers.tsv: script line or unit table + arithmetic), it stands
     in the text of every language, and a text with a number has a row                                   plants script_number, text_number, language_number, no_row
  K4 digits of any other text are the same in every language                                            plant digit_lost
  K5 no English left in another language (words that are no names)                                       plant english_left
  K6 glossary: no forbidden term (data/loc/glossary/<lang>.tsv, column avoid); no Latin name of a Japanese ship in ja / zh-TW (shipnames.tsv)
                                                                                                        plants bad_term, latin_ship
  K7 boxes: a line of the briefing page 3 lines of Arial16 in the width of fe_briefing.lua (375 px), the objective on map / HUD 384 x 144 px (Arial16)
                                                                                                        plants long_brief, long_hud
  K8 the briefing lists the script's objectives: not more than the script has; hidden and secondary all (data/loc/objective_list_exceptions.tsv)
                                                                                                        plants list_long, list_short
  K9 every text key that a script names (missions of one and of many players, hints, tables) has a text; else the player sees the key.
     Keys the game never had: data/loc/added_keys.tsv gives them one                                   plant key_without_text
  K10 a corrected English text is the one the player sees: no row of en_polish.tsv stands under a key that a later English file
     (englishauthentic.lan1 ..) writes again                                                         plant dead_polish
  K11 an objective is not turned round, in any text of the game, all five languages:
     - nobody forbids the player to sink something with a word that means his OWN ships must not be lost ("沈めるな", "đừng đánh chìm", "不要擊沉", "อย่าจม" = do
       not sink the enemy); ships that are really not to be sunk: SINK_OK
     - "keep at least 6" is not "do not lose 6 or more", "no more than 2 lost" keeps its "no more than"
     - "lose none of the 4" is not "do not lose all 4" (両方失うな, 不得失去全部, đừng để mất cả, อย่าเสียทั้ง 4 ลำ)
                                                                                                        plants own_sunk_<lang>, count_turned, limit_lost, all_or_none
  K12 only letters that the language writes with (a broken text shows other ones: "日本語" was Bengali)    plant wrong_letters
  K13 a limit of an English objective ("before", "in time", "within 5 minutes", "until") stands in every language: ESMP02 did not tell the
     Vietnamese player that a clock runs                                                               plants time_lost_<lang>
  K14 the three pages that list objectives, every mission, five languages (objective_layout.py; the stage needs the layer objrows, objective_stage.py):
     - pause menu: a text takes at most three lines in its list, no word is cut, and with any three objectives at a time the frame ends above "Paused"
     - result page: the texts break before the word "Completed" / "Failed", at most three lines, and all groups have room on the page
     - briefing: the hint of a hidden objective begins below the last row and ends above the lower frame; the rows end before the map
     Lines break at the same place at 4:3, 16:10, 16:9 and 21:9 (why: objective_layout.py)
                                                                       plants pause_lines, pause_high, word_cut, score_word, score_full, hint_long, rows_long, no_objrows
  N1 a call that gets English words is known: strings.SHOWN (it shows them) or strings.NOT_SHOWN           plant new_call
"""
import argparse, os, re, sys, unicodedata

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.dirname(os.path.dirname(HERE))
if HERE not in sys.path:
    sys.path.insert(0, HERE)
import lan, strings
import mission_texts as MTX
import objective_layout as OL

LANGS, ALL = MTX.LANGS, MTX.ALL
COND = ('brief', 'hint', 'hud')                                            # texts that state a condition
MAKER = re.compile(r'placeholder|pls fill|lorem|\btodo\b|\bfixme\b|\bxxx+\b|\btest(?:ing)? text\b|skill issue', re.I)
RAW = re.compile(r'(?<![\w.])(?:[a-z]+\d*|FE|FE_pc|ingame|globals|missionglobals)\.[a-z]\w*_\w+')
WORDS = {'en': [None, ['one'], ['two', 'both'], ['three'], ['four'], ['five'], ['six'], ['seven'], ['eight'], ['nine'], ['ten'], ['eleven'], ['twelve'], ['thirteen'], ['fourteen'], ['fifteen'], ['sixteen']],
         'vi': [None, ['một'], ['hai'], ['ba'], ['bốn'], ['năm'], ['sáu'], ['bảy'], ['tám'], ['chín'], ['mười'], ['mười một'], ['mười hai']],
         'ja': [None, ['一', '1'], ['二', '両', '双方', '2'], ['三'], ['四'], ['五'], ['六'], ['七'], ['八'], ['九'], ['十'], ['十一'], ['十二']],
         'zh-TW': [None, ['一', '單', '任何'], ['二', '兩', '雙'], ['三'], ['四'], ['五'], ['六'], ['七'], ['八'], ['九'], ['十'], ['十一'], ['十二']],
         'th': [None, ['หนึ่ง', 'เดียว'], ['สอง', 'คู่'], ['สาม'], ['สี่'], ['ห้า'], ['หก'], ['เจ็ด'], ['แปด'], ['เก้า'], ['สิบ'], ['สิบเอ็ด'], ['สิบสอง']]}
# digits that are part of a name, a date or a placeholder
NAMES = re.compile(r'#[^#]*#|\b[A-Z][A-Za-z]{0,3}[-.]?\d+[A-Za-z]*\b|\b(?:PT|LST|LSM|LCI|TF|TG|CV|BB|DD|CA|CL|SS|VF|VB|VT|HQ|CB|U|I|No|F|B|P|A|G|H|D|N|Q)[ .]\d+\b|\b\d+(?:st|nd|rd|th)\b|\b(?:Task Force|TF|Task Group|Desron|Carrier Division|Group|Phase|Fort|No\.?|Ch\.?|MISSION|BONUS|CHALLENGE|Bonus|Mission|Mark|Mk\.?|Type)\s*\d+(?:\.\d+)*'
                   r'|\b(?:19|20)\d\d\b|\b\d{1,2}:\d\d\b|\b(?:January|February|March|April|May|June|July|August|September|October|November|December)\.? \d{1,2}\b'
                   r'|\b\d{1,2} (?:January|February|March|April|May|June|July|August|September|October|November|December)\b|\b\d+(?:VMB|mm|cm|-?inch|x)\b')


def table(name):
    p = os.path.join(REPO, 'data', 'loc', name)
    return lan.read_tsv(p) if os.path.exists(p) else []


def plain(c, t):
    return t.replace('|', '').replace('\u200b', '') if c == 'th' else t


def numbers_of(text):
    """the numbers an English condition states: [9.0, 6.0]"""
    t = NAMES.sub(' ', text)
    out = [float(x.replace(',', '')) for x in re.findall(r'(?<![\w.-])\d+(?:,\d{3})*(?:\.\d+)?', t)]
    for n, words in enumerate(WORDS['en'][2:], 2):
        out += [float(n)] * len(re.findall(r'\b(?:%s)\b' % '|'.join(words), t, re.I))
    return out


def has_number(c, text, n):
    t = plain(c, text)
    s = '%g' % n
    if re.search(r'(?<![\d.])%s(?![\d]|[.,]\d)' % re.escape(s), t) or re.search(r'(?<![\d.])%s(?![\d]|[.,]\d)' % re.escape(s.replace('.', ',')), t):
        return True
    if s.isdigit() and ''.join(chr(0xFF10 + int(x)) for x in s) in t:                # full-width digits
        return True
    w = WORDS[c]
    return n == int(n) and 0 < n < len(w) and any(re.search((r'\b%s\b' if c in ('en', 'vi') else '%s') % re.escape(x), t, re.I) for x in w[int(n)] or [])


def has_digits(c, t, x):
    """the digits x of an English text (not a condition: any way to write the number counts) in a text t of language c"""
    n, bare = float(x), re.sub(r'(?<=\d)[,. ](?=\d)', '', t)
    if x in t or has_number(c, t, n) or x.lstrip('0') in re.findall(r'\d+', bare):
        return True
    if c in ('ja', 'zh-TW') and n == int(n) and 10 < n < 100:                      # 16 = 十六, Type 93 = 九三式
        d, (a, b) = '〇一二三四五六七八九', divmod(int(n), 10)
        if (d[a] if a > 1 else '') + '十' + (d[b] if b else '') in t or d[a] + d[b] in t:
            return True
    if n >= 10000 and c in ('ja', 'zh-TW'):                                         # 34000 = 3万4000, 三萬四千
        k, rest = divmod(int(n), 10000)
        return bool(re.search('(?:%d|%s)[万萬]' % (k, '|'.join(WORDS[c][k] or ['%d' % k]) if k < len(WORDS[c]) else '%d' % k), t))
    return False


def script_values(lua, source):
    """the numbers a source of objective_numbers.tsv finds in a script: count(Mission.X) = units put into the table, else the <n> of a line"""
    if source.startswith('count('):
        v = source[6:-1].split('.')[-1]
        got = set(re.findall(r'table\.insert\(\s*(?:\w+\.)*%s\s*,\s*(.*?)\)\s*[\r\n]' % re.escape(v), lua))
        if got:
            return {float(len(got))}
        out = set()
        for m in re.finditer(r'\b%s\s*=\s*\{' % re.escape(v), lua):
            out.add(float(len([a for a, _ in strings.call_args(lua, m.end()) if a.strip()])))
        return out
    flat = lambda s: re.sub(r'\s+', '', s)
    p = re.escape(flat(source)).replace('<n>', r'([0-9.]+)')
    return {float(m[1].rstrip('.')) for m in re.finditer(p, flat(lua)) if m.groups()}


class State:
    """everything the checks read; a plant changes a copy"""
    def __init__(self, data, game):
        self.d = MTX.Data(data, game)
        self.rows, self.T = MTX.rows(self.d)
        self.scripts = {}
        for r in self.rows:
            if r['script'] and r['mission'] not in self.scripts:
                p = self.d.path(r['script'])
                self.scripts[r['mission']] = MTX.strip_comments(self.d.text(r['script'])) if p else ''
        self.all_scripts = {}                                                    # {rel: text} of every script that can show something, comments out
        for root in reversed(self.d.roots):                                      # the overlay last: it wins
            for rel, p in strings.lua_files_of(root):
                self.all_scripts[rel] = strings.joined(strings.no_comments(open(p, 'rb').read().decode('latin-1')))
        self.interface = {rel: self.d.text(rel) for rel in ('interface/gui_pause_objectives.lua', 'interface/fe_scoring.lua', 'interface/fe_briefing.lua', 'interface/fe_helpline.lua')}
        self.numbers = table('objective_numbers.tsv')
        self.exceptions = {(r['mission'], r['kind']): r for r in table('objective_list_exceptions.tsv')}
        self.glossary = {c: [(r['en'], [a for a in r['avoid'].split(' / ') if a]) for r in table('glossary/%s.tsv' % c)] for c in LANGS}
        self.names = {(c, r['id'], r['en']) for r in table('english_allow.tsv') for c in r['langs'].split(',')}
        self.ships = {c: {r['name']: r[c] for r in table('shipnames.tsv') if r.get(c) and r[c] != r['name']} for c in ('ja', 'zh-TW')}

    def copy(self):
        s, T = State.__new__(State), MTX.Texts.__new__(MTX.Texts)
        T.__dict__ = dict(self.T.__dict__, stage=dict(self.T.stage), shadowed=set(self.T.shadowed))
        s.__dict__ = dict(self.__dict__, T=T, rows=[dict(r) for r in self.rows], scripts=dict(self.scripts), interface=dict(self.interface), all_scripts=dict(self.all_scripts), numbers=[dict(r) for r in self.numbers])
        return s


def where(r):
    return '%s %s %s %s' % (r['mission'], r['where'], r['kind'], r['num'])


def once(rows):
    """each id once"""
    seen = set()
    for r in rows:
        if r['id'] not in seen:
            seen.add(r['id'])
            yield r


def k1(s):
    bad = []
    for r in s.rows:
        for c in ALL:
            t = plain(c, r[c] or '')
            if t == '' and c == 'en' or strings.KEY.match(t) or RAW.search(t):
                bad.append('K1 %s %s: a key on screen: %r' % (where(r), c, t or r['raw']))
            elif MAKER.search(t):
                bad.append('K1 %s %s: a text of the makers: %r' % (where(r), c, t[:80]))
    return bad


def k2(s):
    bad, mine = [], {r['id'] for r in s.rows}
    for i, en in s.T.stage.items():
        if i not in mine and re.search('[A-Za-z]{2}', re.sub('#[^#]*#', '', en)) and (i.startswith('L.') or strings.classify(i)[0] not in ('credits', 'fe_xbox', 'installer')):
            no = [c for c in LANGS if not s.T.get(c, i) and (c, i, en) not in s.names]
            if no:
                bad.append('K2 %s: no %s text for %r' % (i, ' '.join(no), en[:70]))
    return bad + ['K2 %s: no %s text for %r' % (where(r), ' '.join(c for c in LANGS if not r[c]), r['en'][:70]) for r in once(s.rows)
            if r['en'] and re.search('[A-Za-z]{2}', r['en']) and any(not r[c] for c in LANGS)]


def k3(s):
    bad, have, at = [], {}, {}
    for r in s.rows:
        at.setdefault((r['mission'], r['id']), r)
    for n in s.numbers:
        key = (n['mission'], n['id'])
        r = at.get(key)
        if not r:
            bad.append('K3 %s: objective_numbers.tsv names a text the mission has not: %s' % key)
            continue
        want = float(n['number'])
        have.setdefault(key, []).append(want)
        only_both = want == 2 and not re.search(r'\b(?:2|two)\b', r['en'], re.I) and re.search(r'\bboth\b', r['en'], re.I)      # "both A and B" = A and B
        for c in ('en',) if only_both or want == 1 else ALL:                       # 1 = "a", "any", "one": no numeral needed
            if r[c] and not has_number(c, r[c], want):
                bad.append('K3 %s %s: %g is not in %r' % (where(r), c, want, r[c]))
        if n['source'].startswith('scene'):
            continue
        values = script_values(s.scripts[n['mission']], n['source'])
        if not values:
            bad.append('K3 %s: the script has no %r any more' % (where(r), n['source']))
        elif not any(abs(eval(n['expr'], {'__builtins__': {}}, {'n': v}) - want) < 0.51 for v in values):
            bad.append('K3 %s: the text says %g, the script (%s, %s) says %s' % (where(r), want, n['source'], n['expr'],
                                                                                   ' / '.join('%g' % eval(n['expr'], {'__builtins__': {}}, {'n': v}) for v in sorted(values))))
    for key, r in at.items():
        if r['where'] in COND:
            for x in numbers_of(r['en']):
                if x not in have.get(key, []):
                    bad.append('K3 %s: %g has no row in objective_numbers.tsv: %r' % (where(r), x, r['en']))
    return bad


def k4(s):
    bad = []
    for r in once(s.rows):
        nums = {x.replace(',', '') for x in re.findall(r'(?<![\w#.-])\d+(?:,\d{3})*(?:\.\d+)?(?![\w#])', re.sub(r'#[^#\s]+#|:00\b', ' ', r['en']))}
        for c in LANGS:
            if r[c]:
                t = re.sub(r'#[^#\s]+#', ' ', plain(c, r[c]))
                gone = sorted(x for x in nums if not has_digits(c, t, x))
                if gone:
                    bad.append('K4 %s %s: %s is lost: %r <- %r' % (where(r), c, ', '.join(gone), r[c][:90], r['en'][:90]))
    return bad


ENGLISH = set('''the and your you with from this that all are was has have will must not before after until enemy destroy sink protect keep ship ships fleet attack mission
 complete failed carrier carriers battleship battleships cruiser cruisers destroyer destroyers submarine submarines transport transports convoy airfield island aircraft
 planes plane fighter fighters bomber bombers torpedo torpedoes landing escort survive reach escape capture defend remaining status hull lost sunk time left distance'''.split())


def k5(s):
    bad = []
    for r in once(s.rows):
        for c in LANGS:
            words = [w for w in re.findall(r"[A-Za-z']+", re.sub(r'#[^#\s]+#', ' ', plain(c, r[c] or ''))) if w.lower() in ENGLISH and (w.islower() or c != 'vi')]
            words = [w for w in words if not re.search(r'\b[A-Z]\w+ %s\b|\b%s [A-Z]\w+' % (w, w), plain(c, r[c])) or w.islower()]
            if words:
                bad.append('K5 %s %s: English left (%s): %r' % (where(r), c, ' '.join(words[:4]), r[c][:100]))
    return bad


# ja: the full-width marks; zh-TW: a space between Chinese and a Latin name
STYLE = {'ja': re.compile(r'[\u3040-\u30ff\u4e00-\u9fff）」][!?]'), 'zh-TW': re.compile(r'[\u4e00-\u9fff][A-Za-z]{2}|[A-Za-z]{2}[\u4e00-\u9fff]')}


def k6(s):
    bad = []
    for r in once(s.rows):
        for c in LANGS:
            t = plain(c, r[c] or '').replace('運輸船團', '')                          # 運輸 + 船團 (transport convoy), not the ship 運輸船
            for term, avoid in s.glossary[c]:
                for a in avoid:
                    if a.lower() in t.lower() and not (a == 'ฝ่ายพันธมิตร' and 'สัมพันธมิตร' in t):
                        bad.append('K6 %s %s: %r is not the term for "%s": %r' % (where(r), c, a, term, t[:80]))
        for c, ships in s.ships.items():
            for w in set(re.findall(r'[A-Z][a-z]+', re.sub('#[^#]*#', '', r[c] or ''))):
                if w in ships and not re.search(r'(?:USS|HMS|HMAS|class|\() ?%s' % w, r[c]):
                    bad.append('K6 %s %s: the ship %s is %s here: %r' % (where(r), c, w, ships[w], r[c][:80]))
    for at, _, r in every(s):
        for c, rule in STYLE.items():
            m = rule.search(re.sub(r'#[^#\s]*#', ' ', r[c] or ''))
            if m:
                bad.append('K6 %s %s: mixed style at %r: %r' % (at, c, m[0], r[c][:80]))
    return bad


HUD = (384, 144)


def fonts_of(d):
    import layout
    import layer
    out = {}
    for c, folder in [('en', '')] + [(code, lanfile + '/') for code, lanfile, _ in layer.LANGS]:
        for name in ('Arial16', 'Arial15', 'Viper19'):
            file, scale, upper = layout.FONTS[name]
            p = d.path('fonts/%s%s.dat' % (folder, file))
            out[c, name] = layout.Font(p, None, scale, upper)
    return out


_CLUSTER = re.compile('[\u0e00-\u0e7f](?:[\u0e31\u0e34-\u0e3a\u0e47-\u0e4e])*')


def drawn(c, t):
    """a text as the font sees it: Thai clusters take the room of their base letter (SARA AM adds its SARA AA), '|' is a break point without width"""
    return _CLUSTER.sub(lambda m: m[0][0], t.replace('|', '\u200b')).replace('\u0e33', '\u0e32') if c == 'th' else t


def height(font, t, room):
    import layout
    n = len(layout.lines(font, t, room))
    return n, (n - 1) * 0.85 * font.height + font.height


def k7(s):
    bad, F = [], fonts_of(s.d)
    seen, brief = set(), (OL.Boxes(s.interface.get).brief_room, 60)
    for r in s.rows:
        if r['where'] not in ('brief', 'hud') or (r['where'], r['id'], r['kind']) in seen:
            continue
        seen.add((r['where'], r['id'], r['kind']))
        room, high = brief if r['where'] == 'brief' else HUD
        for c in ALL:
            if not r[c]:
                continue
            t = drawn(c, r[c])
            n, h = height(F[c, 'Arial16'], t, room)
            if h > high + 3:                                                        # 3 lines = 62.6 px: only the empty foot of the last line hangs out
                bad.append('K7 %s %s: %d lines (%d px) in a box of %d x %d px: %r' % (where(r), c, n, h, room, high, r[c][:120]))
    return bad


def k8(s):
    bad, n, sides = [], {}, []
    for r in s.rows:
        if r['where'] in ('brief', 'hud'):
            n.setdefault(r['mission'], {}).setdefault((r['where'], r['kind']), set()).add(r['num'])
    for m, x in n.items():
        for kind in ('primary', 'secondary', 'hidden'):
            a, b = x.get(('brief', kind), set()), x.get(('hud', kind), set())
            if (m, kind) in s.exceptions:
                continue
            if len(a) > len(b):
                bad.append('K8 %s: the briefing lists %d %s objectives, the script has %d' % (m, len(a), kind, len(b)))
            elif len(a) < len(b) and (kind != 'primary' or not a):                       # later primary objectives come up while the mission runs
                bad.append('K8 %s: the briefing lists %d of %d %s objectives' % (m, len(a), len(b), kind))
    return bad


# keys without a text that no player meets
NO_TEXT = re.compile(r'''FE\.unitlib_\w+_d[12](?:_jp)?$      # lines 1 and 2 of the ship library: the page shows line 3 (the game never had them)
    |FE\.unit_stat_\w+$                                 # names of the bars of the multiplayer unit choice: drawn as pictures
    |mm\d*\.obj_p\d$                                  # objectives of the multiplayer maps in missiontree.lua: their briefingGuiLayer is ""
    |mp\d\d\.hint$                                     # "description" of a multiplayer map: the menu shows mpNN.hint_*_desc
    |ijn01\.hint_shooteddown_[12]$|mp09\.nar_comp_kill$  # a hint and a function that no script calls
    |pc1\.\w+$                                         # PC_cargo.lua: its scene is not in missiontree.lua''', re.X | re.I)


def k9(s):
    bad, table = [], {i.lower() for i in s.T.stage if not i.startswith('L.')}
    groups = {i.split('.')[0] for i in table}
    for rel, lua in s.all_scripts.items():
        for m in strings.LUA_LIT.finditer(lua):
            if '.' not in m[1] or m[1].endswith(('.', '..')):
                continue
            for part in m[1].split('|'):
                k = part.lstrip('^')
                if re.fullmatch(r'[A-Za-z]\w*\.[A-Za-z_]\w*', k) and k.lower() not in table and not NO_TEXT.match(k) \
                   and (k.split('.')[0].lower() in groups or re.match(r'\w+\.(?:nar|obj|hint|dlg|line|score)', k)):
                    bad.append('K9 %s:%d: %s has no text, the player sees the key' % (rel, lua.count('\n', 0, m.start()) + 1, k))
    return bad


def k10(s):
    return ['K10 %s: englishauthentic.lan1 .. writes this key after the polished text, which nobody sees: change it there, or give the mission its own '
            'text (mission_own.tsv)' % i for i in sorted(s.T.shadowed)]


# "do not sink ...!" to the player. For his own ships it says the opposite of the goal ("do not sink them" = the enemy's); "do not let them be sunk" is right
FORBID_SINK = {
    'en': r"\b(?:do not|don't|never)\s+(?:sink|scuttle)\b(?=\s+\w)",
    'ja': r'(?:沈め(?:させ)?|沈ませ|撃沈(?:す|させ)|轟沈す)るな(?![らどかい])|(?:沈め(?:させ)?|沈ませ|撃沈(?:し|させ))て(?:は(?:なら|いけ|だめ)|はダメ)|(?:沈め|沈ませ|撃沈し)ないで(?:くれ|くださ|[！。]|$)',
    'zh-TW': r'(?:不要|不可以?|不得|不准|不許|不能|切勿|請勿|勿|別|避免|禁止|嚴禁|切莫)(?:(?!被|遭|讓|使|不|因|為了)[^，。！？；、：\n]){0,10}?(?:擊沉|弄沉|打沉|炸沉|鑿沉)',
    'vi': r'(?:\b(?:không được(?: phép)?|đừng|chớ|tránh|cấm)|(?:^|[.!?:;,(] ?)không)\s+(?:nên\s+)?(?:(?:đánh|bắn|làm|phóng)\s+(?:\w+\s+)?(?:chìm|đắm))\b(?! được)',
    'th': r'(?:อย่า|ห้าม)(?:ไป|ได้)?(?:จม|ยิง[^ !]{0,20}?จม|ทำให้[^!]{0,40}?จม)',
}
# ships that the player really must not sink (id: why)
SINK_OK = {'L.23cfa5569f7a5e02': 'IJN11: the anchored cruiser and the supply ship are to be captured'}
KEEP_N = re.compile(r'\bat least\b[^.!?;]*\b(?:afloat|alive|surviv\w+|intact|safe|escape\w*|remain\w*)\b|\b(?:keep|save|protect|preserve|surviv\w+)\b[^.!?;]*\bat least\b', re.I)
LOSE_N = re.compile(r"\b(?:los(?:e|es|ing|t)|sunk|destroyed|sink)\b[^.!?;]*\b(?:or more|at least)\b|\bat least\b[^.!?;]*\b(?:lost|sunk|destroyed)\b", re.I)
AT_MOST = re.compile(r"\b(?:los(?:e|es|ing|t)|loss(?:es)?)\b[^.!?;]*\b(?:no more than|not more than|at most|or (?:fewer|less))\b|\b(?:not|don't|never|without)\b[^.!?;]*\blos(?:e|ing)\b[^.!?;]*\bmore than\b|\b(?:no more than|at most)\b[^.!?;]*\b(?:lost|loss(?:es)?)\b", re.I)
KEEP_ALL = re.compile(r"\b(?:do not|don't|never|without|avoid)\s+los(?:e|ing)\s+(?:a single|any|one)\b|\blos(?:e|ing) none\b|\b(?:both|all)\b[^.!?;]*\b(?:afloat|survive|alive)\b", re.I)
# a prohibition next to "at least N", "all N"
TURNED = {
    'en': r"(?:do not|don't|never)\s+(?:lose|sink)\b[^.!?;]*\bat least\b",
    'ja': r'(?:以上|少なくとも)[^。！？]*(?:失うな|沈めるな|沈ませるな|させるな|失っては|沈めては)',
    'zh-TW': r'(?:不要|不可|不得|切勿|勿|別)(?:失去|損失|讓|擊沉)[^。！？；，]*(?:至少|以上)|至少[^。！？；，]*(?:不要|不可|不得|切勿|勿|別)(?:失去|損失|讓|擊沉)',
    'vi': r'\b(?:không|đừng|chớ)(?: được)?(?: để)? (?:mất|chìm)\b[^.!?;,]*(?:ít nhất|trở lên)|ít nhất[^.!?;,]*(?:không|đừng)(?: được)?(?: để)? mất\b',
    'th': r'(?:อย่า|ห้าม)(?:ให้|เสีย)[^!]*(?:อย่างน้อย|ขึ้นไป)',
}
LIMIT = {'en': '', 'ja': r'まで|以内|以下|未満|超え|超す|以上', 'zh-TW': r'最多|至多|超過|以內|以下|以上', 'vi': r'tối đa|quá|nhiều nhất|trở xuống|hơn|trở lên', 'th': r'ไม่เกิน|เกิน|อย่างมาก|มากที่สุด|มากกว่า|ขึ้นไป'}
ALL_LOST = {
    'en': r"\b(?:do not|don't|never|without)\s+los(?:e|ing)\s+(?:both|all)\b",
    'ja': r'(?:両方|両艦|隻とも|機とも|すべて|全て|全部|全艦|全隻)(?:とも)?(?:を|も)?(?:失うな|沈めるな|沈ませるな|失って(?:は)?なら|失わせるな)',
    'zh-TW': r'(?:不要|不可|不得|切勿|勿|別|不能)(?:同時)?(?:失去|損失)[^。！？；，]*(?:全部|所有|兩艘|兩者|全數|都)|(?:不要|不可|不得|切勿|勿|別)(?:同時|全部|全數)(?:失去|損失)',
    'vi': r'\b(?:không|đừng|chớ)(?: được)?(?: để)? mất (?:cả|hết|tất cả|toàn bộ)\b(?![^.!?;,]*\bnào\b)',
    'th': r'(?:อย่า|ห้าม|ไม่)เสีย(?:(?!แม้แต่|ใด|เลยสัก)[^!])*?(?:ทั้ง|หมด)(?:(?!แม้แต่|ใด)[^!])*(?:!|$)',
}


def every(s):
    """(where, id, {language: text}) of every text: those of the missions, then the rest of the table"""
    seen = set()
    for r in once(s.rows):
        seen.add(r['id'])
        yield where(r), r['id'], r
    for i in s.T.stage:
        if i not in seen:
            yield i, i, {c: s.T.get(c, i) or '' for c in ALL}


def k11(s):
    rule = lambda table: {c: re.compile(p, re.I) for c, p in table.items()}
    forbid, turned, limit, both = rule(FORBID_SINK), rule(TURNED), rule(LIMIT), rule(ALL_LOST)
    bad = []
    for at, i, r in every(s):
        en = r['en'] or ''
        keep, most, every_one = KEEP_N.search(en) and not LOSE_N.search(en), AT_MOST.search(en), KEEP_ALL.search(en)
        for c in ALL:
            t = plain(c, r[c] or '')
            m = forbid[c].search(t)
            if m and i not in SINK_OK:
                bad.append('K11 %s %s: "do not sink" (%s): is it the player\'s own ship? %r <- %r' % (at, c, m[0], t[:90], en[:90]))
            m = turned[c].search(t) if keep or c == 'en' else None
            if m:
                bad.append('K11 %s %s: "keep at least" is turned round (%s): %r <- %r' % (at, c, m[0], t[:90], en[:90]))
            if most and t and not limit[c].search(t):
                bad.append('K11 %s %s: "no more than" is lost: %r <- %r' % (at, c, t[:90], en[:90]))
            m = both[c].search(t) if every_one or c == 'en' else None
            if m:
                bad.append('K11 %s %s: "lose none" reads "do not lose all" (%s): %r <- %r' % (at, c, m[0], t[:90], en[:90]))
    return bad


LETTERS = {'en': 'LATIN', 'vi': 'LATIN', 'ja': 'LATIN|FULLWIDTH LATIN|CJK|HIRAGANA|KATAKANA|HALFWIDTH KATAKANA|IDEOGRAPHIC', 'zh-TW': 'LATIN|FULLWIDTH LATIN|CJK|BOPOMOFO|IDEOGRAPHIC', 'th': 'LATIN|THAI'}
OTHER_LETTERS = {'FE.opt_russian': 'the name of the language in its own letters'}


def k12(s):
    bad, ok = [], {c: re.compile('(?:%s)' % p) for c, p in LETTERS.items()}
    fine = {c: set() for c in ALL}
    for at, i, r in every(s):
        for c in ALL:
            other = set()
            for x in set(r[c] or '') - fine[c]:
                if unicodedata.category(x)[0] in 'LM' and not ok[c].match(unicodedata.name(x, '?')) and x not in 'ªº':
                    other.add(x)
                else:
                    fine[c].add(x)
            if other and i not in OTHER_LETTERS:
                bad.append('K12 %s %s: letters of another script (%s): %r' % (at, c, ' '.join('U+%04X' % ord(x) for x in sorted(other)[:4]), r[c][:80]))
    return bad


# a limit in time or order. "within reach" is none, "until you find it" only says when a search ends, "for 7 minutes" has its number (K3)
TIME_LIMIT = re.compile(r"\bbefore\b|\bin time\b|\bwithin (?:the )?(?:time|\d+(?:, \d+)*(?: or \d+)? (?:min|sec|hour))|\b(?:under|in(?: less than)?) \d+ (?:min|sec)|\buntil\b(?! you find)", re.I)
# the words for it; "do not let her escape" says the same as "before she escapes"
IN_TIME = {'vi': r'trước|\bkịp\b|trong (?:vòng|thời hạn|\d+)|\bdưới \d+ (?:phút|giây)|chưa (?:đến|tới) \d+|cho (?:đến|tới)|(?:đến|tới) (?:khi|đợt|lúc)|\bkẻo\b|đừng để (?:\w+ )?thoát',
           'ja': r'前(?!方|進|衛|線)|まで|以内|未満|時間内|うちに|先に|間に合|逃が[すさ]',
           'zh-TW': r'前(?!往|進|方|線|衛)|[分秒時]鐘?(?:之)?內|限時|及時|直到|直至|為止|趁|[撐守]到|放走',
           'th': r'ก่อน|ภายใน|ทัน|จนกว่า|จนถึง|จน|ใน \d[\d, หรือ]*(?:นาที|วินาที)|ไม่เกิน|อย่าให้หนี'}


def k13(s):
    bad, words = [], {c: re.compile(p, re.I) for c, p in IN_TIME.items()}
    for r in once(r for r in s.rows if r['where'] in COND):
        m = TIME_LIMIT.search(r['en'] or '')
        for c in LANGS if m else ():
            t = plain(c, r[c] or '')
            if t and not words[c].search(t):
                bad.append('K13 %s %s: the limit "%s" is lost: %r <- %r' % (where(r), c, m[0], t[:90], r['en'][:90]))
    return bad


KINDS = ('primary', 'secondary', 'hidden')
MOST_LINES, MOST_ACTIVE = 3, 3                                                       # lines of a text; objectives of a kind the pause menu shows at once


def k14(s, sizes=None):
    """sizes: gets (page, language, mission, lines or pixels) of everything measured, for the report"""
    bad, F, box = [], fonts_of(s.d), OL.Boxes(s.interface.get)
    note = sizes.append if sizes is not None else lambda x: None
    if not box.score_breaks:
        bad.append('K14 result page: primary_Text of fe_scoring.lua does not break into lines (is the layer objrows missing?)')
    pages = {}
    for r in s.rows:
        if r['where'] in COND and r['kind'] in KINDS:
            pages.setdefault((r['mission'], r['side'], r['script']), {}).setdefault((r['where'], r['kind']), []).append(r)
    for c in ALL:
        small, big, head = F[c, OL.FONT], F[c, OL.FONT_BRIEF], F[c, OL.FONT_HEAD]
        word = max(small.width(drawn(c, (s.T.get(c, i) if c != 'en' else s.T.stage.get(i)) or '').upper()) for i in ('FE.rewards_completed', 'FE.rewards_failed'))
        if box.score_left + box.score_room > box.score_word_right - word - 4:
            bad.append('K14 result page %s: the texts reach to %d px, the word for "completed" begins at %d px' % (c, box.score_left + box.score_room, box.score_word_right - word))
        for (mission, side, _), page in pages.items():
            at = '%s %s %s' % (mission, side, c)
            heights = {}
            for (w, kind), rows in page.items():
                rooms = {'hud': [('pause', box.pause_room.get(kind), small), ('result', box.score_room, small)], 'brief': [('briefing', box.brief_room, big)],
                         'hint': [('hint', box.hint_room, small)]}[w]
                for r in rows:
                    t = drawn(c, r[c] or r['en'])
                    for name, room, font in rooms:
                        if not room:                                                     # hidden objectives are not in the pause menu
                            continue
                        n = OL.count(font, t, room)
                        heights.setdefault((name, kind), []).append(OL.high(font, n))
                        note((name, c, mission, n))
                        if n > MOST_LINES:
                            bad.append('K14 %s %s %s %s: %d lines of %d px: %r' % (at, name, kind, r['num'], n, room, plain(c, r[c] or r['en'])[:120]))
                        if OL.is_cut(font, t, room):
                            bad.append('K14 %s %s %s %s: a word is wider than %d px: %r' % (at, name, kind, r['num'], room, plain(c, r[c] or r['en'])[:120]))
            lists = [sorted(heights.get(('pause', k), []), reverse=True)[:MOST_ACTIVE] for k in KINDS[:2]]
            _, top, high = OL.pause_frame(*lists, small.height, box.pause_top, box.pause_high, box.pause_lists)
            note(('pause frame', c, mission, top + high))
            if top + high > OL.TITLE_TOP:
                bad.append('K14 %s pause menu: the frame of the objectives ends at %d px, the title "Paused" begins at %d px' % (at, top + high, OL.TITLE_TOP))
            groups = [heights[('result', k)] for k in KINDS if ('result', k) in heights]
            if groups:
                _, gap, _ = OL.score_page(groups, small.height, box.score_head)
                note(('result gap', c, mission, gap))
                if gap < OL.GAP_LEAST + 1:
                    bad.append('K14 %s result page: %d rows in %d groups leave no room between the groups (%.1f px)' % (at, sum(map(len, groups)), len(groups), gap))
            if ('brief', 'primary') in page:
                end = OL.briefing_end({k: heights.get(('briefing', k), []) for k in KINDS}, big, head, box)
                hint = max([h for (n, _), hs in heights.items() if n == 'hint' for h in hs] or [0])
                note(('briefing end', c, mission, end + hint))
                if end - OL.GLYPH_FOOT > box.hint_bottom - hint:
                    bad.append('K14 %s briefing: the rows end at %d px, the hint begins at %d px' % (at, end, box.hint_bottom - hint))
    if box.brief_head < OL.HEAD_CLEAR:
        bad.append('K14 briefing: the list begins at %d px, under the title (ends at %d px)' % (box.brief_head, OL.HEAD_CLEAR))
    if box.hint_bottom > OL.BOTTOM_FRAME:
        bad.append('K14 briefing: the hint ends at %d px, in the lower frame (%d px)' % (box.hint_bottom, OL.BOTTOM_FRAME))
    if max(box.brief_left + box.brief_room, box.hint_left + box.hint_room) > OL.MAP_LEFT:
        bad.append('K14 briefing: the texts reach into the map')
    return bad


def n1(s):
    bad, call = [], re.compile(r'([A-Za-z_][\w.:]*)\s*\(\s*(?:[^()"]*,)?\s*"((?:[^"\\\n]|\\.)*)"')
    known = set(strings.SHOWN) | strings.NOT_SHOWN
    for m, lua in list(s.scripts.items()) + [(rel, t) for rel, t in s.all_scripts.items() if '/multi/' in rel]:
        for x in call.finditer(lua):
            if x[1] not in known and x[1].split('.')[-1] not in known and re.search(r'[A-Za-z]{2,} [A-Za-z]{2,} [A-Za-z]{2,}', x[2]):
                bad.append('N1 %s: %s("%s"): does it show the text? strings.SHOWN or NOT_SHOWN' % (m, x[1], x[2][:60]))
    return sorted(set(bad))


CHECKS = {'K1': k1, 'K2': k2, 'K3': k3, 'K4': k4, 'K5': k5, 'K6': k6, 'K7': k7, 'K8': k8, 'K9': k9, 'K10': k10, 'K11': k11, 'K12': k12, 'K13': k13, 'K14': k14, 'N1': n1}


# ---------------------------------------------------------------- plants
def pick(s, **want):
    return next(r for r in s.rows if all(r[k] == v for k, v in want.items()))


def set_text(r, **t):
    r.update({k.replace('_', '-'): v for k, v in t.items()})


def p_script_number(s):
    n = next(x for x in s.numbers if '<n>' in x['source'] and x['expr'] == 'n')
    flat = re.escape(n['source']).replace('<n>', r')([0-9.]+)').replace(r'\ ', r'\s*')
    s.scripts[n['mission']] = re.sub('(' + flat, lambda m: m[1] + '77', s.scripts[n['mission']])


def p_text_number(s):
    n = next(x for x in s.numbers if re.search(r'\b%s\b' % re.escape(x['number']), pick(s, mission=x['mission'], id=x['id'])['en']))
    r = pick(s, mission=n['mission'], id=n['id'])
    r['en'] = re.sub(r'\b%s\b' % re.escape(n['number']), '77', r['en'])


def p_language_number(s):
    n = s.numbers[0]
    r = pick(s, mission=n['mission'], id=n['id'])
    r['ja'] = '敵艦を撃沈せよ！'


def turned(en, **t):
    """a survival objective of IJN02 with these texts; the other languages keep a right one"""
    good = {'vi': 'Giữ hai tàu sống sót!', 'ja': '2隻を守り抜け！', 'zh-TW': '保住兩艘不沉！', 'th': 'รักษาเรือให้รอด!'}
    return lambda s: s.rows.append(dict(pick(s, mission='IJN02', where='hud'), id='L.plant', en=en, **dict(good, **{k.replace('_', '-'): v for k, v in t.items()})))


def untimed(**t):
    """an objective with a clock whose text in one language does not tell of it; the other languages do"""
    good = {'vi': 'Phá hủy 3 sân bay trong thời hạn', 'ja': '時間内に3飛行場を破壊せよ', 'zh-TW': '限時內摧毀 3 座機場', 'th': 'ทำลาย 3 สนามบินให้ทัน'}
    return lambda s: s.rows.append(dict(pick(s, mission='IJN02', where='brief'), id='L.plant', en='Destroy the 3 airfields in time', **dict(good, **{k.replace('_', '-'): v for k, v in t.items()})))


def more(n, where, kind, text, **rest):
    """n more objectives of this kind in IJN02"""
    return lambda s: s.rows.extend(dict(pick(s, mission='IJN02', where=where), id='L.plant%d' % i, kind=kind, num=90 + i, en=text, **dict({c: text for c in LANGS}, **rest)) for i in range(n))


def box(rel, old, new):
    def change(s):
        if s.interface[rel].count(old) < 1:
            raise StopIteration
        s.interface[rel] = s.interface[rel].replace(old, new)
    return change


PLANTS = {
    'raw_key': ('K1', lambda s: set_text(pick(s, mission='IJN02', where='hud'), en='ijn02.obj_p1')),
    'maker_text': ('K1', lambda s: set_text(pick(s, mission='IJN02', where='brief'), en='Primary Objective Placeholder')),
    'no_vi': ('K2', lambda s: set_text(pick(s, mission='IJN02', where='hint'), vi='')),
    'no_tip': ('K2', lambda s: set_text(pick(s, mission='IJN02', kind='hints'), th='')),
    'script_number': ('K3', p_script_number),
    'text_number': ('K3', p_text_number),
    'language_number': ('K3', p_language_number),
    'no_row': ('K3', lambda s: set_text(pick(s, mission='IJN02', where='brief', kind='secondary'), en='Sink 77 enemy carriers!')),
    'digit_lost': ('K4', lambda s: set_text(pick(s, mission='IJN02', where='menu', kind='background'), en='The 38 bombers of 1941 came.')),
    'english_left': ('K5', lambda s: s.rows.append(dict(pick(s, mission='IJN02', where='run'), id='L.plant', ja='敵の destroyer を撃沈せよ！'))),
    'bad_term': ('K6', lambda s: s.rows.append(dict(pick(s, mission='IJN02', where='run'), id='L.plant', **{'zh-TW': '擊沉敵方潛艇！'}))),
    'half_mark': ('K6', lambda s: s.rows.append(dict(pick(s, mission='IJN02', where='run'), id='L.plant', ja='敵艦を撃沈せよ!'))),
    'latin_ship': ('K6', lambda s: s.rows.append(dict(pick(s, mission='IJN02', where='run'), id='L.plant', ja='Iseが沈む！'))),
    'long_brief': ('K7', lambda s: s.rows.append(dict(pick(s, mission='IJN02', where='brief'), id='L.plant', vi='Đánh chìm mọi tàu địch ' * 8))),
    'long_hud': ('K7', lambda s: s.rows.append(dict(pick(s, mission='IJN02', where='hud'), id='L.plant', ja='敵艦を撃沈せよ！' * 30))),
    'list_long': ('K8', lambda s: s.rows.append(dict(pick(s, mission='IJN02', where='brief', kind='secondary'), num=9))),
    'list_short': ('K8', lambda s: s.rows.remove(pick(s, mission='IJN02', where='brief', kind='secondary'))),
    'no_menu': ('K2', lambda s: s.T.stage.update({'FE.plant_name': 'Fleet Command'})),
    'dead_polish': ('K10', lambda s: s.T.shadowed.add('ijn06.obj_h1')),
    'key_without_text': ('K9', lambda s: s.all_scripts.update({'scripts/missions/multi/plant.lua': 'MissionNarrativePlayer(0, "mp01.nar_no_such_line")'})),
    'own_sunk_en': ('K11', turned('Do not sink your two carriers!')),
    'own_sunk_ja': ('K11', turned('Keep both carriers afloat!', ja='空母2隻を沈めるな！')),
    'own_sunk_zh': ('K11', turned('Keep both carriers afloat!', zh_TW='不要擊沉兩艘航艦！')),
    'own_sunk_vi': ('K11', turned('Keep both carriers afloat!', vi='Đừng đánh chìm hai tàu sân bay!')),
    'own_sunk_th': ('K11', turned('Keep both carriers afloat!', th='อย่า|จม|เรือ|บรรทุก|เครื่องบิน 2 ลำ!')),
    'count_turned_ja': ('K11', turned('Keep at least 6 of the 9 cargo ships afloat!', ja='貨物船9隻のうち6隻以上を失うな！')),
    'count_turned_zh': ('K11', turned('Keep at least 6 of the 9 cargo ships afloat!', zh_TW='不得失去至少 6 艘貨船！')),
    'count_turned_vi': ('K11', turned('Keep at least 6 of the 9 cargo ships afloat!', vi='Không để mất ít nhất 6 trong 9 tàu hàng!')),
    'count_turned_th': ('K11', turned('Keep at least 6 of the 9 cargo ships afloat!', th='อย่า|เสีย|เรือ|สินค้า|อย่าง|น้อย 6 ลำ!')),
    'limit_lost': ('K11', turned('Lose no more than 2 ships!', vi='Tối đa mất 2 tàu!', ja='2隻を失え！', zh_TW='最多損失 2 艘！', th='เสีย|เรือ|ไม่|เกิน 2 ลำ!')),
    'all_or_none_en': ('K11', turned("Don't lose both carriers!")),
    'all_or_none_ja': ('K11', turned("Don't lose any of your 2 carriers!", ja='空母を2隻とも失うな！')),
    'all_or_none_zh': ('K11', turned("Don't lose any of your 2 carriers!", zh_TW='不得同時失去兩艘航艦！')),
    'all_or_none_vi': ('K11', turned("Don't lose any of your 2 carriers!", vi='Không để mất cả hai tàu sân bay!')),
    'all_or_none_th': ('K11', turned("Don't lose any of your 2 carriers!", th='อย่า|เสีย|เรือ|บรรทุก|เครื่องบิน|ทั้ง 2 ลำ!')),
    'wrong_letters': ('K12', lambda s: s.rows.append(dict(pick(s, mission='IJN02', where='run'), id='L.plant', ja='\u0997\u00a5\u099c'))),
    'time_lost_vi': ('K13', untimed(vi='Phá hủy 3 sân bay')),
    'time_lost_ja': ('K13', untimed(ja='3飛行場を破壊せよ')),
    'time_lost_zh': ('K13', untimed(zh_TW='前往摧毀 3 座機場')),
    'time_lost_th': ('K13', untimed(th='ทำลาย 3 สนามบิน')),
    'pause_lines': ('K14', more(1, 'hud', 'secondary', 'Sink the ships of the convoy! ' * 8)),
    'pause_high': ('K14', more(3, 'hud', 'primary', 'Sink the ships of the convoy! ' * 5)),
    'word_cut': ('K14', more(1, 'hud', 'primary', 'Donaudampfschifffahrtsgesellschaftskapitaensmuetzenabzeichen!')),
    'score_word': ('K14', lambda s: s.T.stage.update({'FE.rewards_completed': 'Completed with distinction'})),
    'score_full': ('K14', more(16, 'hud', 'hidden', 'Sink the convoy!')),
    'hint_long': ('K14', more(1, 'hint', 'hidden', 'There is something in the bay behind the island. ' * 30)),
    'rows_long': ('K14', more(12, 'brief', 'secondary', 'Sink the ships of the convoy! ' * 3)),
    'no_objrows': ('K14', box('interface/fe_scoring.lua', '["Multiline"] = true, -- objrows', '["Multiline"] = false,')),
    'new_call': ('N1', lambda s: s.scripts.update(IJN02=s.scripts['IJN02'] + '\nShowBigBanner("Sink the enemy fleet now!")\n')),
}


def main():
    ap = argparse.ArgumentParser()
    MTX.add_args(ap)
    ap.add_argument('--plant', action='store_true')
    ap.add_argument('--only', nargs='*', default=list(CHECKS))
    ap.add_argument('--max', type=int, default=12, help='lines printed for each check')
    a = ap.parse_args()
    s = State(a.data, a.game)
    print('%d missions, %d texts (%d different)' % (len({r['mission'] for r in s.rows}), len(s.rows), len({r['id'] for r in s.rows})))
    ok, found = True, {}
    for name in a.only:
        found[name] = CHECKS[name](s)
        print('%s %s' % (name, 'OK' if not found[name] else 'FAIL %d' % len(found[name])))
        for b in found[name][:a.max]:
            print('   ', b)
        ok &= not found[name]
    if a.plant:
        for name, (check, f) in PLANTS.items():
            if check not in a.only:
                continue
            p = s.copy()
            try:
                f(p)
                new = [b for b in CHECKS[check](p) if b not in found[check]]
            except StopIteration:
                new = []
            print('  plant %-16s %s' % (name, 'caught: ' + new[0][:150] if new else 'NOT CAUGHT'))
            ok &= bool(new)
    sys.exit(0 if ok else 1)


if __name__ == '__main__':
    main()
