"""strings.py - every text the player can see, as one table: data/loc/strings_en.tsv (id, en, context, tier, source).

Two kinds of id:
  group.key   a record of lockit/englishauthentic.lan (the game's own texts, and the texts the mod added to that file)
  L.<hash>    a literal English text in mission Lua that the game shows as it is (the mod's missions write
              ["Text"] = "Go to the USS Phoenix!" and subtitles "1^Welcome aboard..." instead of a lockit key). The game looks the text up as a
              key, finds nothing and shows it (Localization_ResolveKey). Our C++ (own/menu/localization_resolve_key.cpp) then looks up the
              key L.<hash> (FNV-1a 64 of the text's bytes, 16 hex digits): the .lan of a language holds such records for its translations,
              englishauthentic.lan for polished English. No mission Lua is changed.
English: lockit/englishauthentic.lan, then the English files of the other stage layers, englishauthentic.lan1 .. lan98 (layer 20 objectives_text
writes .lan1); a later record wins, as in the game. .lan0 is this layer's own polished English and is not read here.
missiontree.lua: the menu shows its texts (mission name, helpline, background, debriefing, objectives, hints) through the same lookup, so its
literal texts get L.<hash> ids too (context briefing / objective).
Tier: 1 menus, HUD, objectives, unit and ship names (most seen) - 2 help, hints, briefings, library texts - 3 dialogue, credits, Xbox, installer.

  python -B tools/loc/strings.py [--data <stage overlay dir>] [--out data/loc/strings_en.tsv]
The texts are read from the stage overlay when it has the file, else from the installed game (C:\\BSP\\BSP_Source\\out\\game, read only).
"""
import argparse, glob, os, re, sys

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.dirname(os.path.dirname(HERE))
sys.path.insert(0, HERE)
import lan

GAME = os.environ.get('BSP_LOC_GAME') or r'C:\BSP\BSP_Source\out\game'
ENGLISH = 'lockit/englishauthentic.lan'
HEAD = ['id', 'en', 'context', 'tier', 'source']
MISSION_GROUP = re.compile(r'^(ijn|usn|mp|trn)\d*$|^missionglobals$')
LUA_TEXT = re.compile(r'\["Text"\]\s*=\s*"((?:[^"\\\n]|\\.)*)"')
SUBTITLE = re.compile(r'\{\s*"(\d+)\^((?:[^"\\\n]|\\.)*)"')
KEY = re.compile(r'^\.?[A-Za-z0-9_]+\.[A-Za-z0-9_]+$')


def fnv64(data):
    """FNV-1a 64 bit; the same as loc::literalKey in src/x64/clean/own/menu/localization_resolve_key.cpp"""
    h = 0xCBF29CE484222325
    for b in data:
        h = ((h ^ b) * 0x100000001B3) & 0xFFFFFFFFFFFFFFFF
    return h


def literal_id(text):
    return 'L.%016x' % fnv64(text.encode('latin-1', 'replace'))


def lua_unquote(s):
    """the text of a Lua "..." literal (the escapes the mission files use)"""
    out, i = [], 0
    while i < len(s):
        c = s[i]
        if c == '\\' and i + 1 < len(s):
            n = s[i + 1]
            out.append({'n': '\n', 't': '\t', '"': '"', "'": "'", '\\': '\\'}.get(n, n))
            i += 2
            continue
        out.append(c)
        i += 1
    return ''.join(out)


def classify(ident):
    group, key = ident.split('.', 1)
    k = key.lower()
    if group == 'FE':
        if k.startswith('credits_'):
            return 'credits', 3
        if re.search(r'lib_.*_d\d+$', k) or k.endswith('_desc') or 'tutoriallib' in k and not k.endswith('_title'):
            return 'library', 2
        if k.endswith('_help') or k.endswith('_helpline'):
            return 'menu_help', 1
        return 'menu', 1
    if group == 'FE_pc':
        return 'controls', 1
    if group in ('FE_xbox', 'installer'):
        return group.lower(), 3
    if group == 'globals':
        return 'units', 1
    if group == 'hints':
        return 'hint', 2
    if group == 'ingame':
        if k.startswith('shipnames_'):
            return 'shipname', 1
        return 'hud', 1
    if MISSION_GROUP.match(group):
        if k.startswith('obj_') or k in ('name', 'title') or k.startswith('name') or 'objective' in k:
            return 'objective', 1
        if k.startswith('dlg_'):
            return 'dialogue', 3
        if k.startswith('hint_'):
            return 'mission_hint', 2
        return 'briefing', 2
    return 'other', 2


# the engine calls (and the helpers of scripts/global) that show a text: {name: indices of the arguments that are texts}. The game splits a text at
# '|' and looks each part up on its own (Localization_ResolveKeyList): "Status:| #MultiScore.0.1#%" = two lookups, "Status:" has its own record.
SHOWN = {'luaLocText': (0,), 'MissionNarrative': (0, 1), 'MissionNarrativeEnqueue': (0,), 'MissionNarrativeUrgent': (0,), 'MissionNarrativeOverride': (0,),
         'MissionNarrativePlayer': (1,), 'MissionNarrativeParty': (1,),
         'luaMissionCompletedNew': (1,), 'luaMissionFailedNew': (1,), 'luaUSN06_MissionFailed': (0, 1), 'DisplayScores': (2, 3), 'DisplayUnitHP': (0, 1, 2),
         'luaDisplayScore': (1, 2), 'luaDistanceCounter': (3, 4), 'Countdown': (0,), 'SetGuiName': (1,)}
# calls that get English words but show nothing: names of objects, files, functions and log lines. A call in neither list that gets a text with a
# space is a finding of the check (text_checks.py N1): someone looks at it once and puts it in one of the two lists.
NOT_SHOWN = {'FindEntity', 'luaFindHidden', 'GenerateObject', 'error', 'print', 'Log', 'luaLog', 'string.find', 'string.format', 'string.gsub', 'string.sub',
             'file:write', 'table.insert', 'AddShipyardStock', 'SetVisibilityTerrainNode', 'luaAirLog', 'luaRemoveDeadsFromTable', 'luaSpawn', 'Blackout',
             'luaStartDialog', 'FillPathPoints', 'luaUSN06_GenerateEscortShip', 'luaUSN06_GenerateConvoyShip', 'Assert', 'assert', 'luaHelperLog',
             'ShowHint'}   # ShowHint takes the id of a hint; its text is a key hints.*
SHOWN_FIELDS = re.compile(r'\["(?:TextCompleted|TextFailed)"\]\s*=\s*"((?:[^"\\\n]|\\.)*)"')
LUA_LIT = re.compile(r'"((?:[^"\\\n]|\\.)*)"')
LUA_TOKEN = re.compile(r'"(?:\\.|[^"\\\n])*"|--\[\[.*?\]\]|--[^\n]*', re.S)


def no_comments(lua):
    """Lua comments blanked, lines kept"""
    return LUA_TOKEN.sub(lambda m: m[0] if m[0][0] == '"' else '\n' * m[0].count('\n'), lua)


def call_args(lua, i):
    """[(text of the argument, offset)] of the call whose '(' is just before i"""
    out, depth, st = [], 0, i
    while i < len(lua):
        c = lua[i]
        if c == '"':
            m = LUA_LIT.match(lua, i)
            i = m.end() if m else i + 1
            continue
        if c in '({[':
            depth += 1
        elif c in ')}]':
            if depth == 0:
                out.append((lua[st:i], st))
                break
            depth -= 1
        elif c == ',' and depth == 0:
            out.append((lua[st:i], st))
            st = i + 1
        i += 1
    return out


def text_parts(text):
    """the parts of a shown text that the game looks up: split at '|', '^' (capitals) taken off, '.' = shown as it is, keys and bare numbers left out"""
    out = []
    for p in text.split('|'):
        p = p[1:] if p.startswith('^') else p
        if p.startswith(('.', 'Dialogue non-existent')) or KEY.match(p) or re.fullmatch(r'\w*_\w*', p) or \
           not re.search(r'[A-Za-z]{2}', re.sub(r'#[^#]*#', '', p)):          # a name with _ is a function or hint id, the Dialogue line is for makers
            continue
        out.append(p)
    return out


def joined(lua):
    """"a".."b" written as "ab" (the game looks up the joined text), the rest of the place filled with spaces: every offset stays"""
    def one(m):
        t = '"%s"' % ''.join(x[1] for x in LUA_LIT.finditer(m[0]))
        return t + '\n' * m[0].count('\n') + ' ' * (len(m[0]) - len(t) - m[0].count('\n'))
    return re.sub(r'%s(?:\s*\.\.\s*%s)+' % ((LUA_LIT.pattern,) * 2), one, lua)


def indexing(line, i):
    """the literal at i stands between '[' and ']': it chooses an entry ("({ far = NMT.a })[why or "far"]"), it is no text (WW2DUNK, train 6)"""
    before = LUA_LIT.sub('', line[:i])
    return before.count('[') > before.count(']')


def shown_literals(lua, names=False):
    """[(text, offset, call)] of the literal English texts a script (no_comments'ed) hands to the calls that show texts, straight, in a .. chain or by way
    of a variable assigned in the same script. names: also SetGuiName (names of units)"""
    lua, out, seen, variables, tables = joined(lua), [], set(), {}, set()
    def add(raw, at, call):
        for p in text_parts(lua_unquote(raw)):
            if p not in seen:
                seen.add(p)
                out.append((p, at, call))
    for m in re.finditer(r'\b(%s)\s*\(' % '|'.join(SHOWN), lua):
        if lua[max(0, m.start() - 9):m.start()].endswith('function ') or m[1] == 'SetGuiName' and not names:
            continue
        for n, (a, at) in enumerate(call_args(lua, m.end())):
            if n not in SHOWN[m[1]]:
                continue
            for t in LUA_LIT.finditer(a):
                add(t[1], at + t.start(), m[1])
            v = re.fullmatch(r'\s*(?:\w+\.)*(\w+)(\[\w+\])?\s*', a)
            if v and v[1] not in ('nil', 'true', 'false'):
                variables.setdefault(v[1], m[1])
                if v[2]:
                    tables.add(v[1])                                       # Mission.Narratives.x[1]: also ["x"] = { "..." }
    for v, call in variables.items():
        for m in re.finditer((r'(?:\b%s|\["%s"\])\s*=\s*(?=["{(])' if v in tables else r'\b%s\s*=\s*(?=["{(])').replace('%s', re.escape(v)), lua):
            if lua[m.end()] == '{':
                body, at = call_args(lua, m.end() + 1), m.end()
                hits = [(t[1], o + t.start()) for a, o in body for t in LUA_LIT.finditer(a) if not re.match(r'\s*\[\s*"[^"]*"\s*\]\s*$', a[:t.end() + 1])]
            else:
                line = lua[m.end():(lua + '\n').index('\n', m.end())]
                hits = [(t[1], m.end() + t.start()) for t in LUA_LIT.finditer(line) if not indexing(line, t.start())]
            for raw, at in hits:
                add(raw, at, call)
    for m in SHOWN_FIELDS.finditer(lua):
        add(m[1], m.start(1), 'TextCompleted')
    return out


MTREE = 'scripts/datatables/missiontree.lua'
MTREE_FIELDS = {'name': ('briefing', 2), 'helpline': ('briefing', 2), 'background': ('briefing', 2), 'debriefingText': ('briefing', 2)}
MTREE_LISTS = {'primaryObjectives': ('objective', 1), 'secondaryObjectives': ('objective', 1), 'hiddenObjectives': ('objective', 1),
               'hiddenHints': ('objective', 1), 'hints': ('mission_hint', 2)}   # hints = the tips of the loading screen
LUA_STR = r'"((?:[^"\\\n]|\\.)*)"'


def read_file(data, rel, mode='rb'):
    for root in ([data] if data else []) + [GAME]:
        p = os.path.join(root, rel)
        if os.path.exists(p):
            return open(p, mode).read(), root
    return None, None


def lua_files(data):
    """{relative path: absolute path} of mission scripts and message maps, the stage overlay over the game"""
    found = {}
    for root in [GAME] + ([data] if data else []):
        for pat in ('scripts/missions/**/*.lua', 'scripts/datatables/messagemaps/**/*.lua'):
            for p in glob.glob(os.path.join(root, pat), recursive=True):
                found[os.path.relpath(p, root).replace('\\', '/').lower()] = p
    return found


def lua_files_of(root):
    """[(relative path, absolute path)] of the scripts of one folder that name texts: missions, their helpers and the data tables. Not classtables: the
    names of bombs and shells there are never shown (no text file ever had one of them)"""
    return [(os.path.relpath(p, root).replace('\\', '/').lower(), p) for d in ('missions', 'global', 'datatables')
            for p in glob.glob(os.path.join(root, 'scripts', d, '**', '*.lua'), recursive=True) if 'classtables' not in p.lower()]


def tree_scripts(data):
    """the mission scripts (lower case paths) the scenes of missiontree.lua start: a script no menu entry reaches needs no translation"""
    raw, root = read_file(data, MTREE)
    out = set()
    for pre, sf in set(re.findall(r'"sceneFile"\]\s*=\s*(sceneFilePath\s*\.\.\s*)?"([^"]+)"', no_comments((raw or b'').decode('latin-1')))):
        sf, scn = ('universe/Scenes/missions/' if pre else '') + sf.strip(), None
        for r in ([data] if data else []) + [GAME]:
            scn = scn or find_file(r, sf)
        if scn:
            m = re.search(rb'StageScript\s*=\s*S\s*"([^"]*)"', open(scn, 'rb').read())
            if m and m[1]:
                out.add('scripts/missions/' + re.sub(r'[\\/]+', '/', m[1].decode('latin-1')).lower() + '.lua')
    return out


def find_file(root, rel):
    """rel under root, any case (the game's own paths mix cases); None = not there"""
    p = os.path.join(root, rel)
    if os.path.exists(p):
        return p
    cur = root
    for part in rel.replace('\\', '/').split('/'):
        if not part:
            continue
        hit = [x for x in os.listdir(cur) if x.lower() == part.lower()] if os.path.isdir(cur) else []
        if not hit:
            return None
        cur = os.path.join(cur, hit[0])
    return cur


def mtree_literals(data):
    """[(raw text, context, tier)] of the literal texts of missiontree.lua (the stage's, else the game's), in file order"""
    raw, root = read_file(data, MTREE)
    if raw is None:
        return []
    text = raw.decode('latin-1')
    text = re.sub(r'--\[\[.*?\]\]', '', text, flags=re.S)
    text = '\n'.join(l for l in text.split('\n') if not l.lstrip().startswith('--'))
    hits = []
    for field, (ctx, tier) in MTREE_FIELDS.items():
        for m in re.finditer(r'\["%s"\]\s*=\s*' % field + LUA_STR, text):
            hits.append((m.start(), m.group(1), ctx, tier))
    for field, (ctx, tier) in MTREE_LISTS.items():
        for m in re.finditer(r'\["%s"\]\s*=\s*\{([^{}]*)\}' % field, text):
            for n in re.finditer(LUA_STR, m.group(1)):
                hits.append((m.start(1) + n.start(), n.group(1), ctx, tier))
    return [(r, c, t) for _, r, c, t in sorted(hits)]


HUD_TEXT = re.compile(r'(?:\bline[12]\s*=\s*|\bCountdown\(\s*)' + LUA_STR)
CARD_NAME = re.compile(r'\["Name"\]\s*=\s*' + LUA_STR)
SCORE_CALL = re.compile(r'\b(?:luaDisplayScore|DisplayScores)\s*\([^\n]*')
SCORE_VALUE = re.compile(LUA_STR)


def score_texts(text):
    """Direct score arguments, including adjacent constant strings joined by Lua .."""
    for line in text.splitlines():
        match = SCORE_CALL.search(line)
        if not match or line.lstrip().startswith('--'):
            continue
        call = match.group()
        for raw in SCORE_VALUE.findall(re.sub(r'"\s*\.\.\s*"', '', call)):
            label = raw.split('|', 1)[0]
            if KEY.match(label) or not re.search('[a-zA-Z]{2}', re.sub('#[^#]+#', '', label)):
                continue
            yield raw
            if label != raw:
                yield label


def literals(data):
    """[(text, context, tier, source)] of every literal English text in mission Lua and missiontree.lua (first source of each text)"""
    seen, out = set(), []
    for raw, ctx, tier in mtree_literals(data):
        t = lua_unquote(raw)
        if not t.strip() or KEY.match(t) or t in seen:
            continue
        seen.add(t)
        out.append((t, ctx, tier, MTREE))
    unitlib = 'scripts/datatables/unitlib.lua'
    raw, _ = read_file(data, unitlib)
    if raw:
        for name in CARD_NAME.findall(raw.decode('latin-1')):
            t = lua_unquote(name)
            if t.strip() and not KEY.match(t) and t not in seen:
                seen.add(t)
                out.append((t, 'units', 1, unitlib))
    reached = tree_scripts(data)
    for rel, path in sorted(lua_files(data).items()):
        text = open(path, 'rb').read().decode('latin-1')
        hits = []
        if rel.startswith('scripts/missions/'):
            hits = [(m.group(1), 'objective', 1) for m in LUA_TEXT.finditer(text)]
            for t, at, call in shown_literals(no_comments(text)) if rel in reached or '/multi/' in rel else ():
                hits.append((None, 'mission_text', 1, t))
            hits.extend((raw, 'hud', 1) for raw in HUD_TEXT.findall(text))
            hits.extend((raw, 'hud', 1) for raw in score_texts(text))
        else:
            hits = [(m.group(2), 'dialogue', 3) for m in SUBTITLE.finditer(text)]
        for raw, ctx, tier, *text_ in hits:
            t = text_[0] if text_ else lua_unquote(raw)
            if not t.strip() or KEY.match(t) or t in seen:
                continue
            seen.add(t)
            out.append((t, ctx, tier, rel))
    for t, ctx, src in traced(data):
        if t not in seen:
            seen.add(t)
            out.append((t, ctx, 1, src))
    return out


ALLOW = os.path.join(REPO, 'data', 'loc', 'hardcoded_allow.tsv')
# texts of data tables that the game shows through the same lookup: file -> the fields (a menu page's rows, the badges, the option's help)
TABLES = {
    'scripts/datatables/keyboardsetup.lua': (r'^\s*\{\s*%s\s*,\s*(?:\{|KSST_)' % LUA_STR, 'controls'),
    'scripts/datatables/achievements.lua': (r'\["(?:Name|Description)"\]\s*=\s*' + LUA_STR, 'menu'),
    'scripts/datatables/multiglobals.lua': (r'^\s*\[\d+\]\s*=\s*\{\s*\[\d+\]\s*=\s*' + LUA_STR, 'menu_help'),
    'scripts/datatables/powerupclasses.lua': (r'\["(?:name|description)"\]\s*=\s*' + LUA_STR, 'hud')}
# lines the exe's own code writes, whole (weapon_line.h takes the composed ones of the same place apart)
EXE_TEXTS = ('WEAPON: NO BOMBS ON BOARD', 'WEAPON: NO ANTI-SHIP/GROUND WEAPON ON BOARD', 'WEAPON: NO AIR-TO-AIR MISSILE ON BOARD', 'BOMBS')


def hardcoded_allow():
    """data/loc/hardcoded_allow.tsv: the shown texts that stay as they are, each with its reason (tools/checks/hardcoded_text.py)"""
    return lan.read_tsv(ALLOW) if os.path.exists(ALLOW) else []


def is_words(t):
    """a text of a language: two letters outside a #value#, not a key, not marked as literal (a leading '.')"""
    return bool(re.search('[A-Za-z]{2}', re.sub('#[^#]*#|%\\d', '', t))) and not KEY.match(t) and not t.startswith('.')


def script_texts(data):
    """{relative path: text} of the mission and global scripts, the stage over the game"""
    found = {}
    for root in [GAME] + ([data] if data else []):
        for sub in ('missions', 'global'):
            for p in glob.glob(os.path.join(root, 'scripts', sub, '**', '*.lua'), recursive=True):
                found[os.path.relpath(p, root).replace('\\', '/').lower()] = p
    return {rel: open(p, 'rb').read().decode('latin-1') for rel, p in sorted(found.items())}


_traced, _composed = {}, {}
VALUE = '\x01'                                                              # the place of a value in a text that a script puts together


def lua_trace(texts):
    """[(file, line, sink, parts)] of lua_shown.shown, kept in out/loc_trace per content (the trace takes 40 s, the scripts seldom change)"""
    import hashlib, json, lua_shown
    h = hashlib.sha1(open(lua_shown.__file__, 'rb').read())
    for rel in sorted(texts):
        h.update(rel.encode() + b'\0' + texts[rel].encode('latin-1') + b'\0')
    kept = os.path.join(REPO, 'out', 'loc_trace', h.hexdigest() + '.json')
    if os.path.exists(kept):
        return json.load(open(kept, encoding='utf-8'))
    rows = [(x.file, x.line, x.sink, x.parts) for x in lua_shown.shown(texts)]
    os.makedirs(os.path.dirname(kept), exist_ok=True)
    with open(kept + '.%d' % os.getpid(), 'w', encoding='utf-8') as f:
        json.dump(rows, f)
    os.replace(kept + '.%d' % os.getpid(), kept)
    return rows


PLACE = re.compile(r'%(?:\d|\.?\d*[a-zA-Z])|#[\w.\[\]]+#')               # %1 (player_text.h), %d, #Mission.x#


def place_problems(en, tables, plant=None):
    """P1: a translation has the same places for values as the English text the player sees ({id: en}, where en_polish.tsv has no better one;
    {language: {id: text}}); their order is free"""
    import collections
    bad, polish = [], {r['id']: r['en'] for r in lan.read_tsv(os.path.join(REPO, 'data', 'loc', 'en_polish.tsv'))}
    en = {i: polish.get(i, t) for i, t in en.items()}
    for code, texts in tables.items():
        if plant:
            i = next(i for i, t in en.items() if '%1' in t and i in texts)
            texts = dict(texts, **{i: texts[i].replace('%1', '%7' if plant == 'other_place' else '')})
        for i, t in texts.items():
            a, b = (collections.Counter(PLACE.findall(x)) for x in (en.get(i, t), t))
            if a != b:
                bad.append('P1 %s %s: places %s, English %s: %s' % (code, i, sorted(b.elements()), sorted(a.elements()), en[i][:60]))
    return bad


def composed_problems(data):
    return ['H1 %s:%d puts a text together that no table can hold: "%s" (use luaLocText("...%%1", value))' % x for x in composed(data)]


def composed(data):
    """[(file, line, text with % for a value)]: texts a script puts together around a value: no table can hold them (use luaLocText)"""
    traced(data)
    return _composed[data]


def traced(data):
    """[(text, context, source)]: the texts lua_shown.py and cpp_shown.py follow to the screen, as the lookup asks for them: the parts between '|',
    without the '^' of capitals; plus the data tables above. Each text once"""
    if data in _traced:
        return _traced[data]
    import cpp_shown
    allowed = {(f, r['text']) for r in hardcoded_allow() for f in r['file'].split(';')}
    out = {}

    def add(t, ctx, file):
        if is_words(t) and (file, t) not in allowed:
            out.setdefault(t, (ctx, file))
    _composed[data] = []
    for file, line, sink, parts in lua_trace(script_texts(data)):
        whole = ''.join(v if kind == 'text' else VALUE for kind, v in parts)
        for part in whole.split('|'):                                       # the lookup asks for every part by itself
            if VALUE not in part:
                add(part.lstrip('^'), 'hud' if sink != 'SetGuiName' else 'units', file)
            elif is_words(part.replace(VALUE, '')) and (file, part.replace(VALUE, '%')) not in allowed:
                _composed[data].append((file, line, part.replace(VALUE, '%')))
    for rel, (pattern, ctx) in TABLES.items():
        raw, _ = read_file(data, rel)
        text = (raw or b'').decode('latin-1')
        if rel.endswith('keyboardsetup.lua'):
            text = re.sub(r'\["Name"\]\s*=\s*"DevInputs".*?(?=\["Name"\]|\Z)', '', text, flags=re.S)       # the developers' page: not in the menu
        for raw_text in re.findall(pattern, '\n'.join(l for l in text.split('\n') if not l.lstrip().startswith('--')), re.M):
            add(lua_unquote(raw_text), ctx, rel)
    for x in cpp_shown.shown(REPO):
        add(x.text, 'hud', x.file)
    for t in EXE_TEXTS:
        out.setdefault(t, ('hud', 'exe'))
    _traced[data] = [(t, c, f) for t, (c, f) in out.items()]
    return _traced[data]


def english_files(data):
    """[(rel, bytes)] of the English lockit files in the game's order: englishauthentic.lan, then .lan1 .. .lan98 (other layers; .lan0 is loc's)"""
    out = []
    raw, root = read_file(data, ENGLISH)
    out.append((ENGLISH, raw))
    for n in range(1, 99):
        rel = ENGLISH + str(n)
        raw, root = read_file(data, rel)
        if raw is not None:
            out.append((rel, raw))
    return out


def english_records(data):
    """{id: (text, rel of the file that set it)}: a key twice (in a file or in a later file): the game keeps the later text"""
    last = {}
    for rel, raw in english_files(data):
        for ident, text in lan.read_lan(raw):
            last[ident] = (text, rel)
    return last


def added_keys():
    """{id: English} of data/loc/added_keys.tsv: keys that the game's scripts show and that no text file has (the player saw the key). Layer 22
    writes them into englishauthentic.lan0; text_checks.py K9 finds new ones"""
    return {r['id']: r['en'] for r in lan.read_tsv(os.path.join(REPO, 'data', 'loc', 'added_keys.tsv'))}


def src_hash(text):
    """the 'src' column of data/loc/<lang>.tsv: the English a translation was made from (8 hex digits of FNV-1a 64 of its UTF-8)"""
    return '%08x' % (fnv64(text.encode('utf-8')) & 0xFFFFFFFF)


def build(data=None):
    last = english_records(data)
    rows = []
    for ident, (text, rel) in last.items():
        ctx, tier = classify(ident)
        rows.append({'id': ident, 'en': text, 'context': ctx, 'tier': tier, 'source': rel})
    have = {i.lower() for i in last}
    for i, text in added_keys().items():
        if i.lower() not in have:
            ctx, tier = classify(i)
            rows.append({'id': i, 'en': text, 'context': ctx, 'tier': tier, 'source': 'data/loc/added_keys.tsv'})
    for t, ctx, tier, src in literals(data):
        rows.append({'id': literal_id(t), 'en': t, 'context': ctx, 'tier': tier, 'source': src})
    ids = [r['id'] for r in rows]
    dup = {i for i in ids if ids.count(i) > 1} if len(set(ids)) != len(ids) else set()
    if dup:
        raise SystemExit('duplicate ids: %s' % sorted(dup)[:10])
    return rows


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--data', help='stage overlay folder (read before the game)')
    ap.add_argument('--out', default=os.path.join(REPO, 'data', 'loc', 'strings_en.tsv'))
    a = ap.parse_args()
    rows = build(a.data)
    lan.write_tsv(a.out, HEAD, rows)
    by = {}
    for r in rows:
        by.setdefault((r['tier'], r['context']), [0, 0])
        by[(r['tier'], r['context'])][0] += 1
        by[(r['tier'], r['context'])][1] += len(r['en'])
    print('%d strings -> %s' % (len(rows), a.out))
    for (t, c), (n, ch) in sorted(by.items()):
        print('  tier %s %-14s %5d strings %7d chars' % (t, c, n, ch))


if __name__ == '__main__':
    main()
