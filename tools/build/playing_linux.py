#!/usr/bin/env python3
"""playing_linux.py - the Linux twin of tools/build/playing.py, run ON big (deployed to ~/bsp_ci/playguard/ by tools/build/bigplay.py deploy).
Does the owner play the game on big's desktop?  Exit 0 = yes (a game process shows on a real display, or one cannot be read), 1 = no, really
nothing of the owner runs, 2 = this script failed (error printed): NOT a safe answer. Only exit 1 means "free" (callers: != 1 -> do not start work).

A game process = exe / argv0 (or the script an interpreter runs) / comm named like bsp_native, bsp.sh, bsp64(.exe), bsp.exe, bsp_hybrid.exe,
battlestationspacific.exe, boot.exe, bsp_boot_rows, Battlestations* (Wine / Proton too: their argv0 is the Windows path of the exe).
It is the OWNER's when its environment has WAYLAND_DISPLAY, or a DISPLAY that is not served by an Xvfb (the displays named on the command lines
of every running Xvfb, any user, + "hidden_displays"), and it does not run from one of our hidden folders (exe, script or working folder under
"hidden_folders", unless the exe / script is under "owner_folders": ~/bsp_release is the owner's install AND the tree our hidden flights use,
so there the display decides). No display at all = a hidden run. A matching process whose environment cannot be read = PLAYING (as playing.py),
unless it belongs to another user that has no desktop session here.
A process with BSP_PLAYGUARD_PLANT=1 in its environment is a test plant: it counts, except with --ignore-plants (used by everything that would
disturb a running job: the watcher, a running compile worker; a NEW start is refused on a plant too).
  python3 -B playing_linux.py [--quiet] [--ignore-plants] [--config FILE] [--ensure-watcher] [--root FAKE_PROC_ROOT --home HOME]
Config (optional JSON, default playguard.json next to this file): {"owner_folders": [...], "hidden_folders": [...], "hidden_displays": [":99"],
"extra_names": [...]}; "~" is the home folder. Standard library only (python3 -B, no pip)."""
import json, os, posixpath, re, sys
if __name__ == '__main__':
    sys.excepthook = lambda t, v, tb: (print('playing_linux.py: INTERNAL ERROR at load (%s: %s): not a safe answer' % (t.__name__, v), file=sys.stderr), os._exit(2))

NAMES = {'bsp_native', 'bsp.sh', 'bsp64', 'bsp64.exe', 'bsp.exe', 'bsp_hybrid.exe', 'battlestationspacific.exe', 'boot.exe', 'bsp_boot_rows', 'bsp_boot'}
START = 'battlestations'
INTERP = re.compile(r'^(ba|da|z|k)?sh$|^python[0-9.]*$|^env$|^nice$|^timeout$|^wine(64)?(-preloader)?$|^wine64-preloader$')
XSERVERS_HIDDEN = ('Xvfb',)
DESKTOP = {'Xorg', 'Xwayland', 'gnome-shell', 'gnome-session-b', 'kwin_x11', 'kwin_wayland', 'plasmashell', 'xfwm4', 'xfce4-session', 'mutter',
           'sway', 'weston', 'Hyprland', 'cinnamon', 'mate-session', 'openbox', 'i3', 'lxsession', 'budgie-wm', 'marco'}
DEFAULTS = {'owner_folders': ['~/bsp_release', '~/.steam', '~/.local/share/Steam', '~/snap/steam', '~/Games', '~/.wine/drive_c'],
            'hidden_folders': ['~/bsp_farm', '~/bsp_ci/agents', '~/bsp_ci/farm', '~/bsp_ci/fuzz', '~/bsp_ci/regress', '~/bsp_logic64', '~/bsp_claude',
                               '/dev/shm/bsp_farm', '/tmp/bsp_rel_data'],
            'hidden_displays': [], 'extra_names': [], 'never_dirs': []}
HERE = os.path.dirname(os.path.abspath(__file__))


def config(path=None, home=None):
    home = home or os.path.expanduser('~'); c = dict(DEFAULTS)
    p = path or os.path.join(HERE, 'playguard.json')
    if os.path.exists(p):
        with open(p) as f: c.update(json.load(f))
    fix = lambda xs: [posixpath.normpath(home + x[1:] if x.startswith('~') else x) for x in xs]
    c['owner_folders'], c['hidden_folders'] = fix(c['owner_folders']), fix(c['hidden_folders'])
    return c


class Proc:
    """one process of a /proc tree (real or a fake test root). Fake roots may hold exe / cwd as text files instead of links."""
    def __init__(s, root, pid):
        s.pid, s.d = int(pid), os.path.join(root, str(pid))
        s.cmd = [a.decode('utf-8', 'replace') for a in s._read('cmdline', b'').split(b'\0') if a]
        s.comm = s._read('comm', b'').decode('utf-8', 'replace').strip()
        s.uid = None
        for l in s._read('status', b'').decode('latin1', 'replace').splitlines():
            if l.startswith('Uid:'): s.uid = int(l.split()[1])
            if l.startswith('State:') and l.split()[1:2] == ['Z']: s.cmd = []          # a zombie runs nothing
        s.exe, s.cwd = s._link('exe'), s._link('cwd')
        s._env = False
        try: t = s._read('stat', b'').decode('latin1').rsplit(')', 1)[1].split(); s.ppid, s.start = int(t[1]), t[19]
        except (IndexError, ValueError): s.ppid, s.start = 0, None                       # start = start time in ticks: tells a reused pid from the same process
        s.cgroup = s._read('cgroup', b'').decode('utf-8', 'replace').strip()
    def _read(s, n, d=None):
        try:
            with open(os.path.join(s.d, n), 'rb') as f: return f.read()
        except OSError: return d
    def _link(s, n):
        p = os.path.join(s.d, n)
        try: return os.readlink(p)
        except OSError: pass
        if os.path.isfile(p):                                                   # fake root: the target as text
            t = s._read(n, b'').decode('utf-8', 'replace').strip(); return t or None
        return None
    def env(s):
        """dict, or None when it cannot be read"""
        if s._env is False:
            b = s._read('environ')
            s._env = None if b is None else dict(x.decode('utf-8', 'replace').split('=', 1) for x in b.split(b'\0') if b'=' in x)
        return s._env


def base(p):
    return re.split(r'[\\/]', p.rstrip('\\/'))[-1] if p else ''


def game_name(names, extra=()):
    for n in names:
        b = base(n).lower()
        if b.endswith(' (deleted)'): b = b[:-10]
        if b in NAMES or b in extra or b.startswith(START): return b
    return None


def script_args(cmd):
    """argv0 and, for an interpreter (bash bsp.sh, python x.py, wine C:\\..\\bsp64.exe), the first argument that is not an option"""
    out = cmd[:1]
    if cmd and INTERP.match(base(cmd[0])):
        rest = cmd[1:]
        while rest and (rest[0].startswith('-') or re.fullmatch(r'\d+[smhd]?', rest[0]) or '=' in rest[0] and not rest[0].startswith('/')):
            if rest[0] in ('-c', '-m'): return out                             # bash -c "text", python -m: not a program path
            rest = rest[1:]
        out += rest[:1]
    return out


def is_game(p, extra=()):
    if not p.cmd: return None
    return game_name([p.exe or ''] + script_args(p.cmd) + [p.comm], extra)


def under(path, folders):
    if not path: return None
    q = posixpath.normpath(path.replace('\\', '/'))
    if re.match(r'^[A-Za-z]:/', q): return None                               # a Windows path (Wine argv0): checked through exe / cwd
    return next((f for f in folders if q == f or q.startswith(f.rstrip('/') + '/')), None)


def display_no(d):
    m = re.fullmatch(r'(?:unix)?:(\d+)(?:\.\d+)?', d or '')
    return int(m[1]) if m else None


def all_procs(root='/proc'):
    procs = []
    for d in os.listdir(root):
        if d.isdigit() and int(d) != os.getpid():
            try: procs.append(Proc(root, d))
            except OSError: pass
    return procs


def hidden_displays(procs, cfg):
    """numbers of the displays that are an Xvfb (every running one, any user, + the config's)"""
    xvfb = {display_no(x) for x in cfg.get('hidden_displays') or []}
    for p in procs:
        if p.cmd and base(p.cmd[0]) in XSERVERS_HIDDEN or p.comm in XSERVERS_HIDDEN:
            xvfb |= {display_no(a) for a in p.cmd[1:] if display_no(a) is not None}
    return xvfb - {None}


def scan(root='/proc', home=None, cfg=None, ignore_plants=False, me=None, procs=None):
    """(verdict 0/1, owner processes, lines). Never raises for one process that vanishes meanwhile."""
    cfg = cfg or config(home=home); me = os.getuid() if me is None else me
    procs = all_procs(root) if procs is None else procs
    xvfb = hidden_displays(procs, cfg)
    desk = {me} | {p.uid for p in procs if p.comm in DESKTOP and p.uid is not None}
    extra = {x.lower() for x in cfg.get('extra_names', [])}
    owner, lines = [], []
    for p in sorted(procs, key=lambda p: p.pid):
        g = is_game(p, extra)
        if not g: continue
        e = p.env(); what = '%d uid %s %s exe=%s cwd=%s' % (p.pid, p.uid, ' '.join(p.cmd)[:160], p.exe, p.cwd)
        if e is None:
            if p.uid in desk: owner.append(p); lines.append('PLAYING (environment cannot be read) ' + what)
            else: lines.append('other user, no desktop here: ' + what)
            continue
        plant = e.get('BSP_PLAYGUARD_PLANT') == '1'
        if plant and ignore_plants: lines.append('plant ignored (--ignore-plants): ' + what); continue
        wl, dp = e.get('WAYLAND_DISPLAY'), e.get('DISPLAY')
        n = display_no(dp)
        if not wl and not dp: lines.append('hidden (no display): ' + what); continue
        if not wl and n is not None and n in xvfb: lines.append('hidden (DISPLAY=%s is an Xvfb): %s' % (dp, what)); continue
        paths = [p.exe] + [a for a in script_args(p.cmd) if a.startswith('/')]
        own = any(under(x, cfg['owner_folders']) for x in paths)
        hid = next((h for h in [under(x, cfg['hidden_folders']) for x in paths + [p.cwd]] if h), None)
        if hid and not own: lines.append('hidden (runs from %s, though on a real display %s): %s' % (hid, wl and 'WAYLAND_DISPLAY=' + wl or 'DISPLAY=' + dp, what)); continue
        owner.append(p)
        lines.append('PLAYING%s (%s, a real display) %s' % (' [plant]' if plant else '', 'WAYLAND_DISPLAY=' + wl if wl else 'DISPLAY=' + dp, what))
    return (0 if owner else 1), owner, lines


def watcher_alive(d=HERE):
    """the watcher of this folder runs (pid file + its command line)"""
    try:
        pid = int(open(os.path.join(d, 'watch.pid')).read().split()[0])
        return pid if b'playwatch_linux.py' in open('/proc/%d/cmdline' % pid, 'rb').read() else None
    except (OSError, ValueError, IndexError): return None


def ensure_watcher(d=HERE):
    """start playwatch_linux.py of this folder (nohup, own session, log watch.log) when it does not run"""
    pid = watcher_alive(d)
    if pid: return 'watcher runs (pid %d)' % pid
    w = os.path.join(d, 'playwatch_linux.py')
    if not os.path.exists(w): return 'watcher NOT started: %s missing' % w
    import subprocess
    with open(os.path.join(d, 'watch.log'), 'ab') as log:
        subprocess.Popen(['nohup', sys.executable, '-B', w], stdin=subprocess.DEVNULL, stdout=log, stderr=log, cwd=d, start_new_session=True, close_fds=True)
    import time
    for _ in range(20):
        time.sleep(0.25); pid = watcher_alive(d)
        if pid: return 'watcher started (pid %d)' % pid
    return 'watcher started, no pid file yet (see %s/watch.log)' % d


def main(av):
    opt = lambda k: av[av.index(k) + 1] if k in av else None
    root, home = opt('--root') or '/proc', opt('--home')
    cfg = config(opt('--config'), home)
    if '--ensure-watcher' in av: print(ensure_watcher())
    v, owner, lines = scan(root, home, cfg, '--ignore-plants' in av)
    if '--quiet' not in av: [print(l) for l in lines]
    print('PLAYING: the owner plays on big\'s desktop (%d process(es): %s)' % (len(owner), ' '.join('%d %s' % (p.pid, is_game(p)) for p in owner)) if v == 0 else
          'FREE: nobody plays on big\'s desktop (%d hidden game process(es))' % sum(1 for l in lines if l.startswith('hidden')))
    return v


if __name__ == '__main__':
    try: sys.exit(main(sys.argv[1:]))
    except SystemExit: raise
    except Exception as x:
        print('playing_linux.py: INTERNAL ERROR, cannot tell (%s: %s): not a safe answer' % (type(x).__name__, x), file=sys.stderr); sys.exit(2)
