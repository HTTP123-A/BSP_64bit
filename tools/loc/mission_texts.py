"""mission_texts.py - every text of every single-player mission, with the place it is used and its five languages.

  python -B tools/loc/mission_texts.py --data <overlay or full game data> [--game <clean game>] [--dossier DIR] [--mission ID ...]
--data is read first, --game (default: the folder itself / BSP_LOC_GAME) after it; both read only.

rows(): dict(group, mission, side, script, where, kind, num, id, raw, en, vi, ja, zh-TW, th, polished)
  where  menu     name, helpline, background, debriefing, hints of missiontree.lua (kind = the field, num = place in the list)
         brief    primary / secondary / hidden objectives of missiontree.lua: the briefing page
         hint     the hint of a hidden objective (missiontree.lua hiddenHints)
         hud      ["Text"] of the script's own objective tables: map, HUD and pause menu
         run      texts the script shows while it runs (strings.SHOWN; kind = the call): narration, counters, countdowns, the end of the mission
The text shown is the one of the next build: English = the stage's text, then data/loc/en_polish.tsv; a language = data/loc/<lang>.tsv when its src is
the stage's English, else the rows the newmis layer hands over (tools/newmis/loc.tsv), else '' (the player sees English).
"""
import argparse, importlib.util, json, os, re, sys

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.dirname(os.path.dirname(HERE))
if HERE not in sys.path:
    sys.path.insert(0, HERE)
import lan, strings

LANGS = ['vi', 'ja', 'zh-TW', 'th']
ALL = ['en'] + LANGS
MT = 'scripts/datatables/missiontree.lua'
FIELDS = [('primaryObjectives', 'brief', 'primary'), ('secondaryObjectives', 'brief', 'secondary'), ('hiddenObjectives', 'brief', 'hidden'),
          ('hiddenHints', 'hint', 'hidden'), ('hints', 'menu', 'hints')]


class Data:
    """the stage (overlay) over the clean game"""
    def __init__(self, data, game=None):
        self.roots = [r for r in (data, game) if r]
        strings.GAME = game or data
        self.data = data

    def path(self, rel):
        for r in self.roots:
            p = strings.find_file(r, rel)
            if p:
                return p
        return None

    def text(self, rel):
        p = self.path(rel)
        if p is None:
            raise FileNotFoundError(rel)
        return open(p, 'rb').read().decode('latin-1')


strip_comments = strings.no_comments


def block_end(s, i):
    """index just past the } that closes the { at s[i]"""
    depth = 0
    for m in re.compile(r'"(?:\\.|[^"\\\n])*"|[{}]').finditer(s, i):
        depth += (m[0] == '{') - (m[0] == '}')
        if depth == 0:
            return m.end()
    raise SyntaxError('open { at %d' % i)


def newmis_module():
    """tools/newmis/layer.py as a module (its tree parser); it is also called layer, so it is loaded under another name"""
    if 'bsp_newmis_layer' not in sys.modules:
        spec = importlib.util.spec_from_file_location('bsp_newmis_layer', os.path.join(REPO, 'tools', 'newmis', 'layer.py'))
        m = importlib.util.module_from_spec(spec)
        sys.modules['bsp_newmis_layer'] = m
        spec.loader.exec_module(m)
    return sys.modules['bsp_newmis_layer']


def missionkit():
    """the descriptions of tools/missionkit/missions: their texts (en + four languages) and objectives stand there, not in data/loc or in this.Objectives"""
    d = os.path.join(REPO, 'tools', 'missionkit', 'missions')
    return [json.load(open(os.path.join(d, f), encoding='utf-8')) for f in sorted(os.listdir(d)) if f.endswith('.json')] if os.path.isdir(d) else []


OBJ_TABLE = re.compile(r'\b(?:this|Mission)\.(Objectives|AdditionalObjectives|SecondaryObjectives|I186Objective)\s*=\s*\{')
SLOT = re.compile(r'\[\s*(\d+)\s*\]\s*=\s*\{')
TEXT = re.compile(r'\["Text"\]\s*=\s*(?:"((?:[^"\\\n]|\\.)*)"|NMT\.(\w+))')


def slots(lua, at, end):
    """[(num, raw text or None, offset)] of [n] = { ... ["Text"] = "..." } directly in lua[at:end]"""
    out, i = [], at
    while True:
        m = SLOT.search(lua, i, end)
        if not m:
            return out
        e = block_end(lua, m.end() - 1)
        t = TEXT.search(lua, m.end(), e)
        raw = None
        if t:
            raw = t[1]
            if t[2]:
                d = re.search(r'\b%s\s*=\s*"((?:[^"\\\n]|\\.)*)"' % t[2], lua)
                raw = d[1] if d else None
        out.append((int(m[1]), raw, m.start()))
        i = e


def script_objectives(lua):
    """[(kind, num, raw, line)] of every objective slot a script defines (lua = strip_comments'ed text), first definition of a text once"""
    out, seen = [], set()
    def add(kind, items, shift=0):
        for n, raw, at in items:
            if raw is None or not raw.strip() or (kind, n + shift, raw) in seen:
                continue
            seen.add((kind, n + shift, raw))
            out.append((kind, n + shift, raw, lua.count('\n', 0, at) + 1))
    for m in OBJ_TABLE.finditer(lua):
        e = block_end(lua, m.end() - 1)
        if m[1] == 'I186Objective':                                          # LOMP03 adds it as secondary 2 when the submarine is found
            add('secondary', slots(lua, m.end(), e), 1)
            continue
        kinds = [(k[1], k.end()) for k in re.compile(r'\["(primary|secondary|hidden|marker2?)"\]\s*=\s*\{').finditer(lua, m.end(), e)]
        if not kinds:
            add('secondary' if m[1] == 'SecondaryObjectives' else 'primary', slots(lua, m.end(), e))
        for kind, at in kinds:
            if kind in ('primary', 'secondary', 'hidden'):
                add(kind, slots(lua, at, block_end(lua, at - 1)))
    return out


class Texts:
    """id -> the text of each language in the next build"""
    def __init__(self, d):
        self.stage = {i: t for i, (t, _) in strings.english_records(None if d.roots[-1] == d.data else d.data).items()}
        self.stage.update({r['id']: r['en'] for r in strings.build(None if d.roots[-1] == d.data else d.data)})
        late = {i for rel, raw in strings.english_files(None if d.roots[-1] == d.data else d.data)[1:] for i, _ in lan.read_lan(raw)}
        self.polish = {r['id']: r['en'] for r in lan.read_tsv(os.path.join(REPO, 'data', 'loc', 'en_polish.tsv'))}
        self.shadowed = late & set(self.polish)                                # a later English file wins over .lan0: the polish is never seen
        self.lang = {}
        self.stale = {}
        NM = newmis_module()
        newmis = dict(NM.english_records())
        self.newmis = newmis
        mem = NM.memory()
        kit = {'missionglobals.' + k: s for m in missionkit() for k, s in m['strings'].items()}
        menu = {s['en']: s for m in missionkit() for s in [*m['strings'].values(), *(x for v in (m.get('briefing') or {}).values() if isinstance(v, list) for x in v)]}
        kit.update({i: menu[en] for i, en in self.stage.items() if i.startswith('FE.mtree_') and en in menu})      # the briefing page's own keys, the same texts
        newmis = {i: en for i, en in newmis.items() if i not in kit}         # the mission kit's layer comes after newmis and writes these texts anew
        self.stage.update(newmis)                                             # the next build writes tools/newmis' own English
        for c in LANGS:
            t, st = {}, set()
            for r in lan.read_tsv(os.path.join(REPO, 'data', 'loc', c + '.tsv')):
                if r['id'] in self.stage:
                    if r['src'] == strings.src_hash(self.stage[r['id']]):
                        t[r['id']] = r['text']
                    else:
                        st.add(r['id'])
            for i, en in newmis.items():
                if mem.get(en, {}).get(c):
                    t[i] = mem[en][c]
                    st.discard(i)
            for i, s in kit.items():
                if s.get(c) and self.stage.get(i) == s['en']:                 # the stage shows this very English: the kit's own translation stands beside it
                    t[i] = s[c]
                    st.discard(i)
            self.lang[c], self.stale[c] = t, st

        self.case = {i.lower(): i for i in self.stage}

    def key(self, text):
        """(id, literal English or None) of a text as the game resolves it: a key in any case (compareNames = _stricmp), else L.<hash>"""
        if strings.KEY.match(text):
            k = text.lstrip('.')
            return self.case.get(k.lower(), k), None
        return strings.literal_id(text), text

    def en(self, i, literal=None):
        if i in self.polish and i not in self.shadowed and i not in self.newmis:
            return self.polish[i]
        return self.stage.get(i, literal)

    def get(self, c, i, literal=None):
        return self.en(i, literal) if c == 'en' else self.lang[c].get(i, '')


def missions(d):
    """[(group name, entry of the tree, side, sides table)] of the single-player menu, in its order"""
    NM = newmis_module()
    out = []
    for gi, name, _, ents in NM.groups_of(d.text(MT)):
        for e in ents:
            for side in e['side']:
                out.append((name, e['d'], side, e['d'][side]['d']))
    return out


def script_of(d, entry):
    sf = str(entry['sceneFile']).replace('$sceneFilePath', 'universe/Scenes/missions/').strip()     # PRCP03's name ends with a space
    m = re.search(r'StageScript\s*=\s*S\s*"([^"]*)"', d.text(sf))
    return 'scripts/missions/' + re.sub(r'\\+', '/', m[1]) + '.lua' if m and m[1] else ''


def rows(d, only=None):
    T, KIT = Texts(d), missionkit()
    out = []
    for group, e, side, s in missions(d):
        mid = e['id']
        if only and mid not in only:
            continue
        script = script_of(d, e)
        base = dict(group=group, mission=mid, side=side, script=script)
        def add(where, kind, num, raw_text, line=0):
            i, lit = T.key(raw_text)
            r = dict(base, where=where, kind=kind, num=num, id=i, raw=raw_text, line=line, polished=i in T.polish)
            r.update({c: T.get(c, i, lit) for c in ALL})
            out.append(r)
        for f in ('name', 'helpline', 'background', 'debriefingText'):
            if isinstance(e.get(f), str) and e[f].strip():
                add('menu', f, 1, e[f])
        for field, where, kind in FIELDS:
            for n, raw in enumerate(s.get(field, {}).get('arr', []) if isinstance(s.get(field), dict) else [], 1):
                if isinstance(raw, str) and raw.strip():
                    add(where, kind, n, raw)
        if script and d.path(script):
            for kind, num, raw, line in script_objectives(strip_comments(d.text(script))):
                add('hud', kind, num, strings.lua_unquote(raw), line)
            lua = strip_comments(d.text(script))
            for m in KIT:
                if m['tree_id'] == mid and all('"missionglobals.%s"' % o['text'] in lua for o in m['objectives']):      # its compiled script is the one in the data
                    for o in m['objectives']:
                        add('hud', o['level'], o['n'], 'missionglobals.' + o['text'])
            for n, (text, at, call) in enumerate(strings.shown_literals(lua), 1):
                add('run', call, n, text, lua.count('\n', 0, at) + 1)
    return out, T


def dossier(rs, folder):
    """one text file a mission, for a person who checks the texts against the script"""
    os.makedirs(folder, exist_ok=True)
    used = {}
    for r in rs:
        used.setdefault(r['id'], set()).add(r['mission'])
    by = {}
    for r in rs:
        by.setdefault(r['mission'], []).append(r)
    for mid, items in by.items():
        L = ['# %s  side %s  group %s' % (mid, items[0]['side'], items[0]['group']), 'script: %s' % items[0]['script'], '']
        for r in items:
            also = sorted(used[r['id']] - {mid})
            L.append('## %s %s %s%s   id %s%s%s' % (r['where'], r['kind'], r['num'], ' line %d' % r['line'] if r['line'] else '', r['id'],
                                                    '   ALSO IN ' + ' '.join(also) if also else '', '   (script/tree: %s)' % r['raw'] if r['en'] != r['raw'] else ''))
            L += ['%-5s %s' % (c, (r[c] or '-- MISSING --').replace('\n', '\\n')) for c in ALL] + ['']
        with open(os.path.join(folder, mid + '.md'), 'w', encoding='utf-8', newline='\n') as f:
            f.write('\n'.join(L))


def add_args(ap):
    ap.add_argument('--data', required=True, help='stage overlay (or a whole game data folder), read only')
    ap.add_argument('--game', default=os.environ.get('BSP_LOC_GAME'), help='clean game under the overlay')


def main():
    ap = argparse.ArgumentParser()
    add_args(ap)
    ap.add_argument('--dossier')
    ap.add_argument('--mission', nargs='*')
    a = ap.parse_args()
    rs, T = rows(Data(a.data, a.game), a.mission)
    n = {}
    for r in rs:
        n[(r['where'], r['kind'])] = n.get((r['where'], r['kind']), 0) + 1
    print('%d missions, %d texts' % (len({r['mission'] for r in rs}), len(rs)), n)
    if a.dossier:
        dossier(rs, a.dossier)
        print('dossiers ->', a.dossier)


if __name__ == '__main__':
    main()
