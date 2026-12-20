"""install / uninstall / status of a package (manifest JSON) on a target (main | laptop | local:<folder>)."""
import datetime
import glob
import json
import os
import tempfile

import bspfreeze
import bspini
import bsptext as T
from bsptargets import make_target

PKG_DIR = os.path.join(os.path.dirname(os.path.abspath(__file__)), 'packages')
STATE_DIR = os.path.join(os.path.dirname(os.path.abspath(__file__)), 'state')


class Blocked(Exception):
    pass


# ---------------------------------------------------------------- manifest
def find_manifest(ref: str) -> str:
    for p in (ref, os.path.join(PKG_DIR, ref), os.path.join(PKG_DIR, ref + '.json'), os.path.join(PKG_DIR, ref.lower() + '.json')):
        if os.path.isfile(p):
            return os.path.abspath(p)
    for p in glob.glob(os.path.join(PKG_DIR, '*.json')):
        try:
            if json.load(open(p, encoding='utf-8')).get('name', '').upper() == ref.upper():
                return p
        except ValueError:
            pass
    raise FileNotFoundError(f'package {ref!r} not found (a .json path, or a name in {PKG_DIR})')


def load_manifest(ref: str) -> dict:
    path = find_manifest(ref)
    m = json.load(open(path, encoding='utf-8'))
    base = os.path.dirname(path)
    for k in ('name', 'description', 'status'):
        if k not in m:
            raise ValueError(f'{path}: missing "{k}"')
    m.setdefault('files', [])
    m.setdefault('ini', [])
    if not m['files'] and not m['ini']:
        raise ValueError(f'{path}: needs "files" and/or "ini"')
    if not m['name'].replace('_', '').isalnum() or m['name'] != m['name'].upper():
        raise ValueError(f'{path}: name must be UPPER_CASE letters/digits/_ (it names the backup folder pre_<NAME>_<date>)')
    for f in m['files']:
        # manifests write \ or /; normpath turns / into the OS separator (Windows: \, Linux CI: /)
        src = f['src'].replace('${MOD}', T.MOD).replace('\\', '/')
        f['src_abs'] = os.path.normpath(src if os.path.isabs(src) else os.path.join(base, src))
        f['dst'] = os.path.normpath(f['dst'].replace('\\', '/')).lstrip('\\/')
        f['md5_pinned'] = f['md5'].upper() if f.get('md5') else None    # frozen copy (bspfreeze); f['md5'] is reused below
        if f['dst'].startswith('..') or os.path.isabs(f['dst']) or ':' in f['dst']:
            raise ValueError(f'{path}: dst must be a path inside the game folder: {f["dst"]}')
    for e in m['ini']:
        e.setdefault('file', 'bsp_ultra.ini')     # the shared DLL ini unless said otherwise
        for k in ('file', 'section', 'key', 'value'):
            if k not in e:
                raise ValueError(f'{path}: ini entry needs file, section, key, value: {e}')
        e['file'] = os.path.normpath(e['file'].replace('\\', '/')).lstrip('\\/')
        if e['file'].startswith('..') or os.path.isabs(e['file']) or ':' in e['file']:
            raise ValueError(f'{path}: ini file must be inside the game folder: {e["file"]}')
        e['value'] = ('1' if e['value'] else '0') if isinstance(e['value'], bool) else str(e['value'])
        if '\n' in e['value'] or '\r' in e['value']:
            raise ValueError(f'{path}: ini value on one line only: {e}')
    clash = {e['file'].lower() for e in m['ini']} & {f['dst'].lower() for f in m['files']}
    if clash:
        raise ValueError(f'{path}: {sorted(clash)} is both a whole file and ini entries')
    keys = [(e['file'].lower(), e['section'].lower(), e['key'].lower()) for e in m['ini']]
    if len(keys) != len(set(keys)):
        raise ValueError(f'{path}: the same ini key twice')
    m['_path'] = path
    return m


def list_packages():
    out = []
    for p in sorted(glob.glob(os.path.join(PKG_DIR, '*.json'))):
        try:
            m = json.load(open(p, encoding='utf-8'))
            out.append((m.get('name', '?'), m.get('status', '?'), m.get('description', ''), len(m.get('files', [])) + len(m.get('ini', [])),
                        os.path.basename(p)))
        except ValueError as e:
            out.append(('?', 'BAD JSON', str(e), 0, os.path.basename(p)))
    return out


# ---------------------------------------------------------------- helpers
def _now():
    return datetime.datetime.now()


def _state_path(tgt, name):
    tag = tgt.label.replace(':', '_').replace('\\', '_').replace('/', '_')
    return os.path.join(STATE_DIR, tag, name + '.json')


def _find_record(tgt, name):
    """Latest install record of a package on a target: local state file first, then _bsptool.json in the backup folders."""
    sp = _state_path(tgt, name)
    if os.path.isfile(sp):
        rec = json.load(open(sp, encoding='utf-8'))
        txt = tgt.read_record(rec['backup'])
        return json.loads(txt) if txt else rec
    dirs = tgt.list_backups(name)
    for d in reversed(dirs):
        txt = tgt.read_record(d)
        if txt:
            return json.loads(txt)
    return None


def _legacy_record(tgt, ref, name, say):
    """A package installed by an old install_*.ps1: no _bsptool.json, but a backup pre_<NAME>_<date> holding every
    replaced file. Main machine / local folder only (old laptop scripts used other backup folders)."""
    if tgt.kind == 'laptop':
        return None
    try:
        m = load_manifest(ref)
    except FileNotFoundError:
        return None
    dirs = sorted(glob.glob(os.path.join(glob.escape(tgt.backup_root), f'pre_{name}_*')))
    for d in reversed(dirs):
        if all(os.path.isfile(os.path.join(d, f['dst'])) for f in m['files']):
            say(f'  no bsptool record: using the backup of the old install script {d}')
            return {'package': name, 'manifest': m['_path'], 'target': tgt.label, 'game': tgt.game, 'backup': d,
                    'installed_at': '(old script)', 'status': m['status'], 'legacy': True,
                    'files': [{'dst': f['dst'], 'src': f['src_abs'], 'existed': True,
                               'md5_before': T.md5_file(os.path.join(d, f['dst'])), 'md5_after': T.md5_file(f['src_abs']), 'eol': ''}
                              for f in m['files']]}
    return None


def _save_record(tgt, rec):
    text = json.dumps(rec, indent=2, ensure_ascii=False)
    tgt.write_record(rec['backup'], text)
    sp = _state_path(tgt, rec['package'])
    os.makedirs(os.path.dirname(sp), exist_ok=True)
    with open(sp, 'w', encoding='utf-8') as f:
        f.write(text)


def _short(h):
    return h[:8] if h else 'none'


def _gates(tgt, probe, lock_owner, problems):
    if probe['running']:
        problems.append(f'{tgt.label}: the game is running - close it first')
    lock = probe['lock']
    if lock and not (lock_owner and lock_owner.lower() in lock.lower()):
        problems.append(f'{tgt.label}: lock {tgt.lock_path} is held: "{lock[:120]}" (empty it, or --lock-owner <name in it>)')


def _write_logs(tgt, line, say):
    T.append_install_log(tgt.mod_log, tgt.log_tag + line)
    say(f'  log: {tgt.mod_log}')
    tgt.game_log(line)
    say(f'  log: {tgt.label} _ultra_tools\\docs\\install_log.txt')


def _put_bytes(tgt, data, rel, note):
    fd, tmp = tempfile.mkstemp(suffix='.ini'); os.close(fd)
    try:
        with open(tmp, 'wb') as f:
            f.write(data)
        return tgt.put(tmp, rel, note)
    finally:
        os.remove(tmp)


def _ini_plan(tgt, entries, cur):
    """-> {file: (old bytes, new bytes, [entry + before])} for the ini entries of a package"""
    plan = {}
    for e in entries:
        if e['file'] not in plan:
            raw = tgt.fetch(e['file']) if cur.get(e['file']) else b''
            if raw is None or (cur.get(e['file']) and T.md5_bytes(raw) != cur[e['file']]):
                # never edit a copy we could not read whole: writing it back would wipe the other sections
                raise Blocked(f'{e["file"]}: could not read the game copy (MD5 {cur[e["file"]]}) - nothing written')
            plan[e['file']] = [raw, raw, []]
        p = plan[e['file']]
        p[1], before = bspini.set_value(p[1], e['section'], e['key'], e['value'])
        p[2].append(dict(e, **before, file_existed=bool(cur.get(e['file']))))
    return plan


def _show(v):
    return '<none>' if v is None else repr(v)


def _pin_problems(files):
    return [f'{f["dst"]}: source {f["src_abs"]} is {f["md5"][:8]}, the manifest pins {f["md5_pinned"][:8]} - refused '
            f'(the frozen copy was changed or replaced)' for f in files if f.get('md5_pinned') and 'md5' in f and f['md5'] != f['md5_pinned']]


# ---------------------------------------------------------------- verify (read only)
def verify(ref, target='main', offline=False, say=print):
    """Checks a package before any install, writing nothing anywhere:
    sources present; LuaCheck (Lua 5.1 syntax, 28591); 28591 encoding (no BOM, no UTF-8 text in lines the game file
    does not already have); line endings; MD5 of the game copy against base_md5 (the file the package was built on);
    if the package was installed before: each backup file against the MD5 the install record wrote for it.
    offline: package only (no game copy: every non-ASCII line is judged, no MD5 / EOL comparison).
    -> 0 when nothing is wrong, 1 otherwise."""
    m = load_manifest(ref)
    name = m['name']
    problems, warns = [], []
    files = m['files']
    for f in files:
        if not os.path.isfile(f['src_abs']):
            problems.append(f'source missing: {f["src_abs"]}')
            continue
        f['data'] = open(f['src_abs'], 'rb').read()
        f['md5'] = T.md5_bytes(f['data'])
    files = [f for f in files if 'data' in f]
    tgt = None if offline else make_target(target)
    say(f'verify {name} ({m["status"]}) ' + ('[offline: package only]' if offline else f'against {tgt.label} ({tgt.game}), read only'))
    cur, bk, rec = {}, {}, None
    if tgt:
        probe = tgt.probe([f['dst'] for f in files] + sorted({e['file'] for e in m['ini']}), tgt.bkdir(name, '00000000'))
        cur = probe['cur']
        if probe['running']:
            warns.append(f'{tgt.label}: the game is running (install would be blocked)')
        if probe['lock']:
            warns.append(f'{tgt.label}: lock held: "{" ".join(probe["lock"].split())[:100]}" (install needs --lock-owner)')
        rec = _find_record(tgt, name) or _legacy_record(tgt, ref, name, lambda *a: None)
        if rec:
            bk = tgt.probe([x['dst'] for x in rec['files']], rec['backup'])['bk']

    # frozen copies (bspfreeze): a pinned md5 that the source no longer has is refused; a loose source that differs from
    # what this package installed before is the "build output moved on" case
    problems += _pin_problems(files)
    if m.get('warning'):
        warns.append('manifest: ' + m['warning'])
    prev = bspfreeze.record_md5(rec)
    for f in files:
        if bspfreeze.is_frozen(m, f):
            continue
        was = prev.get(f['dst']) or prev.get(f['dst'].replace(os.sep, '\\'))
        if was and was != f['md5']:
            problems.append(f'{f["dst"]}: installed before as {was[:8]}, source is now {f["md5"][:8]} (not frozen) - '
                            f'new package name, or bsptool freeze {name} (pin current), or bsptool freeze {name} --from-record {tgt.kind if tgt else "main"}')
        else:
            warns.append(f'{f["dst"]}: not frozen (source outside the package or no md5) - install will freeze it')

    lua = [f for f in files if f['dst'].lower().endswith('.lua')]
    try:
        checks = T.luacheck([f['src_abs'] for f in lua]) if lua else {}
    except (RuntimeError, OSError) as e:
        checks = None
        warns.append(f'LuaCheck could not run here ({str(e)[:120]}): Lua syntax NOT checked')
    for f in files:
        d = f['dst']
        notes = []
        old = tgt.fetch(d) if tgt and cur.get(d) else None
        if d.lower().endswith('.lua'):
            err = checks.get(f['src_abs']) if checks is not None else None
            if err:
                problems.append(f'{d}: LuaCheck: {err}')
            elif checks is not None:
                notes.append('LuaCheck OK')
            enc = T.lua_problems(d, f['data'], old)
            if enc and offline and f.get('base_md5'):
                # no game copy to tell the new lines from the stock ones (stock unitlib.lua has UTF-8 lines)
                warns += [x + ' - offline: may be stock lines, run verify against the target' for x in enc]
            else:
                problems += enc
            if not enc:
                notes.append('28591 OK')
            rule = T.eol_rule_for(d, f.get('eol_rule', 'auto'))
            if rule != 'any':
                e, w, summ = T.check_eol(d, f['data'], old, rule)
                problems += e; warns += w
                notes.append(summ)
        if tgt:
            c, base = cur.get(d), (f.get('base_md5') or '').upper()
            if c == f['md5']:
                notes.append(f'game copy = package {_short(c)} (installed)')
            elif base and c != base:
                problems.append(f'{d}: game file is {_short(c)}, the package was built on {_short(base)} - rebuild it')
            elif base:
                notes.append(f'game copy = base {_short(c)}')
            elif c:
                notes.append(f'game copy {_short(c)} will be replaced')
            else:
                notes.append('new file')
        say(f'  {d}  {_short(f["md5"])}  ' + ', '.join(notes))
    for e in m['ini']:
        line = f'  ini {e["file"]} [{e["section"]}] {e["key"]} = {e["value"]!r}'
        if tgt and cur.get(e['file']):
            raw = tgt.fetch(e['file'])
            line += f'  (now {_show(bspini.get(raw, e["section"], e["key"]) if raw is not None else "?")})'
        say(line)
    if rec:
        say(f'  install record: {rec["backup"]} ({rec.get("installed_at", "?")}{", uninstalled" if rec.get("uninstalled_at") else ""})')
        for x in rec['files']:
            if not x.get('existed'):
                continue
            h = bk.get(x['dst'])
            want = (x.get('md5_before') or '').upper()
            if not h:
                problems.append(f'{x["dst"]}: backup copy missing in {rec["backup"]} - uninstall could not restore it')
            elif want and h != want:
                problems.append(f'{x["dst"]}: backup copy is {_short(h)}, the install record says {_short(want)}')
            else:
                say(f'  backup {x["dst"]}  {_short(h)} = record')
    elif tgt:
        say('  no install record on this target (never installed by bsptool)')
    for w in warns:
        say('  WARN ' + w)
    for p in problems:
        say('  PROBLEM ' + p)
    say(f'  -> {"OK" if not problems else str(len(problems)) + " problem(s)"}')
    return 1 if problems else 0


# ---------------------------------------------------------------- install
def install(ref, target='main', dry_run=False, force=False, lock_owner=None, say=print):
    m = load_manifest(ref)
    tgt = make_target(target)
    name = m['name']
    allowed = m.get('targets')
    from bsptargets import TEST_ALIASES
    if allowed and tgt.kind != 'local' and tgt.kind not in allowed and TEST_ALIASES.get(tgt.kind) not in allowed:
        raise Blocked(f'{name}: manifest allows targets {allowed}, not {tgt.kind}')
    date = _now().strftime('%Y%m%d')
    bkdir = tgt.bkdir(name, date)
    # 08/12 LG: LOGIC64_M4 installed 20:02, uninstalled 20:04, installed again 21:19 -> backup() keeps files already in
    # pre_<NAME>_<date> (from 20:02: smartweapons 081676AC, DLL 7AF189BB), so the 21:21 uninstall put those back over
    # what was there at 21:19 (MSL_STABLE_LUA 2E1881E8, R7 DLL BE931A53). A backup whose install was already undone
    # is spent: a new install after it gets its own folder.
    prev = _find_record(tgt, name)
    if prev and prev.get('uninstalled_at') and os.path.normcase(prev.get('backup', '')) == os.path.normcase(bkdir):
        bkdir = tgt.bkdir(name, date + '_' + _now().strftime('%H%M%S'))
    files = m['files']
    ini = m['ini']
    ini_files = sorted({e['file'] for e in ini})
    rels = [f['dst'] for f in files] + ini_files
    problems, warns = [], []

    # 1. sources
    for f in files:
        if not os.path.isfile(f['src_abs']):
            problems.append(f'source missing: {f["src_abs"]}')
            continue
        f['data'] = open(f['src_abs'], 'rb').read()
        f['md5'] = T.md5_bytes(f['data'])
    problems += _pin_problems(files)            # never overridden by --force
    if problems:
        raise Blocked('\n'.join(problems))

    # 1b. frozen copies: a package installs only bytes kept in its own folder (bspfreeze)
    say(f'{name} -> {tgt.label} ({tgt.game}){"  [dry run]" if dry_run else ""}')
    loose = [f for f in files if not bspfreeze.is_frozen(m, f)]
    if loose:
        prev = bspfreeze.record_md5(_find_record(tgt, name))
        for f in loose:
            was = prev.get(f['dst']) or prev.get(f['dst'].replace(os.sep, '\\'))
            if was and was != f['md5']:
                problems.append(f'{f["dst"]}: this package was installed before with {was[:8]}, its source is now {f["md5"][:8]} '
                                f'(build output changed) - new bytes = new package name; or bsptool freeze {name} to pin the current source as '
                                f'this package (your decision), or bsptool freeze {name} --from-record {tgt.kind} to pin what was installed')
        if problems:
            raise Blocked('\n'.join(problems))
        if dry_run:
            say(f'  freeze: {len(loose)} file(s) not frozen yet - install will copy them into {bspfreeze.frozen_dir(m)} with their MD5')
        else:
            acts, fp = bspfreeze.plan(m)
            if fp:
                raise Blocked('\n'.join(fp))
            bspfreeze.apply(m, acts)
            m = load_manifest(m['_path'])
            for f, g in zip(m['files'], files):
                g['src_abs'], g['md5_pinned'] = f['src_abs'], f['md5_pinned']
            say(f'  frozen {len(acts)} file(s) into {bspfreeze.frozen_dir(m)} (manifest md5 written)')
    probe = tgt.probe(rels, bkdir)
    _gates(tgt, probe, lock_owner, problems)
    cur, bk = probe['cur'], probe['bk']
    plan = _ini_plan(tgt, ini, cur) if ini else {}
    ini_same = all(bspini.get(old, b['section'], b['key']) == b['value'] for old, new, bs in plan.values() for b in bs)
    if all(cur[f['dst']] == f['md5'] for f in files) and ini_same and not force:
        say(f'  already installed (every file and ini key matches the package) - nothing to do'); return 0

    # 3. checks per file
    lua = [f for f in files if f['dst'].lower().endswith('.lua')]
    checks = T.luacheck([f['src_abs'] for f in lua]) if lua else {}
    for f in files:
        d = f['dst']
        f['eol'] = ''
        if d.lower().endswith('.lua'):
            err = checks.get(f['src_abs'])
            if err:
                problems.append(f'{d}: LuaCheck: {err}')
            old = tgt.fetch(d) if cur[d] else None
            problems += T.lua_problems(d, f['data'], old)
        rule = T.eol_rule_for(d, f.get('eol_rule', 'auto'))
        if rule != 'any':
            old = tgt.fetch(d) if cur[d] else None
            e, w, summ = T.check_eol(d, f['data'], old, rule)
            problems += e; warns += w; f['eol'] = summ
        base = f.get('base_md5')
        if base and cur[d] not in (base.upper(), f['md5']) and not force:
            problems.append(f'{d}: game file is {cur[d]}, the package was built on {base.upper()} - rebuild it (or --force)')
        if cur[d] == f['md5'] and not bk[d]:
            warns.append(f'{d}: already the package version and no backup in {bkdir} - original unknown, will not be restored by uninstall')

    # 4. plan
    for f in files:
        d = f['dst']
        act = 'same' if cur[d] == f['md5'] else ('replace' if cur[d] else 'add')
        lc = ' LuaCheck OK' if d.lower().endswith('.lua') and not checks.get(f['src_abs']) else ''
        say(f'  {act:7s} {d}  {_short(cur[d])} -> {_short(f["md5"])}{lc}{"  " + f["eol"] if f["eol"] else ""}'
            f'{"  (backup kept: " + _short(bk[d]) + ")" if bk[d] else ""}')
    for fn, (old, new, bs) in plan.items():
        for b in bs:
            say(f'  ini     {fn} [{b["section"]}] {b["key"]}: {_show(b["old"])} -> {b["value"]!r}'
                + ('' if b['existed'] else ' (new key' + ('' if b['section_existed'] else ', new section') + ')'))
        if not cur[fn]:
            warns.append(f'{fn}: not in the game yet - it will be created')
    for w in warns:
        say('  warn: ' + w)
    say(f'  backup: {bkdir}')
    if problems:
        for p in problems:
            say('  BLOCKED: ' + p)
        if dry_run:
            return 1
        raise Blocked('\n'.join(problems))
    if dry_run:
        say('  dry run: all checks passed, nothing written'); return 0

    # 5. do it
    note = f'bsptool {name}'
    tgt.backup(bkdir, [f['dst'] for f in files if cur[f['dst']] and cur[f['dst']] != f['md5']] + [fn for fn in plan if cur[fn]])
    probe2 = tgt.probe(rels, bkdir)
    recfiles = []
    for f in files:
        d = f['dst']
        # True: there was a game file (backed up); False: the package adds it; None: already the package version, original unknown
        existed = True if probe2['bk'][d] else False if cur[d] is None else None if cur[d] == f['md5'] else True
        if existed and not probe2['bk'][d]:
            raise Blocked(f'{d}: backup was not written to {bkdir}')
        got = tgt.put(f['src_abs'], d, note) if cur[d] != f['md5'] else cur[d]
        if got != f['md5']:
            raise Blocked(f'{d}: MD5 after copy is {got}, expected {f["md5"]} (backup in {bkdir})')
        recfiles.append({'dst': d, 'src': f['src_abs'], 'existed': existed, 'md5_before': probe2['bk'][d] if existed else None,
                         'md5_after': f['md5'], 'eol': f['eol']})
        say(f'  ok {d} {f["md5"]}')
    recini = []
    for fn, (old, new, bs) in plan.items():
        if new != old:
            got = _put_bytes(tgt, new, fn, note)
            if got != T.md5_bytes(new):
                raise Blocked(f'{fn}: MD5 after writing the ini is {got}, expected {T.md5_bytes(new)} (backup in {bkdir})')
        recini += bs
        say(f'  ok {fn} ({len(bs)} key(s))')
    stamp = _now().strftime('%Y-%m-%d %H:%M')
    rec = {'package': name, 'manifest': m['_path'], 'target': tgt.label, 'game': tgt.game, 'backup': bkdir,
           'installed_at': stamp, 'status': m['status'], 'files': recfiles, 'ini': recini}
    _save_record(tgt, rec)

    # 6. logs + rollback row
    tgt_opt = '' if tgt.kind == 'main' else f' --target {tgt.label}'
    files_txt = '; '.join(f'{r["dst"]} {_short(r["md5_before"])} -> {_short(r["md5_after"])}' + (f' ({r["eol"]})' if r['eol'] else '')
                          for r in recfiles)
    if recini:
        files_txt += ('; ' if files_txt else '') + 'ini ' + '; '.join(
            f'{b["file"]} [{b["section"]}] {b["key"]} {b["old"] if b["existed"] else "(none)"} -> {b["value"]}' for b in recini)
    luatxt = f' LuaCheck OK ({len(lua)} Lua).' if lua else ''
    bkshow = bkdir.replace(tgt.game + '\\', '') if tgt.kind == 'main' else bkdir
    line = (f'{stamp} {name} ({m["status"]}) [bsptool]: {m["description"]} Files: {files_txt}.{luatxt} '
            f'Backup {bkshow}. Rollback: bsptool uninstall {name}{tgt_opt}')
    _write_logs(tgt, line, say)
    row = T.rollback_row(stamp[:10], name, (f'({tgt.label}) ' if tgt.kind != 'main' else '') + m['description'] + ' ' + m['status'],
                         f'`MOD\\tools\\bsptool\\bsptool.cmd uninstall {name}{tgt_opt}` (backup {os.path.basename(bkdir)})')
    if T.append_rollback_row(tgt.rollback, row):
        say(f'  rollback row: {tgt.rollback}')
    say(f'{name} installed on {tgt.label}')
    return 0


# ---------------------------------------------------------------- uninstall
def uninstall(ref, target='main', dry_run=False, force=False, lock_owner=None, say=print):
    try:
        name = load_manifest(ref)['name']
    except FileNotFoundError:
        name = ref.upper()
    tgt = make_target(target)
    rec = _find_record(tgt, name)
    if not rec:
        rec = _legacy_record(tgt, ref, name, say)
    if not rec:
        raise Blocked(f'{name}: no install record on {tgt.label} (local state or _bsptool.json in a backup pre_{name}_*)')
    if rec.get('uninstalled_at'):
        say(f'{name}: already uninstalled on {tgt.label} at {rec["uninstalled_at"]}'); return 0
    bkdir = rec['backup']
    recini = rec.get('ini', [])
    ini_files = sorted({b['file'] for b in recini})
    rels = [r['dst'] for r in rec['files']] + ini_files
    say(f'{name} uninstall on {tgt.label} (installed {rec["installed_at"]}, backup {bkdir}){"  [dry run]" if dry_run else ""}')
    probe = tgt.probe(rels, bkdir)
    problems = []
    _gates(tgt, probe, lock_owner, problems)
    for r in rec['files']:
        d, c = r['dst'], probe['cur'][r['dst']]
        if r['existed'] is None:
            act = 'keep    (was already the package version before the install, original unknown)'
        elif r['existed']:
            act = f'restore {_short(c)} -> {_short(r["md5_before"])}'
            if probe['bk'][d] != r['md5_before']:
                problems.append(f'{d}: backup file is {probe["bk"][d]}, record says {r["md5_before"]}')
        else:
            act = f'remove  {_short(c)} (added by the package; moved to backup _removed)'
        if c != r['md5_after'] and not force:
            problems.append(f'{d}: changed since the install ({c} != {r["md5_after"]}) - another install touched it (--force to restore anyway)')
        say(f'  {act}  {d}')
    undo = {}
    for fn in ini_files:
        raw = tgt.fetch(fn) if probe['cur'].get(fn) else None
        if raw is None or T.md5_bytes(raw) != probe['cur'][fn]:
            problems.append(f'{fn}: ini file is gone from the game or could not be read whole'); continue
        new = raw
        for b in reversed([x for x in recini if x['file'] == fn]):
            now = bspini.get(new, b['section'], b['key'])
            if now != b['value'] and not force:
                problems.append(f'{fn} [{b["section"]}] {b["key"]}: is {_show(now)} now, the install wrote {b["value"]!r} - '
                                f'changed since (--force to restore anyway)')
            new = bspini.restore(new, b)
            say(f'  ini     {fn} [{b["section"]}] {b["key"]}: {_show(now)} -> '
                + (repr(b['old']) if b['existed'] else '(key removed' + ('' if b['section_existed'] else ', section too if empty') + ')'))
        undo[fn] = (raw, new)
    if problems:
        for p in problems:
            say('  BLOCKED: ' + p)
        if dry_run:
            return 1
        raise Blocked('\n'.join(problems))
    if dry_run:
        say('  dry run: all checks passed, nothing written'); return 0
    note = f'bsptool {name} OFF'
    for r in rec['files']:
        if r['existed'] is None:
            say(f'  kept {r["dst"]}'); continue
        if r['existed']:
            got = tgt.restore(bkdir, r['dst'], note)
            if got != r['md5_before']:
                raise Blocked(f'{r["dst"]}: MD5 after restore {got} != {r["md5_before"]}')
        else:
            tgt.retire(bkdir, r['dst'], note)
        say(f'  ok {r["dst"]}')
    for fn, (raw, new) in undo.items():
        if new != raw:
            got = _put_bytes(tgt, new, fn, note)
            if got != T.md5_bytes(new):
                raise Blocked(f'{fn}: MD5 after restoring the ini keys is {got}, expected {T.md5_bytes(new)}')
        say(f'  ok {fn}')
    stamp = _now().strftime('%Y-%m-%d %H:%M')
    rec['uninstalled_at'] = stamp
    _save_record(tgt, rec)
    line = f'{stamp} {name} OFF [bsptool]: ' + '; '.join(
        (f'{r["dst"]} restored {_short(r["md5_before"])}' if r['existed'] else f'{r["dst"]} kept (original unknown)'
         if r['existed'] is None else f'{r["dst"]} removed (kept in backup _removed)') for r in rec['files']) \
        + ('; ' if rec['files'] and recini else '') + '; '.join(
            f'{b["file"]} [{b["section"]}] {b["key"]} ' + (f'back to {b["old"]}' if b['existed'] else 'removed') for b in recini) \
        + f'. From {bkdir}.'
    _write_logs(tgt, line, say)
    say(f'{name} uninstalled on {tgt.label}')
    return 0


# ---------------------------------------------------------------- status
def status(ref, target='main', say=print):
    m = load_manifest(ref)
    tgt = make_target(target)
    name = m['name']
    rec = _find_record(tgt, name)
    bkdir = rec['backup'] if rec else tgt.bkdir(name, _now().strftime('%Y%m%d'))
    ini_files = sorted({e['file'] for e in m['ini']})
    rels = [f['dst'] for f in m['files']] + ini_files
    probe = tgt.probe(rels, bkdir)
    before = {r['dst']: r['md5_before'] for r in rec['files']} if rec else {}
    states, lines = [], []
    for f in m['files']:
        d = f['dst']
        src = T.md5_file(f['src_abs'])
        c = probe['cur'][d]
        if c is None:
            s = 'absent'
        elif c == src:
            s = 'INSTALLED'
        elif c == before.get(d) or (f.get('base_md5') and c == f['base_md5'].upper()):
            s = 'original'
        else:
            s = 'other'
        states.append(s)
        lines.append(f'  {s:9s} {d}  game {_short(c)}  package {_short(src)}')
    olds = {(b['file'], b['section'].lower(), b['key'].lower()): b for b in (rec or {}).get('ini', [])}
    raws = {fn: (tgt.fetch(fn) if probe['cur'].get(fn) else None) for fn in ini_files}
    for e in m['ini']:
        raw = raws[e['file']]
        v = bspini.get(raw, e['section'], e['key']) if raw is not None else None
        b = olds.get((e['file'], e['section'].lower(), e['key'].lower()))
        if v == e['value']:
            s = 'INSTALLED'
        elif v is None:
            s = 'absent'
        elif (b and b['existed'] and v == b['old']) or not b or rec.get('uninstalled_at'):
            s = 'original'          # the value the game had before (no install record: whatever is there now)
        else:
            s = 'other'
        states.append(s)
        lines.append(f'  {s:9s} {e["file"]} [{e["section"]}] {e["key"]}  game {_show(v)}  package {e["value"]!r}')
    live = bool(rec) and not rec.get('uninstalled_at')
    if not live:   # nothing of this package is on the target: equal values were written by someone else
        same = sum(s == 'INSTALLED' for s in states)
        states = ['same' if s == 'INSTALLED' else s for s in states]
        lines = [l.replace('  INSTALLED ', '  same      ', 1) for l in lines]
        whole = ('not installed by bsptool; every value equals the package' if same == len(states) else
                 'not installed' + (f' ({same}/{len(states)} values equal the package, written outside bsptool)' if same else ''))
    else:
        whole = 'INSTALLED' if all(s == 'INSTALLED' for s in states) else \
            'not installed' if all(s in ('original', 'absent') for s in states) else 'mixed/changed'
    say(f'{name} on {tgt.label}: {whole}  ({m["status"]})'
        + (f'; last record: installed {rec["installed_at"]}' + (f', uninstalled {rec["uninstalled_at"]}' if rec.get('uninstalled_at') else '')
           + f', backup {rec["backup"]}' if rec else '; no install record'))
    for l in lines:
        say(l)
    if probe['running']:
        say(f'  note: game is running on {tgt.label}')
    if probe['lock']:
        say(f'  note: lock held: {" ".join(probe["lock"].split())[:120]}')
    return 0
