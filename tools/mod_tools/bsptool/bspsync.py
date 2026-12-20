"""bspsync - mirror a local game folder to a test machine (10/12, L: all-in-one hybrid build MOD\\hybrid\\out\\game).

robocopy /MIR semantics over ssh (no SMB share to the test machines):
  * local manifest (rel path -> size, mtime) vs remote manifest (one PowerShell listing over ssh)
  * changed / new files go as ONE tar stream: tar -cf - -T list | ssh host "tar -xf - -C dest" (Windows tar.exe on both
    sides keeps mtimes, so the next run only sends what changed)
  * files on the remote side that the source no longer has are deleted (mirror), except excluded names
  * names in `exclude` (any path component, case-insensitive) are neither sent nor deleted: the machine keeps them
Laptop / LG only (direct ssh); win4060 sits behind a jump host and would need a relay.
"""
import base64
import os
import subprocess
import tempfile
import uuid

import bsptargets as T


SKIP_SUFFIX = ('.log',)   # 11/12: a log growing on the source (user playing out\game) truncated the tar stream;
                          # logs are output, never game data: neither sent nor deleted
NO_LINK_SUFFIX = ('.ini', '.cfg', '.sav', '.log', '.txt', '.json', '.xml')   # files a game may write in place


KEEP_PREFIX = ('_ultra_tools/dumps/',)   # 11/12: minidumps the game wrote on the machine (crash evidence): never deleted
DUMP_DIR = r'_ultra_tools\dumps'


def _excluded(rel, excl):
    r = rel.replace('\\', '/').lower()
    if r.startswith(KEEP_PREFIX) or (r.startswith('_ultra_tools/') and r.endswith('.log')):
        return True
    return rel.lower().endswith(SKIP_SUFFIX) or any(p.lower() in excl for p in rel.replace('\\', '/').split('/'))


def local_manifest(src, excl):
    out = {}
    for root, dirs, files in os.walk(src):
        dirs[:] = [d for d in dirs if d.lower() not in excl]
        for f in files:
            p = os.path.join(root, f)
            rel = os.path.relpath(p, src).replace('\\', '/')
            if _excluded(rel, excl):
                continue
            st = os.stat(p)
            out[rel] = (st.st_size, int(st.st_mtime))
    return out


# 11/12 (LG held a lock 06:02-07:1x with nothing running): every ssh step of a sync has its own limit; a step past
# it raises TimeoutExpired -> the pipeline grades INFRA and releases claim + lock
STEP_TIMEOUT_S = 120
MANIFEST_TIMEOUT_S = 600


def remote_manifest(tgt, dest):
    body = (f"$d = {T._q(dest)}; New-Item -ItemType Directory -Force $d | Out-Null; $n = $d.TrimEnd('\\').Length + 1\n"
            "$e = [DateTime]'1970-01-01'\n"
            # names as base64 UTF-8: the ssh console code page turns "–" into "-" (10/12)
            "Get-ChildItem -LiteralPath $d -Recurse -File -Force | ForEach-Object { 'F|' + "
            "[Convert]::ToBase64String([Text.Encoding]::UTF8.GetBytes($_.FullName.Substring($n))) + '|' + "
            "$_.Length + '|' + [int64]($_.LastWriteTimeUtc - $e).TotalSeconds }\n'@@OK'")
    out = {}
    old = getattr(tgt, 'call_timeout', None)
    tgt.call_timeout = MANIFEST_TIMEOUT_S   # 46k files listed: longer than the small steps
    try:
        lines = tgt._remote(body)
    finally:
        tgt.call_timeout = old if old is not None else 600
    for l in lines:
        if l.startswith('F|'):
            rel, size, mt = l[2:].rsplit('|', 2)
            rel = base64.b64decode(rel).decode('utf-8')
            out[rel.replace('\\', '/')] = (int(size), int(mt))
    return out


def plan(src, tgt, dest, exclude):
    excl = {x.lower() for x in exclude or []}
    loc = local_manifest(src, excl)
    rem = {k: v for k, v in remote_manifest(tgt, dest).items() if not _excluded(k, excl)}
    send = sorted(k for k, v in loc.items() if rem.get(k) is None or rem[k][0] != v[0] or abs(rem[k][1] - v[1]) > 2)
    delete = sorted(k for k in rem if k not in loc)
    return loc, send, delete


def _remote_lines(tgt, dest, lines, ps_per_line):
    """run a PowerShell body per (base64 batch of) relative names; $r = the name, $d = dest"""
    for i in range(0, len(lines), 200):
        b64 = base64.b64encode('\n'.join(lines[i:i + 200]).encode('utf-8')).decode()
        tgt._remote(f"$d = {T._q(dest)}; foreach ($l in [Text.Encoding]::UTF8.GetString([Convert]::FromBase64String('{b64}')) -split \"`n\") "
                    f"{{ if ($l) {{ {ps_per_line} }} }}\n'@@OK'")


def sync(src, machine, dest, exclude=(), say=print, timeout=4 * 3600, link_from=None):
    """-> dict(sent, deleted, bytes, files, linked) ; raises on failure.
    link_from (11/12, laptop D: full with a 2nd 23 GB copy): a folder on the same machine/volume whose files with the
    same size+mtime become HARD LINKS in dest instead of being sent. Every file about to be written is deleted first,
    so tar never writes through a link into link_from."""
    tgt = T.make_target(machine)
    tgt.call_timeout = STEP_TIMEOUT_S
    # 11/12: jump hosts too (win4060): the tar stream goes "ssh jump ssh alias tar -xf -"; the base copy should already be
    # on the machine (seed / link_from), only the difference crosses the jump
    loc, send, delete = plan(src, tgt, dest, exclude)
    linked = 0
    if link_from and send:
        seed = remote_manifest(tgt, link_from)
        same = [k for k in send if k in seed and seed[k][0] == loc[k][0] and abs(seed[k][1] - loc[k][1]) <= 2
                and not k.lower().endswith(NO_LINK_SUFFIX)]
        if same:
            _remote_lines(tgt, dest, [k.replace('/', '\\') for k in same],
                          f"$p = Join-Path $d $l; $s = Join-Path {T._q(link_from)} $l; "
                          "New-Item -ItemType Directory -Force (Split-Path $p) | Out-Null; "
                          "Remove-Item -LiteralPath $p -Force -EA SilentlyContinue; "
                          "New-Item -ItemType HardLink -Path $p -Target $s -EA SilentlyContinue | Out-Null")
            linked = len(same)
            say(f'sync {machine}:{dest}: {linked} unchanged files hard-linked from {link_from}')
            loc, send, delete = plan(src, tgt, dest, exclude)
    # break links / old copies before tar writes (a hard link would be written through)
    busy = []
    for i in range(0, len(send), 200):
        chunk = [k.replace('/', '\\') for k in send[i:i + 200] if k.isascii()]
        b64 = base64.b64encode('\n'.join(chunk).encode('utf-8')).decode()
        for l in tgt._remote(f"$d = {T._q(dest)}; foreach ($l in [Text.Encoding]::UTF8.GetString([Convert]::FromBase64String('{b64}')) -split \"`n\") "
                             "{ if ($l) { $p = Join-Path $d $l; if (Test-Path -LiteralPath $p) { "
                             "Remove-Item -LiteralPath $p -Force -EA SilentlyContinue; if (Test-Path -LiteralPath $p) { 'BUSY|' + $l } } } }\n'@@OK'"):
            if l.startswith('BUSY|'):
                busy.append(l[5:])
    if busy:   # 11/12: a running game holds them (LG: native soak in native_game) -> INFRA, not a tar error
        procs = [l for l in tgt._remote(f"Get-CimInstance Win32_Process | ? {{ $_.CommandLine -like '*{dest}*' }} | "
                                        "% { $_.Name + ' pid ' + $_.ProcessId }\n'@@OK'") if 'pid' in l]
        raise RuntimeError(f'files being used by another process in {dest}: {busy[:3]} ({len(busy)}); '
                           f'running there: {procs[:3] or "?"}')
    nbytes = sum(loc[k][0] for k in send)
    say(f'sync {machine}:{dest}: {len(loc)} files in source, send {len(send)} ({nbytes / 2**30:.2f} GB), delete {len(delete)}')
    if nbytes > 2**30:   # 11/12: a full disk failed mid-tar; say it before sending (+2 GB margin)
        free = [l for l in tgt._remote(f"(Get-PSDrive {T._q(dest[0])}).Free\n'@@OK'") if l.strip().isdigit()]
        if free and int(free[0]) < nbytes + 2 * 2**30:
            raise RuntimeError(f'not enough space on {machine} {dest[0]}: {int(free[0]) / 2**30:.1f} GB free, '
                               f'{nbytes / 2**30:.1f} GB to send (+2 GB margin)')
    # 10/12: Windows tar reads the -T list in the ANSI code page: names like "deck_gun – kopija.mmod" (en dash) came out
    # as "" ("Couldn't visit directory"). Non-ASCII names go one by one: scp under an ASCII name + Move-Item (base64 path).
    odd = [k for k in send if not k.isascii()]
    send = [k for k in send if k.isascii()]
    for k in odd:
        tmp = f'bspsync_{uuid.uuid4().hex[:10]}.bin'
        rc, err = tgt._scp_up(os.path.join(src, k), tmp)
        if rc:
            raise RuntimeError(f'scp of {k!r} failed: {err[-200:]}')
        b64 = base64.b64encode(k.replace('/', '\\').encode('utf-8')).decode()
        mt = loc[k][1]
        tgt._remote(f"$r = [Text.Encoding]::UTF8.GetString([Convert]::FromBase64String('{b64}')); $p = Join-Path {T._q(dest)} $r\n"
                    "New-Item -ItemType Directory -Force (Split-Path $p) | Out-Null\n"
                    f"Move-Item -LiteralPath (Join-Path $HOME {T._q(tmp)}) $p -Force\n"
                    f"(Get-Item -LiteralPath $p).LastWriteTimeUtc = ([DateTime]'1970-01-01').AddSeconds({mt})\n'@@OK'")
    if odd:
        say(f'sent {len(odd)} non-ASCII names one by one')
    # empty source folders (tar only carries files)
    empty = [os.path.relpath(r, src) for r, d, f in os.walk(src) if not d and not f and r != src
             and not _excluded(os.path.relpath(r, src), {x.lower() for x in exclude or []})]
    for i in range(0, len(empty), 200):
        b64 = base64.b64encode('\n'.join(empty[i:i + 200]).encode('utf-8')).decode()
        tgt._remote(f"$d = {T._q(dest)}; foreach ($r in [Text.Encoding]::UTF8.GetString([Convert]::FromBase64String('{b64}')) -split \"`n\") "
                    "{ if ($r) { New-Item -ItemType Directory -Force (Join-Path $d $r) | Out-Null } }\n'@@OK'")
    if send:
        fd, lst = tempfile.mkstemp(suffix='.txt'); os.close(fd)
        try:
            with open(lst, 'w', encoding='ascii', newline='\n') as f:
                f.write('\n'.join(k for k in send if k))
            tar = subprocess.Popen(['tar', '-cf', '-', '-C', src, '-T', lst], stdout=subprocess.PIPE, stderr=subprocess.PIPE)
            # remote shell is cmd.exe on the test machines; tar.exe ships with Windows 10+
            if isinstance(tgt, T.JumpTarget):
                hop = [tgt.jump, f"ssh -o BatchMode=yes -o ServerAliveInterval=30 {tgt.alias} 'tar -xf - -C \"{dest}\"'"]
            else:
                hop = [tgt.host, f'tar -xf - -C "{dest}"']
            ssh = subprocess.Popen(['ssh', '-o', 'BatchMode=yes', '-o', 'ConnectTimeout=10', '-o', 'ServerAliveInterval=30']
                                   + hop, stdin=tar.stdout,
                                   stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
            tar.stdout.close()
            out, _ = ssh.communicate(timeout=timeout)
            terr = tar.stderr.read().decode('utf-8', 'replace')
            tar.wait(60)
            if ssh.returncode or tar.returncode:
                raise RuntimeError(f'tar stream failed: tar rc {tar.returncode} {terr[-300:]} / ssh rc {ssh.returncode} '
                                   f'{out.decode("utf-8", "replace")[-300:]}')
        finally:
            os.remove(lst)
    for i in range(0, len(delete), 200):
        chunk = delete[i:i + 200]
        b64 = base64.b64encode('\n'.join(chunk).encode('utf-8')).decode()
        tgt._remote(f"$d = {T._q(dest)}; foreach ($r in [Text.Encoding]::UTF8.GetString([Convert]::FromBase64String('{b64}')) -split \"`n\") "
                    "{ if ($r) { Remove-Item -LiteralPath (Join-Path $d $r) -Force -ErrorAction SilentlyContinue } }\n'@@OK'")
    # check: a second plan must be empty (sizes + mtimes now equal)
    _, send2, delete2 = plan(src, tgt, dest, exclude)
    if send2 or delete2:
        raise RuntimeError(f'after sync still {len(send2)} to send / {len(delete2)} to delete (e.g. {(send2 + delete2)[:3]})')
    say(f'sync ok: sent {len(send)}, deleted {len(delete)}; mirror verified')
    return {'sent': len(send), 'deleted': len(delete), 'bytes': nbytes, 'files': len(loc), 'linked': linked}


def fetch_dumps(machine, dest, since_ts, out_dir, say=print):
    """11/12: copy the minidumps written in <dest>/_ultra_tools/dumps since since_ts (epoch s) to out_dir -> list of files"""
    tgt = T.make_target(machine)
    tgt.call_timeout = STEP_TIMEOUT_S
    d = dest.rstrip('\\') + '\\' + DUMP_DIR
    lines = tgt._remote(f"$d = {T._q(d)}; $e = [DateTime]'1970-01-01'; if (Test-Path -LiteralPath $d) {{ "
                        "Get-ChildItem -LiteralPath $d -File -Filter *.dmp | ? { ($_.LastWriteTimeUtc - $e).TotalSeconds -ge "
                        f"{int(since_ts) - 5} }} | % {{ 'D|' + $_.Name }} }}\n'@@OK'")
    got = []
    for l in lines:
        if not l.startswith('D|'):
            continue
        os.makedirs(out_dir, exist_ok=True)
        local = os.path.join(out_dir, l[2:])
        r = subprocess.run(['scp', '-q', '-o', 'BatchMode=yes', '-o', 'ConnectTimeout=10',
                            f'{tgt.host}:{(d + chr(92) + l[2:]).replace(chr(92), "/")}', local],
                           capture_output=True, stdin=subprocess.DEVNULL, timeout=600)
        if r.returncode == 0:
            got.append(local)
        else:
            say(f'dump {l[2:]} not copied: {r.stderr.decode("utf-8", "replace")[-200:]}')
    return got
