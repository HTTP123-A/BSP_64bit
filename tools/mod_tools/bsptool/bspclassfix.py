"""bsptool classdb fixpkg: builds fix packages for the class-table findings of `classdb check` from the CURRENT game
files (they change often: other sessions edit vehicleclasses.lua), so the packages are rebuilt, never hand-edited.

What the game does with each finding (checked 07/12):
- a class assigned twice (ArcadeTable[355] = {...} twice) or a key written twice inside one table constructor
  ([34] = {...} twice in Platforms): Lua keeps the LAST one, the first is dead text;
- Mass = "25,03": the exe reads class numbers with lua_type(L,-1) == LUA_TNUMBER first (0xB66330), a string fails
  that test and the default is used (bullet Mass: fldz at 0x6E94A0 -> 0.0, stored at bullet class +0x4C).

Fixes (every line keeps its place, so line numbers in the files do not move):
- dead duplicate (identical to the one Lua keeps, or a whole dead class block): lines commented out with "-- CLASSFIX dup "
  -> the game sees exactly the same tables;
- duplicate with different content: only with a decision in DECISIONS (e.g. Fubuki 1944 depth charges), else reported
  and left alone;
- comma number string: written as a Lua number.
Every package is verified: the patched files are parsed again and compared with the originals as the game sees them
(last key wins); the difference must be exactly the intended one."""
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

PKG_DIR = os.path.join(MOD, 'tools', 'bsptool', 'packages')
SRC_DIR = os.path.join(PKG_DIR, 'classfix')
PREFIX = '-- CLASSFIX dup '

# Duplicates with different content need a decision. (file, record key, parent path, dup key, Name of the entry) -> new key
DECISIONS = {
    # Fubuki 1944: DC A / DC B were written on keys 34/35 (copied from Akizuki/Shimakaze where 34/35 are the stern slots).
    # On fubuki.mmod slots 34/35 are the rear side AA mounts (x -4.27/+4.23, z -38.9/-37.8, "AA 3 -- bal hatso"/"AA 4 --
    # jobb hatso") and the free stern slots are 30/31 (x -1.06/+1.44, z -63.2/-63.0), like Minekaze/Hayate DC on 30/31.
    ('autoload/vehicleclasses.lua', 73, 'Platforms', 34, 'DC A'): 30,
    ('autoload/vehicleclasses.lua', 73, 'Platforms', 35, 'DC B'): 31,
}

# which package each file goes to
PACKAGES = {
    'CLASSFIX_MASS': ('Mass viet bang chuoi co dau phay -> so (dan 8 va 1002 5in HVAR: game dang doc Mass = 0)',
                      ['classtables/arcade/bulletclasses.lua', 'classtables/realistic/bulletclasses.lua']),
    'CLASSFIX_DEVDUP': ('Device ID trung 355/375/514 va BackSpeedFact trung: comment khoi chet (game giu ban sau, khong doi hanh vi)',
                        ['classtables/arcade/deviceclasses.lua', 'classtables/realistic/deviceclasses.lua']),
    'CLASSFIX_VCDUP': ('Platforms trung: VC 59 [11] va VC 812 [17] giong het -> comment ban chet; VC 73 Fubuki 1944 DC A/B 34/35 -> 30/31 '
                       '(tra lai 2 ung AA 3/AA 4, bom chim ra duoi tau)',
                       ['autoload/vehicleclasses.lua']),
}


# ------------------------------------------------------------------ the tables as the game sees them
def effective(v):
    """Codex field value -> plain value with Lua semantics (repeated key: last wins; Platform(pc, ..) = pc)."""
    if isinstance(v, dict):
        if 'entries' in v:
            out = {}
            for e in v['entries']:
                out[K._id(e['key'])] = effective(e['value'])
            return out
        if '__call__' in v:
            if v['__call__'] in K.PC_CALLS and v.get('args'):
                return effective(v['args'][0])
            return ('call', v['__call__'], tuple(json.dumps(a, sort_keys=True) for a in v.get('args', [])))
        return ('raw', v.get('__raw__', json.dumps(v, sort_keys=True)))
    if isinstance(v, float) and v.is_integer():
        return int(v)
    return v


def game_view(db, mode_filter=None):
    """{(family, mode, key): effective fields} - for a class assigned twice the last assignment wins."""
    out = {}
    for r in db['records']:
        if isinstance(r['key'], list):
            key = tuple(r['key'])
        else:
            key = K._id(r['key'])
        if mode_filter and r['mode'] not in mode_filter:
            continue
        out[r['family'], r['mode'], key] = effective(r['fields'])
    return out


def sem_diff(a, b, path=''):
    """Yields (path, old, new) between two effective values. Missing = '<none>'."""
    if isinstance(a, dict) and isinstance(b, dict):
        for k in list(a.keys()) + [k for k in b.keys() if k not in a]:
            p = f'{path}[{k}]' if isinstance(k, (int, float)) else (f'{path}.{k}' if path else str(k))
            if k not in a:
                yield p, '<none>', _short(b[k])
            elif k not in b:
                yield p, _short(a[k]), '<none>'
            else:
                yield from sem_diff(a[k], b[k], p)
    elif a != b:
        yield path, _short(a), _short(b)


def _short(v):
    s = json.dumps(v, default=str) if not isinstance(v, str) else repr(v)
    return s if len(s) < 120 else s[:117] + '...'


# ------------------------------------------------------------------ finding the edits
def _dups_in(fields, path=''):
    """Repeated keys inside one table constructor -> (parent path, key, [entries in file order])."""
    groups = collections.defaultdict(list)
    for e in fields.get('entries', []):
        groups[K._id(e['key'])].append(e)
    for k, es in groups.items():
        if len(es) > 1:
            yield path, k, es
    for e in fields.get('entries', []):
        v = e['value']
        if isinstance(v, dict) and 'entries' in v:
            k = K._id(e['key'])
            yield from _dups_in(v, f'{path}[{k}]' if isinstance(k, (int, float)) else (f'{path}.{k}' if path else str(k)))


def _name(v):
    if isinstance(v, dict):
        for e in v.get('entries', []):
            if e['key'] in ('Name', 'Comment') and isinstance(e['value'], str):
                return e['value']
    return None


def plan_edits(db, files):
    """-> (edits {file: [(kind, first, last, info)]}, notes [text], skipped [text])"""
    edits = collections.defaultdict(list)
    notes, skipped = [], []
    recs = [r for r in db['records'] if r['file'] in files]
    # 1. classes assigned twice in the same file/table: all but the last are dead
    by = collections.defaultdict(list)
    for r in recs:
        if not isinstance(r['key'], list):
            by[r['file'], r['table'], K._id(r['key'])].append(r)
    for (f, t, k), rs in sorted(by.items(), key=lambda x: (x[0][0], x[0][2] if isinstance(x[0][2], int) else 0)):
        if len(rs) < 2:
            continue
        keep = rs[-1]
        for r in rs[:-1]:
            same = effective(r['fields']) == effective(keep['fields'])
            edits[f].append(('comment', r['line'], r['end'],
                             f'{t}[{k}] dong {r["line"]}-{r["end"]} ({_name(r["fields"]) or "?"}) bi {t}[{k}] dong {keep["line"]} '
                             f'({_name(keep["fields"]) or "?"}) de len' + (' - giong het' if same else '')))
    dead = {(f, a, b) for f, es in edits.items() for _, a, b, _ in es}
    # 2. keys written twice inside one table (not inside a class block that is dead anyway)
    for r in recs:
        if (r['file'], r['line'], r['end']) in dead:
            continue
        for parent, k, es in _dups_in(r['fields']):
            keep = es[-1]
            for e in es[:-1]:
                if effective(e['value']) == effective(keep['value']):
                    edits[r['file']].append(('comment', e['line'], e['end'],
                                             f'{r["table"]}[{r["key"]}].{parent}[{k}] dong {e["line"]} giong het dong {keep["line"]}'))
                    continue
                # different content: the LAST one (what Lua keeps) is the one a decision may move away
                d = DECISIONS.get((r['file'], K._id(r['key']), parent, k, _name(keep['value'])))
                if d is not None:
                    edits[r['file']].append(('rekey', keep['line'], keep['line'], (k, d,
                                             f'{r["table"]}[{r["key"]}].{parent}[{k}] "{_name(keep["value"])}" dong {keep["line"]} '
                                             f'de len "{_name(e["value"])}" dong {e["line"]} -> doi khoa thanh [{d}]')))
                else:
                    skipped.append(f'{r["file"]}:{e["line"]} {r["table"]}[{r["key"]}].{parent}[{k}] "{_name(e["value"])}" bi '
                                   f'"{_name(keep["value"])}" (dong {keep["line"]}) de len, noi dung khac: can quyet dinh, KHONG sua')
    # 3. comma numbers
    for r in recs:
        for p, e in K._walk(r['fields']):
            v = e['value']
            if isinstance(v, str) and re.fullmatch(r'\s*-?\d+,\d+\s*', v):
                edits[r['file']].append(('number', e['line'], e['line'], (v, v.strip().replace(',', '.'),
                                         f'{r["table"]}[{r["key"]}] {p} = "{v}" -> {v.strip().replace(",", ".")}')))
    return edits, notes, skipped


def apply_edits(raw: bytes, edits):
    """raw file bytes (28591) + edits -> new bytes. Line count and line endings are kept."""
    lines = raw.decode('latin-1').splitlines(keepends=True)
    done = []
    for kind, a, b, info in sorted(edits, key=lambda x: x[1]):
        if kind == 'comment':
            if lines[b - 1].strip()[:1] not in ('}', '[', '"') and a != b:
                raise RuntimeError(f'line {b}: expected the end of a table, got {lines[b - 1].strip()[:60]!r}')
            for i in range(a - 1, b):
                if lines[i].startswith(PREFIX):
                    raise RuntimeError(f'line {i + 1} already commented')
                lines[i] = PREFIX + lines[i]
            done.append(info)
        elif kind == 'rekey':
            old, new, text = info
            ln = lines[a - 1]
            pat = re.compile(r'^(\s*)\[' + str(old) + r'\](\s*=)')
            if not pat.match(ln):
                raise RuntimeError(f'line {a}: expected "[{old}] =", got {ln.strip()[:60]!r}')
            lines[a - 1] = pat.sub(lambda m: f'{m.group(1)}[{new}]{m.group(2)}', ln, count=1)
            done.append(text)
        elif kind == 'number':
            old, new, text = info
            ln = lines[a - 1]
            q = f'"{old}"'
            if ln.count(q) != 1:
                raise RuntimeError(f'line {a}: expected exactly one {q}, got {ln.strip()[:60]!r}')
            lines[a - 1] = ln.replace(q, new)
            done.append(text)
    return ''.join(lines).encode('latin-1'), done


# ------------------------------------------------------------------ the command
def build_packages(game=None, only=None, say=print):
    game = game or MAIN_GAME
    dt = os.path.join(game, 'scripts', 'datatables')
    db0, _ = K.build(dt)
    files = [f for n, (_, fs) in PACKAGES.items() if not only or n in only for f in fs]
    edits, notes, skipped = plan_edits(db0, set(files))
    # patched copy of the class files
    stage = tempfile.mkdtemp(prefix='classfix_')
    result = {}
    try:
        for rel in K.CLASS_FILES:
            src = os.path.join(dt, *rel.split('/'))
            if os.path.isfile(src):
                d = os.path.join(stage, *rel.split('/'))
                os.makedirs(os.path.dirname(d), exist_ok=True)
                shutil.copyfile(src, d)
        for rel in files:
            raw = open(os.path.join(dt, *rel.split('/')), 'rb').read()
            new, done = apply_edits(raw, edits.get(rel, []))
            with open(os.path.join(stage, *rel.split('/')), 'wb') as f:
                f.write(new)
            result[rel] = (raw, new, done)
        db1, _ = K.build(stage)
        res1 = K.check(db1, K.game_mode(game))
    finally:
        shutil.rmtree(stage, ignore_errors=True)
    # what the game sees, before -> after
    v0, v1 = game_view(db0), game_view(db1)
    diff = []
    for key in list(v0.keys()) + [k for k in v1 if k not in v0]:
        if key[0] in ('deviceclasses', 'bulletclasses', 'vehicleclass', 'unitlib'):
            for p, a, b in sem_diff(v0.get(key, {}), v1.get(key, {})):
                diff.append((key, p, a, b))
    # packages
    pk = []
    for name, (desc, fs) in PACKAGES.items():
        if only and name not in only:
            continue
        man = {'name': name, 'description': desc, 'status': 'CHUA THU (dung bang bsptool classdb fixpkg '
               f'{datetime.datetime.now():%d/%m %H:%M}, chua cai)', 'targets': ['laptop', 'main'], 'files': []}
        for rel in fs:
            raw, new, done = result[rel]
            if not done:
                continue
            out = os.path.join(SRC_DIR, name.lower(), *rel.split('/'))
            os.makedirs(os.path.dirname(out), exist_ok=True)
            with open(out, 'wb') as f:
                f.write(new)
            man['files'].append({'src': f'classfix/{name.lower()}/{rel}', 'dst': f'scripts/datatables/{rel}',
                                 'base_md5': md5_bytes(raw), 'changes': done})
        if man['files']:
            with open(os.path.join(PKG_DIR, name.lower() + '.json'), 'w', encoding='utf-8', newline='\n') as f:
                json.dump(man, f, ensure_ascii=False, indent=2)
            pk.append(man)
    return {'packages': pk, 'skipped': skipped, 'diff': diff, 'dup_after': res1['dup'], 'numstr_after': res1['numstr'],
            'ref_after': res1['ref']}


def cmd_fixpkg(a):
    r = build_packages(a.game, set(a.only) if a.only else None)
    for m in r['packages']:
        print(f'{m["name"]}: packages\\{m["name"].lower()}.json')
        for f in m['files']:
            print(f'  {f["dst"]} (base {f["base_md5"][:8]}...)')
            for c in f['changes']:
                print(f'    - {c}')
    for s in r['skipped']:
        print('SKIPPED', s)
    print(f'\nwhat the game sees, before -> after ({len(r["diff"])} differences):')
    for (fam, mode, key), p, x, y in r['diff']:
        print(f'  {fam}/{mode}[{key}] {p}: {x} -> {y}')
    print(f'\nafter the fix: duplicate IDs {len(r["dup_after"])}, comma numbers {len(r["numstr_after"])}, '
          f'broken references {len(r["ref_after"])}')
    for f, l, m in r['dup_after']:
        print('  still:', f, l, m)
    if a.json:
        with open(a.json, 'w', encoding='utf-8') as f:
            json.dump({k: v for k, v in r.items()}, f, ensure_ascii=False, indent=1, default=str)
    return 0


def register(cs):
    k = cs.add_parser('fixpkg', help='build CLASSFIX_* packages from the current game files (nothing is installed)')
    k.add_argument('--game', help='game folder (default: main game, read only)')
    k.add_argument('--only', nargs='*', choices=list(PACKAGES), help='build only these packages')
    k.add_argument('--json', help='also write the result (edits, semantic diff) to this file')
    k.set_defaults(fn=cmd_fixpkg)
