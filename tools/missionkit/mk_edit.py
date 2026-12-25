"""mk_edit.py - change a mission in the page and put the changes back into the mission's own layer.

  mk.py edit MISSION [--out FILE.html]     the page of `mk.py view` with editing switched on: drag units, points of paths and places, type numbers, times and
                                           texts; its button "Lưu" gives a file <mission>.edit.json
  mk.py edit apply FILE.edit.json [--dry]  puts it back, reads the mission again and compares: every value must be there, else nothing is kept
  mk.py edit list | show MISSION | revert MISSION
  mk.py edit stage OUT                     the changed game files of all missions with edits into the folder OUT (an overlay): what the release layer
                                           tools/scale_release_stage/kitedit_layer.py runs
Where the changes go ("the mission's own layer"):
  a mission of the kit (missions/<name>.json with "mk")   into that JSON and into its own script lua/<name>.*; `mk.py compile` takes it from there
  every other mission                                     into edits/<scene id>.json. Git holds no text of the game: a line of a script is named by its number
                                                          and a hash, an old text of the player by a hash. `mk.py view` and `check` lay it over the mission at once
An edit holds what was there ("was"). When the scene or script says something else today, the edit is refused with the place: nothing is guessed.
A line of a script that only moved is found again by its hash.
  {"what": "unit"|"point", "name", "kind", "k", "was": {"x","z","hdg","hidden"}, "set": {..}}    k = number among those with that name (0 = first)
  {"what": "path", "name", "k", "was": {"points"}, "set": {"points"}}                           the same number of points
  {"what": "map", "was": {"border_x"..}, "set": {..}}                                            whole width in metres
  {"what": "number", "file", "line", "col", "hash", "was": "400", "set": "600"}                  a number of the script; col from 0
  {"what": "json", "path": ["stages", 1, "end", "t"], "was": 900, "set": 600}                    a number of a kit mission's JSON
  {"what": "text", "id", "lang", "was" | "was_hash", "set"}
Not possible here (the page says so): bases, forts and landscapes (they stand on the ground they were made for); new units: see README.md, copy_of.
"""
import argparse, collections, copy, hashlib, json, math, os, re, sys
from pathlib import Path

import numpy as np

import mklib as M

FORMAT = 'missionkit-edit/1'
NEAR = 1.6                                                       # the page holds whole metres
LANGS = M.LANGS
NEEDS = {'unit': ('name', 'kind', 'was', 'set'), 'point': ('name', 'was', 'set'), 'path': ('name', 'was', 'set'), 'map': ('was', 'set'), 'number': ('file', 'line', 'col', 'hash', 'was', 'set'), 'json': ('path', 'was', 'set'), 'text': ('id', 'lang', 'set')}
NUMBER = re.compile(r'^-?(\d+\.?\d*|\.\d+)$')
UNIT_KEYS = ('x', 'z', 'hdg', 'hidden')


class EditError(SystemExit): pass


def folder(): return Path(os.environ.get('MK_EDITS') or M.HERE / 'edits')
def store(sid): return folder() / (M.file_id(sid) + '.json')
def h12(t): return hashlib.sha1(t.encode('utf-8', 'surrogatepass')).hexdigest()[:12]
def line_hash(l): return h12(l.strip())


def stored(sid):
    p = store(sid)
    if not p.exists(): return []
    js = json.load(open(p, encoding='utf-8'))
    if js.get('format') != FORMAT: raise EditError('%s: no %s file' % (p, FORMAT))
    return js['edits']


# ----------------------------------------------------------------------------------------------- the scene
def tokens(line, new):
    """the line with some of its numbers replaced {index: value}; the rest stays as it is, byte for byte"""
    out, last = [], 0
    for i, m in enumerate(re.finditer(M.NUM, line)):
        if i in new: out += [line[last:m.start()], num4(new[i])]; last = m.end()
    return ''.join(out) + line[last:]


def num4(v):
    t = '%.4f' % v
    return '0.0000' if t == '-0.0000' else t


def pick(sc, e, kinds, where):
    """the entity an edit means: name, kind and the place it had"""
    same = [x for x in sc['ents'] if x.name == e['name'] and x.kind in kinds and x.world is not None]
    if not same: raise EditError('%s: the scene has no %s of this name' % (where, '/'.join(kinds)))
    if e['what'] == 'path': fits = [x for x in same if points_equal(M.path_world(x), e['was']['points'])]
    else: fits = [x for x in same if 'x' not in e['was'] or math.hypot(x.pos[0] - e['was']['x'], x.pos[1] - e['was']['z']) <= NEAR]
    if not fits:
        at = 'other points' if e['what'] == 'path' else 'at %s' % ', '.join('%.0f %.0f' % x.pos for x in same[:3])
        raise EditError('%s: the scene has it %s, the edit was made for %s' % (where, at, e['was'].get('points') if e['what'] == 'path' else '%s %s' % (e['was']['x'], e['was']['z'])))
    if len(fits) == 1: return fits[0]
    k = same[e['k']] if e.get('k', 0) < len(same) else None
    return k if k in fits else fits[0]


def points_equal(a, b): return len(a) == len(b) and all(math.hypot(p[0] - q[0], p[1] - q[1]) <= NEAR for p, q in zip(a, b))


def patch_scene(text, edits):
    """the scene with the edits; every other byte as it was"""
    todo = [e for e in edits if e['what'] in ('unit', 'point', 'path', 'map')]
    if not todo: return text
    sc = M.parse_scene('', text); lines = list(sc['lines']); ins = {}
    for e in todo:
        s = e['set']; where = '%s %s' % (e['what'], e.get('name', ''))
        if e['what'] == 'map':
            for key, field in (('border_x', 'Map/BorderSizeX'), ('border_y', 'Map/BorderSizeY')):
                if key not in s: continue
                n = next((v for k, v in sc['hlines'].items() if k.endswith(field)), None); have = M.header_num(sc['header'], field)
                if n is None or abs(have - e['was'][key]) > 1: raise EditError('map: %s is %s in the scene, the edit was made for %s' % (key, have, e['was'][key]))
                lines[n] = tokens(lines[n], {0: float(s[key])})
            continue
        x = pick(sc, e, ('Path',) if e['what'] == 'path' else ('NavPoint',) if e['what'] == 'point' else (e['kind'],), where)
        par = sc['ents'][x.parent].world if x.parent is not None and sc['ents'][x.parent].world is not None else np.eye(4)
        if e['what'] == 'path':
            if len(s['points']) != len(x.points): raise EditError('%s: %d points, the scene has %d' % (where, len(s['points']), len(x.points)))
            inv = np.linalg.inv(x.world)
            for (px, py, pz, n), old, new in zip(x.points, e['was']['points'], s['points']):
                if old == new: continue
                w = np.array([px, py, pz, 1.0]) @ x.world; w[0] += new[0] - old[0]; w[2] += new[1] - old[1]; q = w @ inv
                i = lines[n].index('V3') + 2; lines[n] = lines[n][:i] + tokens(lines[n][i:], {0: q[0], 2: q[2]} if x.parent is None else {0: q[0], 1: q[1], 2: q[2]})
            continue
        w = x.world.copy(); new = {}
        if 'hdg' in s:
            if 'hdg' in e['was'] and M.angle_diff(x.hdg(), e['was']['hdg']) > 1.5: raise EditError('%s: heading %d in the scene, the edit was made for %s' % (where, x.hdg(), e['was']['hdg']))
            a = math.radians(s['hdg'] - x.hdg()); c, n = math.cos(a), math.sin(a)
            w[:3, :3] = w[:3, :3] @ np.array([[c, 0, -n], [0, 1, 0], [n, 0, c]])
        if 'x' in s or 'z' in s: w[3, 0] += s.get('x', e['was'].get('x')) - e['was']['x']; w[3, 2] += s.get('z', e['was'].get('z')) - e['was']['z']
        f = w @ np.linalg.inv(par)
        if 'hdg' in s: new.update({r * 4 + c: f[r, c] for r in range(3) for c in range(3)})
        if 'x' in s or 'z' in s: new.update({12: f[3, 0], 14: f[3, 2]} if x.parent is None else {12: f[3, 0], 13: f[3, 1], 14: f[3, 2]})
        if new: lines[x.fline] = tokens(lines[x.fline], new)
        if 'hidden' in s:
            have = bool(M.val(x, 'Hidden', False))
            if 'hidden' in e['was'] and have != e['was']['hidden']: raise EditError('%s: hidden is %s in the scene' % (where, have))
            body = range(x.line, x.end + 1); stop = next((y.line for y in sc['ents'] if y.parent == x.i), x.end + 1)
            n = next((i for i in body if i < stop and re.match(r'\s*Hidden = B ', lines[i])), None)
            if n is not None: lines[n] = re.sub(r'B\s+(true|false)', 'B ' + str(bool(s['hidden'])).lower(), lines[n], count=1)
            elif s['hidden']:
                n = next((i for i in body if i < stop and re.match(r'\s*properties \(', lines[i])), None)
                if n is None: raise EditError('%s: no properties in the scene, cannot hide it' % where)
                while '{' not in lines[n]: n += 1
                ins.setdefault(n, []).append(re.match(r'\s*', lines[n + 1])[0] + 'Hidden = B true ;' + ('\r' if lines[n].endswith('\r') else ''))
    out = []
    for i, l in enumerate(lines): out.append(l); out += ins.get(i, [])
    return '\n'.join(out)


# ----------------------------------------------------------------------------------------------- the script
def find_line(lines, e):
    n = e['line'] - 1
    if 0 <= n < len(lines) and line_hash(lines[n]) == e['hash']: return n
    hit = [i for i, l in enumerate(lines) if line_hash(l) == e['hash']]
    if len(hit) == 1: return hit[0]
    raise EditError('%s line %d: %s' % (e['file'], e['line'], 'the line is not there any more' if not hit else 'the line moved and stands there %d times' % len(hit)))


def patch_script(text, edits, rel):
    todo = [e for e in edits if e['what'] == 'number' and e['file'].lower() == (rel or '').lower()]
    if not todo: return text
    lines = text.split('\n'); by = collections.defaultdict(list)
    for e in todo: by[find_line(lines, e)].append(e)
    for n, es in by.items():
        l = lines[n]; ind = len(l) - len(l.lstrip())
        for e in sorted(es, key=lambda e: -e['col']):
            c = e['col'] - e.get('indent', ind) + ind                             # the same line, indented otherwise
            if l[c:c + len(e['was'])] != e['was']: raise EditError('%s line %d: %r stands where the edit wants %r' % (rel, n + 1, l[c:c + len(e['was'])], e['was']))
            if re.match(r'[\w.]', l[c + len(e['was']):c + len(e['was']) + 1]): raise EditError('%s line %d: %r is only a part of the number there' % (rel, n + 1, e['was']))
            if not NUMBER.match(e['set']): raise EditError('%s line %d: %r is no number' % (rel, n + 1, e['set']))
            l = l[:c] + e['set'] + l[c + len(e['was']):]
        lines[n] = l
    return '\n'.join(lines)


# ----------------------------------------------------------------------------------------------- what the page saved
def key_of(e):
    w = e['what']
    if w in ('unit', 'point', 'path'): return (w, e.get('kind'), e['name'], e.get('k', 0))
    if w == 'number': return (w, e['file'].lower(), e['line'], e['col'])
    if w == 'json': return (w, tuple(e['path']))
    if w == 'text': return (w, e['id'], e['lang'])
    return (w,)


def read_file(p):
    js = json.load(open(p, encoding='utf-8'))
    if js.get('format') != FORMAT or not isinstance(js.get('edits'), list) or not js.get('id'): raise EditError('%s: no %s file' % (p, FORMAT))
    seen = set()
    for e in js['edits']:
        if not isinstance(e, dict) or e.get('what') not in NEEDS: raise EditError('%s: unknown kind of edit %r' % (p, e.get('what') if isinstance(e, dict) else e))
        if [k for k in NEEDS[e['what']] if k not in e]: raise EditError('%s: %s without %s' % (p, e['what'], ', '.join(k for k in NEEDS[e['what']] if k not in e)))
        if e['what'] == 'number' and not (isinstance(e['set'], str) and NUMBER.match(e['set'])): raise EditError('%s: %s line %s: %r is no number' % (p, e['file'], e['line'], e['set']))
        if e['what'] == 'unit' and not set(e['set']) <= set(UNIT_KEYS): raise EditError('%s: %s: only %s can change' % (p, e['name'], ', '.join(UNIT_KEYS)))
        for v in ([e['set'].get(k) for k in ('x', 'z', 'hdg') if k in e['set']] if e['what'] in ('unit', 'point') else []):
            if not isinstance(v, (int, float)) or isinstance(v, bool) or not math.isfinite(v) or abs(v) > 1e6: raise EditError('%s: %s: %r is no place' % (p, e['name'], v))
        if e['what'] == 'text' and e['lang'] not in LANGS: raise EditError('%s: %s: unknown language %r' % (p, e['id'], e['lang']))
        if e['what'] == 'text' and not str(e['set']).strip(): raise EditError('%s: %s (%s): an empty text' % (p, e['id'], e['lang']))
        if key_of(e) in seen: raise EditError('%s: two edits of the same thing: %s' % (p, key_of(e)))
        seen.add(key_of(e))
    return js


def merge(old, new):
    """edits on edits: the new ones were made on a page that already showed the old ones. A thing set back to what the game has leaves the list"""
    by = collections.OrderedDict((key_of(e), copy.deepcopy(e)) for e in old)
    for e in new:
        k = key_of(e); e = copy.deepcopy(e)
        if k in by:
            o = by[k]
            if isinstance(o['set'], dict):
                for f, v in e['set'].items():
                    now = o['set'].get(f, o['was'].get(f))
                    if f in o['set'] and not same(now, e['was'].get(f)): raise EditError('%s: %s is %s today, the page had %s' % (k, f, now, e['was'].get(f)))
                    if f not in o['was']: o['was'][f] = e['was'][f]
                    o['set'][f] = v
                o['set'] = {f: v for f, v in o['set'].items() if not same(v, o['was'][f])}
                if not o['set']: del by[k]
            elif e['what'] == 'text':
                if e.get('was') not in (None, o['set']): raise EditError('%s: the text is another one today' % (k,))
                o['set'] = e['set']
                if h12(e['set']) == o['was_hash']: del by[k]
            else:
                if o['set'] != e['was']: raise EditError('%s: %s today, the page had %s' % (k, o['set'], e['was']))
                o['set'] = e['set']
                if o['set'] == o['was']: del by[k]
        else: by[k] = e
    return list(by.values())


def same(a, b):
    if isinstance(a, list) and isinstance(b, list): return points_equal(a, b) if len(a) == len(b) else False
    return a == b


def rebase(old, new, original, rel):
    """number edits made on a patched script, told in the terms of the game's own line (its hash, its column, its number)"""
    lines = original.split('\n'); out = []
    for e in new:
        if e['what'] != 'number' or e['file'].lower() != (rel or '').lower(): out.append(e); continue
        mine = sorted((o for o in old if o['what'] == 'number' and o['file'].lower() == rel.lower() and find_line(lines, o) == e['line'] - 1), key=lambda o: o['col'])
        if not mine: out.append(e); continue
        shift = 0; hit = None
        for o in mine:                                                            # columns of the patched line -> the game's
            if o['col'] + shift < e['col']: shift += len(o['set']) - len(o['was'])
            elif o['col'] + shift == e['col']: hit = o; break
        col = e['col'] - shift; l = lines[e['line'] - 1]
        out.append(dict(e, col=col, hash=line_hash(l), line=e['line']) if not hit else dict(e, col=hit['col'], line=hit['line'], hash=hit['hash']))
    return out


# ----------------------------------------------------------------------------------------------- the kit's own missions
def json_writer(text, js):
    """the way this file is written, found by trying: the diff in git then shows the change and nothing else"""
    import mk_extract as X
    ways = [X.to_text] + [lambda v, i=i, e=e, n=n: json.dumps(v, ensure_ascii=e, indent=i) + n for i in (1, 2, 4) for e in (False, True) for n in ('\n', '')]
    for w in ways:
        if w(js) == text: return w
    return None


def patch_kit(jp, edits):
    """(new JSON text, {path of a script: new bytes})"""
    import mk_compile, mk_script
    text = open(jp, encoding='utf-8', newline='').read(); js = json.loads(text, object_pairs_hook=collections.OrderedDict)
    crlf = '\r\n' in text; way = json_writer(text.replace('\r\n', '\n'), js)
    if way is None: raise EditError('%s is not written in a way this tool can write again: change it by hand' % jp)
    U = {(u['name'], u.get('kind')): u for u in js['units']}; script_edits = []; nmt = []
    for e in edits:
        s, w = e['set'], e['what']
        if w == 'unit':
            u = U.get((e['name'], e.get('kind'))) or raise_(EditError('unit %s: not in %s' % (e['name'], jp.name)))
            if u.get('parent') and set(s) & {'x', 'z', 'hdg'}: raise EditError('unit %s hangs on %s: the compiler cannot move it' % (e['name'], u['parent']))
            for k, v in s.items():
                if not same_num(u.get(k, 0 if k != 'hidden' else False), e['was'].get(k)): raise EditError('unit %s: %s is %s in the JSON, the page had %s' % (e['name'], k, u.get(k), e['was'].get(k)))
                u[k] = v
        elif w == 'path':
            p = [p for p in js['paths'] if p['name'] == e['name']][e.get('k', 0):][:1] or raise_(EditError('path %s: not in %s' % (e['name'], jp.name)))
            if p[0]['points'] != e['was']['points']: raise EditError('path %s: other points in the JSON' % e['name'])
            p[0]['points'] = s['points']
        elif w == 'map':
            for k, v in s.items():
                if js['map'].get(k) != e['was'][k]: raise EditError('map: %s is %s in the JSON' % (k, js['map'].get(k)))
                js['map'][k] = v
        elif w == 'json':
            v = js
            for k in e['path'][:-1]: v = v[k]
            k = e['path'][-1]
            if v[k] != e['was']: raise EditError('%s: %s in the JSON, the page had %s' % (e['path'], v[k], e['was']))
            if not isinstance(s, (int, float)) or isinstance(s, bool): raise EditError('%s: %r is no number' % (e['path'], s))
            v[k] = s
        elif w == 'text':
            t = js.get('strings', {}).get(e['id']) or raise_(EditError('text %s: not one of this mission' % e['id']))
            if 'was' in e and t.get(e['lang'], '') != e['was']: raise EditError('text %s (%s): another one in the JSON' % (e['id'], e['lang']))
            if e['lang'] == 'en': nmt.append((e['id'], t.get('en', ''), s))
            t[e['lang']] = s
        elif w == 'number': script_edits.append(e)
        else: raise EditError('%s %s: places of the scene cannot be moved in a mission of the kit (the compiler keeps them)' % (w, e.get('name', '')))
    files = {}
    if script_edits or nmt:
        lua, rec = mk_script.paths(js)
        if not lua: raise EditError('this mission runs the game\'s own script: change numbers of the script in %s after `mk.py new --own-script`' % jp.name)
        plain_file = os.path.exists(lua) and not os.path.exists(rec)
        t = open(lua, 'rb').read().decode('latin-1') if plain_file else mk_script.text(js)
        for e in script_edits:
            if os.path.basename(e['file']) != os.path.basename(lua): raise EditError('%s: not this mission\'s script' % e['file'])
        t = patch_script(t, [dict(e, file='x') for e in script_edits], 'x')
        for k, old, new in nmt:                                                    # the script keeps the English text beside its key: C4 compares them
            def put(m): return m[1] + '"' + mk_compile.lua_str(new)[1:-1] + '"' + m[0][m.end(3) + 1 - m.start():] if m[2] == k else m[0]
            t = mk_compile.NMT_LINE.sub(put, t.replace('\r\n', '\n')) if '\r\n' not in t else mk_compile.NMT_LINE.sub(put, t.replace('\r\n', '\n')).replace('\n', '\r\n')
        if plain_file: files[lua] = t.encode('latin-1')
        else:
            files[rec] = ('\n'.join(mk_script.pack_lines(js['source']['lua'], mk_script._src(js, None), t.split('\n'))) + '\n').encode('latin-1')
            if os.path.exists(lua): files[lua] = t.encode('latin-1')
    out = way(js)
    return (out.replace('\n', '\r\n') if crlf else out), files


def raise_(x): raise x
def same_num(a, b): return a == b or (isinstance(a, (int, float)) and isinstance(b, (int, float)) and abs(a - b) < 1e-6)


# ----------------------------------------------------------------------------------------------- apply
def values(s, edits):
    """what the mission says today about everything the edits touch"""
    import mk_scene
    out = {}
    for e in edits:
        w = e['what']; k = key_of(e)
        if w == 'unit':
            us = [u for u in s.js['units'] if u['name'] == e['name'] and u.get('kind') == e.get('kind')]
            u = us[e.get('k', 0)] if e.get('k', 0) < len(us) else {}
            out[k] = {f: u.get(f, False if f == 'hidden' else None) for f in e['set']}
        elif w == 'point':
            ps = [p for p in s.js['points'] if p['name'] == e['name'] and p.get('kind') == 'NavPoint']
            out[k] = {f: ps[e.get('k', 0)].get(f) for f in e['set']} if e.get('k', 0) < len(ps) else {}
        elif w == 'path':
            ps = [p for p in s.js['paths'] if p['name'] == e['name']]
            out[k] = {'points': ps[e.get('k', 0)]['points']} if e.get('k', 0) < len(ps) else {}
        elif w == 'map': out[k] = {f: s.js['map'].get(f) for f in e['set']}
        elif w == 'number':
            l = s.lua.split('\n')[e['line'] - 1]; out[k] = l
        elif w == 'json':
            v = s.js
            for p in e['path']: v = v[p]
            out[k] = v
        elif w == 'text': out[k] = next((t[e['lang']] for t in mk_scene.texts(s) if t['id'] == e['id']), None)
    return out


def proof(s, edits):
    """faults: edits the mission does not show after they were applied"""
    bad = []; now = values(s, edits)
    for e in edits:
        v, k = now[key_of(e)], key_of(e)
        if e['what'] in ('unit', 'point', 'map'):
            for f, want in e['set'].items():
                got = v.get(f)
                ok = got is not None and (M.angle_diff(got, want) <= 1 if f == 'hdg' else got == want if f == 'hidden' else abs(got - want) <= 1)
                if not ok: bad.append('%s: %s is %s, wanted %s' % (k, f, got, want))
        elif e['what'] == 'path':
            if not points_equal(v.get('points', []), e['set']['points']): bad.append('%s: other points' % (k,))
        elif e['what'] == 'number':
            if e['set'] not in v: bad.append('%s: the line does not hold %s' % (k, e['set']))
        elif v != e['set']: bad.append('%s: is %r, wanted %r' % (k, v, e['set']))
    return bad


def apply(file, dry=False, out=print):
    """puts the edits of a file into the mission's own layer and proves it by reading the mission again; on any fault the files are as before"""
    import mk_scene
    js = read_file(file); edits = js['edits']
    if not edits: out('%s: no change in it' % file); return 0
    kit = mk_scene.kit_files().get(js['id'].lower())
    before = {}
    def put(p, data):
        p = Path(p); before[p] = p.read_bytes() if p.exists() else None
        p.parent.mkdir(parents=True, exist_ok=True); tmp = p.with_suffix('.tmp%d' % os.getpid()); tmp.write_bytes(data); os.replace(tmp, p)
    try:
        if kit:
            text, files = patch_kit(Path(kit), edits); put(kit, text.encode('utf-8'))
            for p, b in files.items(): put(p, b)
        else:
            old = stored(js['id']); s = mk_scene.load(js['id'], edits=False); L = None
            new = []
            for e in rebase(old, edits, s.lua, s.lua_rel):
                e = dict(e)
                if e['what'] == 'json': raise EditError('%s has no JSON of its own' % js['id'])
                if e['what'] == 'text':
                    L = L or mk_scene.lockit(); t = mk_scene.plain(e['lang'], L[e['lang']].get(e['id']))
                    if e['id'] not in L['en'] and e['id'] not in {k for k, _, _ in mk_scene.text_ids(s)}: raise EditError('text %s: the game has none of this name' % e['id'])
                    if e['lang'] == 'en' and not t: t = next(en for k, _, en in mk_scene.text_ids(s) if k == e['id'])      # written in the script itself
                    o = next((o for o in old if key_of(o) == key_of(e)), None)
                    if o is None and 'was' in e and (t or '') != e['was']: raise EditError('text %s (%s): the game has another one today' % (e['id'], e['lang']))
                    e['was_hash'] = o['was_hash'] if o else h12(t or '')
                if e['what'] == 'number': e['indent'] = len(s.lua.split('\n')[e['line'] - 1]) - len(s.lua.split('\n')[e['line'] - 1].lstrip()) if e['line'] <= s.lua.count('\n') + 1 else 0
                new.append(e)
            all_ = merge(old, new)
            for e in all_:
                if e['what'] == 'text': e.pop('was', None)                          # no text of the game in git
            if all_: put(store(js['id']), (json.dumps(dict(format=FORMAT, id=js['id'], edits=all_), ensure_ascii=False, indent=1) + '\n').encode('utf-8'))
            elif store(js['id']).exists(): before[store(js['id'])] = store(js['id']).read_bytes(); store(js['id']).unlink()
        bad = proof(mk_scene.load(js['id']), edits)
        if bad: raise EditError('read again, the mission does not show the change:\n  ' + '\n  '.join(bad[:10]))
    except BaseException:
        restore(before); raise
    if dry: restore(before); out('%s: %d changes fit (nothing written: --dry)' % (js['id'], len(edits))); return 0
    out('%s: %d changes put into %s and read back' % (js['id'], len(edits), ', '.join(M.rel_of(p, M.HERE) for p in before)))
    return 0


def restore(before):
    for p, b in before.items():
        if b is None: p.unlink(missing_ok=True)
        else: p.write_bytes(b)


# ----------------------------------------------------------------------------------------------- the release
def all_edited():
    return [json.load(open(p, encoding='utf-8')) for p in sorted(folder().glob('*.json'))] if folder().is_dir() else []


def stage(out, say=print, rows=None):
    """the changed files of every edited mission below OUT; the texts also as rows for the loc layer (beside OUT, or below `rows`). [paths]"""
    import mk_compile, mk_scene
    out = Path(out); wrote = []; texts = collections.defaultdict(dict)
    mk_scene.lockit.cache_clear()
    def put(rel, data):
        have = M.game_path(rel); rel = M.rel_of(have) if have else rel
        p = out / rel; p.parent.mkdir(parents=True, exist_ok=True); p.write_bytes(data); wrote.append(rel)
    for js in all_edited():
        s = mk_scene.load(js['id'], edits=False); es = js['edits']
        t = patch_scene(s.scn_text, es)
        if t != s.scn_text: put(s.scn_rel, t.encode('latin-1'))
        for f in sorted({e['file'] for e in es if e['what'] == 'number'}):
            p, old = mk_scene.unedited_text(f)
            if not p: raise EditError('%s: no script %s' % (js['id'], f))
            put(f, patch_script(old, es, f).encode('latin-1'))
        for e in es:
            if e['what'] != 'text': continue
            if e['lang'] in texts[e['id']] and texts[e['id']][e['lang']] != e['set']: raise EditError('text %s (%s): two missions want it differently' % (e['id'], e['lang']))
            have = mk_scene.plain(e['lang'], mk_scene.lockit()[e['lang']].get(e['id'])) or ''
            if h12(have) != e['was_hash'] and h12(next((en for k, _, en in mk_scene.text_ids(s) if k == e['id']), have)) != e['was_hash']: raise EditError('text %s (%s): the game has another one today' % (e['id'], e['lang']))
            texts[e['id']][e['lang']] = e['set']
    if texts:
        lan = mk_scene.lan_tools(); table = None; en = mk_scene.lockit()['en']
        for code, f in mk_scene.LAN.items():
            mine = {k: v[code] for k, v in texts.items() if code in v}
            if not mine: continue
            if code == 'th': table = table or {v: ord(k) for k, v in mk_scene.thai().items()}
            enc = {k: mk_compile.lang_text(code, v, table if code == 'th' else {}, en.get(k, '')) for k, v in mine.items()}; found = set()
            for n in [None, *range(99)]:                                           # a later file overwrites: the text goes wherever its id stands, a new one into the last
                rel = 'lockit/%s.lan%s' % (f, '' if n is None else n); q = M.game_path(rel)
                if not q: continue
                recs = lan.read_lan(str(q)); last = (rel, recs); hit = {i for i, _ in recs} & set(enc)
                if hit: found |= hit; put(rel, lan.lan_bytes([(i, enc.get(i, t)) for i, t in recs]))
            if set(enc) - found: rel, recs = last; put(rel, lan.lan_bytes([(i, enc.get(i, t)) for i, t in recs] + [(k, v) for k, v in enc.items() if k not in found]))
            d = (rows or out.parent) / 'kitedit_loc_rows'; d.mkdir(parents=True, exist_ok=True)
            lan.write_tsv(str(d / (code + '.tsv')), ['id', 'text'], [{'id': k, 'text': v} for k, v in sorted(mine.items())])
    say('kitedit: %d missions with edits, %d files' % (len(all_edited()), len(wrote)))
    return wrote


def main(argv=None):
    a = list(sys.argv[1:] if argv is None else argv)
    if not a or a[0] in ('-h', '--help'): print(__doc__); return 0 if a else 2
    if a[0] == 'apply':
        ap = argparse.ArgumentParser(prog='mk.py edit apply'); ap.add_argument('file'); ap.add_argument('--dry', action='store_true'); o = ap.parse_args(a[1:])
        return apply(o.file, o.dry)
    if a[0] == 'list':
        for js in all_edited(): print('%-44s %d changes' % (js['id'], len(js['edits'])))
        print('%d missions with edits in %s' % (len(all_edited()), folder())); return 0
    if a[0] in ('show', 'revert'):
        import mk_scene
        sid = M.canon_id(mk_scene.find_id(a[1])); es = stored(sid)
        for e in es: print(json.dumps({k: v for k, v in e.items() if k not in ('hash', 'was_hash')}, ensure_ascii=False))
        if a[0] == 'revert' and es: store(sid).unlink(); print('%s: %d changes taken out' % (sid, len(es)))
        elif not es: print('%s: no edits%s' % (sid, ' (a mission of the kit: its changes stand in its JSON, see git)' if sid.lower() in mk_scene.kit_files() else ''))
        return 0
    if a[0] == 'stage': stage(a[1]); return 0
    import mk_map
    return mk_map.main(a + ['--edit'])


if __name__ == '__main__': sys.exit(main())
