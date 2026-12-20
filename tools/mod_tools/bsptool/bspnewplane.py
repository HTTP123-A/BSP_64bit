"""bsptool classdb new-plane / export-plane: one JSON definition of a plane (or weapon) -> the Lua blocks of the class
tables (vehicleclasses, unitlib, deviceclasses + bulletclasses for arcade and realistic), as snippets and, with
--package, as a bsptool package built from the current game files (never installed by this command).

Definition (UTF-8 JSON; every class may be written in full ("fields") or as a copy of another class ("base" + "set")):
{
  "name": "F-15 Eagle",                        # package name = --package NAME
  "vehicles": [ {"id": 1024, "comment": "F-15 Eagle", "base": 1009, "set": {"Name": "F-15 Eagle", "MaxSpd": 160}} ],
  "devices":  [ {"id": 775, "mode": "arcade", "fields": {...}} ],          # mode: arcade | realistic | both
  "bullets":  [ {"id": 194, "mode": "both", "base": 6, "set": {...}} ],
  "unitlib":  [ {"vc": 1024, "group": 4, "after_vc": 1025, "comment": "USA - F-15", "fields": {...}} ]
}
Values: numbers, strings, true/false, null (= nil) as in JSON; a table with keys 1..n is a JSON array; other numeric keys
are written as digit strings ("34"); a call is {"$call": "DEG", "args": [90]}; an expression kept as text is
{"$raw": "globals.x"}. In "set" (merged into "base" key by key), {"$delete": true} removes a key and {"$replace": {...}}
replaces a whole table instead of merging into it.
Where a block goes: a class that already exists is replaced in place (same lines), a new class is added after the last
class of its file; a unitlib entry replaces the entry of the same VehicleClass or goes after the entry of "after_vc".
Every result is parsed again and compared with what was asked for, as the game sees it (last key wins)."""
import collections
import datetime
import json
import os
import re
import shutil
import tempfile

from bsptext import MOD, md5_bytes
from bsptargets import MAIN_GAME
import bspclassdb as K
import bspclassfix as F

PKG_DIR = os.path.join(MOD, 'tools', 'bsptool', 'packages')
OUT_DIR = os.path.join(MOD, 'tools', 'bsptool', 'reports', 'newplane')
FILES = {('vehicleclass', 'autoload'): ('autoload/vehicleclasses.lua', 'VehicleClass'),
         ('deviceclasses', 'arcade'): ('classtables/arcade/deviceclasses.lua', 'ArcadeTable'),
         ('deviceclasses', 'realistic'): ('classtables/realistic/deviceclasses.lua', 'RealisticTable'),
         ('bulletclasses', 'arcade'): ('classtables/arcade/bulletclasses.lua', 'ArcadeTable'),
         ('bulletclasses', 'realistic'): ('classtables/realistic/bulletclasses.lua', 'RealisticTable'),
         ('unitlib', 'autoload'): ('unitlib.lua', 'UnitLib')}
SECTION = {'vehicles': 'vehicleclass', 'devices': 'deviceclasses', 'bullets': 'bulletclasses'}


# ------------------------------------------------------------------ Codex value <-> definition JSON
def to_def(v):
    """Codex field value -> definition JSON (Lua semantics: repeated key = last wins)."""
    if isinstance(v, dict):
        if 'entries' in v:
            d = {}
            for e in v['entries']:
                k = K._id(e['key'])
                if isinstance(k, float):
                    raise ValueError(f'fractional table key {k}')
                key = str(k) if isinstance(k, int) else k
                d.pop(key, None)              # the last assignment wins and keeps its place
                d[key] = to_def(e['value'])
            if d and all(isinstance(K._id(e['key']), int) for e in v['entries']) and list(d) == [str(i) for i in range(1, len(d) + 1)]:
                return list(d.values())
            return d
        if '__call__' in v:
            return {'$call': v['__call__'], 'args': [to_def(a) for a in v.get('args', [])]}
        if '__raw__' in v:
            return {'$raw': v['__raw__']}
    if isinstance(v, float) and v.is_integer() and abs(v) < 1e15:
        return v                              # keep 5.0 as written (Lua: same number)
    return v


def _lua_str(s):
    return '"' + ''.join('\\' + c if c in '\\"' else '\\n' if c == '\n' else '\\%03d' % ord(c) if ord(c) < 32 or ord(c) == 127 else c
                         for c in s) + '"'


def _lua_num(x):
    if isinstance(x, bool):
        return 'true' if x else 'false'
    if isinstance(x, int):
        return str(x)
    r = repr(float(x))
    if r in ('inf', '-inf', 'nan'):
        raise ValueError(f'number {r} cannot be written in Lua')
    return r


def _is_special(v):
    return isinstance(v, dict) and any(k in v for k in ('$call', '$raw'))


def lua_value(v, ind):
    """definition JSON -> Lua text (tabs, one key per line, the game files' style)."""
    t = '\t' * ind
    if v is None:
        return 'nil'
    if isinstance(v, bool) or isinstance(v, (int, float)):
        return _lua_num(v)
    if isinstance(v, str):
        return _lua_str(v)
    if isinstance(v, dict) and '$call' in v:
        return v['$call'] + '(' + ', '.join(lua_value(a, ind) for a in v.get('args', [])) + ')'
    if isinstance(v, dict) and '$raw' in v:
        return v['$raw']
    items = list(enumerate(v, 1)) if isinstance(v, list) else list(v.items())
    if not items:
        return '{}'
    out = ['', t + '{']
    for k, x in items:
        if isinstance(k, int) or (isinstance(k, str) and re.fullmatch(r'-?\d+', k)):
            key = f'[{int(k)}]'
        else:
            key = f'[{_lua_str(k)}]'
        out.append(f'{t}\t{key} = {lua_value(x, ind + 1)},')
    out.append(t + '}')
    return '\n'.join(out)


def merge(base, over):
    if isinstance(over, dict) and '$replace' in over:
        return over['$replace']
    if isinstance(over, dict) and over.get('$delete'):
        return None
    if isinstance(base, list) and isinstance(over, dict) and not _is_special(over):
        base = {str(i): x for i, x in enumerate(base, 1)}
    if isinstance(base, dict) and not _is_special(base) and isinstance(over, dict) and not _is_special(over):
        out = dict(base)
        for k, x in over.items():
            if isinstance(x, dict) and x.get('$delete'):
                out.pop(k, None)
            else:
                out[k] = merge(out.get(k), x) if k in out else (x['$replace'] if isinstance(x, dict) and '$replace' in x else x)
        if out and list(out) == [str(i) for i in range(1, len(out) + 1)]:
            return list(out.values())
        return out
    return over


def diff_def(base, new):
    """Minimal "set" so that merge(base, set) == new."""
    if isinstance(base, list):
        base = {str(i): x for i, x in enumerate(base, 1)}
    n = {str(i): x for i, x in enumerate(new, 1)} if isinstance(new, list) else new
    if isinstance(base, dict) and isinstance(n, dict) and not _is_special(base) and not _is_special(n):
        out = {}
        for k in n:
            if k not in base:
                out[k] = n[k]
            elif base[k] != n[k]:
                sub = diff_def(base[k], n[k])
                out[k] = sub
        for k in base:
            if k not in n:
                out[k] = {'$delete': True}
        if isinstance(new, list) and len(new) < len(base):
            return {'$replace': new}
        return out
    return new


# ------------------------------------------------------------------ definition -> classes
def _view(db):
    v = {}
    for r in db['records']:
        key = tuple(r['key']) if isinstance(r['key'], list) else K._id(r['key'])
        v[r['family'], r['mode'], key] = r
    return v


def resolve(defn, db):
    """-> list of (family, mode, id, comment, fields-as-definition-JSON) + unitlib entries"""
    recs = _view(db)
    out = []
    for sec, fam in SECTION.items():
        for c in defn.get(sec, []):
            modes = ['autoload'] if fam == 'vehicleclass' else (['arcade', 'realistic'] if c.get('mode', 'arcade') == 'both' else [c.get('mode', 'arcade')])
            for mode in modes:
                if 'fields' in c:
                    fields = c['fields']
                else:
                    b = recs.get((fam, mode, c['base']))
                    if b is None:
                        raise ValueError(f'{sec} {c["id"]}: base {c["base"]} not found in {fam}/{mode}')
                    fields = merge(to_def(b['fields']), c.get('set', {}))
                out.append((fam, mode, c['id'], c.get('comment', ''), fields))
    for u in defn.get('unitlib', []):
        f = dict(u['fields'])
        f.setdefault('VehicleClass', u['vc'])
        out.append(('unitlib', 'autoload', u['vc'], u.get('comment', ''), f, u))
    return out


def block_text(fam, mode, cid, comment, fields, table):
    body = lua_value(fields, 0).lstrip('\n')
    if fam == 'unitlib':
        lines = lua_value(fields, 2).lstrip('\n').split('\n')
        lines[0] = lines[0] + (f' -- {comment}' if comment else '')
        lines[-1] += ','
        return '\n'.join(lines)
    head = f'{table}[{cid}] =' + (f' -- {comment}' if comment else '')
    return head + '\n' + body


def apply(defn, dt, say=print):
    """Builds patched copies of the class files. -> (staged dir, {rel: (old bytes, new bytes)}, blocks, placed)"""
    db, _ = K.build(dt)
    recs = _view(db)
    classes = resolve(defn, db)
    by_file = collections.defaultdict(list)       # rel -> [(first line, last line or None=insert after, text)]
    blocks = collections.defaultdict(list)
    placed = []
    for c in classes:
        fam, mode, cid, comment, fields = c[:5]
        rel, table = FILES[fam, mode]
        if fam == 'unitlib':
            u = c[5]
            cur = [r for r in db['records'] if r['family'] == 'unitlib' and K._id(dict((e['key'], e['value']) for e in r['fields']['entries']).get('VehicleClass')) == cid]
            text = block_text(fam, mode, cid, comment, fields, table)
            if cur:
                r = cur[0]; by_file[rel].append((r['line'], r['end'], text)); placed.append(f'{rel}: UnitLib VehicleClass {cid} thay tai dong {r["line"]}-{r["end"]}')
            else:
                anc = [r for r in db['records'] if r['family'] == 'unitlib' and K._id(dict((e['key'], e['value']) for e in r['fields']['entries']).get('VehicleClass')) == u.get('after_vc')]
                if not anc:
                    raise ValueError(f'unitlib: after_vc {u.get("after_vc")} not found')
                r = anc[0]; by_file[rel].append((r['end'], None, text)); placed.append(f'{rel}: UnitLib VehicleClass {cid} them sau dong {r["end"]} (sau VC {u["after_vc"]})')
            blocks[rel].append(text)
            continue
        text = block_text(fam, mode, cid, comment, fields, table)
        r = recs.get((fam, mode, cid))
        if r is not None:
            by_file[rel].append((r['line'], r['end'], text)); placed.append(f'{rel}: {table}[{cid}] thay tai dong {r["line"]}-{r["end"]}')
        else:
            last = max(x['end'] for x in db['records'] if x['file'] == rel)
            by_file[rel].append((last, None, '\n' + text)); placed.append(f'{rel}: {table}[{cid}] them moi sau dong {last}')
        blocks[rel].append(text)
    stage = tempfile.mkdtemp(prefix='newplane_')
    for rel in K.CLASS_FILES:
        src = os.path.join(dt, *rel.split('/'))
        if os.path.isfile(src):
            d = os.path.join(stage, *rel.split('/'))
            os.makedirs(os.path.dirname(d), exist_ok=True)
            shutil.copyfile(src, d)
    changed = {}
    for rel, eds in by_file.items():
        raw = open(os.path.join(dt, *rel.split('/')), 'rb').read()
        txt = raw.decode('latin-1')
        nl = '\r\n' if txt.count('\r\n') * 2 > txt.count('\n') else '\n'
        lines = txt.splitlines(keepends=True)
        for a, b, text in sorted(eds, key=lambda x: -x[0]):      # bottom-up keeps line numbers valid
            new = [s + nl for s in text.split('\n')]
            if b is None:
                lines[a:a] = new
            else:
                lines[a - 1:b] = new
        out = ''.join(lines).encode('latin-1')
        with open(os.path.join(stage, *rel.split('/')), 'wb') as f:
            f.write(out)
        changed[rel] = (raw, out)
    return stage, changed, blocks, placed, classes, db


def verify(classes, db0, stage):
    """Parse the patched files again: the asked classes must read back exactly; nothing else may change."""
    db1, _ = K.build(stage)
    v0, v1 = F.game_view(db0), F.game_view(db1)
    problems, others = [], []
    asked = set()
    want = {}
    for c in classes:
        fam, mode, cid, comment, fields = c[:5]
        if fam == 'unitlib':
            continue
        asked.add((fam, mode, cid))
        want[fam, mode, cid] = fields
    # unitlib: keys shift when an entry is inserted -> compare by VehicleClass
    def ul(v):
        return {f.get('VehicleClass'): f for (fam, m, k), f in v.items() if fam == 'unitlib'}
    u0, u1 = ul(v0), ul(v1)
    for c in classes:
        if c[0] == 'unitlib':
            got = u1.get(c[2])
            exp = F.effective(_def_to_codex(c[4]))
            for p, a, b in F.sem_diff(exp, got or {}):
                problems.append(f'unitlib VC {c[2]} {p}: asked {a}, file has {b}')
    for key, fields in want.items():
        exp = F.effective(_def_to_codex(fields))
        for p, a, b in F.sem_diff(exp, v1.get(key, {})):
            problems.append(f'{key[0]}/{key[1]}[{key[2]}] {p}: asked {a}, file has {b}')
    for key in set(v0) | set(v1):
        if key in asked or key[0] == 'unitlib':
            continue
        for p, a, b in F.sem_diff(v0.get(key, {}), v1.get(key, {})):
            others.append(f'{key[0]}/{key[1]}[{key[2]}] {p}: {a} -> {b}')
    for vc in set(u0) | set(u1):
        if vc in {c[2] for c in classes if c[0] == 'unitlib'}:
            continue
        for p, a, b in F.sem_diff(u0.get(vc, {}), u1.get(vc, {})):
            others.append(f'unitlib VC {vc} {p}: {a} -> {b}')
    return problems, others, db1


def _def_to_codex(v):
    """definition JSON -> Codex-shaped value (so F.effective can read it)."""
    if isinstance(v, list):
        return {'entries': [{'key': i, 'value': _def_to_codex(x)} for i, x in enumerate(v, 1)]}
    if isinstance(v, dict):
        if '$call' in v:
            return {'__call__': v['$call'], 'args': [_def_to_codex(a) for a in v.get('args', [])]}
        if '$raw' in v:
            return {'__raw__': v['$raw']}
        return {'entries': [{'key': int(k) if re.fullmatch(r'-?\d+', k) else k, 'value': _def_to_codex(x)} for k, x in v.items()]}
    return v


# ------------------------------------------------------------------ export (definition from the current tables)
def export(db, vc, base=None, deep=False):
    recs = _view(db)
    V = F.game_view(db)
    r = recs[('vehicleclass', 'autoload', vc)]
    plane = {'id': vc, 'comment': (r['names'].get('Comment') or r['names'].get('Name') or '')}
    full = to_def(r['fields'])
    if base is not None:
        plane['base'] = base
        plane['set'] = diff_def(to_def(recs[('vehicleclass', 'autoload', base)]['fields']), full)
    else:
        plane['fields'] = full
    d = {'name': str(r['names'].get('Name') or vc), 'vehicles': [plane], 'devices': [], 'bullets': [], 'unitlib': []}
    for u in db['records']:
        if u['family'] == 'unitlib':
            f = to_def(u['fields'])
            if isinstance(f, dict) and f.get('VehicleClass') == vc:
                d['unitlib'].append({'vc': vc, 'group': u['key'][0], 'comment': '', 'fields': f})
    if deep:
        devs, buls, vcs = set(), set(), set()
        e = V[('vehicleclass', 'autoload', vc)]
        for p in (e.get('Platforms') or {}).values():
            for g in (p.get('Gun') or {}).values():
                if isinstance(g, int) and g > 0:
                    devs.add(g)
        for st in (e.get('Equipments') or {}).values():
            for s in (st or {}).values():
                if isinstance(s, dict) and isinstance(s.get('Platform'), int):
                    devs.add(s['Platform'])
        for mode in ('arcade', 'realistic'):
            for g in sorted(devs):
                dv = V.get(('deviceclasses', mode, g))
                if dv:
                    for b in (dv.get('Bullet') or {}).values():
                        if isinstance(b, dict) and isinstance(b.get('Bullet'), int):
                            buls.add(b['Bullet'])
            for b in sorted(buls):
                bv = V.get(('bulletclasses', mode, b)) or {}
                for f in ('KamikazePlaneClass', 'DummyTargetVehicleClass'):
                    if isinstance(bv.get(f), int) and bv[f] > 0:
                        vcs.add(bv[f])
        for fam, ids, sec in (('deviceclasses', devs, 'devices'), ('bulletclasses', buls, 'bullets')):
            for i in sorted(ids):
                for mode in ('arcade', 'realistic'):
                    rr = recs.get((fam, mode, i))
                    if rr:
                        d[sec].append({'id': i, 'mode': mode, 'comment': rr['names'].get('Comment') or '', 'fields': to_def(rr['fields'])})
        for i in sorted(vcs - {vc}):
            rr = recs[('vehicleclass', 'autoload', i)]
            d['vehicles'].append({'id': i, 'comment': rr['names'].get('Comment') or '', 'fields': to_def(rr['fields'])})
    return d


# ------------------------------------------------------------------ commands
def cmd_export(a):
    dt = a.dir or os.path.join(a.game or MAIN_GAME, 'scripts', 'datatables')
    db, _ = K.build(dt)
    d = export(db, a.vc, a.base, a.deep)
    out = a.o or os.path.join(OUT_DIR, f'vc{a.vc}.json')
    os.makedirs(os.path.dirname(out), exist_ok=True)
    with open(out, 'w', encoding='utf-8', newline='\n') as f:
        json.dump(d, f, ensure_ascii=False, indent=1)
    print(f'{out}: vehicles {len(d["vehicles"])}, devices {len(d["devices"])}, bullets {len(d["bullets"])}, unitlib {len(d["unitlib"])}')
    return 0


def write_package(name, desc, changed, extra=(), pkg_dir=PKG_DIR):
    """packages\\<name>.json + its files: patched class files (with base_md5) and new files (model copies)."""
    man = {'name': name, 'description': desc,
           'status': f'CHUA THU (dung {datetime.datetime.now():%d/%m %H:%M}, chua cai)', 'targets': ['laptop', 'main'], 'files': []}
    for rel, (old, new) in changed.items():
        dst = os.path.join(pkg_dir, name.lower(), *rel.split('/'))
        os.makedirs(os.path.dirname(dst), exist_ok=True)
        with open(dst, 'wb') as f:
            f.write(new)
        man['files'].append({'src': f'{name.lower()}/{rel}', 'dst': f'scripts/datatables/{rel}', 'base_md5': md5_bytes(old),
                             'md5': md5_bytes(new)})
    for src, rel in extra:
        dst = os.path.join(pkg_dir, name.lower(), *rel.split('/'))
        os.makedirs(os.path.dirname(dst), exist_ok=True)
        shutil.copyfile(src, dst)
        man['files'].append({'src': f'{name.lower()}/{rel}', 'dst': rel, 'md5': md5_bytes(open(dst, 'rb').read())})
    p = os.path.join(pkg_dir, name.lower() + '.json')
    with open(p, 'w', encoding='utf-8', newline='\n') as f:
        json.dump(man, f, ensure_ascii=False, indent=2)
    return p


def cmd_new(a):
    import bspclone as C
    defn = json.load(open(a.json, encoding='utf-8')) if a.json else {}
    if a.from_vc is not None:
        defn.update({'from': a.from_vc, 'name': a.name or defn.get('name') or f'Copy of {a.from_vc}'})
        if a.vc is not None:
            defn['vc'] = a.vc
        if a.model_dst:
            defn['model'] = {'dst': a.model_dst, **({'src': a.model_src} if a.model_src else {})}
    if not defn:
        print(f'new-{a.kind}: give a definition JSON or --from VC')
        return 2
    if 'from' in defn:
        defn['kind'] = a.kind
    elif a.kind == 'ship':
        print('new-ship: only the clone form (--from VC or a JSON with "from")')
        return 2
    game = a.game or MAIN_GAME
    dt = a.dir or os.path.join(game, 'scripts', 'datatables')
    extra, cproblems = [], []
    if 'from' in defn:
        db, _ = K.build(dt)
        defn, extra, cproblems, cwarns, cinfo = C.build_definition(defn, db, game)
        for s in cinfo:
            print('  ' + s)
        for s in cwarns:
            print('  WARN ' + s)
        for s in cproblems:
            print('  PROBLEM ' + s)
    stage, changed, blocks, placed, classes, db0 = apply(defn, dt)
    try:
        problems, others, _ = verify(classes, db0, stage)
        ndiff = len(problems)
        problems = cproblems + problems
        label = os.path.splitext(os.path.basename(a.json))[0] if a.json else re.sub(r'\W+', '_', defn['name']).strip('_').lower()
        out = a.out or os.path.join(OUT_DIR, label)
        os.makedirs(out, exist_ok=True)
        for rel, bl in blocks.items():
            p = os.path.join(out, rel.replace('/', '__'))
            with open(p, 'wb') as f:
                f.write(('\r\n\r\n'.join(b.replace('\n', '\r\n') for b in bl) + '\r\n').encode('latin-1'))
            print(f'blocks: {p}')
        for s in placed:
            print('  ' + s)
        print(f'check (parsed again, as the game reads it): {ndiff} differences from the definition, '
              f'{len(others)} changes in other classes')
        for s in problems[len(cproblems):][:40]:
            print('  ASKED != FILE', s)
        for s in others[:40]:
            print('  OTHER CHANGED', s)
        if a.package and not problems and not others:
            name = a.package.upper()
            src = os.path.basename(a.json) if a.json else f'--from {defn.get("vehicles", [{}])[0].get("id")}'
            p = write_package(name, f'{defn.get("name", name)}: sinh bang bsptool classdb new-plane ({src})', changed, extra,
                              a.pkg_dir or PKG_DIR)
            print(f'package: {p} (not installed; next: bsptool verify {name}, bsptool install {name} --dry-run)')
        elif a.package:
            print('package NOT written: the check found problems')
        return 1 if problems or others else 0
    finally:
        shutil.rmtree(stage, ignore_errors=True)


def register(cs):
    for kind in ('plane', 'ship'):
        _add_new(cs, kind)
    _register_export(cs)


def _add_new(cs, kind):
    hlp = ('plane/weapon definition (JSON) -> Lua blocks for the class tables (+ optional package)' if kind == 'plane' else
           'new ship cloned from an existing one (--from VC or JSON with "from"; hardpoints with "direction") -> blocks + package')
    n = cs.add_parser(f'new-{kind}', help=hlp)
    n.add_argument('json', nargs='?', help='definition JSON (full form, or clone form with "from")')
    n.add_argument('--from', dest='from_vc', type=int, help='clone this vehicle class (see bspclone.py)')
    n.add_argument('--name'); n.add_argument('--vc', type=int, help='new VehicleClass id (default: next free)')
    n.add_argument('--model-dst', help='new model path in the game, e.g. models/planes/us/f-15x.mmod')
    n.add_argument('--model-src', help='local .mmod for it (default: copy of the template model)')
    n.add_argument('--pkg-dir', help='where packages go (default packages\\)')
    n.add_argument('--game', help='game folder for models and default tables (read only)')
    n.add_argument('--dir', help='datatables folder to build against (default: <game>\\scripts\\datatables, read only)')
    n.add_argument('--out', help='folder for the generated blocks (default reports\\newplane\\<json name>)')
    n.add_argument('--package', help='also write packages\\<name>.json with the patched class files (not installed)')
    n.set_defaults(fn=cmd_new, kind=kind)


def _register_export(cs):
    e = cs.add_parser('export-plane', help='write the definition JSON of an existing vehicle class (start point for a new one)')
    e.add_argument('vc', type=int)
    e.add_argument('--base', type=int, help='write the plane as base + set (only what differs from this class)')
    e.add_argument('--deep', action='store_true', help='also its devices, bullets and missile classes (full fields)')
    e.add_argument('--game'); e.add_argument('--dir'); e.add_argument('-o')
    e.set_defaults(fn=cmd_export)
