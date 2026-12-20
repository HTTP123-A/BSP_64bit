"""bsptool classdb: the class tables (vehicle / unitlib / device / bullet, arcade + realistic) as one database.
Parser and raw validator: Codex (MOD\\agents\\codex\\classdb: lua51_data.py + classdb.py, 15/15 pytest).
This layer adds what the raw validator cannot know (checked against the game files 07/12):
- the game loads ONE mode: autoload\\deviceclasses.lua picks realistic only if gamemode.lua says GameMode == 1
  (the mod ships GameMode = 0, so realistic tables are not loaded: their gaps are info, not errors);
- references are checked only on fields known to be references (REFS), not on value overlap guesses
  (RunwayLength, Smoke, EngineSoundEfx... match device IDs by chance);
- DEG(x)/RAD(x) calls count as numbers in type checks.
Reads the game folder only (or --dir); writes reports to MOD\\tools\\bsptool\\reports\\classdb."""
import collections
import datetime
import json
import os
import re
import sys

from bsptext import MOD
from bsptargets import MAIN_GAME

CODEX = os.path.join(MOD, 'agents', 'codex', 'classdb')
OUT = os.path.join(MOD, 'tools', 'bsptool', 'reports', 'classdb')

# (source family, field path as walk() spells it, target family) - the reference fields we trust
REFS = [
    ('vehicleclass', 'Platforms[].Gun[]', 'deviceclasses'),
    ('vehicleclass', 'KamikazeBulletClass', 'bulletclasses'),
    ('deviceclasses', 'Bullet[].Bullet', 'bulletclasses'),
    ('bulletclasses', 'KamikazePlaneClass', 'vehicleclass'),
    ('bulletclasses', 'DummyTargetVehicleClass', 'vehicleclass'),
    ('unitlib', 'VehicleClass', 'vehicleclass'),
]
NUMERIC_CALLS = {'DEG', 'RAD', 'KTS', 'RPM_RT', 'RPM_DT'}   # luamw_init.lua / deviceclasses.lua helpers returning numbers
PC_CALLS = {'Platform', 'PlatformCompatibility'}           # fundamentals.lua: Platform(_pc, _xenon) returns _pc on PC


def _codex():
    if CODEX not in sys.path:
        sys.path.insert(0, CODEX)
    import classdb as C   # noqa: E402
    return C


def game_mode(game):
    p = os.path.join(game, 'gamemode.lua')
    if os.path.isfile(p):
        m = re.search(rb'^\s*GameMode\s*=\s*(\d+)', open(p, 'rb').read(), re.M)
        if m:
            return int(m.group(1))
    return 0


def _walk(fields, prefix=''):
    """walk() over the JSON-encoded record fields (same path spelling as Codex's walk)."""
    for e in fields.get('entries', []):
        k = e['key']
        path = prefix + '[]' if isinstance(k, (int, float)) else (prefix + '.' if prefix else '') + str(k)
        yield path, e
        v = e['value']
        if isinstance(v, dict) and 'entries' in v:
            yield from _walk(v, path)


def _kind(v):
    if isinstance(v, dict):
        if 'entries' in v:
            return 'table'
        if '__call__' in v:
            if v['__call__'] in PC_CALLS and v.get('args'):
                return _kind(v['args'][0])
            return 'number' if v['__call__'] in NUMERIC_CALLS else 'call'
        return 'raw'
    return {int: 'number', float: 'number', bool: 'boolean', str: 'string', type(None): 'nil'}[type(v)]


def _id(k):
    if isinstance(k, float) and k.is_integer():
        k = int(k)
    return k


CLASS_FILES = ('autoload/vehicleclasses.lua', 'autoload/deviceclasses.lua', 'autoload/bulletclasses.lua', 'unitlib.lua',
               'classtables/arcade/deviceclasses.lua', 'classtables/arcade/bulletclasses.lua',
               'classtables/realistic/deviceclasses.lua', 'classtables/realistic/bulletclasses.lua')


def build(datatables):
    """Codex build() over the class files only (staged into a temp folder, the game folder is only read)."""
    import shutil, tempfile
    C = _codex()
    tmp = tempfile.mkdtemp(prefix='classdb_')
    try:
        for rel in CLASS_FILES:
            src = os.path.join(datatables, *rel.split('/'))
            if os.path.isfile(src):
                dst = os.path.join(tmp, *rel.split('/'))
                os.makedirs(os.path.dirname(dst), exist_ok=True)
                shutil.copyfile(src, dst)
        return C.build(tmp), C
    finally:
        shutil.rmtree(tmp, ignore_errors=True)


def check(db, active_mode):
    """-> dict with errors / refs / info, all lists of (file, line, text)."""
    act = 'realistic' if active_mode == 1 else 'arcade'
    recs = db['records']
    keys = collections.defaultdict(dict)          # (family, mode) -> {key: record}
    for r in recs:
        if isinstance(r['key'], list):
            continue
        keys[r['family'], r['mode']][_id(r['key'])] = r
    res = {'dup': [], 'ref': [], 'ref_inactive': collections.Counter(), 'ref_sentinel': collections.Counter(),
           'ref_call': collections.Counter(), 'types': collections.defaultdict(list), 'mode_gap': collections.Counter(),
           'ref_checked': collections.Counter(), 'numstr': []}
    for f in db['findings']:
        if f['severity'] == 'error':
            res['dup'].append((f['file'], f['line'], f['message']))
    for r in recs:
        fam, mode = r['family'], r['mode']
        if mode not in ('autoload', act) and fam in ('deviceclasses', 'bulletclasses'):
            continue    # inactive mode tables: only counted below
        for src, path, tgt in REFS:
            if fam != src:
                continue
            tmode = act if tgt in ('deviceclasses', 'bulletclasses') else 'autoload'
            table = keys.get((tgt, tmode), {})
            for p, e in _walk(r['fields']):
                if p != path:
                    continue
                v = e['value']
                vals = [v]
                if isinstance(v, dict):
                    if v.get('__call__') in PC_CALLS and v['args']:   # Gun[1] = Platform(40, 46, 46): device 40 on PC
                        vals = v['args'][:1]
                    else:
                        res['ref_call'][path] += 1; continue
                for x in vals:
                    if not isinstance(x, (int, float, str)):
                        res['ref_call'][path] += 1; continue
                    if isinstance(x, (int, float)) and x <= 0:
                        res['ref_sentinel'][path] += 1; continue
                    res['ref_checked'][path] += 1
                    if _id(x) not in table:
                        nm = r['names'].get('Name') or r['names'].get('Comment') or ''
                        res['ref'].append((r['file'], e['line'], f'{fam}[{r["key"]}] {nm!s:.40} {path} = {x!r}: no {tgt} [{x}] in {tmode}'))
    # references from vehicles into the inactive mode tables (info only)
    ina = 'arcade' if act == 'realistic' else 'realistic'
    for r in recs:
        if r['family'] != 'vehicleclass':
            continue
        for p, e in _walk(r['fields']):
            if p == 'Platforms[].Gun[]' and isinstance(e['value'], (int, float)) and e['value'] > 0 \
                    and _id(e['value']) not in keys.get(('deviceclasses', ina), {}):
                res['ref_inactive'][p] += 1
    # type outliers with DEG/RAD = number, per family + path (strict majority, both modes pooled like Codex)
    tally = collections.defaultdict(collections.Counter)
    seen = []
    for r in recs:
        for p, e in _walk(r['fields']):
            k = _kind(e['value'])
            tally[r['family'], p][k] += 1
            seen.append((r, p, e, k))
    for r, p, e, k in seen:
        v = e['value']
        if isinstance(v, str) and re.fullmatch(r'\s*-?\d+,\d+\s*', v):   # "25,03": tonumber() gives nil in Lua
            res['numstr'].append((r['file'], e['line'], f'{r["family"]}[{r["key"]}] {p} = "{v}" (so viet dau phay, Lua doc ra nil)'))
        t = tally[r['family'], p]
        if len(t) > 1:
            maj, n = t.most_common(1)[0]
            if n * 2 > sum(t.values()) and k != maj and not (k in ('nil',) or maj in ('nil',)):
                res['types'][r['family'], p, k, maj].append((r['file'], e['line']))
    for fam in ('deviceclasses', 'bulletclasses'):
        a, b = keys.get((fam, 'arcade'), {}), keys.get((fam, 'realistic'), {})
        res['mode_gap'][fam, 'only arcade'] = len(a.keys() - b.keys())
        res['mode_gap'][fam, 'only realistic'] = len(b.keys() - a.keys())
    return res


def write_report(db, res, active_mode, datatables, path, say=print):
    act = 'realistic' if active_mode == 1 else 'arcade'
    L = []; w = L.append
    w(f'# classdb check ({datetime.datetime.now():%Y-%m-%d %H:%M})')
    w('')
    w(f'Nguon: `{datatables}` (chi doc). Parser: Codex `agents\\codex\\classdb`. GameMode = {active_mode} -> game nap bang **{act}**.')
    w('')
    counts = collections.Counter((r['family'], r['mode']) for r in db['records'])
    w('| Bang | Che do | So class |'); w('|---|---|---:|')
    for (fam, mode), n in sorted(counts.items()):
        if fam in ('vehicleclass', 'unitlib', 'deviceclasses', 'bulletclasses'):
            w(f'| {fam} | {mode} | {n} |')
    w('')
    w(f'## Loi: ID trung ({len(res["dup"])}) - Lua giu dinh nghia SAU, dinh nghia truoc bi mat')
    w('')
    for f, l, m in res['dup']:
        w(f'- `{f}:{l}` {m}')
    w('')
    w(f'## Loi: tham chieu gay trong che do {act} ({len(res["ref"])})')
    w('')
    w('Truong kiem: ' + ', '.join(f'`{s}.{p}` -> {t} ({res["ref_checked"][p]} gia tri)' for s, p, t in REFS) + '.')
    w(f'Bo qua: gia tri <= 0 (khong co) {sum(res["ref_sentinel"].values())}, goi ham {sum(res["ref_call"].values())}.')
    w('')
    for f, l, m in res['ref'][:300]:
        w(f'- `{f}:{l}` {m}')
    if len(res['ref']) > 300:
        w(f'- ... con {len(res["ref"]) - 300}')
    w('')
    w(f'## Loi: so viet bang chuoi co dau phay ({len(res["numstr"])})')
    w('')
    for f, l, m in res['numstr']:
        w(f'- `{f}:{l}` {m}')
    w('')
    w('## Thong tin (khong phai loi voi GameMode hien tai)')
    w('')
    ina = 'arcade' if act == 'realistic' else 'realistic'
    w(f'- Sung cua tau/may bay tro toi device khong co trong bang {ina}: {sum(res["ref_inactive"].values())} (chi quan trong neu doi GameMode).')
    for (fam, side), n in sorted(res['mode_gap'].items()):
        w(f'- {fam}: {n} ID {side}.')
    w('')
    w(f'## Canh bao kieu truong (DEG/RAD/KTS/RPM_RT tinh la so, Platform(pc, xenon) = doi so dau; {len(res["types"])} nhom)')
    w('')
    w('| Bang | Truong | Kieu | Da so | So cho | Vi du |'); w('|---|---|---|---|---:|---|')
    for (fam, p, k, maj), locs in sorted(res['types'].items(), key=lambda x: -len(x[1]))[:80]:
        w(f'| {fam} | `{p}` | {k} | {maj} | {len(locs)} | ' + ', '.join(f'{f}:{l}' for f, l in locs[:2]) + ' |')
    text = '\r\n'.join(L) + '\r\n'
    os.makedirs(os.path.dirname(path), exist_ok=True)
    with open(path, 'w', encoding='utf-8', newline='') as fh:
        fh.write(text)
    say(f'report: {path}')


def cmd_check(a):
    game = a.game or MAIN_GAME
    dt = a.dir or os.path.join(game, 'scripts', 'datatables')
    mode = game_mode(game) if a.mode is None else a.mode
    db, C = build(dt)
    res = check(db, mode)
    os.makedirs(a.out, exist_ok=True)
    if a.json:
        with open(os.path.join(a.out, 'classdb.json'), 'w', encoding='utf-8') as f:
            json.dump(db, f, ensure_ascii=False, separators=(',', ':'))
        with open(os.path.join(a.out, 'codex_raw_report.md'), 'w', encoding='utf-8') as f:
            f.write(C.report(db))
    write_report(db, res, mode, dt, os.path.join(a.out, 'classdb_check.md'))
    print(f'{len(db["records"])} classes; GameMode {mode}; duplicate IDs {len(res["dup"])}; broken references {len(res["ref"])}; '
          f'comma numbers {len(res["numstr"])}; type-outlier groups {len(res["types"])}')
    return 1 if a.strict and (res['dup'] or res['ref'] or res['numstr']) else 0


def cmd_test(a):
    import subprocess
    return subprocess.call([sys.executable, '-m', 'pytest', '-q', '-p', 'no:cacheprovider', 'test_classdb.py'], cwd=CODEX)


def register(sub):
    c = sub.add_parser('classdb', help='class tables -> database + checks (Codex parser)')
    cs = c.add_subparsers(dest='ccmd', required=True)
    k = cs.add_parser('check', help='build the database and write classdb_check.md')
    k.add_argument('--game', help='game folder (default: main game, read only)')
    k.add_argument('--dir', help='a datatables folder to check instead (e.g. a staged copy with a package applied)')
    k.add_argument('--mode', type=int, choices=(0, 1), help='GameMode (default: read from <game>\\gamemode.lua)')
    k.add_argument('--out', default=OUT)
    k.add_argument('--json', action='store_true', help='also write classdb.json (~18 MB) + the raw Codex report')
    k.add_argument('--strict', action='store_true', help='exit 1 on duplicate IDs or broken references')
    k.set_defaults(fn=cmd_check)
    cs.add_parser('test', help="run Codex's pytest").set_defaults(fn=cmd_test)
    import bspclassfix
    bspclassfix.register(cs)
    import bspnewplane
    bspnewplane.register(cs)
