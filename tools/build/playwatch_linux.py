#!/usr/bin/env python3
"""playwatch_linux.py - the background-job throttle on big (deployed to ~/bsp_ci/playguard/ with playing_linux.py; user level: nohup, no sudo).
Every INTERVAL s (15) it asks playing_linux.py (plants ignored). While the owner plays (or the answer is not a clean "free"):
  - every job process of ours is reniced to 19 (and stays so after the play);
  - the heavy ones are stopped (SIGSTOP): hidden game runs, the Xvfb they draw into, Wine / compilers, our make / python runners;
  - a compile worker of the remote helpers (remote_cl.py) is ended with its Wine processes: the Windows build then compiles those units at home
    (player.py hands every unit of a worker that ended to the local compilers); a stopped worker would hang that build for the whole evening.
When the play ends every process it stopped is resumed (SIGCONT, Xvfb first). The stopped pids (+ their start times, so a reused pid is never
touched) are kept in stopped.json: a restarted watcher resumes exactly those; SIGTERM / SIGINT resume everything and end the watcher.
"Ours" = our user AND (exe, working folder, a path on the command line or WINEPREFIX under OUR_DIRS, or a game process playing_linux.py calls
hidden, or an Xvfb whose display such a process uses) AND nothing of protected() holds. The owner logs in with the SAME user as our ssh jobs, so a
path alone proves nothing (his terminal, editor or stream may stand in ~/bsp_ci): protected() = never stopped, reniced or ended:
  - his game, everything it was started from and everything it started; every process that shares its Wine prefix (one wineserver serves both);
  - whatever draws on a real display (WAYLAND_DISPLAY, or a DISPLAY that is no Xvfb), also a game that runs from one of our folders;
  - whatever the desktop started: control group under user@UID.service (GNOME apps, terminals, Sunshine; ssh jobs are in session-N.scope), or in
    the login session of an X server / desktop shell; flatpak programs (their DISPLAY is renamed to :99 inside the sandbox);
  - whatever cannot be read (environment, control group, start time): no proof that it is ours.
Never either: the names of NEVER_COMM, the home folders of the config's "never_dirs" (playguard.json; the private names stay out of git), the guard itself, other users. A process someone else has stopped already stays as it is.
  python3 -B playwatch_linux.py [--interval S] [--once] [--test-dir DIR]
--test-dir DIR: a test watcher that selects ONLY processes under DIR and counts plants (state, pid file and log in DIR/.watch); the real
watcher keeps running beside it and ignores the plant."""
import json, os, posixpath, re, signal, sys, time
HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
import playing_linux as PL

HOME = os.path.expanduser('~')
OUR_DIRS = ['~/bsp_ci', '~/bsp_farm', '~/bsp_logic64', '~/bsp_claude', '/dev/shm/bsp_farm']
WINE = re.compile(r'wine|\.exe', re.I)
NEVER_COMM = {'sshd', 'ssh', 'scp', 'sftp', 'sftp-server', 'weed', 'tailscale', 'tailscaled', 'systemd', 'dbus-daemon', 'Xorg', 'Xwayland',
              'gnome-shell', 'pipewire', 'wireplumber', 'pulseaudio', 'gdm-x-session', 'gnome-session-b', 'tmux: server', 'screen',
              'sunshine', 'moonlight', 'steam', 'gamescope', 'bwrap', 'flatpak'}
LIGHT = {'bash', 'sh', 'dash', 'zsh', 'tail', 'sleep', 'timeout', 'xvfb-run', 'nohup', 'cat', 'tee', 'less', 'watch', 'env', 'nice', 'flock'}
INTERVAL = 15


def log(*a):
    print(time.strftime('%d.%m %H:%M:%S'), *a, flush=True)


def stat_of(pid):
    """(state letter, start time) of a live process, (None, None) when it is gone"""
    try: t = open('/proc/%d/stat' % pid).read().rsplit(')', 1)[1].split(); return t[0], t[19]
    except (OSError, IndexError): return None, None
def start_time(pid): return stat_of(pid)[1]


def inside(p, dirs):
    return any(x and (x == d or x.startswith(d.rstrip('/') + '/')) for x in p for d in dirs)


def paths_of(pr):
    return [pr.exe or '', pr.cwd or ''] + [a for a in pr.cmd if a.startswith('/')] + [a.split('=', 1)[1] for a in pr.cmd if '=/' in a]


def ancestors():
    out, pid = set(), os.getpid()
    while pid > 1:
        out.add(pid)
        try: pid = int(open('/proc/%d/stat' % pid).read().rsplit(')', 1)[1].split()[1])
        except (OSError, IndexError, ValueError): break
    return out


def tree_of(pids, procs):
    """pids + all their ancestors (below init) + all their descendants"""
    parent, kids = {p.pid: p.ppid for p in procs}, {}
    for p in procs: kids.setdefault(p.ppid, []).append(p.pid)
    out = set()
    for q in pids:
        while q > 1 and q not in out: out.add(q); q = parent.get(q, 0)
    todo = list(pids)
    while todo:
        q = todo.pop(); out.add(q); todo += [k for k in kids.get(q, []) if k not in out]
    return out


def prefix_of(p, home):
    return posixpath.normpath((p.env() or {}).get('WINEPREFIX') or home + '/.wine')


def session_of(p):
    """login session of a process (session-873.scope), None when it is not in one"""
    m = re.search(r'/(session-\w+\.scope)', p.cgroup); return m[1] if m else None


def protector(procs, owner, xvfb, home):
    """-> protected(p): the reason why this process may never be stopped, reniced or ended, else None (see the text at the top)"""
    tree = tree_of([p.pid for p in owner], procs); prefixes = {prefix_of(p, home) for p in owner}
    desk = {session_of(p) for p in procs if p.comm in PL.DESKTOP or p.cmd and PL.base(p.cmd[0]) in PL.DESKTOP} - {None}
    def protected(p):
        e = p.env()
        if e is None or p.start is None or not p.cgroup: return 'cannot be read'
        if p.pid in tree: return "the owner's game, its parents or children"
        if e.get('WAYLAND_DISPLAY'): return 'on a real display (WAYLAND_DISPLAY)'
        if e.get('DISPLAY') and PL.display_no(e['DISPLAY']) not in xvfb: return 'on a real display (DISPLAY)'
        if '/user@' in p.cgroup or session_of(p) in desk: return 'started by the desktop'
        if e.get('FLATPAK_ID') or e.get('container') == 'flatpak' or 'flatpak' in p.cgroup: return 'a flatpak program'
        if prefixes and ('WINEPREFIX' in e or WINE.search(p.comm + ' ' + (p.exe or ''))) and prefix_of(p, home) in prefixes: return "shares the Wine prefix of the owner's game"
        return None
    return protected


def select(test_dir=None, root='/proc', me=None, home=HOME, cfg=None):
    """[(Proc, heavy?, kind)] of our job processes now; kind 'worker' = remote_cl.py (ended, not stopped). root / me / home: a fake machine (tests)"""
    real = root == '/proc'; me = os.getuid() if me is None else me; mine = ancestors() if real else set()
    cfg = cfg or PL.config(home=home); everything = PL.all_procs(root)
    never = [home + '/' + d.strip('/') for d in cfg.get('never_dirs', [])] + ([HERE] if real else [home + '/bsp_ci/playguard'])
    v, owner, _ = PL.scan(root, home, cfg, test_dir is None, me, everything)
    protected = protector(everything, owner, PL.hidden_displays(everything, cfg), home)
    procs = [p for p in everything if p.uid == me and p.cmd and p.pid not in mine and not protected(p)]
    games = [p for p in procs if PL.is_game(p)]
    used = {PL.display_no((g.env() or {}).get('DISPLAY')) for g in games} - {None}
    dirs = [home + d[1:] if d.startswith('~') else d for d in OUR_DIRS]
    out = []
    for p in procs:
        if p.comm in NEVER_COMM or PL.base(p.cmd[0]) in NEVER_COMM: continue
        ps = paths_of(p)
        if inside(ps, never) or any(n in ' '.join(p.cmd) for n in never): continue
        e = p.env() or {}
        if test_dir:
            if not inside(ps, [test_dir]): continue
        else:
            ours = inside(ps, dirs) or inside([e.get('WINEPREFIX', '')], dirs) or p in games
            xv = (p.comm == 'Xvfb' or PL.base(p.cmd[0]) == 'Xvfb') and any(PL.display_no(a) in used for a in p.cmd[1:])
            if not (ours or xv): continue
        name = p.comm or PL.base(p.cmd[0])
        if any(PL.base(a) == 'remote_cl.py' for a in p.cmd[:3]) and name.startswith('python'): out.append((p, True, 'worker')); continue
        out.append((p, name not in LIGHT, 'xvfb' if name == 'Xvfb' else 'job'))
    return out


def children(pid):
    kids = {}
    for d in os.listdir('/proc'):
        if d.isdigit():
            try: kids.setdefault(int(open('/proc/%s/stat' % d).read().rsplit(')', 1)[1].split()[1]), []).append(int(d))
            except (OSError, IndexError, ValueError): pass
    out, i = [pid], 0
    while i < len(out): out += kids.get(out[i], []); i += 1
    return out


class Watch:
    def __init__(s, d, test_dir=None):
        s.d, s.test = d, test_dir; os.makedirs(d, exist_ok=True)
        s.state_f = os.path.join(d, 'stopped.json')
        try: s.stopped = {int(k): v for k, v in json.load(open(s.state_f)).items()}
        except (OSError, ValueError): s.stopped = {}
        s.playing = None
    def save(s):
        t = s.state_f + '.tmp'; json.dump({str(k): v for k, v in s.stopped.items()}, open(t, 'w')); os.replace(t, s.state_f)
    def ask(s):
        try: v, owner, lines = PL.scan(ignore_plants=s.test is None); return v, [l for l in lines if l.startswith('PLAYING')]
        except Exception as x: return 2, ['detector failed (%s: %s): treated as playing' % (type(x).__name__, x)]
    def resume_all(s, why):
        order = sorted(s.stopped.items(), key=lambda kv: kv[1].get('kind') != 'xvfb')      # Xvfb first, then the programs that draw into it
        for pid, v in order:
            if start_time(pid) != v['start']: log('resume: %d is gone (or another process now)' % pid); continue
            try: os.kill(pid, signal.SIGCONT); log('SIGCONT %d %s (nice kept)' % (pid, v['what']))
            except OSError as x: log('resume %d: %s' % (pid, x))
        s.stopped.clear(); s.save(); log('resumed everything:', why)
    def tick(s):
        v, why = s.ask(); playing = v != 1
        if playing != s.playing: log('owner %s: %s' % ('PLAYING' if playing else 'not playing', '; '.join(why)[:400] or 'free')); s.playing = playing
        if not playing:
            if s.stopped: s.resume_all('the play ended')
            return
        for p, heavy, kind in select(s.test):
            what = ' '.join(p.cmd)[:140]; state, st = stat_of(p.pid)
            if st is None or st != p.start: continue                                       # gone, or another process has the pid now
            try:
                if os.getpriority(os.PRIO_PROCESS, p.pid) < 19: os.setpriority(os.PRIO_PROCESS, p.pid, 19); log('nice 19 %d %s' % (p.pid, what))
            except OSError: pass
            if not heavy or p.pid in s.stopped: continue
            if kind == 'worker':
                tree = children(p.pid)
                for q in reversed(tree):
                    try: os.kill(q, signal.SIGKILL)
                    except OSError: pass
                log('compile worker ENDED (its build compiles those units at home): %s, %d processes' % (what, len(tree))); continue
            if state in ('T', 't', 'Z'): continue                                          # stopped by someone else (or a debugger): not ours to resume
            s.stopped[p.pid] = {'start': st, 'what': what, 'kind': kind, 'at': time.strftime('%d.%m %H:%M:%S')}
            s.save()                                                                       # written first: a watcher that dies here still resumes it
            try: os.kill(p.pid, signal.SIGSTOP); log('SIGSTOP %d %s' % (p.pid, what))
            except OSError as x: log('stop %d: %s' % (p.pid, x)); s.stopped.pop(p.pid, None); s.save()


def main(av):
    opt = lambda k, d=None: av[av.index(k) + 1] if k in av else d
    test = opt('--test-dir'); test = os.path.abspath(test) if test else None
    d = os.path.join(test, '.watch') if test else HERE
    import fcntl
    lk = open(os.path.join(d if os.path.isdir(d) else (os.makedirs(d) or d), 'watch.lock'), 'w')
    try: fcntl.flock(lk, fcntl.LOCK_EX | fcntl.LOCK_NB)
    except OSError: print('playwatch: another watcher holds %s/watch.lock' % d); return 0
    if test: sys.stdout = open(os.path.join(d, 'watch.log'), 'a', buffering=1)
    open(os.path.join(d, 'watch.pid'), 'w').write('%d\n' % os.getpid())
    w = Watch(d, test); interval = float(opt('--interval', INTERVAL))
    log('watcher start pid %d%s, interval %.0f s, %d stopped pids from the last run' % (os.getpid(), ' TEST ' + test if test else '', interval, len(w.stopped)))
    def bye(sig, _f):
        if w.stopped: w.resume_all('watcher ends (signal %d)' % sig)
        try: os.remove(os.path.join(d, 'watch.pid'))
        except OSError: pass
        log('watcher end'); os._exit(0)
    for sg in (signal.SIGTERM, signal.SIGINT): signal.signal(sg, bye)
    signal.signal(signal.SIGHUP, signal.SIG_IGN)                           # the ssh session that started it may end
    while True:
        try: w.tick()
        except Exception as x: log('tick failed: %s: %s' % (type(x).__name__, x))
        if '--once' in av: return 0
        time.sleep(interval)


if __name__ == '__main__': sys.exit(main(sys.argv[1:]))
