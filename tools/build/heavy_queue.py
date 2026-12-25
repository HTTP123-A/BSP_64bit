"""heavy_queue.py - the queue in front of the heavy-build lock (24.12, task t14). player.py heavy_lock() is the only user; Windows only.

Why: until now every waiter polled the lock and whoever polled first got it: train 1 waited 80 min (23.12 20:17-21:36) while private experiment
builds that came later took the lock in turn.
Who is next: 1. a release build (product), 2. a train build (TRAIN=1 or worktree C:/BSP/w/train*), 3. an experiment that gave the lock up in the
middle (it goes on before a new one starts), 4. an experiment; within one rank the lower ticket number. No clock is used for the order.

The queue only decides who may TRY the lock. That two builds never run at once is the job of the byte lock on bsp_heavy_build.lock alone, which old
and new versions of player.py take the same way; so no fault in here can let two builds in, only make the order unfair.

Files in <common .git>/bsp_heavy_build.wait/:
  <pid>.txt            as before: byte 0 locked while the waiter lives (gone with the process), then its text. Old versions read it: a word
                       "experiment" = an experiment, anything else = a product build that goes first. A train started with --experiment writes
                       "train-experiments": old experiments let it go first, and main_gate.py (looks for the letters "experiment") still lets flights go.
  ticket_<number>.tkt  one per waiter, closed after it is written: "<text> | rank R pid P start S". Written under another name and renamed: os.rename
                       fails on Windows when the name exists, so a number has one owner and a ticket is never seen half written.
A ticket is dead, and removed by whoever sees it, when no process P with the start time S runs (pids get used again) or <P>.txt is not locked.
A waiter of an old version has no ticket: the first new waiter that sees it writes one for it.
  python -B tools/build/heavy_queue.py      who holds the lock and who waits, in order (reads only, takes no lock)"""
import ctypes, ctypes.wintypes as wt, os, re, sys, time
from collections import namedtuple

PRODUCT, TRAIN, RESUMED, EXPERIMENT = 0, 1, 2, 3
TICKET = re.compile(r'ticket_(\d{8})\.tkt')
TAIL = re.compile(r' \| rank (\d) pid (\d+) start (\d+)$')
Waiter = namedtuple('Waiter', 'rank number pid start text old')                # old = a waiter of a player.py without tickets


def is_train(repo, env=os.environ):
    """TRAIN=1, or a train worktree C:/BSP/w/train, train2, train2b, train_x (not a private one whose name only begins like it: trainrow)"""
    return env.get('TRAIN') == '1' or bool(re.fullmatch(r'c:/bsp/w/train(\d\w*|[_-].*)?/?', repo.replace('\\', '/').lower()))


def start_of(pid):
    """when the running process pid was started (100 ns units, set once by Windows, a clock change does not move it); None = no such process runs;
    0 = it runs but may not be asked"""
    k = ctypes.windll.kernel32; k.OpenProcess.restype = ctypes.c_void_p; k.GetLastError.restype = wt.DWORD
    h = k.OpenProcess(0x1000, False, pid)                                      # PROCESS_QUERY_LIMITED_INFORMATION
    if not h: return 0 if k.GetLastError() == 5 else None                      # 5 = access denied: it exists
    h = ctypes.c_void_p(h); code = wt.DWORD(); t = [ctypes.c_ulonglong() for _ in range(4)]
    try:
        if not k.GetExitCodeProcess(h, ctypes.byref(code)) or code.value != 259: return None      # 259 = STILL_ACTIVE
        return t[0].value if k.GetProcessTimes(h, *(ctypes.byref(x) for x in t)) else 0
    finally: k.CloseHandle(h)


def same_process(pid, start): return start_of(pid) in (start, 0)


def try_lock(f):
    import msvcrt
    f.seek(0)
    try: msvcrt.locking(f.fileno(), msvcrt.LK_NBLCK, 1); return True
    except OSError: return False


def unlock(f):
    import msvcrt
    f.seek(0); msvcrt.locking(f.fileno(), msvcrt.LK_UNLCK, 1)


def write_text(f, b):
    """the text of a lock/waiter file after byte 0 (byte 0 is the locked byte: Windows refuses to read a locked range)"""
    if os.fstat(f.fileno()).st_size: f.truncate(1)
    else: f.write(b'#')
    f.write(b); f.flush()


def held(path):
    """another handle has byte 0 locked. Only reads (Windows refuses to read a locked byte), so looking never gets in the way of a waiter"""
    try:
        with open(path, 'rb', buffering=0) as f: f.read(1); return False
    except FileNotFoundError: return False
    except OSError: return True                                                # locked, or not to be opened at this moment: never call a live waiter dead


def text_of(path, skip=1):
    """the text after byte 0 (the locked byte); None when it cannot be read"""
    try:
        with open(path, 'rb', buffering=0) as f: f.seek(skip); return f.read(500).decode('utf-8', 'replace').strip(' \0\r\n')
    except OSError: return None


def remove(path, tries=40):
    """delete; another process may have the file open for a moment. True when it is gone"""
    for i in range(tries):
        try: os.remove(path); return True
        except FileNotFoundError: return True
        except OSError:
            if i + 1 < tries: time.sleep(0.05)
    return False


def kind_of(text):
    """as every version of player.py reads a waiter: the word product or experiment; anything else counts as product"""
    m = re.search(r'\b(product|experiment)\b', text)
    return m[1] if m else 'product'


def new_ticket(waitdir, text, rank, pid, start, first=0):
    """publishes a ticket behind every ticket that exists (first: with this number if it is free); returns its number"""
    import threading
    tmp = '%s/new_%d_%d_%d.tmp' % (waitdir, os.getpid(), threading.get_ident(), pid)
    with open(tmp, 'w', encoding='utf-8') as f: f.write('%s | rank %d pid %d start %d' % (text, rank, pid, start))
    n = first - 1 if first else max([int(m[1]) for m in map(TICKET.fullmatch, os.listdir(waitdir)) if m], default=0)
    while True:
        n += 1
        try: os.rename(tmp, '%s/ticket_%08d.tkt' % (waitdir, n)); return n
        except FileExistsError: pass                                          # somebody else took this number just now
        except PermissionError: time.sleep(0.02); n -= 1                      # a virus scanner has the new file open


def queue(waitdir, change=True):
    """the live waiters in order. change: remove dead tickets, give tickets to waiters of old versions"""
    try: names = os.listdir(waitdir)
    except FileNotFoundError: return []
    out = {}
    for n in sorted(names):                                                    # numbers have 8 digits: lowest first
        m = TICKET.fullmatch(n)
        if not m:
            m = re.fullmatch(r'new_(\d+)_\d+_\d+\.tmp', n)
            if m and change and start_of(int(m[1])) is None: remove(waitdir + '/' + n, 1)      # its writer died before the rename
            continue
        text = text_of(waitdir + '/' + n, 0)
        if text is None: continue                                              # just removed, or not to be opened at this moment
        t = TAIL.search(text)
        if t and same_process(int(t[2]), int(t[3])) and held('%s/%s.txt' % (waitdir, t[2])):
            w = Waiter(int(t[1]), int(m[1]), int(t[2]), int(t[3]), text[:t.start()], text[:t.start()].endswith(' (old player.py)'))
            out.setdefault(w.pid, w)                                           # two newcomers may both have written one for the same old waiter
        elif change: remove(waitdir + '/' + n, 1)
    for n in names:
        m = re.fullmatch(r'(\d+)\.txt', n)
        start = start_of(int(m[1])) if m and int(m[1]) not in out else None
        if start is None or not held(waitdir + '/' + n): continue
        text = text_of(waitdir + '/' + n)
        if not text or TAIL.search(text): continue                             # a new waiter on its way to its ticket
        rank = PRODUCT if kind_of(text) == 'product' else EXPERIMENT
        num = new_ticket(waitdir, text + ' (old player.py)', rank, int(m[1]), start) if change else 99999999
        out[int(m[1])] = Waiter(rank, num, int(m[1]), start, text + ' (old player.py)', True)
    return sorted(out.values())


def reap(waitdir):
    """24.12 lockfix: remove the <pid>.txt files of dead waiters (493 of them lay in the folder, some from 23.12). A live waiter keeps its file OPEN
    (and byte 0 locked) for its whole life, and Windows refuses to delete an open file: so a file that can be removed belonged to a dead process.
    A file whose byte 0 is locked is never touched. Returns the number removed."""
    n = 0
    try: names = os.listdir(waitdir)
    except FileNotFoundError: return 0
    for f in names:
        p = waitdir + '/' + f
        if re.fullmatch(r'done_\d+\.txt', f):                                 # left by older player.py versions when a waiter took the lock; read by nobody
            try:
                if time.time() - os.path.getmtime(p) > 3600 and remove(p, 1): n += 1
            except OSError: pass
            continue
        if not re.fullmatch(r'\d+\.txt', f) or held(p): continue
        try: young = time.time() - os.path.getmtime(p) < 3600
        except OSError: continue                                               # review4: gone since the listing: a waiter that has just got the lock removes its own file and lives on
        if young and start_of(int(f[:-4])) is not None: continue                  # a waiter of this pid may be opening it right now
        if remove(p, 1): n += 1
    return n


# 24.12 lockfix (owner rule: ONE build per cycle). Builds of an older player.py (any worktree keeps its own copy) ran gen / guest / checks before they
# asked for the lock, so a release build and an experiment ran side by side for minutes. A release or train build that holds the lock now suspends
# every other FULL build (player.py without --only) that runs outside the lock, and resumes it when it lets the lock go. A suspended build is recorded in
# <common .git>/bsp_heavy_build.paused/<pid>.txt ("pauser <pid> <start>"); whoever sees such a file whose pauser is dead resumes that build
# (resume_orphans: every player.py start does it), so a killed release build leaves a build frozen until the next start.
def _cmdlines():
    """{pid: (parent, command line)} of the python processes (one WMI call, ~1 s)"""
    import subprocess
    r = subprocess.run(['powershell', '-NoProfile', '-NonInteractive', '-Command',
                        "Get-CimInstance Win32_Process -Filter \"Name like 'python%'\" | % { '' + $_.ProcessId + ' ' + $_.ParentProcessId + ' ' + ($_.CommandLine -replace '[\r\n]+', ' ') }"],
                       capture_output=True, text=True, timeout=60, stdin=subprocess.DEVNULL, creationflags=0x08000000)
    out = {}
    for l in (r.stdout or '').splitlines():
        p = l.split(' ', 2)
        if len(p) == 3 and p[0].isdigit() and p[1].isdigit(): out[int(p[0])] = (int(p[1]), p[2])
    return out


HEAVY_STEPS = ('gen', 'core', 'modules', 'renderer', 'link')                    # the steps that make a run of player.py a heavy (full) build: it takes the lock
OTHER_STEPS = ('names', 'abi', 'guest', 'stage', 'overlay', 'runtime', 'lib', 'films', 'compare')


def is_full_build(c):
    """a command line of player.py that builds: no --only, no --help / selftest, and not only light steps (review4: 'player.py names abi --changed origin/main',
    the checks before a push, never takes the lock and was suspended until the release build ended)"""
    m = re.search(r'tools[/\\]build[/\\]player\.py"?(.*)', c)
    if not m or '--only' in c or '--selftest' in c or '--help' in c: return False
    words = m[1].replace('"', ' ').split(); steps = [w for w in words if w in HEAVY_STEPS + OTHER_STEPS]
    return not steps or any(w in HEAVY_STEPS for w in steps)                    # no step named = all


def full_builds(cmd=None):
    """pids of the running full builds"""
    cmd = _cmdlines() if cmd is None else cmd
    return [pid for pid, (_, c) in cmd.items() if is_full_build(c)]


def unlocked_builds(waitdir, lockfile, me, cmd=None):
    """full builds other than `me` that are neither the lock holder nor a live waiter: they build outside the lock"""
    cmd = _cmdlines() if cmd is None else cmd
    waiting = {w.pid for w in queue(waitdir, change=False)} | {int(f[:-4]) for f in os.listdir(waitdir) if re.fullmatch(r'\d+\.txt', f) and held(waitdir + '/' + f)}
    holder = re.search(r'\bpid (\d+)', text_of(lockfile) or '')
    skip = {me, int(holder[1]) if holder else -1} | waiting
    p = me                                                                    # our own parents (release.py, a train script) are not builds of their own
    for _ in range(8):
        p = cmd.get(p, (0, ''))[0]; skip.add(p)
    return [pid for pid in full_builds(cmd) if pid not in skip]


def pause_dir(lockfile): return os.path.dirname(lockfile) + '/bsp_heavy_build.paused'


def record_pause(lockfile, pid, me):
    d = pause_dir(lockfile); os.makedirs(d, exist_ok=True)
    with open('%s/%d.txt' % (d, pid), 'w') as f: f.write('pauser %d %d start %d\n' % (me, start_of(me) or 0, start_of(pid) or 0))


def paused_pids(lockfile):
    """pids of the builds that are suspended now by any release / train build"""
    try: return {int(f[:-4]) for f in os.listdir(pause_dir(lockfile)) if re.fullmatch(r'\d+\.txt', f)}
    except FileNotFoundError: return set()


def clear_pause(lockfile, pid): remove('%s/%d.txt' % (pause_dir(lockfile), pid), 5)


def resume_orphans(lockfile, resume):
    """resume(pid) every build recorded as paused whose pauser is gone; returns their pids"""
    d = pause_dir(lockfile); out = []
    try: names = os.listdir(d)
    except FileNotFoundError: return out
    for f in names:
        m = re.fullmatch(r'(\d+)\.txt', f)
        t = re.match(r'pauser (\d+) (\d+)', text_of(d + '/' + f, 0) or '') if m else None
        if not m: continue
        if t and same_process(int(t[1]), int(t[2])) and int(t[2]): continue        # its pauser still runs and will resume it itself
        resume(int(m[1])); remove(d + '/' + f, 5); out.append(int(m[1]))
    return out


class Place:
    """this process's place in the queue"""
    def __init__(s, waitdir, kind, repo, train=False, resumed=False):
        os.makedirs(waitdir, exist_ok=True); s.dir, s.pid = waitdir, os.getpid(); s.start = start_of(s.pid)
        s.rank = TRAIN if train else PRODUCT if kind == 'product' else RESUMED if resumed else EXPERIMENT
        s.text = '%s %s pid %d waiting since %s' % ('train-experiments' if train and kind != 'product' else kind, repo, s.pid, time.strftime('%d.%m %H:%M:%S'))
        s.path = '%s/%d.txt' % (waitdir, s.pid); remove(s.path)                 # left by a dead process with our pid
        s.f = open(s.path, 'a+b')
        while not try_lock(s.f): time.sleep(0.02)                                   # an old version looks at the file by locking it for a moment
        write_text(s.f, ('%s | rank %d pid %d start %d\n' % (s.text, s.rank, s.pid, s.start)).encode())
        reap(waitdir)                                                           # 24.12 lockfix: the files of dead waiters go
        queue(waitdir)                                                          # old waiters that are here already get their tickets before us
        s.number = new_ticket(waitdir, s.text, s.rank, s.pid, s.start)

    def look(s):
        """(all other live waiters, those of them that come before us)"""
        if not os.path.exists('%s/ticket_%08d.tkt' % (s.dir, s.number)): s.number = new_ticket(s.dir, s.text, s.rank, s.pid, s.start, s.number)     # somebody cleaned up the folder
        q = [w for w in queue(s.dir) if (w.pid, w.number) != (s.pid, s.number)]
        return q, [w for w in q if (w.rank, w.number) < (s.rank, s.number)]

    def leave(s):
        s.f.close()                                                             # the byte lock goes with it: from here on we are no waiter
        remove(s.path); remove('%s/ticket_%08d.tkt' % (s.dir, s.number))


if __name__ == '__main__':
    import subprocess
    g = subprocess.run(['git', 'rev-parse', '--path-format=absolute', '--git-common-dir'], cwd=os.path.dirname(os.path.abspath(__file__)), capture_output=True, text=True).stdout.strip()
    l = g + '/bsp_heavy_build.lock'; w = g + '/bsp_heavy_build.wait'
    if '--reap' in sys.argv: print('reaped %d dead waiter files' % reap(w))
    t = text_of(l) or '?'; hp = re.search(r'\bpid (\d+)', t)
    print('heavy-build lock: ' + ((t + ('' if not hp else ' [holder pid %s %s]' % (hp[1], 'alive' if start_of(int(hp[1])) is not None else 'GONE'))) if held(l) else 'free'))
    for p in unlocked_builds(w, l, os.getpid()) if os.path.isdir(w) else []: print('  OUTSIDE THE LOCK: full build pid %d (%s)' % (p, _cmdlines().get(p, (0, '?'))[1][:160]))
    for i, w in enumerate(queue(g + '/bsp_heavy_build.wait', change=False)): print('  %d. ticket %s: %s' % (i + 1, w.number if w.number < 99999999 else '-', w.text))
