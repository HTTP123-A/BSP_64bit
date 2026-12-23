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

GAME = r'C:\BSP\BSP_Source\out\game'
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


MTREE = 'scripts/datatables/missiontree.lua'
MTREE_FIELDS = {'name': ('briefing', 2), 'helpline': ('briefing', 2), 'background': ('briefing', 2), 'debriefingText': ('briefing', 2)}
MTREE_LISTS = {'primaryObjectives': ('objective', 1), 'secondaryObjectives': ('objective', 1), 'hiddenObjectives': ('objective', 1),
               'hiddenHints': ('objective', 1)}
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


def literals(data):
    """[(text, context, tier, source)] of every literal English text in mission Lua and missiontree.lua (first source of each text)"""
    seen, out = set(), []
    for raw, ctx, tier in mtree_literals(data):
        t = lua_unquote(raw)
        if not t.strip() or KEY.match(t) or t in seen:
            continue
        seen.add(t)
        out.append((t, ctx, tier, MTREE))
    for rel, path in sorted(lua_files(data).items()):
        text = open(path, 'rb').read().decode('latin-1')
        hits = []
        if rel.startswith('scripts/missions/'):
            hits = [(m.group(1), 'objective', 1) for m in LUA_TEXT.finditer(text)]
        else:
            hits = [(m.group(2), 'dialogue', 3) for m in SUBTITLE.finditer(text)]
        for raw, ctx, tier in hits:
            t = lua_unquote(raw)
            if not t.strip() or KEY.match(t) or t in seen:
                continue
            seen.add(t)
            out.append((t, ctx, tier, rel))
    return out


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


def src_hash(text):
    """the 'src' column of data/loc/<lang>.tsv: the English a translation was made from (8 hex digits of FNV-1a 64 of its UTF-8)"""
    return '%08x' % (fnv64(text.encode('utf-8')) & 0xFFFFFFFF)


def build(data=None):
    last = english_records(data)
    rows = []
    for ident, (text, rel) in last.items():
        ctx, tier = classify(ident)
        rows.append({'id': ident, 'en': text, 'context': ctx, 'tier': tier, 'source': rel})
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
