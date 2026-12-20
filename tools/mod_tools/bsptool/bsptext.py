"""Text rules of the project: install_log (28591, CRLF, ASCII only), rollback table (UTF-8 no BOM, CRLF),
Lua files (28591, LuaCheck, line-ending rules; smartweapons.lua = LF with exactly one CRLF)."""
import hashlib
import os
import subprocess
import tempfile
import unicodedata

MOD = os.environ.get('BSP_MOD') or os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))   # ...\MOD (BSP_MOD: copies elsewhere)
LUACHECK_CS = os.path.join(MOD, 'tools', 'scripts', 'LuaCheck.cs')

_REPL = {'đ': 'd', 'Đ': 'D', '–': '-', '—': '-', '→': '->', '←': '<-', '↔': '<->', '“': '"', '”': '"',
         '‘': "'", '’': "'", '…': '...', '×': 'x', '≤': '<=', '≥': '>=', '≈': '~', '✔': 'OK', '°': ' deg'}


def ascii_fold(s: str) -> str:
    """'không dấu': Vietnamese and typographic characters -> plain ASCII ('?' for anything left)."""
    for k, v in _REPL.items():
        s = s.replace(k, v)
    s = unicodedata.normalize('NFKD', s)
    s = ''.join(c for c in s if not unicodedata.combining(c))
    s = s.replace('\r', ' ').replace('\n', ' ')
    return s.encode('ascii', 'replace').decode('ascii')


def md5_bytes(b: bytes) -> str:
    return hashlib.md5(b).hexdigest().upper()


def md5_file(path: str):
    if not os.path.isfile(path):
        return None
    h = hashlib.md5()
    with open(path, 'rb') as f:
        for blk in iter(lambda: f.read(1 << 20), b''):
            h.update(blk)
    return h.hexdigest().upper()


def append_install_log(path: str, line: str) -> None:
    """One line, ASCII (28591-safe), CRLF; adds a CRLF first if the file does not end with one."""
    data = (ascii_fold(line) + '\r\n').encode('latin-1')
    os.makedirs(os.path.dirname(path), exist_ok=True)
    prefix = b''
    if os.path.isfile(path) and os.path.getsize(path) > 0:
        with open(path, 'rb') as f:
            f.seek(-1, 2)
            if f.read(1) != b'\n':
                prefix = b'\r\n'
    with open(path, 'ab') as f:
        f.write(prefix + data)


def rollback_row(date: str, name: str, change: str, rollback: str) -> str:
    cell = lambda s: ascii_fold(s).replace('|', '/')
    return f'| {date} | {cell(name)} | {cell(change)} | {cell(rollback)} |'


def append_rollback_row(path: str, row: str) -> bool:
    """Append one table row (UTF-8 without BOM, CRLF). Returns False if the same row is already there."""
    raw = open(path, 'rb').read() if os.path.isfile(path) else b''
    bom = raw.startswith(b'\xef\xbb\xbf')
    text = raw[3:].decode('utf-8') if bom else raw.decode('utf-8')
    if row in text.replace('\r\n', '\n').split('\n'):
        return False
    if text and not text.endswith('\n'):
        text += '\r\n'
    text += row + '\r\n'
    with open(path, 'wb') as f:
        f.write(text.encode('utf-8'))     # no BOM, even if the old file had one
    return True


# ---------------------------------------------------------------- line endings
def eol_stats(b: bytes) -> dict:
    crlf = b.count(b'\r\n')
    lf = b.count(b'\n') - crlf
    cr = b.count(b'\r') - crlf
    kind = 'none' if crlf == lf == cr == 0 else 'crlf' if lf == cr == 0 else 'lf' if crlf == cr == 0 else 'mixed'
    return {'crlf': crlf, 'lf': lf, 'cr': cr, 'kind': kind}


def eol_rule_for(dst: str, rule: str) -> str:
    if rule and rule != 'auto':
        return rule
    if os.path.basename(dst).lower() == 'smartweapons.lua':
        return 'smartweapons'
    return 'auto' if dst.lower().endswith('.lua') else 'any'


def check_eol(dst: str, new: bytes, old, rule: str = 'auto'):
    """Returns (errors, warnings, summary). old = current file bytes in the game or None (new file)."""
    rule = eol_rule_for(dst, rule)
    n = eol_stats(new)
    o = eol_stats(old) if old is not None else None
    errs, warns = [], []
    if rule == 'smartweapons':
        if n['crlf'] != 1 or n['cr']:
            errs.append(f'{dst}: smartweapons.lua must be LF with exactly 1 CRLF (has {n["crlf"]} CRLF, {n["lf"]} LF, {n["cr"]} CR)')
    elif rule in ('crlf', 'lf'):
        if n['kind'] not in (rule, 'none'):
            errs.append(f'{dst}: must be {rule.upper()} only (has {n["crlf"]} CRLF, {n["lf"]} LF)')
    elif rule == 'auto' and o is not None:
        if o['kind'] in ('crlf', 'lf') and n['kind'] not in (o['kind'], 'none'):
            errs.append(f'{dst}: game file is {o["kind"].upper()} only, new file is {n["kind"]} ({n["crlf"]} CRLF, {n["lf"]} LF)')
        elif o['kind'] == 'mixed' and n['kind'] != 'mixed':
            warns.append(f'{dst}: game file has mixed line endings, new file is {n["kind"]}')
    summary = (f'CRLF {o["crlf"]}->{n["crlf"]}, LF {o["lf"]}->{n["lf"]}' if o else f'new file: {n["crlf"]} CRLF, {n["lf"]} LF')
    return errs, warns, summary


def lua_problems(dst: str, new: bytes, old: bytes = None):
    """BOM, or UTF-8 text that the game file did not already have (stock unitlib.lua carries some UTF-8 descriptions:
    lines already in the game file are accepted, only new lines are judged)."""
    errs = []
    if new.startswith(b'\xef\xbb\xbf'):
        errs.append(f'{dst}: UTF-8 BOM (game Lua files are 28591)')
    known = set(old.splitlines()) if old else set()
    added = [ln for ln in new.splitlines() if ln not in known and any(b > 127 for b in ln)]
    try:
        t = b'\n'.join(added).decode('utf-8')
        if any(ord(c) > 127 for c in t):
            errs.append(f'{dst}: {len(added)} new line(s) look like UTF-8 text with non-ASCII characters (game Lua files are 28591)')
    except UnicodeDecodeError:
        pass   # bytes >= 0x80 that are not UTF-8: fine for 28591
    return errs


def luacheck(paths):
    """Runs the project's LuaCheck.cs (Lua 5.1 syntax, file read as 28591) on local files -> {path: None | error}."""
    if not paths:
        return {}
    if not os.path.isfile(LUACHECK_CS):
        raise RuntimeError(f'LuaCheck.cs not found: {LUACHECK_CS}')
    fd, lst = tempfile.mkstemp(suffix='.txt'); os.close(fd)
    fd, ps1 = tempfile.mkstemp(suffix='.ps1'); os.close(fd)
    try:
        with open(lst, 'w', encoding='utf-8') as f:
            f.write('\n'.join(paths))
        with open(ps1, 'w', encoding='utf-8-sig') as f:
            f.write("param([string]$List)\n$ErrorActionPreference='Stop'\n"
                    f"if (-not ('LuaCheck' -as [type])) {{ Add-Type -Path '{LUACHECK_CS}' }}\n"
                    "$enc = [Text.Encoding]::GetEncoding(28591)\n"
                    "foreach ($f in [IO.File]::ReadAllLines($List)) { if (-not $f) { continue }\n"
                    "  $e = [LuaCheck]::Check([IO.File]::ReadAllText($f, $enc)); if ($e) { \"ERR`t$f`t$e\" } else { \"OK`t$f\" } }\n")
        out = subprocess.run(['powershell', '-NoProfile', '-NonInteractive', '-ExecutionPolicy', 'Bypass', '-File', ps1, lst],
                             capture_output=True, timeout=300)
        res = {}
        for line in out.stdout.decode('utf-8', 'replace').splitlines():
            parts = line.split('\t')
            if len(parts) >= 2 and parts[0] in ('OK', 'ERR'):
                res[parts[1]] = None if parts[0] == 'OK' else (parts[2] if len(parts) > 2 else 'error')
        missing = [p for p in paths if p not in res]
        if missing:
            raise RuntimeError('LuaCheck did not answer for ' + ', '.join(missing) + ': ' + out.stderr.decode('utf-8', 'replace')[-500:])
        return res
    finally:
        for p in (lst, ps1):
            try:
                os.remove(p)
            except OSError:
                pass
