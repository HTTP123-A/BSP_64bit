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
Shell use:   TOK=$(python -B tools/lenovo/lenovo_lock.py acquire "my-lane:$(basename $0)" --wait 3600) || exit 3
             export LENOVO_LOCK_TOKEN=$TOK; trap 'python -B tools/lenovo/lenovo_lock.py release $TOK' EXIT
"""
import base64, os, socket, subprocess, sys, time, uuid
WAITERS = 'C:/BSP/g2d_wt/out/lenovo_waiters'
def _host():   # user@host of the Lenovo: LENOVO_SSH or out/lenovo_ssh.txt (untracked); never a literal in git
    h = os.environ.get('LENOVO_SSH')
    if not h:
        f = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', 'out', 'lenovo_ssh.txt')
        try: h = open(f).read().strip()
        except OSError: h = ''
    if not h: sys.exit('lenovo_lock: no Lenovo ssh target: set LENOVO_SSH=user@host or write it to out/lenovo_ssh.txt (not in git)')
    return h
HOST = None; DIR = r'D:\BSP_test\lenovo.lock'


def ps(script):
    enc = base64.b64encode(script.encode('utf-16-le')).decode()
    r = subprocess.run(['ssh', '-o', 'BatchMode=yes', '-o', 'ConnectTimeout=15', HOST or _host(), 'powershell -NoProfile -EncodedCommand ' + enc],
                       stdin=subprocess.DEVNULL, capture_output=True, text=True, timeout=90)
    return r.returncode, (r.stdout or '').strip()

def read():
    rc, out = ps(r"$f='%s\owner.txt'; if (Test-Path '%s') { if (Test-Path $f) { 'HELD ' + (Get-Content $f -Raw).Trim() } else { 'HELD ?' } } else { 'FREE' }; 'NOW ' + [DateTimeOffset]::UtcNow.ToUnixTimeSeconds()" % (DIR, DIR))
    held, now = None, None
    for l in out.splitlines():
        if l.startswith('HELD'): held = l[5:].split()
        if l.startswith('NOW'): now = int(l.split()[1])
    return held, now

def try_take(token, owner):
    script = (r"New-Item -ItemType Directory -Path 'D:\BSP_test' -Force | Out-Null; cmd /c mkdir '%s' 2>$null; if ($LASTEXITCODE -ne 0) { 'BUSY'; exit 0 };"
              r" $t=[DateTimeOffset]::UtcNow.ToUnixTimeSeconds(); Set-Content '%s\owner.txt' ('%s %s %s %d ' + $t + ' ' + $t) -Encoding ASCII; 'TAKEN'"
              % (DIR, DIR, token, owner.replace(' ', '_').replace("'", ''), socket.gethostname(), os.getpid()))
    return ps(script)[1].endswith('TAKEN')

def heartbeat(token):
    rc, out = ps(r"$f='%s\owner.txt'; if (-not (Test-Path $f)) { 'GONE'; exit 0 }; $p=(Get-Content $f -Raw).Trim().Split(' '); if ($p[0] -ne '%s') { 'OTHER'; exit 0 };"
                 r" $p[5]=[DateTimeOffset]::UtcNow.ToUnixTimeSeconds(); Set-Content $f ($p -join ' ') -Encoding ASCII; 'OK'" % (DIR, token))
    return out.endswith('OK')

def main(a):
    cmd = a[0] if a else 'status'
    opt = lambda n, d: float(a[a.index(n) + 1]) if n in a else d
    if cmd == 'status':
        held, now = read(); print('FREE' if not held else 'HELD by %s (pid %s on %s), %d s, heartbeat %d s ago, token %s' % (
            held[1], held[3], held[2], now - int(held[4]), now - int(held[5]), held[0]) if len(held) >= 6 else 'HELD (no owner file)'); return 0
    if cmd == 'waiters':
        os.makedirs(WAITERS, exist_ok=True)   # waiters ACTIVE in the last 60 s (they rewrite their file every 20 s), minus the tokens given
        w = [f for f in os.listdir(WAITERS) if f.endswith('.txt') and f[:-4] not in a[1:] and time.time() - os.path.getmtime(WAITERS + '/' + f) < 60]
        for f in w: print(open(WAITERS + '/' + f).read().strip())
        return 0 if w else 1
    if cmd in ('release', 'refresh'):
        tok = a[1]
        if cmd == 'refresh': return 0 if heartbeat(tok) else 1
        out = ps(r"$f='%s\owner.txt'; if ((Test-Path $f) -and ((Get-Content $f -Raw).Trim().Split(' ')[0] -eq '%s')) { Remove-Item '%s' -Recurse -Force; 'FREED' } else { 'NOT MINE' }" % (DIR, tok, DIR))[1]
        print(out); return 0 if out.endswith('FREED') else 1
    if cmd != 'acquire': print(__doc__); return 2
    owner, wait, stale = a[1] if len(a) > 1 else 'unknown', opt('--wait', 0), opt('--stale', 1800)
    mine = os.environ.get('LENOVO_LOCK_TOKEN')
    if mine and heartbeat(mine): print(mine); return 0                       # the caller's parent holds it
    token, t0, said = uuid.uuid4().hex[:12], time.time(), False
    os.makedirs(WAITERS, exist_ok=True); wf = WAITERS + '/' + token + '.txt'
    try:
        return wait_loop(token, owner, wait, stale, t0, wf)
    finally:
        try: os.remove(wf)
        except OSError: pass

def wait_loop(token, owner, wait, stale, t0, wf):
    said = False
    while True:
        open(wf, 'w').write('%s since %s' % (owner, time.strftime('%H:%M:%S', time.localtime(t0))))   # fresh mtime = still waiting
        if try_take(token, owner): print(token); return 0
        held, now = read()
        if held and len(held) >= 6 and now - int(held[5]) > stale:
            ps(r"Rename-Item '%s' ('lenovo.lock.stale_' + [DateTimeOffset]::UtcNow.ToUnixTimeSeconds())" % DIR)
            sys.stderr.write('lenovo_lock: stale lock of %s (heartbeat %d s ago) moved aside\n' % (held[1], now - int(held[5]))); continue
        if time.time() - t0 >= wait:
            sys.stderr.write('lenovo_lock: BUSY, held by %s\n' % (held[1] if held and len(held) > 1 else '?')); return 3
        if not said: sys.stderr.write('lenovo_lock: waiting, held by %s\n' % (held[1] if held and len(held) > 1 else '?')); said = True
        time.sleep(20)

if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
