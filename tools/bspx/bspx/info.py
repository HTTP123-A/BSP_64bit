"""Read-only commands that work the same on Windows and Linux: `bspx status` and `bspx package verify`.
Nothing here writes outside the bspx log, starts the game or reads a host address."""
import hashlib
import os
import platform
import re
import struct
import subprocess
import sys

from . import core
from .core import P, IS_WIN

LAUNCHER = 'Battlestations Pacific x64.exe'
MACHINES = {0x8664: 'x64', 0x14c: 'x86', 0xaa64: 'arm64'}


def _git_head(src):
    """-> 'abcdef123 branch' of the tree (git when it exists, else .git/HEAD), or '-'"""
    try:
        r = subprocess.run(['git', '-C', src, 'log', '-1', '--format=%h %s'], capture_output=True, timeout=20,
                           creationflags=core.CREATE_NO_WINDOW if IS_WIN else 0)
        if r.returncode == 0:
            return r.stdout.decode('utf-8', 'replace').strip()[:100]
    except (OSError, subprocess.TimeoutExpired):
        pass
    try:
        g = os.path.join(src, '.git')
        if os.path.isfile(g):                                 # a worktree: "gitdir: ..."
            g = os.path.join(src, open(g, encoding='utf-8').read().split(':', 1)[1].strip())   # relative gitdir: from src
        return open(os.path.join(g, 'HEAD'), encoding='utf-8').read().strip()
    except (OSError, IndexError):
        return '-'


def _last_line(path):
    try:
        with open(path, 'rb') as h:
            h.seek(0, 2)
            h.seek(max(0, h.tell() - 4096))
            lines = [l for l in h.read().decode('utf-8', 'replace').splitlines() if l.strip()]
        return lines[-1].strip()[:200] if lines else '(empty)'
    except OSError:
        return None


def status(ctx, a):
    """one screen: what bspx is, where it looks, what is installed, whether the game runs. Read only, exit 0."""
    out = []

    def row(k, v):
        out.append('%-14s %s' % (k, v))

    from .cli import VERSION
    row('bspx', '%s (%s)' % (VERSION, 'bspx.exe' if core.FROZEN else ('bspx.pyz' if '.pyz' in (sys.argv[0] or '') else 'source')))
    row('system', '%s %s, python %s' % (platform.system(), platform.release(), platform.python_version()))
    try:
        row('python', ' '.join(core.python_exe()) + ('  (for the wrapped scripts)' if core.FROZEN else ''))
    except core.Refused as e:
        row('python', 'NONE: %s' % e)
    row('host', '%s  caps: threads %s, gb %s, priority %s' % (ctx.host, ctx.caps.get('threads') or '-', ctx.caps.get('gb') or '-',
                                                             ctx.caps.get('priority') or '-'))
    row('BSP_Source', '%s%s' % (P['src'], '' if os.path.isdir(P['src']) else '  (MISSING)'))
    if os.path.isdir(P['src']):
        row('  head', _git_head(P['src']))
    row('MOD', '%s%s' % (P['mod'], '' if os.path.isdir(P['mod']) else '  (missing here%s)' % ('' if IS_WIN else '; set BSPX_MOD')))
    s = core.local_settings()
    row('local.json', ('keys: ' + ', '.join(sorted(s))) if s else 'missing')
    game = P['game']
    if os.path.isdir(game):
        build = None
        try:
            build = open(os.path.join(game, 'bin', 'build.txt'), encoding='utf-8', errors='replace').read().strip().splitlines()[0][:80]
        except (OSError, IndexError):
            pass
        row('out/game', '%s, build %s' % (game, build or '?'))
    else:
        row('out/game', 'not on this machine' if not IS_WIN else 'MISSING: %s' % game)
    st, detail = core.game_state()
    row('game', st + (('  ' + detail.splitlines()[0][:120]) if detail else ''))
    last = _last_line(os.path.join(P['mod'], 'install_log.txt'))
    if last is not None:
        row('last install', last)
    try:
        logs = sorted(f for f in os.listdir(P['logs']) if f.endswith('.log'))
        row('bspx logs', '%s (%d, last %s)' % (P['logs'], len(logs), logs[-2] if len(logs) > 1 else '-'))   # [-1] is this call
    except OSError:
        row('bspx logs', '%s (none)' % P['logs'])
    row('install', 'this machine' if IS_WIN else 'refused here (Windows only); read-only commands work')
    for l in out:
        ctx.log.say(l)
    return 0


# ---------------------------------------------------------------- package verify
def pe_machine(path):
    """-> 'x64' / 'x86' / ... for a PE file, None when it is not one"""
    try:
        with open(path, 'rb') as h:
            mz = h.read(64)
            if len(mz) < 64 or mz[:2] != b'MZ':
                return None
            off = struct.unpack_from('<I', mz, 0x3c)[0]
            h.seek(off)
            hdr = h.read(6)
            if hdr[:4] != b'PE\0\0':
                return None
            m = struct.unpack_from('<H', hdr, 4)[0]
            return MACHINES.get(m, hex(m))
    except (OSError, struct.error):
        return None


def _md5(p):
    h = hashlib.md5()
    with open(p, 'rb') as f:
        for b in iter(lambda: f.read(1 << 20), b''):
            h.update(b)
    return h.hexdigest()


def _sha256(p):
    h = hashlib.sha256()
    with open(p, 'rb') as f:
        for b in iter(lambda: f.read(1 << 20), b''):
            h.update(b)
    return h.hexdigest()


def package_verify(ctx, a):
    """read-only check of a BSP64 player package folder (old or g6 layout). Exit 0 = good, 1 = problems, 3 = not a folder."""
    root = a.folder
    if not root or not os.path.isdir(root):
        raise core.Refused('package verify FOLDER: no such folder: %s' % root)
    bad, warn = [], []
    files = []
    for d, _, fs in os.walk(root):
        for f in fs:
            if os.path.isfile(os.path.join(d, f)):
                files.append(os.path.relpath(os.path.join(d, f), root))
            else:
                bad.append('not a readable file (broken link?): %s' % os.path.relpath(os.path.join(d, f), root))
    files.sort()
    total = sum(os.path.getsize(os.path.join(root, r)) for r in files)
    layout = 'old' if os.path.isfile(os.path.join(root, 'bin', 'boot.exe')) else 'g6'
    ctx.log.say('package %s: %d files, %.1f MB, layout %s' % (root, len(files), total / 1048576.0, layout))
    launcher = os.path.join(root, LAUNCHER)
    if not os.path.isfile(launcher):
        bad.append('no root exe "%s"' % LAUNCHER)
    elif pe_machine(launcher) != 'x64':
        bad.append('root exe is not an x64 PE (%s)' % pe_machine(launcher))
    ini = os.path.join(root, 'bin', 'clean', 'replace.ini')
    if not os.path.isfile(ini):
        bad.append('no bin/clean/replace.ini')
    else:
        txt = open(ini, 'rb').read().decode('latin-1')
        vals = re.findall(r'(?m)^\s*([0-9A-Fa-f]{8})\s*=\s*([01])', txt)
        on = sum(1 for _, v in vals if v == '1')
        ctx.log.say('replace.ini: %d address lines, %d on, %d off' % (len(vals), on, len(vals) - on))
        if not vals:
            warn.append('replace.ini has no address lines')
    if layout == 'old':
        for r in (os.path.join('bin', 'bsp_guest.exe'), os.path.join('bin', 'renderer', 'bsp_r4.dll')):
            if not os.path.isfile(os.path.join(root, r)):
                bad.append('old layout without %s' % r)
    pes = {}
    for r in files:
        if r.lower().endswith(('.exe', '.dll')):
            m = pe_machine(os.path.join(root, r))
            pes[r] = m
            if m is None:
                bad.append('%s is not a PE file' % r)
    kinds = {}
    for m in pes.values():
        kinds[m] = kinds.get(m, 0) + 1
    ctx.log.say('PE files: ' + (', '.join('%d %s' % (n, k) for k, n in sorted(kinds.items(), key=lambda x: str(x[0]))) or 'none'))
    empty = [r for r in files if os.path.getsize(os.path.join(root, r)) == 0]
    if empty:
        warn.append('%d empty file(s): %s' % (len(empty), ', '.join(empty[:5])))
    for sub in ('user', ):
        if os.path.isdir(os.path.join(root, sub)):
            warn.append('package carries %s/ (install never writes it; saves stay as they are)' % sub)
    if os.path.isfile(os.path.join(root, 'boot.ini')):
        warn.append('package carries boot.ini (install never writes it)')
    sums = os.path.join(os.path.dirname(os.path.abspath(root)), 'SHA256.txt')   # pack_player.py writes it beside BSP64
    if os.path.isfile(sums):
        n = 0
        for l in open(sums, encoding='utf-8', errors='replace'):
            if not l.strip():
                continue
            m = re.match(r'^([0-9a-fA-F]{64}) [ *](.+)$', l.strip())      # "HASH *name" (pack_player) or "HASH  name" (sha256sum)
            if not m:
                bad.append('SHA256.txt: line not understood: %s' % l.strip()[:80])
                continue
            n += 1
            f = os.path.join(root, *m.group(2).replace('\\', '/').split('/'))
            if not os.path.isfile(f):
                bad.append('SHA256.txt names a missing file: %s' % m.group(2))
            elif _sha256(f) != m.group(1).lower():
                bad.append('SHA256 differs: %s' % m.group(2))
        ctx.log.say('SHA256.txt: %d file(s) checked' % n)
        if not n:
            bad.append('SHA256.txt checks no file')
    else:
        warn.append('no SHA256.txt beside the package folder (pack_player.py writes one)')
    if a.against:
        if not os.path.isdir(a.against):
            raise core.Refused('--against: no such folder: %s' % a.against)
        add = rep = same = 0
        for r in files:
            if r.split(os.sep)[0] in ('user', ) or r == 'boot.ini':
                continue
            o = os.path.join(a.against, r)
            if not os.path.isfile(o):
                add += 1
            elif os.path.getsize(o) != os.path.getsize(os.path.join(root, r)) or (a.bytes and _md5(o) != _md5(os.path.join(root, r))):
                rep += 1
            else:
                same += 1
        ctx.log.say('against %s: %d add, %d replace, %d same%s' % (a.against, add, rep, same,
                                                                   '' if a.bytes else ' (size only; --bytes compares md5)'))
    for w in warn:
        ctx.log.say('WARN ' + w)
    for b in bad:
        ctx.log.say('FAIL ' + b)
    ctx.log.say('package verify: %s' % ('PASS' if not bad else 'FAIL (%d)' % len(bad)))
    return 1 if bad else 0
