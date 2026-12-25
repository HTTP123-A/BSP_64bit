"""mk_scene.py - one mission as one plain table: what `mk.py view`, `check` and `edit` work on. Reads the game's own scene and script; writes nothing.

  load(name)    name = a scene id (usn/usn_1_marshall), a menu id (USN01), a .scn path, or a missionkit JSON. A mission the kit has rebuilt
                (missions/<name>.json with a block "mk") is read from that JSON and its own script, because that is its source; every other one from
                the scene and the script of the stage / game (mk_extract.py). The mission's own edits (edits/<id>.json, mk_edit.py) are laid over it.
  model(mis)    the table for the page (JSON-able): map, land and depth pictures, units with ranges and "fixed / may be exchanged / may be upgraded",
                bases, forts, paths, places, zones of the scene (capture, landing, mines, spawn), zones the script asks for, steps, objectives, texts
  names()       every single-player mission of the menu: [(menu id, scene id, title, group)], the kit's own that are in no menu behind them

Who may be changed (unit page before a mission, src/x64/clean/own/menu/order_of_battle*.h; missiontree side block of the player):
  fixed      the class is not in `changeables`
  exchange   it is, and the page has another class of the same Type to offer: Unlock = true, in unitlib.lua, a race of the side (Japanese: Japan and
             Germany, else USA, GB, Netherlands, France), carrier planes only for carrier planes
  upgrade    one of those offers is worth more than the class itself (VehicleClass Cost)
  none       in `changeables`, but there is nothing to offer: the player sees the row and can change nothing
All distances in engine metres; x east, z north; heading 0 = north.
"""
import collections, functools, json, math, os, re, struct, sys, zlib
from pathlib import Path

import numpy as np

import mklib as M
import mk_extract as X
import mk_ranges

EDITS = M.HERE / 'edits'
RACES = {'Japanese': (1, 4), 'Allied': (2, 3, 5, 6)}
LAN = {'en': 'englishauthentic', 'ja': 'bsp_ja', 'zh-TW': 'bsp_zh_tw', 'th': 'bsp_th', 'vi': 'bsp_vi'}


# ----------------------------------------------------------------------------------------------- which mission
def rel_scene(sid):
    """the .scn of a scene id; the training grounds of the menu lie outside scenes/missions: their id is the whole path"""
    return (sid if sid.lower().startswith('universe/') else 'universe/scenes/missions/' + sid) + '.scn'


def scene_file(sid): return M.game_path(rel_scene(sid))


def canon_id(sid):
    p = scene_file(sid)
    return re.sub(r'(?i)^universe/scenes/missions/', '', M.rel_of(p))[:-4] if p else sid


PLAIN_TREE = M.mission_tree


def _tree(plain=PLAIN_TREE):
    """a row of the menu may end in ".scn " (USN11 does): the scene id without it"""
    return [dict(m, scene_id=re.sub(r'(?i)\.scn$', '', m['scene_id'].strip()).strip()) for m in plain()]


M.mission_tree = functools.lru_cache(maxsize=1)(_tree)
M.scene_file, M.canon_id = scene_file, canon_id                   # mk_extract asks these


def kit_files():
    """{scene id in small letters: path} of the kit's own missions"""
    out = {}
    for p in sorted(M.MISSIONS.glob('*.json')):
        try: js = json.load(open(p, encoding='utf-8'))
        except ValueError: continue
        if js.get('mk'): out[js['id'].lower()] = p
    return out


def names():
    out, seen = [], set()
    for m in M.mission_tree():
        out.append((m['id'], m['scene_id'].strip(), m['name'], m['group'])); seen.add(m['scene_id'].strip().lower())
    for sid, p in kit_files().items():
        if sid not in seen: js = json.load(open(p, encoding='utf-8')); out.append((js.get('tree_id') or p.stem, js['id'], js['title'], 'missionkit'))
    return out


def find_id(name):
    """scene id of a menu id, a scene id or a .scn path; a text that says what is near when there is none"""
    n = str(name).replace('\\', '/').strip()
    m = re.search(r'(?i)universe/scenes/missions/(.+?)\.scn$', n)
    if m: n = m.group(1)
    if n.lower().endswith('.scn'): n = n[:-4]
    rows = names()
    for tid, sid, title, _ in rows:
        if n.lower() in (str(tid).lower(), sid.lower()): return sid
    if M.scene_file(n): return n
    tail = [sid for _, sid, _, _ in rows if sid.lower().split('/')[-1] == n.lower()]
    if len(tail) == 1: return tail[0]
    near = [('%s = %s' % (t, s)) for t, s, _, _ in rows if n.lower() in s.lower() or n.lower() in str(t).lower()]
    raise SystemExit('mk: no mission %r. %s' % (name, 'Near: ' + ', '.join(near[:8]) if near else 'mk.py view --list shows all of them.'))


class Mission: pass


def unedited_text(rel):
    p = M.game_path(rel)
    return (p, open(p, 'rb').read().decode('latin-1')) if p else (None, '')


def load(name, edits=True):
    """js (missionkit description), scene (parse), lua (text of the script) + where each came from; edits = lay edits/<id>.json over it; or a list
    of edits to lay over it instead"""
    import mk_edit
    s = Mission(); s.kit = None; s.json_path = None
    if str(name).lower().endswith('.json') and os.path.isfile(name):
        s.js = json.load(open(name, encoding='utf-8'), object_pairs_hook=collections.OrderedDict)
        if s.js.get('format') != M.FORMAT: raise SystemExit('mk: %s is no %s file' % (name, M.FORMAT))
        s.json_path = Path(name)
        if s.js.get('mk'): s.kit = s.js['mk']
        s.id = s.js['id']
    else:
        s.id = M.canon_id(find_id(name)); s.js = None
        k = kit_files().get(s.id.lower())
        if k: return load(str(k), edits)
    s.scn_rel = rel_scene(s.id)
    s.scn_path = M.scene_file(s.id)
    if not s.scn_path: raise SystemExit('mk: %s has no scene in this data (%s). A mission made by a layer needs --from STAGE.' % (s.id, s.scn_rel))
    s.scn_text = M.read_text(s.scn_path)
    s.edits = edits if isinstance(edits, list) else mk_edit.stored(s.id) if edits and not s.kit else []
    if s.edits: s.scn_text = mk_edit.patch_scene(s.scn_text, s.edits)
    s.scene = M.parse_scene(s.scn_path, s.scn_text)
    if s.js is None: s.js = extract(s, X.extract)
    lost_forts(s); never_made(s)
    s.lua_rel = (s.js.get('source') or {}).get('lua')
    s.lua_file, s.lua, s.lua_how = None, '', 'none'
    if s.kit and s.kit.get('script'):
        import mk_script
        own = M.HERE / s.kit['script']
        try: s.lua = mk_script.text(s.js); s.lua_file = own; s.lua_how = 'own'
        except SystemExit: pass
    if not s.lua and s.lua_rel:
        s.lua_file, s.lua = unedited_text(s.lua_rel)
        if s.lua: s.lua_how = 'game'
        if s.edits: s.lua = mk_edit.patch_script(s.lua, s.edits, s.lua_rel)
    s.player = s.js.get('player_party') or 'Allied'
    s.world = M.World.from_scene(s.scene)
    return s


def never_made(s):
    """GenerateInGame = false on a unit that is not hidden: it stands in the scene file and the game never makes it. It must not be on the map, in a count or in a finding"""
    flags = collections.defaultdict(list)
    for e in s.scene['ents']:
        if e.name: flags[e.name, e.kind].append(M.val(e, 'GenerateInGame', True) is False and not M.val(e, 'Hidden', False))
    if not any(any(v) for v in flags.values()): return
    for rows in (s.js.get('units', []), s.js.get('bases', [])):
        for u, k in zip(rows, nth(rows, lambda r: (r['name'], r.get('kind') or r.get('type')))):
            v = flags.get((u['name'], u.get('kind') or u.get('type'))) or [x for (n, _), w in flags.items() if n == u['name'] for x in w]
            if k < len(v) and v[k]: u['removed'] = u['never'] = True


def lost_forts(s):
    """mk_extract leaves out a fort whose gun is 0 in its class list; that list does not know every gun (coastal_gun_us: 6045 m). With the ranges of the game they are back"""
    have = {b['name'] for b in s.js.get('bases', [])}; C = classes()
    for e in s.scene['ents']:
        if e.kind != 'LandFort' or not e.name or e.name in have or e.world is None: continue
        cls = M.val(e, 'Type'); cid = C.id_of('LandFortClasses', cls) if cls else None; gun = mk_ranges.of(cid).get('gun') if cid is not None else 0
        if gun: s.js.setdefault('bases', []).append(dict(name=e.name, side=M.side_of(e) or 'Neutral', type='LandFort', cls=cls, class_id=cid, x=M.r1(e.world[3, 0]), z=M.r1(e.world[3, 2]), capturable=False, found=True,
                                                         hidden=bool(M.val(e, 'Hidden', False))))


def extract(s, make):
    """mk_extract reads the files by their path: give it the patched text when the mission has edits"""
    if not s.edits: return make(s.id, classes(), False)
    import mk_edit
    keep_p, keep_r = M.parse_scene, M.read_text
    def parse(path, text=None): return keep_p(path, s.scn_text if str(path) == str(s.scn_path) else text)
    def read(p):
        t = keep_r(p); rel = M.rel_of(p)
        return mk_edit.patch_script(t, s.edits, rel) if any(e['what'] == 'number' and e['file'].lower() == rel.lower() for e in s.edits) else t
    M.parse_scene, M.read_text = parse, read
    try: return make(s.id, classes(), False)
    finally: M.parse_scene, M.read_text = keep_p, keep_r


@functools.lru_cache(maxsize=1)
def classes(): return M.Classes()


# ----------------------------------------------------------------------------------------------- classes the unit page can offer
@functools.lru_cache(maxsize=1)
def worth():
    """{class id: (Type, race, Unlock, Cost, visible name)}; cached (the class table takes seconds to read)"""
    key = M._srcs_key([M.VC]) + '|w1'; cp = M.CACHE / 'worth.json'
    if cp.exists():
        try:
            d = json.load(open(cp, encoding='utf-8'))
            if d['key'] == key: return {int(k): tuple(v) for k, v in d['rows'].items()}
        except (ValueError, KeyError, OSError): pass
    rows = {}
    for k, v in M.lua_load(M.game_path(M.VC)).get('VehicleClass', {}).items():
        if isinstance(k, float) and isinstance(v, dict):
            rows[int(k)] = (v.get('Type'), int(v.get('Race') or 0) if isinstance(v.get('Race'), float) else 0, v.get('Unlock') is True, v.get('Cost') if isinstance(v.get('Cost'), float) else 0.0,
                            v.get('Name') if isinstance(v.get('Name'), str) else v.get('Comment') if isinstance(v.get('Comment'), str) else '')
    M.CACHE.mkdir(parents=True, exist_ok=True); M.save_cache(cp, dict(key=key, rows=rows), separators=(',', ':'))
    return rows


@functools.lru_cache(maxsize=None)
def offers(cid, side):
    """[(class id, worth more than cid)] the page offers for a changeable class of this side"""
    W, C = worth(), classes()
    own = W.get(cid)
    if not own: return []
    lib = M.unitlib_ids(); races = RACES.get(side, ()); out = []
    carrier = own[0] in M.PLANE_TYPES and M.carrier_capable(cid, C.get(cid) or {})
    for i, w in W.items():
        if i == cid or w[0] != own[0] or not w[2] or i not in lib or w[1] not in races: continue
        if carrier and not M.carrier_capable(i, C.get(i) or {}): continue
        out.append((i, w[3] > own[3]))
    return sorted(out)


# ----------------------------------------------------------------------------------------------- texts
def lan_tools():
    sys.path.insert(0, str(M.HERE.parent / 'loc'))
    try: import lan; return lan
    finally: sys.path.pop(0)


@functools.lru_cache(maxsize=1)
def lockit():
    """{language: {id: text}} of the stage / game"""
    lan = lan_tools(); out = {}
    for code, f in LAN.items():
        p = M.game_path('lockit/%s.lan' % f)
        out[code] = {}
        for q in [p] + [M.game_path('lockit/%s.lan%d' % (f, n)) for n in range(99)]:                # as the game reads them: a later file overwrites
            try: out[code].update(lan.read_lan(str(q)) if q else ())
            except ValueError as x: print('mk: %s: %s' % (q, x), file=sys.stderr)
    return out


@functools.lru_cache(maxsize=1)
def thai():
    """{private-use character: cluster} to show the Thai texts as they are read (the language files hold them encoded for the game's fonts)"""
    p = os.environ.get('MK_THAI_TABLE') or (M.STAGE / 'loc_report' / 'thai_clusters.tsv' if M.STAGE else None); lan = lan_tools()
    if p and os.path.isfile(p): return {chr(int(r['code'], 16)): r['cluster'] for r in lan.read_tsv(str(p))}
    # no table: the clusters of each text of data/loc/th.tsv stand beside the codes of its record (as mk_compile.thai_table does it for the game's own file)
    import unicodedata
    import mk_compile
    L, fonts = mk_compile.loc()['layer'], mk_compile.loc()['fonts']; tsv = M.HERE.parents[1] / 'data' / 'loc' / 'th.tsv'; out, recs = {}, lockit()['th']
    if not (L and fonts and tsv.exists()): return {}
    for r in lan.read_tsv(str(tsv)):
        pieces = fonts.thai_clusters(L.thai_breaks(unicodedata.normalize('NFC', r['text']), '')); enc = recs.get(r['id']) or ''
        if len(pieces) == len(enc):
            for (piece, cl), ch in zip(pieces, enc):
                if cl and 0xE000 <= ord(ch) <= 0xF8FF: out.setdefault(ch, piece)
    return out


def plain(code, t):
    """the text as the translators write it: in Thai a '|' where a line may break (data/loc/th.tsv)"""
    if code == 'th' and t:
        t = ''.join(thai().get(c, c) for c in t).replace('\u200b', '|')
    return t


KEY = re.compile(r'^[A-Za-z_]\w*\.[\w.\-]+$')


@functools.lru_cache(maxsize=1)
def loc_tools():
    sys.path.insert(0, str(M.HERE.parent / 'loc'))
    try: import lua_shown, strings; return lua_shown, strings
    finally: sys.path.pop(0)


@functools.lru_cache(maxsize=1)
def common_scripts():
    return {'scripts/global/%s.lua' % n: M.read_text(p) for n in ('luamw_init', 'commandhelpers', 'timetable', 'messagesender') if (p := M.game_path('scripts/global/%s.lua' % n))}


def shown(s):
    """[(id, line, English of the script, is a name)]: every text the script brings to the screen, traced to the function that draws it (tools/loc/lua_shown.py). A text written in the
    script itself is looked up under L.<hash of it> (localization_resolve_key.cpp); a key under itself. Second value: [(line, text with %1)] put together at run time"""
    trace, strings = loc_tools(); rel = s.lua_rel or 'scripts/missions/x.lua'; out, made = collections.OrderedDict(), []
    if not s.lua: return [], []
    for x in trace.shown({**common_scripts(), rel: s.lua}):
        if x.file != rel: continue
        if x.literal is None: made.append((x.line, x.template)); continue
        for part in x.literal.split('|'):
            q = part.lstrip('^')
            if KEY.match(q) and not re.search(r'\s', q): out.setdefault(low_ids().get(q.lower(), q), (x.line, '', x.sink == 'SetGuiName'))
        for q in strings.text_parts(x.literal): out.setdefault(strings.literal_id(q), (x.line, q, x.sink == 'SetGuiName'))
    return [(k, *v) for k, v in out.items()], made


def text_ids(s):
    """[(id, line, English of the script or '')]: what the script shows, and every other language key it names (subtitles, names)"""
    out = collections.OrderedDict((k, (n, en)) for k, n, en, _ in shown(s)[0]); low = low_ids()
    for n, l in enumerate(s.lua.split('\n'), 1):
        for t in re.findall(r'"([^"\n]+)"', l.split('--')[0]):
            if KEY.match(t) and t.lower() in low: out.setdefault(low[t.lower()], (n, ''))
    return [(k, n, en) for k, (n, en) in out.items()]


def texts(s):
    """[{id, src, en, ja, zh-TW, th, vi, json: a string of the kit's own JSON}]"""
    out = []; L = lockit()
    for k, v in (s.js.get('strings') or {}).items():
        if isinstance(v, dict): out.append(dict(id=k, json=True, **{c: v.get(c, '') for c in M.LANGS}))
    have = {(s.kit or {}).get('key_prefix', '') + r['id'] for r in out} | {r['id'] for r in out}
    ed = {(e['id'], e['lang']): e['set'] for e in s.edits if e['what'] == 'text'}
    for k, line, en in text_ids(s):
        if k.split('.', 1)[-1] in have: continue
        out.append(dict(id=k, src='lua:%d' % line, **{c: ed.get((k, c), plain(c, L[c].get(k, ''))) or (en if c == 'en' else '') for c in M.LANGS}))
    return out


# ----------------------------------------------------------------------------------------------- pictures of land and depth
# upper bound of a class (m, ground above the sea; below 0 = depth), colour. The first one is not drawn: deep, or no height map at all (the open sea)
BANDS = [(-30, None), (-15, (201, 224, 236)), (-8, (184, 214, 230)), (-4, (163, 201, 221)), (-2, (139, 186, 209)), (0.0, (116, 170, 190)),
         (4, (226, 214, 170)), (25, (201, 203, 150)), (75, (170, 186, 128)), (150, (143, 166, 112)), (300, (150, 144, 112)), (1e9, (178, 170, 152))]
FIRST_LAND = 6


def png8(idx, pal, alpha):
    """bytes of an 8-bit palette PNG"""
    h, w = idx.shape
    raw = np.zeros((h, w + 1), np.uint8); raw[:, 1:] = idx
    chunk = lambda t, b: struct.pack('>I', len(b)) + t + b + struct.pack('>I', zlib.crc32(t + b) & 0xffffffff)
    return (b'\x89PNG\r\n\x1a\n' + chunk(b'IHDR', struct.pack('>IIBBBBB', w, h, 8, 3, 0, 0, 0)) + chunk(b'PLTE', bytes(sum(pal, ()))) + chunk(b'tRNS', bytes(alpha))
            + chunk(b'IDAT', zlib.compress(raw.tobytes(), 9)) + chunk(b'IEND', b''))


def bands(h):
    """index of the class of each height"""
    return np.searchsorted(np.array([b[0] for b in BANDS]), h, side='left').astype(np.uint8)


def land(s, limit=1500):
    """[{uri, x0, z0, x1, z1}]: one picture per landscape, as fine as its height map (18.75 m) up to `limit` pixels a side; places covered twice take the higher ground, as in the game"""
    import base64
    out = []
    for t, W, _, T in s.world.parts:
        r, c = np.nonzero(np.nan_to_num(t.m, nan=-50.0) > BANDS[0][0])
        if not len(r): continue
        lx, lz = c * t.cell - t.off[0], r * t.cell - t.off[1]
        P = np.stack([lx, np.zeros_like(lx), lz], -1) @ W[:3, :3] + T
        x0, z0, x1, z1 = P[:, 0].min() - 40, P[:, 2].min() - 40, P[:, 0].max() + 40, P[:, 2].max() + 40
        span = max(x1 - x0, z1 - z0); step = max(t.cell * float(np.linalg.norm(W[0, :3])), span / limit)
        w, h = max(8, int((x1 - x0) / step)), max(8, int((z1 - z0) / step))
        idx = bands(s.world.raster(x0, z0, x1, z1, w, h))
        pal = [b[1] or (0, 0, 0) for b in BANDS]
        out.append(dict(uri='data:image/png;base64,' + base64.b64encode(png8(idx, pal, [0] + [255] * (len(BANDS) - 1))).decode(), x0=round(x0), z0=round(z0), x1=round(x1), z1=round(z1)))
    return out


# ----------------------------------------------------------------------------------------------- the table
def nth(rows, key=lambda r: (r['name'], r.get('kind'))):
    """number of each row among those with the same name and kind: with it the editor finds the entity again"""
    c = collections.Counter(); out = []
    for r in rows: k = key(r); out.append(c[k]); c[k] += 1
    return out


def role_of_unit(s, u, rows):
    """(fixed | exchange | upgrade | none | script | '', [offers])"""
    if u['side'] != s.player or u.get('cat') not in ('ship', 'plane'): return '', []
    if u.get('ai_only'): return 'script', []
    if rows is None: return 'fixed', []
    if u.get('class_id') not in rows: return 'fixed', []
    o = offers(u['class_id'], s.player)
    if not o: return 'none', []
    return ('upgrade' if any(b for _, b in o) else 'exchange'), [i for i, _ in o]


def scene_zones(s):
    """what lies on the map without a script: capture and landing circles of the bases, landing points, mines, spawn points"""
    out = []; num = lambda e, k: float(re.findall(r'-?[\d.]+', str(M.val(e, k) or 0))[0])
    for e in s.scene['ents']:
        if e.world is None: continue
        x, z = (M.r1(v) for v in e.pos)
        if e.kind == 'CommandBuilding':
            for k, kind in (('LandingRange', 'landing'), ('CaptureRange', 'capture')):
                r = num(e, k)
                if r > 0: out.append(dict(kind=kind, name=e.name, x=x, z=z, r=M.r1(r)))
        elif e.kind in ('LandingPoint', 'WaterMine', 'SpawnPoint'): out.append(dict(kind={'LandingPoint': 'land_at', 'WaterMine': 'mine', 'SpawnPoint': 'spawn'}[e.kind], name=e.name, x=x, z=z, r=0))
        elif e.kind in ('ObjectiveArea', 'Area'): out.append(dict(kind='area', name=e.name, x=x, z=z, r=M.r1(num(e, 'Radius')) if 'Radius' in e.props else 0))
    return out


def label(t):
    """a name of the class table or the menu as the player reads it (Vietnamese, else English); '' when it is a key without a text"""
    if not t or not KEY.match(t): return t or ''
    L = lockit(); k = low_ids().get(t.lower())
    return (L['vi'].get(k) or L['en'].get(k) or '') if k else ''


@functools.lru_cache(maxsize=1)
def low_ids(): return {k.lower(): k for k in lockit()['en']}


def class_name(c, cid):
    c = c or {}
    return label(c.get('name')) or c.get('enum') or str(cid)


def model(s, pictures=True, findings=None):
    import mk_ask, mk_edit, mk_ranges
    js = s.js; mp = js.get('map') or {}; half = 2 if mp.get('border_full_width', True) else 1; C = classes()
    us = js.get('unit_select') or {}; rows = None
    if us.get('rows'): rows = {r['class_id'] for r in us['rows'] if r.get('kind') == 'changeable'}
    elif js.get('tree_id'):
        t = M.tree_entry(s.id); b = (t or {}).get('sides', {}).get(s.player.lower()); rows = set(b['changeables']) if b else None
    wave = {}
    for st in js.get('stages', []):
        for w in st.get('waves', []):
            for n in (w.get('units') or next((g.get('units', []) for g in js.get('groups', []) if g['id'] == w.get('group')), [])): wave.setdefault(n, st.get('n'))
    def rng(cid, u):                                             # the radar of the day of the battle, as the game gives it
        if cid is None: return {}
        r = {k: v for k, v in mk_ranges.of(cid).items() if k in ('gun', 'gun2', 'aa', 'torp', 'missile', 'sam', 'sight', 'sonar') and v}
        return dict(r, radar=round(d)) if (d := mk_ranges.radar_on(cid, s.scn_rel, u['name'])) else r
    units = []; live = js.get('units', []); num = nth(live)
    for u, k in zip(live, num):
        if u.get('removed'): continue
        c = C.get(u.get('class_id')) or {}; fix, off = role_of_unit(s, u, rows)
        r = rng(u.get('class_id'), u)
        if (u.get('ranges') or {}).get('air'): r['air'] = u['ranges']['air']
        units.append(dict(n=u['name'], k=k, kind=u.get('kind'), s=u.get('side') or 'Neutral', c=u.get('class') or c.get('enum') or '?', cn=class_name(c, u.get('class') or '?'), ci=u.get('class_id'), t=u.get('type') or '?', cat=u.get('cat', 'ship'),
                          x=u['x'], z=u['z'], h=u.get('hdg') or 0, y=u.get('y'), hid=bool(u.get('hidden')), w=wave.get(u['name']), g=u.get('group'), r=r, L=u.get('length') or 0, d=mk_ranges.of(u.get('class_id')).get('draft') if u.get('cat', 'ship') == 'ship' else None, fix=fix, off=off[:40], noff=len(off),
                          par=u.get('parent'), copy=u.get('copy_of'), wing=u.get('wing'), planes=stock(u.get('planes')), path=u.get('path')))
    bases = []; bl = js.get('bases', [])
    for b, k in zip(bl, nth(bl, lambda r: (r['name'], r.get('type')))):
        if b.get('removed'): continue
        r = rng(b.get('class_id'), b) if b.get('class_id') else {}
        if (b.get('ranges') or {}).get('air'): r['air'] = b['ranges']['air']
        bases.append(dict(n=b['name'], k=k, t=b.get('type'), s=b.get('side') or 'Neutral', c=b.get('class'), x=b['x'], z=b['z'], cap=bool(b.get('capturable')), r=r, par=b.get('parent'), hid=bool(b.get('hidden')), planes=stock(b.get('planes'))))
    used = {g.get('path') for g in js.get('groups', []) if g.get('path')} | {o.get('path') for st in js.get('stages', []) for o in st.get('orders', [])} | {w.get('path') for st in js.get('stages', []) for w in st.get('waves', [])}
    named = set(re.findall(r'"([^"\n]+)"', s.lua))
    paths = [dict(n=p['name'], k=k, p=p['points'], par=p.get('parent'), use=p['name'] in used or p['name'] in named, new=bool(p.get('new'))) for p, k in zip(js.get('paths', []), nth(js.get('paths', []), lambda r: r['name']))]
    paths = [p for p in paths if p['use'] or not p['par']]                                  # taxiways and roads of a landscape nobody names
    points = [dict(n=p['name'], k=k, x=p['x'], z=p['z'], par=p.get('parent'), use=p['name'] in named) for p, k in zip(js.get('points', []), nth(js.get('points', []), lambda r: (r['name'], r.get('kind')))) if p.get('kind') != 'SpawnPoint']
    ask = mk_ask.read(js, s.lua, s.lua_rel or '') if s.lua else dict(zones=[], numbers=[], steps=[], objectives=[], ends=[], unread=[])
    lines = s.lua.split('\n')
    for n in ask['numbers']: n['hash'] = mk_edit.line_hash(lines[n['line'] - 1])          # the editor finds the line again by it
    names = {i: class_name(C.get(i), i) for u in units for i in u['off']} | {b['class_id']: class_name(C.get(b['class_id']), b['class_id']) for b in us.get('lock') or []}
    return dict(format='missionkit-view/1', id=s.id, menu=js.get('tree_id'), title=label(js.get('title')) or js.get('title'), date=js.get('date'), player=s.player, kind=js.get('kind'), kit=bool(s.kit),
                src=dict(scn=s.scn_rel, scn_sha=sha(s.scn_text), lua=s.lua_rel, lua_how=s.lua_how, lua_file=M.rel_of(s.lua_file, M.HERE) if s.lua_how == 'own' else s.lua_rel, lua_sha=sha(s.lua), json=s.json_path.name if s.json_path else None),
                map=dict(bx=(mp.get('border_x') or 0) / half, bz=(mp.get('border_y') or 0) / half, nav=mp.get('nav_half'), fog=mp.get('fog_end')),
                land=land(s) if pictures else [], bands=[[b[0], b[1]] for b in BANDS], first_land=FIRST_LAND, units=units, bases=bases, paths=paths, points=points, zones=scene_zones(s),
                never=[r['name'] for r in [*live, *bl] if r.get('never')], asks=ask['zones'], numbers=ask['numbers'], steps=ask['steps'], objectives=ask['objectives'], ends=ask['ends'], unread=ask['unread'],
                stages=json_numbers(s), select=dict(rows=us.get('rows') or [], bonus=us.get('lock') or []), names=names, texts=texts(s), groups=[dict(id=g['id'], s=g.get('side'), leader=g.get('leader'), n=len(g.get('units', [])), role=g.get('role'), stage=g.get('stage'), spawn=g.get('spawn'), path=g.get('path')) for g in js.get('groups', [])],
                counts=counts(units), notes=js.get('notes', []), findings=findings if findings is not None else [], edits=len(s.edits))


def counts(units):
    c = collections.Counter((u['s'], u['cat'] if u['cat'] != 'ship' else u['t'], u['hid']) for u in units)
    return [[*k, v] for k, v in sorted(c.items())]


def stock(p):
    """'40 Wildcat, 12 Dauntless' of a carrier or an airfield"""
    if not p: return None
    rows = [*(p.get('stock') or []), *(p.get('slots') or [])]
    c = collections.OrderedDict()
    for r in p.get('stock') or rows: c[r.get('class') or r.get('cls')] = c.get(r.get('class') or r.get('cls'), 0) + r['count']
    return ', '.join('%d %s' % (n, k) for k, n in c.items())


def json_numbers(s):
    """the numbers of a kit mission's own JSON that a maker may turn: [{path, value, unit, what}] (times of stages and waves, rules)"""
    if not s.kit: return []
    out = []
    say = {'t': ('s', 'giây sau khi chặng bắt đầu'), 'delay': ('s', 'giây chờ thêm'), 'max_delay': ('s', 'chờ lâu nhất'), 'max_hold': ('s', 'chờ tàu hộ tống lâu nhất'), 'margin': ('m', 'khoảng chờ'),
           'min_enemy_dist': ('m', 'chỉ hiện khi địch xa hơn'), 'factor': ('x', 'tăng tốc thời gian'), 'contact_range': ('m', 'tầm tính là chạm địch'), 'calm_s': ('s', 'yên bao lâu thì tăng tốc'), 'safety': ('m', 'khoảng an toàn')}
    def walk(v, path, where):
        if isinstance(v, dict):
            for k, x in v.items():
                w = where
                if k == 'waves': w = where + ', đợt'
                if isinstance(x, (int, float)) and not isinstance(x, bool) and k in say: out.append(dict(path=path + [k], value=x, unit=say[k][0], what='%s: %s' % (w, say[k][1])))
                elif isinstance(x, (dict, list)): walk(x, path + [k], {'start': where + ', bắt đầu', 'end': where + ', kết thúc'}.get(k, w))
        elif isinstance(v, list):
            for i, x in enumerate(v): walk(x, path + [i], where + (' %s' % x['group'] if isinstance(x, dict) and x.get('group') else ''))
    for i, st in enumerate(s.js.get('stages', [])): walk(st, ['stages', i], 'Chặng %s' % st.get('n'))
    fields = (s.js.get('rules') or {}).get('fields') or {}
    def rules(v, path):
        for k, x in (v.items() if isinstance(v, dict) else enumerate(v)):
            if path == ['rules'] and k == 'fields': continue
            if isinstance(x, (int, float)) and not isinstance(x, bool): out.append(dict(path=path + [k], value=x, unit='other', what='Luật %s' % ' / '.join(str(p) for p in path[1:] + [k]) + (': %s' % fields[k] if k in fields else '')))
            elif isinstance(x, (dict, list)): rules(x, path + [k])
    rules(s.js.get('rules') or {}, ['rules'])
    return out


def sha(t):
    import hashlib
    return hashlib.sha1(t.encode('latin-1', 'replace')).hexdigest()[:12]
