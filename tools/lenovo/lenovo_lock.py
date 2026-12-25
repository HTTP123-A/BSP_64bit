"""lenovo_lock.py - the machine lock: ONE holder drives the game on a test machine. Core of every machine lock (win4060_lock.py sets the machine,
the folders and the transport and calls main()). Version 2 (lockfix 24.12, owner: "you get stuck on the locks a lot"); D:\\BSP_work\\ops\\lock_rootcause.md.

  python -B lenovo_lock.py status                                       one line: FREE / HELD ... + STUCK / LEASE OVER / HOLDER GONE + the rule
  python -B lenovo_lock.py acquire OWNER [--wait S] [--lease S] [--holder WINPID] [--cmd TEXT] [--kind F|S] [--prio]   -> token, exit 0; busy -> 3
  python -B lenovo_lock.py release TOKEN | refresh TOKEN [--lease S] | where | reclaim | waiters
  python -B lenovo_lock.py hold OWNER --flag FILE [--lease S] [--wait S]   maintenance hold (coordinator): goes before every waiter, kept while FILE exists
  python -B lenovo_lock.py switch [--wait S]                            the kit switch: the old lock folder gets a tombstone (see below)

Why version 2 (the incidents of 24.12: win4060 held 1 h 48 min, LG 1 h 25 min, main 45 min while no game ran):
- ONE KIT: every agent ran flights from its own worktree's copy of these tools, so a fix never reached the old copies. Now the lock is taken only from the
  kit D:\\BSP_work\\kit (BSP_KIT): acquire / hold / release from any other copy are REFUSED. Old copies (lock folder <dir>) are locked out for good: `switch`
  puts a tombstone owner (token kitonly, heartbeat in the year 2100) into the old folder, so an old acquire only ever sees "HELD by KIT_ONLY:...". The lock
  itself lives in <dir>2 (lenovo.lock2, w4060.lock2), which old code does not know.
- LEASE: a holder says how long it needs (--lease: the flight's play/limit seconds + 10 min; default 3600). owner.txt v2 =
  "token owner host winpid start beat lease_until kind" (remote UTC seconds). winpid = the WINDOWS pid of the holding script (bash: /proc/$$/winpid; the
  old field was the pid of this short-lived python), checked here with its start time (pids are used again). A local note C:/BSP/ops/locks/<machine>.json
  (BSP_LOCK_STATE) keeps the holder's command line.
- PROGRESS, NOT LIFE: the heartbeat is written by hidden_run.ps1 on the machine while the run's game lives or its log grows (-Beat), and by `refresh`
  (holds, scripts that drive several flights). A holder that sleeps, stages or hangs in a copy stops beating.
- STUCK = held > 10 min (BSP_STUCK_S), no heartbeat for 10 min and no game process under the machine's root. RECLAIM (acquire does it by itself, `reclaim`
  on demand): the lease is over AND the holder process is gone; or the holder is STUCK, kind F (a flight) and ours (started on this PC): its process tree
  is killed (coordinator 24.12: allowed for our own stuck flights only) and the lock moved aside (<dir>2.stale_<time>, kept). Holds (kind H) are never STUCK.
- FAIR: waiters queue first come first served (C:/BSP/ops/locks/waiters/<machine>/, files of dead waiters are removed); a maintenance hold (--prio /
  hold) goes before them all (24.12: a reboot hold waited behind the queue).
- Every remote call is bounded (ConnectTimeout, ServerAlive, a hard per-call timeout that kills the ssh tree, 2 tries): a machine that does not answer is
  UNKNOWN, never FREE. sshguard: at most 30 connections a minute per machine.
Re-entrant: with LENOVO_LOCK_TOKEN = the current holder's token, acquire prints the same token (an outer script holds, its flights pass through).
Shell use:   TOK=$(python -B $KIT/tools/lenovo/lenovo_lock.py acquire "lane:x" --wait 3600 --lease 1800 --holder $(cat /proc/$$/winpid)) || exit 3
"""
import base64, json, os, shlex, socket, subprocess, sys, time, uuid
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import sshguard                      # 22/12: rate limit (30 connections/min/machine) + backoff, shared by every caller on this PC
MACHINE = 'lenovo'
KIT = os.environ.get('BSP_KIT') or 'D:/BSP_work/kit'
STATE = os.environ.get('BSP_LOCK_STATE') or 'C:/BSP/ops/locks'
WAITERS = STATE + '/waiters/' + MACHINE
STUCK_S = int(os.environ.get('BSP_STUCK_S', '600'))
NOOWNER_S = int(os.environ.get('BSP_NOOWNER_S', '120'))           # review4 item 12: a lock folder without owner.txt older than this is moved aside
LEASE_S = 3600
TOMB = 'KIT_ONLY:flights_run_only_from_D:/BSP_work/kit_(TRAIN.md_rule_15)'
FAR = 4102444800                                                          # 2100-01-01: the tombstone never goes stale for old code


def _host():   # user@host of the Lenovo: LENOVO_SSH or out/lenovo_ssh.txt (untracked); never a literal in git
    h = os.environ.get('LENOVO_SSH')
    if not h:
        for f in (os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', 'out', 'lenovo_ssh.txt'), 'C:/BSP/g2d_wt/out/lenovo_ssh.txt'):
            try: h = open(f).read().strip(); break
            except OSError: h = ''
    if not h: sys.exit('lenovo_lock: no Lenovo ssh target: set LENOVO_SSH=user@host or write it to out/lenovo_ssh.txt (not in git)')
    return h
HOST = None; DIR = os.environ.get('LENOVO_LOCK_DIR', r'D:\BSP_test\lenovo.lock')      # the OLD folder (tombstone); the lock is DIR + '2'
GAME_ROOT = None                                                          # the folder the machine's game runs under (STUCK: no game there); None = parent of DIR


def dir2(): return DIR + '2'
def groot(): return GAME_ROOT or DIR.rsplit('\\', 1)[0]


class Unreachable(Exception):
    pass


def in_kit(path=None):
    k = os.path.normcase(os.path.realpath(KIT)); p = os.path.normcase(os.path.realpath(path or __file__))
    return p.startswith(k + os.sep)


def need_kit(what):
    if not in_kit():
        sys.stderr.write('lock: REFUSED: %s from %s. Locks and flights run only from the kit %s (TRAIN.md rule 15): use %s/tools/...\n'
                         % (what, os.path.dirname(os.path.abspath(__file__)), KIT, KIT))
        sys.exit(2)


def _run_bounded(cmd, timeout):
    """cmd with a hard time limit; output in temp files (a grandchild cannot hold a pipe); the whole process tree is killed on timeout"""
    import tempfile
    with tempfile.TemporaryFile() as o:
        p = subprocess.Popen(cmd, stdin=subprocess.DEVNULL, stdout=o, stderr=subprocess.STDOUT, creationflags=0x08000000 if os.name == 'nt' else 0, start_new_session=os.name != 'nt')
        try:
            rc = p.wait(timeout)
        except subprocess.TimeoutExpired:
            kill_tree(p.pid)
            try: p.kill(); p.wait(10)
            except Exception: pass
            raise Unreachable('no answer after %d s' % timeout)
        o.seek(0)
        return rc, o.read().decode('utf-8', 'replace')


def kill_tree(pid):
    try:
        if os.name == 'nt': subprocess.run(['taskkill', '/F', '/T', '/PID', str(pid)], stdin=subprocess.DEVNULL, capture_output=True, timeout=30)
        else:
            import signal; os.killpg(pid, signal.SIGKILL)
    except Exception:
        pass


def clean(out):
    return '\n'.join(l for l in out.splitlines() if 'CLIXML' not in l and not l.startswith('<Objs')).strip()


def ps(script, timeout=None, tries=2):
    """-> (returncode, text). Raises Unreachable when the laptop did not answer in `tries` bounded attempts (ssh exit 255 = connection failed)."""
    timeout = timeout or int(os.environ.get('LENOVO_SSH_TIMEOUT', '25'))
    enc = base64.b64encode(script.encode('utf-16-le')).decode()
    last = None
    for k in range(tries):
        try:
            sshguard.take(MACHINE, 'lock')
            rc, out = _run_bounded(shlex.split(os.environ.get('LENOVO_SSH_BIN', 'ssh'), posix=False) + ['-o', 'BatchMode=yes', '-o', 'ConnectTimeout=10', '-o', 'ServerAliveInterval=5', '-o', 'ServerAliveCountMax=3', '-o', 'LogLevel=ERROR',
                                    HOST or _host(), 'powershell -NoProfile -EncodedCommand ' + enc], timeout)
            if rc != 255: return rc, clean(out)
            last = Unreachable('ssh failed (255): ' + out.strip()[-120:])
        except Unreachable as e:
            last = e
        time.sleep(1 + k)
    raise last


def q(s): return s.replace("'", "''")


# ---- remote scripts (one ssh call each) ----
def _info():
    """the lock, the game processes under the machine's root, the time, the old folder"""
    return (r"$d2='%s'; $d1='%s'; if (Test-Path ($d2+'\owner.txt')) { 'HELD ' + (Get-Content ($d2+'\owner.txt') -Raw).Trim() } elseif (Test-Path $d2) { 'HELD ? ' + [long]((Get-Date) - (Get-Item $d2).CreationTime).TotalSeconds } else { 'FREE' };"
            r" 'GAME ' + @(Get-Process -Name 'Battlestations*' -EA 0 | ? { $_.Path -and $_.Path.StartsWith('%s\', 'OrdinalIgnoreCase') }).Count;"
            r" 'NOW ' + [DateTimeOffset]::UtcNow.ToUnixTimeSeconds();"
            r" 'OLD ' + $(if (Test-Path ($d1+'\owner.txt')) { (Get-Content ($d1+'\owner.txt') -Raw).Trim() } elseif (Test-Path $d1) { '?' } else { '-' })"
            % (q(dir2()), q(DIR), q(groot())))


def _parse(out):
    r = {'held': None, 'game': 0, 'now': None, 'old': '-'}; free = False
    for l in out.splitlines():
        if l.startswith('HELD'): r['held'] = l[5:].split() or ['?']
        elif l.startswith('FREE'): free = True
        elif l.startswith('GAME '): r['game'] = int(l.split()[1]) if l.split()[1].isdigit() else 0
        elif l.startswith('NOW '): r['now'] = int(l.split()[1])
        elif l.startswith('OLD '): r['old'] = l[4:].strip()
    if r['now'] is None: raise Unreachable('empty answer from %s' % MACHINE)
    if not free and not r['held']: r['held'] = ['?']                             # review4: owner.txt was being written (Set-Content empties it first): held, not FREE
    return r


def read():
    return _parse(ps(_info())[1])


def _take_script(token, owner, lease, winpid, kind):
    """no tombstone in the old folder -> NOKIT (the kit is not switched in on this machine); else mkdir <dir>2 -> TAKEN, or BUSY + _info()"""
    return (r"$d1='%s'; $d2='%s'; New-Item -ItemType Directory -Path (Split-Path $d2) -Force | Out-Null;"
            r" if (-not ((Test-Path ($d1+'\owner.txt')) -and (Get-Content ($d1+'\owner.txt') -Raw).StartsWith('kitonly '))) { 'NOKIT'; exit 0 };"
            r" cmd /c mkdir $d2 2>$null; if ($LASTEXITCODE -eq 0) { $t=[DateTimeOffset]::UtcNow.ToUnixTimeSeconds(); Set-Content ($d2+'\owner.txt') ('%s %s %s %s ' + $t + ' ' + $t + ' ' + ($t + %d) + ' %s') -Encoding ASCII -EA 0; if ((Test-Path ($d2+'\owner.txt')) -and ((Get-Content ($d2+'\owner.txt') -Raw).StartsWith('%s '))) { 'TAKEN' } else { Remove-Item $d2 -Recurse -Force -EA 0; 'TAKEFAIL' }; exit 0 };"
            r" if ((Test-Path ($d2+'\owner.txt')) -and ((Get-Content ($d2+'\owner.txt') -Raw).Trim().Split(' ')[0] -eq '%s')) { 'TAKEN'; exit 0 }; 'BUSY'; "
            % (q(DIR), q(dir2()), token, owner.replace(' ', '_').replace("'", ''), socket.gethostname(), winpid, int(lease), kind, token, token)) + _info()


def take_or_read(token, owner, lease=LEASE_S, winpid=0, kind='S'):
    """-> (taken, info or None); 'NOKIT' raises SystemExit (not switched in)"""
    out = ps(_take_script(token, owner, lease, winpid, kind))[1]
    if out.strip().endswith('NOKIT'):
        sys.stderr.write('lock: REFUSED: the kit is not switched in on %s yet (no tombstone in %s): python -B %s/tools/... switch (the coordinator does it once)\n' % (MACHINE, DIR, KIT))
        sys.exit(2)
    if out.endswith('TAKEN'): return True, None
    if out.endswith('TAKEFAIL'): raise Unreachable('the lock folder was made but owner.txt could not be written (disk full?); removed again')   # review4 item 12
    return False, _parse(out)


def heartbeat(token, lease=None):
    """the holder's own beat (holds, scripts): beat = now; with lease: lease_until = now + lease"""
    rc, out = ps(r"$f='%s\owner.txt'; if (-not (Test-Path $f)) { 'GONE'; exit 0 }; $p=(Get-Content $f -Raw).Trim().Split(' '); if ($p[0] -ne '%s') { 'OTHER'; exit 0 };"
                 r" $t=[DateTimeOffset]::UtcNow.ToUnixTimeSeconds(); $p[5]=$t; if (%d -gt 0 -and $p.Count -ge 7) { $p[6]=$t + %d }; Set-Content $f ($p -join ' ') -Encoding ASCII; 'OK'"
                 % (q(dir2()), token, lease or 0, lease or 0))
    return out.endswith('OK')


def age(s):
    """25200 s -> '7h00m'"""
    s = int(s)
    if s < 0: return '-' + age(-s)
    return '%dh%02dm' % (s // 3600, s % 3600 // 60) if s >= 3600 else '%dm%02ds' % (s // 60, s % 60)


# ---- the holder on this PC ----
def start_of(pid):
    """creation time of the running Windows process pid (100 ns units); None = no such process; 0 = it runs but may not be asked"""
    if os.name != 'nt':
        try: os.kill(pid, 0); return 0
        except OSError: return None
    import ctypes, ctypes.wintypes as wt
    k = ctypes.windll.kernel32; k.OpenProcess.restype = ctypes.c_void_p; k.GetLastError.restype = wt.DWORD
    h = k.OpenProcess(0x1000, False, int(pid))
    if not h: return 0 if k.GetLastError() == 5 else None
    h = ctypes.c_void_p(h); code = wt.DWORD(); t = [ctypes.c_ulonglong() for _ in range(4)]
    try:
        if not k.GetExitCodeProcess(h, ctypes.byref(code)) or code.value != 259: return None
        return t[0].value if k.GetProcessTimes(h, *(ctypes.byref(x) for x in t)) else 0
    finally: k.CloseHandle(h)


def note_path(): return '%s/%s.json' % (STATE, MACHINE)


def note(token=None):
    try:
        n = json.load(open(note_path()))
        return n if token is None or n.get('token') == token else {}
    except (OSError, ValueError): return {}


def holder_alive(held):
    """True / False / None (not ours: another PC, or no pid recorded)"""
    if len(held) < 4 or held[2].lower() != socket.gethostname().lower() or not held[3].isdigit() or int(held[3]) <= 0: return None
    s = start_of(int(held[3])); n = note(held[0])
    if s is None: return False
    return not (n.get('wstart') and s and s != n['wstart'])                # pid used again by another process = gone


def judge(info, stale=1800):
    """-> (state words, why, reclaim: None | 'lease' | 'stuck')"""
    h, now = info['held'], info['now']
    if not h: return 'FREE', '', None
    if h[0] == '?':   # review4 item 12: a folder without owner.txt (a take that failed half way, an old tool) was 'busy' until somebody removed it by hand
        a = int(h[1]) if len(h) > 1 and h[1].isdigit() else 0
        if a > NOOWNER_S: return 'HELD', ' -- NO OWNER (lock folder without owner.txt for %s): the next acquire moves it aside' % age(a), 'noowner'
        return 'HELD', '(no owner file yet, %s)' % age(a), None
    if len(h) < 6 or not h[4].isdigit() or not h[5].isdigit(): return 'HELD', '(no owner file)', None
    start, beat = int(h[4]), int(h[5]); lease = int(h[6]) if len(h) > 6 and h[6].isdigit() else start + 1800; kind = h[7] if len(h) > 7 else 'S'
    alive = holder_alive(h); ours = alive is not None
    held_s, beat_s = now - start, now - beat
    stuck = kind != 'H' and held_s > STUCK_S and beat_s > STUCK_S and info['game'] == 0
    flags = []
    if alive is False: flags.append('HOLDER GONE')
    if now > lease: flags.append('LEASE OVER %s ago' % age(now - lease))
    if stuck: flags.append('STUCK (no game, no progress for %s)' % age(beat_s))
    # review4: a fresh heartbeat (the run on the machine still plays, or a hold refreshes) is no abandoned lock, also when the script that took it is gone
    if now > lease and (alive is False and beat_s > STUCK_S or alive is None and beat_s > stale):
        return 'HELD', ' -- ' + ', '.join(flags) + ': the next acquire reclaims it by itself (lease over, holder gone)', 'lease'
    if stuck and ours and kind == 'F':
        return 'HELD', ' -- ' + ', '.join(flags) + ': our own stuck flight: the next acquire kills its process tree and reclaims the lock', 'stuck'
    if flags: return 'HELD', ' -- ' + ', '.join(flags) + ('' if alive is False else ': not reclaimable yet (holder alive / lease running); stop that job if it is over'), None
    return 'HELD', '', None


def describe(info):
    st, why, _ = judge(info)
    old = info['old']; o = ('old lock: kit only' if old.startswith('kitonly ') else 'old lock: FREE (kit not switched in)' if old == '-' else
                            'old lock HELD by %s (old tools, not switched in)' % (old.split()[1] if len(old.split()) > 1 else '?'))
    if st == 'FREE': return 'FREE | ' + o
    h, now = info['held'], info['now']
    if h[0] == '?' or len(h) < 6 or not h[4].isdigit(): return 'HELD%s | ' % (why or ' (no owner file)') + o
    lease = int(h[6]) if len(h) > 6 and h[6].isdigit() else int(h[4]) + 1800; kind = h[7] if len(h) > 7 else 'S'
    a = holder_alive(h); cmd = note(h[0]).get('cmd', '')
    return ('%s by %s (winpid %s on %s, %s), %s, progress %s ago, lease %s, game %d, token %s%s%s | %s'
            % ('HOLD' if kind == 'H' else 'HELD', h[1], h[3], h[2], {True: 'alive', False: 'GONE', None: 'not ours'}[a], age(now - int(h[4])), age(now - int(h[5])),
               ('%s left' % age(lease - now)) if lease >= now else 'over', info['game'], h[0], why, (' [%s]' % cmd[:120]) if cmd else '', o))


def move_aside(token, why):
    """the lock folder of the holder `token`; the lock of anybody else stays (review4: a second reclaimer that had read the same dead holder moved the lock
    away that the first one had taken meanwhile: two holders). True when it is moved"""
    out = ps(r"$d2='%s'; $f=($d2+'\owner.txt'); if ((Test-Path $f) -and ((Get-Content $f -Raw).Trim().Split(' ')[0] -eq '%s')) { Rename-Item $d2 ((Split-Path $d2 -Leaf) + '.stale_' + [DateTimeOffset]::UtcNow.ToUnixTimeSeconds()); 'MOVED' } else { 'OTHER' }" % (q(dir2()), token))[1]
    if not out.endswith('MOVED'): return False
    os.makedirs(STATE, exist_ok=True)
    open(STATE + '/reclaims.log', 'a').write('%s %s %s\n' % (time.strftime('%Y-%m-%d %H:%M:%S'), MACHINE, why)); return True


def reclaim(info):
    """reclaims when judge() allows; returns the reason or None"""
    st, why, how = judge(info)
    if not how: return None
    h = info['held']
    if how == 'stuck' and note(h[0]).get('wstart') and holder_alive(h): kill_tree(int(h[3]))     # no start time on record = the pid may be another process by now: never kill it
    if how == 'noowner':
        out = ps(r"$d2='%s'; if ((Test-Path $d2) -and -not (Test-Path ($d2+'\owner.txt')) -and ((Get-Date) - (Get-Item $d2).CreationTime).TotalSeconds -gt %d) { Rename-Item $d2 ((Split-Path $d2 -Leaf) + '.stale_' + [DateTimeOffset]::UtcNow.ToUnixTimeSeconds()); 'MOVED' } else { 'OTHER' }" % (q(dir2()), NOOWNER_S))[1]
        if not out.endswith('MOVED'): return None
        os.makedirs(STATE, exist_ok=True); open(STATE + '/reclaims.log', 'a').write('%s %s noowner: %s\n' % (time.strftime('%Y-%m-%d %H:%M:%S'), MACHINE, why))
        sys.stderr.write('lock: %s: lock folder without owner moved aside\n' % MACHINE); return how
    if not move_aside(h[0], '%s: %s %s' % (how, ' '.join(h), why)): return None
    n = note(h[0])
    if n: os.remove(note_path())
    sys.stderr.write('lock: %s of %s reclaimed (%s)\n' % (MACHINE, h[1], why.strip(' -')))
    return how


# ---- waiters ----
def _reap_waiters():
    for f in os.listdir(WAITERS):
        p = WAITERS + '/' + f
        try:
            if time.time() - os.path.getmtime(p) > 600: os.remove(p)                 # a waiter rewrites its file every 15 s: 10 min quiet = dead
        except OSError: pass


def older_waiter(wf, prio=False):
    """True while somebody who must go first is still waiting: a maintenance hold (prio) before everybody, else first come first served"""
    mine = (os.path.getctime(wf), os.path.basename(wf))
    for f in os.listdir(WAITERS):
        p = WAITERS + '/' + f
        try:
            if not f.endswith('.txt') or p == wf or time.time() - os.path.getmtime(p) >= 60: continue
            theirs = open(p).read().startswith('PRIO ')
            if prio and theirs and (os.path.getctime(p), f) < mine: return True
            if not prio and (theirs or (os.path.getctime(p), f) < mine): return True
        except OSError: pass                                                     # it has just left
    return False


def _nap(wf, secs):
    """sleep locally; keep the waiter file fresh every 15 s - costs no connection"""
    end = time.time() + secs
    while True:
        left = end - time.time()
        if left <= 0: return
        try: os.utime(wf, None)
        except OSError: pass
        time.sleep(min(15, left))


def wait_loop(token, owner, wait, stale, t0, wf, lease=LEASE_S, winpid=0, kind='S', prio=False):
    said, n = False, 0
    while True:
        open(wf, 'w').write('%s%s since %s' % ('PRIO ' if prio else '', owner, time.strftime('%H:%M:%S', time.localtime(t0))))
        try:
            if older_waiter(wf, prio):
                if time.time() - t0 >= wait: sys.stderr.write('lock: BUSY, others wait before us\n'); return 3
                if not said: sys.stderr.write('lock: waiting behind an earlier waiter\n'); said = True
                _nap(wf, min(sshguard.backoff(n), max(1, t0 + wait - time.time()))); n += 1; continue
            taken, info = take_or_read(token, owner, lease, winpid, kind)
            if taken: return 0
        except Unreachable as e:
            sys.stderr.write('lock: %s does not answer (%s), trying again\n' % (MACHINE, e))
            if time.time() - t0 >= wait: return 3
            _nap(wf, min(sshguard.backoff(n), max(1, t0 + wait - time.time()))); n += 1; continue
        if reclaim(info): continue
        who = info['held'][1] if info['held'] and len(info['held']) > 1 else '?'
        if time.time() - t0 >= wait: sys.stderr.write('lock: BUSY, held by %s\n' % who); return 3
        if not said: sys.stderr.write('lock: waiting, held by %s\n' % who); said = True
        _nap(wf, min(sshguard.backoff(n), max(1, t0 + wait - time.time()))); n += 1


def acquire(owner, wait, stale, lease, winpid, cmd, kind, prio):
    mine = os.environ.get('LENOVO_LOCK_TOKEN')
    if mine:
        try:
            info = read(); ok = bool(info['held']) and info['held'][0] == mine
        except Unreachable:
            ok = True                                                            # cannot reach the machine: trust the parent that holds the lock
        if ok: return mine
    token, t0 = uuid.uuid4().hex[:12], time.time()
    os.makedirs(WAITERS, exist_ok=True); _reap_waiters(); wf = WAITERS + '/' + token + '.txt'
    try:
        rc = wait_loop(token, owner, wait, stale, t0, wf, lease, winpid, kind, prio)
    finally:
        try: os.remove(wf)
        except OSError: pass
    if rc: return None
    json.dump({'token': token, 'machine': MACHINE, 'owner': owner, 'winpid': winpid, 'wstart': start_of(winpid) if winpid else 0, 'cmd': cmd,
               'lease_s': lease, 'taken': time.strftime('%Y-%m-%d %H:%M:%S'), 'kind': kind}, open(note_path(), 'w'))
    return token


def release(tok):
    t0, out, n = time.time(), None, 0
    while out is None:                                                      # a failed release is the stale lock of the next hour: retry for 120 s
        try:
            out = ps(r"$f='%s\owner.txt'; if ((Test-Path $f) -and ((Get-Content $f -Raw).Trim().Split(' ')[0] -eq '%s')) { Remove-Item '%s' -Recurse -Force; 'FREED' } else { 'NOT MINE' }" % (q(dir2()), tok, q(dir2())), tries=1)[1]
        except Unreachable:
            if time.time() - t0 > 120: raise
            time.sleep(sshguard.backoff(n, 5, 30)); n += 1
    if note(tok):
        try: os.remove(note_path())
        except OSError: pass
    print(out); return 0 if out.endswith('FREED') else 1


def switch(wait):
    """put the tombstone into the old folder (once per machine): when it is free, or its holder went stale (old rule: no heartbeat for 30 min)"""
    t0 = time.time()
    while True:
        out = ps(r"$d1='%s'; $t=[DateTimeOffset]::UtcNow.ToUnixTimeSeconds(); New-Item -ItemType Directory -Path (Split-Path $d1) -Force | Out-Null; $f=($d1+'\owner.txt');"
                 r" if ((Test-Path $f) -and (Get-Content $f -Raw).StartsWith('kitonly ')) { 'ALREADY'; exit 0 };"
                 r" if ((Test-Path $f) -and ($t - [long]((Get-Content $f -Raw).Trim().Split(' ')[5]) -gt 1800)) { Rename-Item $d1 ((Split-Path $d1 -Leaf) + '.stale_' + $t) };"
                 r" cmd /c mkdir $d1 2>$null; if ($LASTEXITCODE -eq 0) { Set-Content $f ('kitonly %s %s 0 ' + $t + ' %d') -Encoding ASCII; 'SWITCHED' } else { 'OLDBUSY ' + $(if (Test-Path $f) { (Get-Content $f -Raw).Trim() } else { '?' }) }"
                 % (q(DIR), TOMB, socket.gethostname(), FAR))[1]
        if out.endswith('SWITCHED') or out.endswith('ALREADY'): print('%s: %s (old lock %s is kit only)' % (MACHINE, out.split()[-1], DIR)); return 0
        if time.time() - t0 >= wait: print('%s: NOT switched, the old lock is held: %s' % (MACHINE, out)); return 3
        time.sleep(20)


def main(a):
    try:
        return _main(a)
    except Unreachable as e:
        sys.stderr.write('lock: %s does not answer (%s)\n' % (MACHINE, e))
        print('UNKNOWN (%s does not answer)' % MACHINE if a and a[0] == 'status' else '')
        return 2 if a and a[0] == 'status' else 1


def _main(a):
    cmd = a[0] if a else 'status'
    opt = lambda n, d: (a[a.index(n) + 1] if n in a and a.index(n) + 1 < len(a) else d)
    if cmd == 'status': print(describe(read())); return 0
    if cmd == 'where': print(dir2()); return 0
    if cmd == 'waiters':
        os.makedirs(WAITERS, exist_ok=True)
        w = [f for f in os.listdir(WAITERS) if f.endswith('.txt') and f[:-4] not in a[1:] and time.time() - os.path.getmtime(WAITERS + '/' + f) < 60]
        for f in w: print(open(WAITERS + '/' + f).read().strip())
        return 0 if w else 1
    if cmd not in ('acquire', 'hold', 'release', 'refresh', 'switch', 'reclaim'): print(__doc__); return 2
    need_kit(cmd)
    if cmd == 'refresh': return 0 if heartbeat(a[1], int(opt('--lease', 0))) else 1
    if cmd == 'release': return release(a[1])
    if cmd == 'switch': return switch(float(opt('--wait', 0)))
    if cmd == 'reclaim':
        r = reclaim(read()); print('reclaimed (%s)' % r if r else 'nothing to reclaim: ' + describe(read())); return 0 if r else 1
    owner, wait, stale = a[1] if len(a) > 1 else 'unknown', float(opt('--wait', 0)), float(opt('--stale', 1800))
    lease = int(opt('--lease', LEASE_S)); winpid = int(opt('--holder', 0) or 0) or os.getppid()
    if cmd == 'hold':
        flag = opt('--flag', None)
        if not flag or not os.path.exists(flag): print('hold needs --flag FILE that exists (remove it to release)'); return 2
        tok = acquire(owner, wait or 3600, stale, lease, os.getpid(), 'hold ' + ' '.join(a), 'H', True)
        if not tok: return 3
        print('HOLD %s %s (remove %s to release)' % (tok, time.strftime('%H:%M:%S'), flag), flush=True)
        while os.path.exists(flag):
            time.sleep(min(60, max(5, lease // 4)))
            try: heartbeat(tok, lease)
            except Unreachable: pass
        return release(tok)
    tok = acquire(owner, wait, stale, lease, winpid, opt('--cmd', ''), opt('--kind', 'S'), '--prio' in a)
    if not tok: return 3
    print(tok); return 0


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
