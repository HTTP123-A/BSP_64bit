"""bsptool hosts diff: what differs between the main machine and the test laptop (read only on both).

A snapshot of each game folder:
  - MD5 of the root binaries/configs (*.dll *.exe *.ini *.lua *.conf *.cfg), of scripts\\** and shaderfx\\**;
  - size of every file under models\\ effects\\ particles\\ interface\\ (15 GB of models: MD5 with --deep, or
    --md5 REGEX for the paths that match, e.g. --md5 fubuki);
  - MD5 of every file a bsptool package writes (so model files of packages are compared exactly);
  - bsp_ultra.ini read as the DLL reads it (first section / key wins);
  - the r4 host exe named by [r4] host= (outside the game folder);
  - install records (_ultra_tools\\backup\\pre_*\\_bsptool.json), bsp_status.json, game running, GAME_LOCK.
Main machine: Python here. Laptop: one PowerShell script over ssh (bsptargets.LapTarget._remote).
Output: short tables (only what differs), optional markdown file and JSON (bsptool dash reads it)."""
import base64
import datetime
import glob
import hashlib
import json
import os
import re

import bspinstall as I
import bsptext as T
from bsptargets import make_target, _game_running_here, _read_lock, LapTarget, SSH_HOSTS, TEST_ALIASES

ROOT_EXT = ('.dll', '.exe', '.ini', '.lua', '.conf', '.cfg')
MD5_DIRS = ('scripts', 'shaderfx')
SIZE_DIRS = ('models', 'effects', 'particles', 'interface')
KEY_FILES = ('battlestationspacific.exe', 'dinput8.dll', 'bsp_ultra.dll', 'd3d9.dll', 'dxgi.dll', 'bsp_ultra.ini', 'dxvk.conf',
             'gamemode.lua', 'shipnames.lua')
OUT_DIR = os.path.join(T.MOD, 'tools', 'bsptool', 'reports', 'hosts')


def _md5(p):
    h = hashlib.md5()
    with open(p, 'rb') as f:
        for b in iter(lambda: f.read(1 << 20), b''):
            h.update(b)
    return h.hexdigest().upper()


def package_files():
    """{dst (lower, '/'): [(package, md5 of the package copy)]}"""
    out = {}
    for name, *_ in I.list_packages():
        try:
            m = I.load_manifest(name)
        except Exception:
            continue
        for f in m['files']:
            if os.path.isfile(f['src_abs']):
                out.setdefault(_norm(f['dst']), []).append((m['name'], T.md5_file(f['src_abs'])))
    return out


def package_ini():
    """{package: [(section.key lower, value)]} for the bsp_ultra.ini entries of the packages"""
    out = {}
    for name, *_ in I.list_packages():
        try:
            m = I.load_manifest(name)
        except Exception:
            continue
        keys = [(f'{e["section"].lower()}.{e["key"].lower()}', e['value']) for e in m['ini'] if e['file'].lower() == 'bsp_ultra.ini']
        if keys:
            out[m['name']] = keys
    return out


def _norm(rel):
    return rel.replace('\\', '/').lower()


def parse_ini(raw):
    """{section.key (lower): value} as GetPrivateProfileString reads it (first wins)"""
    import bspini
    out = {}
    sec = None
    for i, ln in enumerate((raw or b'').decode('latin-1').splitlines()):
        body = bspini._norm_first(ln, i)
        m = bspini._SEC.match(body)
        if m:
            sec = m.group(1).strip().lower()
            continue
        k = bspini._KEY.match(body)
        if sec is not None and k:
            v = k.group(4).strip()
            if len(v) >= 2 and v[0] == v[-1] and v[0] in '"\'':
                v = v[1:-1]
            out.setdefault(f'{sec}.{k.group(2).strip().lower()}', v)
    return out


# ------------------------------------------------------------------ snapshots
def snapshot_local(game, lock_path, deep=False, pkg=None, main=True):
    pkg = package_files() if pkg is None else pkg
    snap = {'game': game, 'md5': {}, 'size': {}, 'records': [], 'ini': {}, 'host': None, 'status': None,
            'running': _game_running_here() if main else os.path.exists(os.path.join(game, '_RUNNING')),
            'lock': _read_lock(lock_path), 'time': datetime.datetime.now().isoformat(timespec='seconds')}
    for n in os.listdir(game):
        p = os.path.join(game, n)
        if os.path.isfile(p) and n.lower().endswith(ROOT_EXT):
            snap['md5'][n.lower()] = _md5(p)
    for d in MD5_DIRS + SIZE_DIRS:
        for root, _, files in os.walk(os.path.join(game, d)):
            for n in files:
                p = os.path.join(root, n)
                rel = _norm(os.path.relpath(p, game))
                if d in MD5_DIRS or (deep and re.search(deep, rel, re.I)):
                    snap['md5'][rel] = _md5(p)
                else:
                    snap['size'][rel] = os.path.getsize(p)
    for rel in pkg:
        p = os.path.join(game, *rel.split('/'))
        if rel not in snap['md5'] and os.path.isfile(p):
            snap['md5'][rel] = _md5(p)
    ini = os.path.join(game, 'bsp_ultra.ini')
    snap['ini'] = parse_ini(open(ini, 'rb').read()) if os.path.isfile(ini) else {}
    h = snap['ini'].get('r4.host')
    if h:
        snap['host'] = {'path': h, 'md5': _md5(h) if os.path.isfile(h) else None}
    for p in glob.glob(os.path.join(glob.escape(game), '_ultra_tools', 'backup', 'pre_*', '_bsptool.json')):
        try:
            r = json.load(open(p, encoding='utf-8-sig'))
            snap['records'].append({k: r.get(k) for k in ('package', 'installed_at', 'uninstalled_at', 'status', 'backup')})
        except ValueError:
            pass
    st = os.path.join(game, 'bsp_status.json')
    if os.path.isfile(st):
        try:
            snap['status'] = json.loads(open(st, 'rb').read().decode('utf-8', 'replace'))
        except ValueError:
            snap['status'] = {'error': 'bad json'}
    return snap


_LAP_PS = r"""
[Console]::OutputEncoding = [Text.Encoding]::UTF8   # file names with non-ASCII (en dash) must survive ssh
$g = __GAME__; $deep = __DEEP__
function Get-BtMd5($p) { (Get-FileHash -LiteralPath $p -Algorithm MD5).Hash }
function Get-BtRel($p) { $p.Substring($g.Length + 1).Replace('\', '/').ToLower() }
if (Get-Process | ? { $_.ProcessName -match 'battlestation' }) { 'RUNNING' }
if (Test-Path __LOCK__) { 'LOCK|' + [Convert]::ToBase64String([IO.File]::ReadAllBytes(__LOCK__)) }
Get-ChildItem -LiteralPath $g -File | ? { $_.Extension -in '.dll','.exe','.ini','.lua','.conf','.cfg' } | % { 'F|' + $_.Name.ToLower() + '|' + (Get-BtMd5 $_.FullName) }
foreach ($d in __MD5DIRS__) { $p = Join-Path $g $d; if (Test-Path $p) { Get-ChildItem -LiteralPath $p -Recurse -File | % { 'F|' + (Get-BtRel $_.FullName) + '|' + (Get-BtMd5 $_.FullName) } } }
foreach ($d in __SIZEDIRS__) { $p = Join-Path $g $d; if (Test-Path $p) { Get-ChildItem -LiteralPath $p -Recurse -File | % {
  if ($deep -and ((Get-BtRel $_.FullName) -match $deep)) { 'F|' + (Get-BtRel $_.FullName) + '|' + (Get-BtMd5 $_.FullName) } else { 'S|' + (Get-BtRel $_.FullName) + '|' + $_.Length } } } }
foreach ($r in @(__PKG__)) { if (-not $r) { continue }; $p = Join-Path $g $r; if (Test-Path -LiteralPath $p) { 'P|' + $r + '|' + (Get-BtMd5 $p) } }
$ini = Join-Path $g 'bsp_ultra.ini'
if (Test-Path $ini) { 'INI|' + [Convert]::ToBase64String([IO.File]::ReadAllBytes($ini))
  $h = Select-String -LiteralPath $ini -Pattern '^\s*host\s*=\s*(.+?)\s*$' | Select-Object -First 1
  if ($h) { $hp = $h.Matches[0].Groups[1].Value; 'HOST|' + $hp + '|' + $(if (Test-Path -LiteralPath $hp) { Get-BtMd5 $hp } else { '' }) } }
Get-ChildItem -LiteralPath (Join-Path $g '_ultra_tools\backup') -Directory -Filter 'pre_*' -ErrorAction SilentlyContinue | % {
  $j = Join-Path $_.FullName '_bsptool.json'; if (Test-Path -LiteralPath $j) { 'REC|' + [Convert]::ToBase64String([IO.File]::ReadAllBytes($j)) } }
$st = Join-Path $g 'bsp_status.json'
if (Test-Path $st) { 'STATUS|' + [Convert]::ToBase64String([IO.File]::ReadAllBytes($st)) }
'@@OK'
"""


def _ps_list(xs):
    return ','.join("'" + x.replace("'", "''") + "'" for x in xs) or "''"


def snapshot_laptop(lap, deep=False, pkg=None):
    pkg = package_files() if pkg is None else pkg
    q = lambda s: "'" + s.replace("'", "''") + "'"
    body = (_LAP_PS.replace('__GAME__', q(lap.game)).replace('__DEEP__', q(deep) if deep else '$null')
            .replace('__LOCK__', q(lap.lock_path)).replace('__MD5DIRS__', _ps_list(MD5_DIRS))
            .replace('__SIZEDIRS__', _ps_list(SIZE_DIRS)).replace('__PKG__', _ps_list([r.replace('/', '\\') for r in pkg])))
    snap = {'game': lap.game, 'md5': {}, 'size': {}, 'records': [], 'ini': {}, 'host': None, 'status': None,
            'running': False, 'lock': None, 'time': datetime.datetime.now().isoformat(timespec='seconds')}
    for l in lap._remote(body):
        tag, _, rest = l.partition('|')
        if l == 'RUNNING':
            snap['running'] = True
        elif tag == 'LOCK':
            snap['lock'] = base64.b64decode(rest).decode('utf-8', 'replace').strip() or None
        elif tag in ('F', 'P'):
            rel, h = rest.rsplit('|', 1)
            snap['md5'][_norm(rel)] = h
        elif tag == 'S':
            rel, n = rest.rsplit('|', 1)
            snap['size'][rel] = int(n)
        elif tag == 'INI':
            snap['ini'] = parse_ini(base64.b64decode(rest))
        elif tag == 'HOST':
            p, h = rest.rsplit('|', 1)
            snap['host'] = {'path': p, 'md5': h or None}
        elif tag == 'REC':
            try:
                r = json.loads(base64.b64decode(rest).decode('utf-8-sig'))
                snap['records'].append({k: r.get(k) for k in ('package', 'installed_at', 'uninstalled_at', 'status', 'backup')})
            except ValueError:
                pass
        elif tag == 'STATUS':
            try:
                snap['status'] = json.loads(base64.b64decode(rest).decode('utf-8', 'replace'))
            except ValueError:
                snap['status'] = {'error': 'bad json'}
    return snap


def snapshot(spec, deep=False, pkg=None):
    t = make_target(spec)
    if isinstance(t, LapTarget):          # the laptop and the other ssh test machines
        return snapshot_laptop(t, deep, pkg)
    return snapshot_local(t.game, t.lock_path, deep, pkg, main=(t.kind == 'main'))


# ------------------------------------------------------------------ compare
def package_states(snap, pkg, pkg_ini=None):
    """{package: 'INSTALLED' | 'partial a/b' | '-'} from the game copies and bsp_ultra.ini keys (whatever the records say)"""
    per = {}
    for rel, lst in pkg.items():
        for name, h in lst:
            per.setdefault(name, []).append(snap['md5'].get(rel) == h)
    for name, keys in (pkg_ini or {}).items():
        for k, v in keys:
            per.setdefault(name, []).append(snap['ini'].get(k) == v)
    out = {}
    for name, ok in per.items():
        n = sum(ok)
        out[name] = 'INSTALLED' if n == len(ok) else ('-' if n == 0 else f'partial {n}/{len(ok)}')
    return out


def last_records(snap):
    """{package: latest record} (by installed_at)"""
    out = {}
    for r in sorted(snap['records'], key=lambda r: str(r.get('installed_at'))):
        out[r['package']] = r
    return out


def compare(a, b, pkg, pkg_ini=None):
    """-> dict of differences (a = main, b = laptop)"""
    d = {}
    pa, pb = package_states(a, pkg, pkg_ini), package_states(b, pkg, pkg_ini)
    ra, rb = last_records(a), last_records(b)

    def rec(r):
        if not r:
            return '-'
        return ('go ' if r.get('uninstalled_at') else 'cai ') + str(r.get('uninstalled_at') or r.get('installed_at'))[:16]

    def cell(state, r):
        # state from the game copies; a record that says installed while the files are not the package copy is flagged
        on = bool(r) and not r.get('uninstalled_at')
        return state + (' (ghi cai, file khac goi)' if on and state != 'INSTALLED' else '')
    names = sorted(set(pa) | set(pb) | {n for n, r in ra.items() if not r.get('uninstalled_at')}
                   | {n for n, r in rb.items() if not r.get('uninstalled_at')})
    rows = [(n, cell(pa.get(n, '-'), ra.get(n)), cell(pb.get(n, '-'), rb.get(n))) for n in names]
    d['packages'] = [r for r in rows if r[1] != r[2] or '(ghi cai' in r[1] + r[2]]
    d['packages_same'] = sorted(n for n, x, y in rows if x == y == 'INSTALLED')
    d['records'] = [(n, rec(ra.get(n)), rec(rb.get(n))) for n in sorted(set(ra) | set(rb))]
    who = {}   # md5 -> packages that carry exactly this file
    for lst in pkg.values():
        for name, h in lst:
            who.setdefault(h, set()).add(name)
    tag = lambda h: '/'.join(sorted(who.get(h, ()))) if h else ''
    d['key_files'] = [(k, a['md5'].get(k), b['md5'].get(k), tag(a['md5'].get(k)), tag(b['md5'].get(k))) for k in KEY_FILES]
    d['host'] = (a.get('host'), b.get('host'))
    ia, ib = a['ini'], b['ini']
    d['ini'] = [(k, ia.get(k), ib.get(k)) for k in sorted(set(ia) | set(ib)) if ia.get(k) != ib.get(k)]
    # both sides hash the same set (root, scripts, shaderfx, package files that exist); the rest is compared by size
    files = {}
    for k in set(a['md5']) | set(b['md5']):
        if k not in KEY_FILES and a['md5'].get(k) != b['md5'].get(k):
            files[k] = (a['md5'].get(k), b['md5'].get(k))
    for k in set(a['size']) | set(b['size']):
        if k not in a['md5'] and k not in b['md5'] and a['size'].get(k) != b['size'].get(k):
            files[k] = (a['size'].get(k), b['size'].get(k))
    d['files'] = sorted(files.items())
    d['md5_compared'] = len(set(a['md5']) & set(b['md5']))
    d['size_compared'] = len(set(a['size']) & set(b['size']))
    return d


def _s(v):
    if v is None:
        return '(khong co)'
    return v[:8] if isinstance(v, str) and re.fullmatch(r'[0-9A-F]{32}', v) else str(v)


def render(a, b, d, la='main', lb='laptop', limit=60):
    L = [f'# So sanh {la} va {lb} ({datetime.datetime.now():%Y-%m-%d %H:%M})', '',
         f'- {la}: `{a["game"]}`, game {"DANG CHAY" if a["running"] else "tat"}, khoa: {" ".join((a["lock"] or "trong").split())[:80]}',
         f'- {lb}: `{b["game"]}`, game {"DANG CHAY" if b["running"] else "tat"}, khoa: {" ".join((b["lock"] or "trong").split())[:80]}',
         f'- So MD5 {d["md5_compared"]} file chung (goc, scripts, shaderfx, file cua goi), so co {d["size_compared"]} file '
         f'(models/effects/particles/interface; MD5: --deep hoac --md5 <mau>)', '']
    L += ['## File chinh', '', f'| File | {la} | {lb} | |', '|---|---|---|---|']
    for k, x, y, px, py in d['key_files']:
        L.append(f'| {k} | {_s(x)}{" (" + px + ")" if px else ""} | {_s(y)}{" (" + py + ")" if py else ""} | {"" if x == y else "**KHAC**"} |')
    ha, hb = d['host']
    hx, hy = (ha or {}).get('md5'), (hb or {}).get('md5')
    L.append(f'| host r4 | {_s(hx)} | {_s(hy)} | {"" if hx == hy else "**KHAC**"} |')
    L += ['', f'## Goi bsptool (theo file trong game) - {len(d["packages_same"])} goi giong nhau da cai: '
          + (', '.join(d['packages_same']) or '-'), '']
    if d['packages']:
        L += [f'| Goi | {la} | {lb} |', '|---|---|---|'] + [f'| {n} | {x} | {y} |' for n, x, y in d['packages']]
    else:
        L.append('Khong goi nao lech.')
    L += ['', f'## bsp_ultra.ini: {len(d["ini"])} khoa khac', '']
    if d['ini']:
        L += [f'| [section] key | {la} | {lb} |', '|---|---|---|'] + [f'| {k} | {_s(x)} | {_s(y)} |' for k, x, y in d['ini']]
    L += ['', f'## File lech: {len(d["files"])}', '']
    groups = {}
    for k, v in d['files']:
        groups.setdefault(k.split('/')[0] if '/' in k else '(goc)', []).append((k, v))
    for gname, items in sorted(groups.items()):
        L.append(f'### {gname}: {len(items)}')
        L += [f'| File | {la} | {lb} |', '|---|---|---|']
        L += [f'| {k} | {_s(x)} | {_s(y)} |' for k, (x, y) in items[:limit]]
        if len(items) > limit:
            L.append(f'| ... con {len(items) - limit} | | |')
        L.append('')
    L += ['## Ban ghi cai dat bsptool (lan cuoi)', '', f'| Goi | {la} | {lb} |', '|---|---|---|']
    L += [f'| {n} | {x} | {y} |' for n, x, y in d['records']]
    return '\n'.join(L) + '\n'


def cmd_diff(a):
    pkg = package_files()
    print(f'snapshot {a.a} ...', flush=True)
    sa = snapshot(a.a, a.md5, pkg)
    print(f'snapshot {a.b} ...', flush=True)
    sb = snapshot(a.b, a.md5, pkg)
    d = compare(sa, sb, pkg, package_ini())
    text = render(sa, sb, d, a.a, a.b, a.limit)
    os.makedirs(OUT_DIR, exist_ok=True)
    out = a.o or os.path.join(OUT_DIR, f'hosts_diff_{datetime.datetime.now():%Y%m%d_%H%M}.md')
    with open(out, 'w', encoding='utf-8', newline='\r\n') as f:
        f.write(text)
    js = os.path.join(OUT_DIR, 'hosts_latest.json')
    with open(js, 'w', encoding='utf-8') as f:
        json.dump({'time': datetime.datetime.now().isoformat(timespec='seconds'), 'a': a.a, 'b': a.b, 'diff': d,
                   'status': {a.a: sa['status'], a.b: sb['status']}, 'report': out}, f, ensure_ascii=False, indent=1, default=str)
    print(text if not a.quiet else '')
    print(f'report: {out}\njson: {js}')
    return 0


# ------------------------------------------------------------------ sync (laptop <- main, packages only)
SYNC_CFG = os.path.join(os.path.dirname(os.path.abspath(__file__)), 'hosts_sync.json')


def load_sync_cfg(path=SYNC_CFG, target='laptop'):
    """the common exceptions, with "targets": {"<name>": {...}} overriding keys for one test machine"""
    c = json.load(open(path, encoding='utf-8')) if os.path.isfile(path) else {}
    c = {**c, **(c.get('targets') or {}).get(target, {})}
    return {'keep_ini': c.get('keep_ini', []), 'skip_packages': set(c.get('skip_packages', [])),
            'laptop_keep': set(c.get('laptop_keep', [])), 'needs_approval': dict(c.get('needs_approval', {}))}


def _ini_kept(keys, patterns):
    import fnmatch
    return [k for k, _ in keys if any(fnmatch.fnmatch(k, p) for p in patterns)]


def plan_sync(sa, sb, pkg, pkg_ini, cfg, targets=None, tkind='laptop'):
    """-> {'uninstall': [(name, why)], 'install': [(name, why)], 'skipped': [(name, why)], 'unowned': [(file, main, laptop)]}
    sa = main (reference), sb = laptop. Only bsptool packages move; files that no package owns are only reported.
    uninstall: newest install first (stacked packages on one file come off in the right order);
    install: in the order main installed them."""
    pa, pb = package_states(sa, pkg, pkg_ini), package_states(sb, pkg, pkg_ini)
    ra, rb = last_records(sa), last_records(sb)
    targets = targets or {}
    plan = {'uninstall': [], 'install': [], 'skipped': [], 'unowned': []}

    def excluded(n):
        if n in cfg['skip_packages']:
            return 'skip_packages (chi may chinh / goi thu)'
        kept = _ini_kept(pkg_ini.get(n, []), cfg['keep_ini'])
        if kept:
            return f'khoa ini giu khac co chu dich: {", ".join(kept)}'
        t = targets.get(n)
        if t and tkind not in t and TEST_ALIASES.get(tkind) not in t:
            return f'manifest targets {t}'
        return None
    on_main = {n for n, s in pa.items() if s == 'INSTALLED'}
    on_lap = {n for n, r in rb.items() if not r.get('uninstalled_at')} | {n for n, s in pb.items() if s == 'INSTALLED'}
    for n in sorted(on_lap - on_main, key=lambda n: str((rb.get(n) or {}).get('installed_at')), reverse=True):
        why = excluded(n) if n not in cfg['laptop_keep'] else 'laptop_keep'
        if why:
            plan['skipped'].append((n, f'go tren {tkind}: ' + why))
        elif n not in rb or rb[n].get('uninstalled_at'):
            plan['skipped'].append((n, f'{tkind} co file cua goi ({pb.get(n)}) nhung khong co ban ghi cai bsptool - khong go duoc, xem tay'))
        else:
            plan['uninstall'].append((n, f'chi co tren {tkind} ({pb.get(n)}, cai {str(rb[n].get("installed_at"))[:16]})'))
    kept = cfg['laptop_keep'] & on_lap
    kept_dst = {d: n for d, lst in pkg.items() for n, _ in lst if n in kept}
    for n in sorted(on_main, key=lambda n: str((ra.get(n) or {}).get('installed_at'))):
        if pb.get(n) == 'INSTALLED':
            continue
        why = excluded(n)
        clash = sorted({f'{d} ({kept_dst[d]})' for d, lst in pkg.items() for nn, _ in lst if nn == n and d in kept_dst})
        if not why and clash:
            why = f'dung file cua goi giu tren {tkind} (laptop_keep): ' + ', '.join(clash)
        if why:
            plan['skipped'].append((n, f'cai tren {tkind}: ' + why))
        else:
            plan['install'].append((n, f'may chinh INSTALLED, {tkind} {pb.get(n, "-")}'))
    import fnmatch
    owned_ini = {k for keys in pkg_ini.values() for k, _ in keys}
    plan['unowned_ini'] = [(k, sa['ini'].get(k), sb['ini'].get(k)) for k in sorted(set(sa['ini']) | set(sb['ini']))
                           if sa['ini'].get(k) != sb['ini'].get(k) and k not in owned_ini
                           and not any(fnmatch.fnmatch(k, p) for p in cfg['keep_ini'])]
    dll_main = sa['md5'].get('bsp_ultra.dll')
    dll_pkgs = sorted({n for n, h in pkg.get('bsp_ultra.dll', []) if h == dll_main and n in on_main})
    if dll_main and dll_main != sb['md5'].get('bsp_ultra.dll') and not any(n in dict(plan['install']) for n in dll_pkgs):
        sk = dict(plan['skipped'])
        plan['dll_note'] = (f'bsp_ultra.dll cua may chinh {dll_main[:8]} ({"/".join(dll_pkgs) or "khong thuoc goi nao"}) se KHONG len {tkind}: '
                            + ('; '.join(f'{n}: {sk.get(n, "?")}' for n in dll_pkgs) if dll_pkgs else 'can mot goi dong bang cho DLL nay'))
    owned = set(pkg)
    for k in KEY_FILES + tuple(sorted(set(sa['md5']) | set(sb['md5']))):
        if k in owned or k == 'bsp_ultra.ini':
            continue
        x, y = sa['md5'].get(k), sb['md5'].get(k)
        if x != y and (k in KEY_FILES or k.startswith('scripts/')) and (k, x, y) not in plan['unowned']:
            plan['unowned'].append((k, x, y))
    return plan


def render_sync(plan, cfg, lap_label='laptop'):
    L = [f'# hosts sync main -> {lap_label} ({datetime.datetime.now():%Y-%m-%d %H:%M})', '']
    step = 0
    for n, why in plan['uninstall']:
        step += 1
        ap = cfg['needs_approval'].get(n) or 'chu goi'
        L.append(f'{step}. `bsptool uninstall {n} --target {lap_label}`  - {why}' + (f'  **can {ap} dong y**' if ap else ''))
    for n, why in plan['install']:
        step += 1
        ap = cfg['needs_approval'].get(n)
        L.append(f'{step}. `bsptool install {n} --target {lap_label}`  - {why}' + (f'  **can {ap} dong y**' if ap else ''))
    if not step:
        L.append('Khong can lam gi: laptop da co du bo goi logic cua may chinh.')
    if plan.get('dll_note'):
        L += ['', '**DLL:** ' + plan['dll_note']]
    if plan.get('unowned_ini'):
        L += ['', '## Khoa bsp_ultra.ini lech, khong thuoc goi nao va khong nam trong keep_ini (sync khong sua)', '',
              '| [section] key | main | laptop |', '|---|---|---|'] + [f'| {k} | {_s(x)} | {_s(y)} |' for k, x, y in plan['unowned_ini']]
    if plan['skipped']:
        L += ['', '## Giu nguyen (ngoai le trong hosts_sync.json)', ''] + [f'- {n}: {w}' for n, w in plan['skipped']]
    if plan['unowned']:
        L += ['', '## File lech KHONG thuoc goi nao (sync khong sua duoc; can goi moi hoac xem tay)', '',
              '| File | main | laptop |', '|---|---|---|'] + [f'| {k} | {_s(x)} | {_s(y)} |' for k, x, y in plan['unowned']]
    return '\n'.join(L) + '\n'


def cmd_sync(a):
    tk = a.target
    cfg = load_sync_cfg(a.config or SYNC_CFG, tk)
    pkg, pkg_ini = package_files(), package_ini()
    targets = {}
    for name, *_ in I.list_packages():
        try:
            targets[name] = I.load_manifest(name).get('targets')
        except Exception:
            pass
    print('snapshot main ...', flush=True)
    sa = snapshot('main', None, pkg)
    print(f'snapshot {tk} ...', flush=True)
    sb = snapshot(tk, None, pkg)
    plan = plan_sync(sa, sb, pkg, pkg_ini, cfg, targets, tk)
    text = render_sync(plan, cfg, tk)
    os.makedirs(OUT_DIR, exist_ok=True)
    out = os.path.join(OUT_DIR, f'hosts_sync_{tk}_{datetime.datetime.now():%Y%m%d_%H%M}.md')
    with open(out, 'w', encoding='utf-8', newline='\r\n') as f:
        f.write(text)
    print(text)
    print(f'plan: {out}')
    if not a.apply:
        print('[dry run] nothing changed (cai that: --apply --approved <goi can dong y>; khoa laptop phai trong)')
        return 0
    steps = [('uninstall', n) for n, _ in plan['uninstall']] + [('install', n) for n, _ in plan['install']]
    approved = {x.strip().upper() for x in (a.approved or '').split(',') if x.strip()}
    # every uninstall (a laptop-only package is somebody's running experiment) and every needs_approval package
    missing = [n for op, n in steps if (op == 'uninstall' or n in cfg['needs_approval']) and n.upper() not in approved]
    if missing:
        need = ', '.join('%s (%s)' % (n, cfg['needs_approval'].get(n, 'chu goi')) for n in missing)   # 17/12 lane D: no nested f-string quotes (Python < 3.12)
        raise I.Blocked(f'can chu goi dong y truoc: {need} - them --approved {",".join(missing)}')
    own = a.lock_owner and sb['lock'] and a.lock_owner.lower() in sb['lock'].lower()
    if (sb['lock'] and not own) or sb['running']:
        raise I.Blocked(f'{tk}: {"game dang chay" if sb["running"] else "khoa dang giu: " + " ".join(sb["lock"].split())[:100]} - sync chi chay khi laptop ranh')
    for i, (op, n) in enumerate(steps, 1):
        print(f'--- {i}/{len(steps)} {op} {n}', flush=True)
        rc = (I.uninstall if op == 'uninstall' else I.install)(n, tk, lock_owner=a.lock_owner)
        if rc:
            print(f'stopped at step {i}: {op} {n} rc {rc}')
            return rc
    print('sync done; check: bsptool hosts diff')
    return 0


def register(sub):
    h = sub.add_parser('hosts', help='compare the game folders of two machines (read only)')
    hs = h.add_subparsers(dest='hcmd', required=True)
    d = hs.add_parser('diff', help='main vs laptop: packages, key binaries, bsp_ultra.ini keys, scripts/models that differ')
    d.add_argument('a', nargs='?', default='main'); d.add_argument('b', nargs='?', default='laptop')
    d.add_argument('--deep', action='store_const', const='.', dest='md5', help='MD5 of all models/effects/... (15 GB, slow) instead of sizes')
    d.add_argument('--md5', metavar='REGEX', help='MD5 only of the models/effects/... files whose path matches, e.g. fubuki')
    d.add_argument('--limit', type=int, default=60, help='rows per folder group')
    d.add_argument('-o', help='markdown file (default reports\\hosts\\hosts_diff_<date>.md)')
    d.add_argument('--quiet', action='store_true')
    d.set_defaults(fn=cmd_diff)
    s = hs.add_parser('sync', help='bring the laptop to the packages of the main machine (dry run unless --apply)')
    s.add_argument('target', choices=['laptop', *SSH_HOSTS])
    s.add_argument('--apply', action='store_true', help='really uninstall/install (laptop lock must be free)')
    s.add_argument('--approved', help='packages whose owner agreed (needs_approval in hosts_sync.json), comma separated')
    s.add_argument('--config', help='exceptions file (default hosts_sync.json next to bsptool.py)')
    s.add_argument('--dry-run', action='store_true', help='default; kept for clarity')
    s.add_argument('--lock-owner', help='run inside a lock held by this session (Enter-GameLock -Session <name>)')
    s.set_defaults(fn=cmd_sync)
