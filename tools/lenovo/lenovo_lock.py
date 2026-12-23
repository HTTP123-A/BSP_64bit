"""lenovo_lock.py - ONE lock for everything that drives the game on the Lenovo test laptop (17/12, lane B).
The lock is a folder on the Lenovo, made with `mkdir` (atomic: only one caller can make it), D:\\BSP_test\\lenovo.lock\\owner.txt holds
"token owner host pid start heartbeat" (times = Lenovo UTC seconds, so the clocks of the callers do not matter).

  python -B lenovo_lock.py acquire OWNER [--wait SECONDS] [--stale SECONDS]   -> prints the token, exit 0; busy after --wait -> exit 3
  python -B lenovo_lock.py release TOKEN       (only the holder's token removes it)
  python -B lenovo_lock.py refresh TOKEN       (heartbeat: a long holder calls it between steps)
  python -B lenovo_lock.py status
Re-entrant: with LENOVO_LOCK_TOKEN=<token of the current holder> in the environment, acquire only refreshes and prints the same token
(a gate script holds the lock, the tour.py runs it starts pass through). A lock whose heartbeat is older than --stale (default 1800 s)
is moved aside to lenovo.lock.stale_<time> (kept, not deleted) and taken.
Fairness: a caller waiting for the lock leaves C:/BSP/g2d_wt/out/lenovo_waiters/<token>.txt (owner, since) on this PC; `waiters` lists them,
and a long holder (lane B gate) gives way at its next stage boundary (lenovo_yield in lenovo_lock.sh) so other lanes get a turn between stages.
20/12 (lockfix): every ssh call is BOUNDED (ConnectTimeout + ServerAliveInterval/CountMax + a hard per-call timeout that kills the ssh process, 2 tries): a hanging or dropped ssh can no longer hang `status`/`acquire`/`release`
or raise TimeoutExpired. A laptop that does not answer = "unknown": status prints UNKNOWN (exit 2), acquire keeps waiting until --wait is over (exit 3), release is retried for 120 s (exit 1 if it never worked;
run it again later: it only removes the folder if owner.txt names the token). take is idempotent (a lost answer after mkdir is recognised by the token). LENOVO_SSH_BIN = ssh program (tests use a fake).
Shell use:   TOK=$(python -B tools/lenovo/lenovo_lock.py acquire "my-lane:$(basename $0)" --wait 3600) || exit 3
             export LENOVO_LOCK_TOKEN=$TOK; trap 'python -B tools/lenovo/lenovo_lock.py release $TOK' EXIT
"""
import base64, os, socket, subprocess, sys, time, uuid
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import sshguard                      # 22/12: rate limit (30 connections/min/machine) + backoff, shared by every caller on this PC
MACHINE = 'lenovo'
WAITERS = 'C:/BSP/g2d_wt/out/lenovo_waiters'
def _host():   # user@host of the Lenovo: LENOVO_SSH or out/lenovo_ssh.txt (untracked); never a literal in git
    h = os.environ.get('LENOVO_SSH')
    if not h:
        f = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', 'out', 'lenovo_ssh.txt')
        try: h = open(f).read().strip()
        except OSError: h = ''
    if not h: sys.exit('lenovo_lock: no Lenovo ssh target: set LENOVO_SSH=user@host or write it to out/lenovo_ssh.txt (not in git)')
    return h
HOST = None; DIR = os.environ.get('LENOVO_LOCK_DIR', r'D:\BSP_test\lenovo.lock')      # LENOVO_LOCK_DIR: tests only


class Unreachable(Exception):
    pass


def _run_bounded(cmd, timeout):
    """cmd with a hard time limit; output in temp files (a grandchild cannot hold a pipe); the whole process tree is killed on timeout"""
    import tempfile
    with tempfile.TemporaryFile() as o:
        p = subprocess.Popen(cmd, stdin=subprocess.DEVNULL, stdout=o, stderr=subprocess.STDOUT, creationflags=0x08000000 if os.name == 'nt' else 0, start_new_session=os.name != 'nt')
        try:
            rc = p.wait(timeout)
        except subprocess.TimeoutExpired:
            try:
                if os.name == 'nt':
                    subprocess.run(['taskkill', '/F', '/T', '/PID', str(p.pid)], stdin=subprocess.DEVNULL, capture_output=True, timeout=15)
                else:
                    import signal; os.killpg(p.pid, signal.SIGKILL)
            except Exception:
                pass
            try: p.kill(); p.wait(10)
            except Exception: pass
            raise Unreachable('no answer after %d s' % timeout)
        o.seek(0)
        return rc, o.read().decode('utf-8', 'replace')


def ps(script, timeout=None, tries=2):
    """-> (returncode, text). Raises Unreachable when the laptop did not answer in `tries` bounded attempts (ssh exit 255 = connection failed)."""
    timeout = timeout or int(os.environ.get('LENOVO_SSH_TIMEOUT', '25'))
    enc = base64.b64encode(script.encode('utf-16-le')).decode()
    last = None
    for k in range(tries):
        try:
            sshguard.take(MACHINE, 'lock')
            rc, out = _run_bounded([os.environ.get('LENOVO_SSH_BIN', 'ssh'), '-o', 'BatchMode=yes', '-o', 'ConnectTimeout=10', '-o', 'ServerAliveInterval=5', '-o', 'ServerAliveCountMax=3', '-o', 'LogLevel=ERROR',
                                    HOST or _host(), 'powershell -NoProfile -EncodedCommand ' + enc], timeout)
            if rc != 255:
                return rc, '\n'.join(l for l in out.splitlines() if 'CLIXML' not in l and not l.startswith('<Objs')).strip()
            last = Unreachable('ssh failed (255): ' + out.strip()[-120:])
        except Unreachable as e:
            last = e
        time.sleep(1 + k)
    raise last

def read():
    rc, out = ps(r"$f='%s\owner.txt'; if (Test-Path '%s') { if (Test-Path $f) { 'HELD ' + (Get-Content $f -Raw).Trim() } else { 'HELD ?' } } else { 'FREE' }; 'NOW ' + [DateTimeOffset]::UtcNow.ToUnixTimeSeconds()" % (DIR, DIR))
    held, now = None, None
    for l in out.splitlines():
        if l.startswith('HELD'): held = l[5:].split()
        if l.startswith('NOW'): now = int(l.split()[1])
    if now is None:
        raise Unreachable('empty answer from the Lenovo')                       # was: read as FREE
    return held, now

def _take_script(token, owner, with_read):
    busy = "'BUSY'" if not with_read else ("'BUSY'; if (Test-Path $f) { 'HELD ' + (Get-Content $f -Raw).Trim() } else { 'HELD ?' }; 'NOW ' + [DateTimeOffset]::UtcNow.ToUnixTimeSeconds()")
    return (r"New-Item -ItemType Directory -Path (Split-Path '%s') -Force | Out-Null; cmd /c mkdir '%s' 2>$null; if ($LASTEXITCODE -ne 0) { $f='%s\owner.txt'; if ((Test-Path $f) -and ((Get-Content $f -Raw).Trim().Split(' ')[0] -eq '%s')) { 'TAKEN' } else { %s }; exit 0 };"
            r" $t=[DateTimeOffset]::UtcNow.ToUnixTimeSeconds(); Set-Content '%s\owner.txt' ('%s %s %s %d ' + $t + ' ' + $t) -Encoding ASCII; 'TAKEN'"
            % (DIR, DIR, DIR, token, busy, DIR, token, owner.replace(' ', '_').replace("'", ''), socket.gethostname(), os.getpid()))

def try_take(token, owner):
    return ps(_take_script(token, owner, False))[1].endswith('TAKEN')

def take_or_read(token, owner):
    """22/12: ONE ssh call instead of two (take, then read): -> (taken, held, now); held/now are None when taken"""
    out = ps(_take_script(token, owner, True))[1]
    if out.endswith('TAKEN'): return True, None, None
    held, now = None, None
    for l in out.splitlines():
        if l.startswith('HELD'): held = l[5:].split()
        if l.startswith('NOW'): now = int(l.split()[1])
    if now is None: raise Unreachable('empty answer from the Lenovo')
    return False, held, now

def heartbeat(token):
    rc, out = ps(r"$f='%s\owner.txt'; if (-not (Test-Path $f)) { 'GONE'; exit 0 }; $p=(Get-Content $f -Raw).Trim().Split(' '); if ($p[0] -ne '%s') { 'OTHER'; exit 0 };"
                 r" $p[5]=[DateTimeOffset]::UtcNow.ToUnixTimeSeconds(); Set-Content $f ($p -join ' ') -Encoding ASCII; 'OK'" % (DIR, token))
    return out.endswith('OK')

def age(s):
    """23/12: 25200 s -> '7h00m' (was raw seconds)"""
    return '%dh%02dm' % (s // 3600, s % 3600 // 60) if s >= 3600 else '%dm%02ds' % (s // 60, s % 60)

LONG = 2 * 3600   # a holder that still beats after 2 h: its job is probably finished or hung (23/12: release:B20.53 held the Lenovo 7 h)

def verdict(held_s, beat_s, stale):
    """23/12: the rule printed with the status, so a flight agent knows what to do without asking"""
    if beat_s > stale:
        return ' -- STALE (no heartbeat for %s > %s): the next acquire moves it aside by itself; just run your flight' % (age(beat_s), age(int(stale)))
    if held_s > LONG:
        return (' -- LONG HOLD (%s, still beating): if that job is over or hung, stop ITS process (pid above on its host), the lock frees in %s;'
                ' never remove the folder by hand' % (age(held_s), age(int(stale - beat_s))))
    return ''

def main(a):
    try:
        return _main(a)
    except Unreachable as e:
        sys.stderr.write('lenovo_lock: the Lenovo does not answer (%s)\n' % e)
        print('UNKNOWN (Lenovo does not answer)' if a and a[0] == 'status' else '')
        return 2 if a and a[0] == 'status' else 1


def _main(a):
    cmd = a[0] if a else 'status'
    opt = lambda n, d: float(a[a.index(n) + 1]) if n in a else d
    if cmd == 'status':
        held, now = read(); print('FREE' if not held else 'HELD by %s (pid %s on %s), %s, heartbeat %s ago, token %s%s' % (
            held[1], held[3], held[2], age(now - int(held[4])), age(now - int(held[5])), held[0], verdict(now - int(held[4]), now - int(held[5]), opt('--stale', 1800))) if len(held) >= 6 else 'HELD (no owner file)'); return 0
    if cmd == 'waiters':
        os.makedirs(WAITERS, exist_ok=True)   # waiters ACTIVE in the last 60 s (they rewrite their file every 20 s), minus the tokens given
        w = [f for f in os.listdir(WAITERS) if f.endswith('.txt') and f[:-4] not in a[1:] and time.time() - os.path.getmtime(WAITERS + '/' + f) < 60]
        for f in w: print(open(WAITERS + '/' + f).read().strip())
        return 0 if w else 1
    if cmd in ('release', 'refresh'):
        tok = a[1]
        if cmd == 'refresh': return 0 if heartbeat(tok) else 1
        t0, out, n_rel = time.time(), None, 0
        while out is None:                                                      # a failed release is the stale lock of the next hour: retry for 120 s
            try:
                out = ps(r"$f='%s\owner.txt'; if ((Test-Path $f) -and ((Get-Content $f -Raw).Trim().Split(' ')[0] -eq '%s')) { Remove-Item '%s' -Recurse -Force; 'FREED' } else { 'NOT MINE' }" % (DIR, tok, DIR), tries=1)[1]
            except Unreachable as e:
                if time.time() - t0 > 120: raise
                time.sleep(sshguard.backoff(n_rel, 5, 30)); n_rel += 1
        print(out); return 0 if out.endswith('FREED') else 1
    if cmd != 'acquire': print(__doc__); return 2
    owner, wait, stale = a[1] if len(a) > 1 else 'unknown', opt('--wait', 0), opt('--stale', 1800)
    mine = os.environ.get('LENOVO_LOCK_TOKEN')
    try:
        ok = heartbeat(mine) if mine else False
    except Unreachable:
        ok = bool(mine)                                                          # cannot reach the Lenovo: trust the parent that holds the lock
    if mine and ok: print(mine); return 0                       # the caller's parent holds it
    token, t0, said = uuid.uuid4().hex[:12], time.time(), False
    os.makedirs(WAITERS, exist_ok=True); wf = WAITERS + '/' + token + '.txt'
    try:
        return wait_loop(token, owner, wait, stale, t0, wf)
    finally:
        try: os.remove(wf)
        except OSError: pass

def older_waiter(wf):   # first come, first served: True while somebody who began to wait earlier (creation time of the file) is still active
    mine = (os.path.getctime(wf), os.path.basename(wf))
    for f in os.listdir(WAITERS):
        p = WAITERS + '/' + f
        try:
            if f.endswith('.txt') and time.time() - os.path.getmtime(p) < 60 and (os.path.getctime(p), f) < mine: return True
        except OSError: pass                                                     # it has just left
    return False

def _nap(wf, secs):
    """sleep locally; keep the waiter file fresh every 15 s (others treat a file older than 60 s as gone) - costs no connection"""
    end = time.time() + secs
    while True:
        left = end - time.time()
        if left <= 0: return
        try: os.utime(wf, None)
        except OSError: pass
        time.sleep(min(15, left))

def wait_loop(token, owner, wait, stale, t0, wf):
    """22/12: polls back off 10 s -> 120 s (+-20 % jitter) instead of every 20 s, ONE ssh call per poll (take_or_read), and no call at all while an older waiter
    is in front of us (it will take the lock first; we only look again later). A 10 minute wait costs ~9 connections."""
    said, n = False, 0
    while True:
        open(wf, 'w').write('%s since %s' % (owner, time.strftime('%H:%M:%S', time.localtime(t0))))   # fresh mtime = still waiting
        try:
            if older_waiter(wf):
                held = None
                if time.time() - t0 >= wait: sys.stderr.write('lenovo_lock: BUSY, others wait before us\n'); return 3
                if not said: sys.stderr.write('lenovo_lock: waiting behind an earlier waiter\n'); said = True
                _nap(wf, min(sshguard.backoff(n), max(1, t0 + wait - time.time()))); n += 1; continue
            taken, held, now = take_or_read(token, owner)
            if taken: print(token); return 0
        except Unreachable as e:
            sys.stderr.write('lenovo_lock: the Lenovo does not answer (%s), trying again\n' % e)
            held, now = None, None
            if time.time() - t0 >= wait: return 3
            _nap(wf, min(sshguard.backoff(n), max(1, t0 + wait - time.time()))); n += 1; continue
        if held and len(held) >= 6 and now - int(held[5]) > stale:
            ps(r"Rename-Item '%s' ('lenovo.lock.stale_' + [DateTimeOffset]::UtcNow.ToUnixTimeSeconds())" % DIR)
            sys.stderr.write('lenovo_lock: stale lock of %s (heartbeat %d s ago) moved aside\n' % (held[1], now - int(held[5]))); continue
        if time.time() - t0 >= wait:
            sys.stderr.write('lenovo_lock: BUSY, held by %s\n' % (held[1] if held and len(held) > 1 else '?')); return 3
        if not said: sys.stderr.write('lenovo_lock: waiting, held by %s\n' % (held[1] if held and len(held) > 1 else '?')); said = True
        _nap(wf, min(sshguard.backoff(n), max(1, t0 + wait - time.time()))); n += 1

if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
