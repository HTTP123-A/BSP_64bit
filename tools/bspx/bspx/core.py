"""bspx core: paths, host caps, the game guard, logging and the one place where child processes are started.

Nothing here reads or prints a host address. Host addresses stay in the existing private files (MOD\\tools\\farm\\hosts.json,
~/.ssh/config, the autotrain remote module); bspx only reads thread / memory numbers from hosts.json.
"""
import datetime
import json
import os
import shlex
import subprocess
import sys

IS_WIN = os.name == 'nt'
FROZEN = bool(getattr(sys, 'frozen', False))   # True inside dist/bspx.exe (PyInstaller): sys.executable is bspx.exe itself, not python
CREATE_NO_WINDOW = 0x08000000
IDLE_PRIORITY_CLASS = 0x00000040
NORMAL_PRIORITY_CLASS = 0x00000020


# ---------------------------------------------------------------- paths
def _find_source():
    env = os.environ.get('BSPX_SOURCE')
    if env:
        return os.path.abspath(env)
    starts = [os.path.dirname(os.path.abspath(__file__))]    # works from the source tree and from inside dist/bspx.pyz
    if FROZEN:                                              # dist/bspx.exe: __file__ is in the unpack folder, the exe sits in tools/bspx/dist
        starts.insert(0, os.path.dirname(os.path.abspath(sys.executable)))
    for d in starts:
        r = _walk_up(d)
        if r:
            return r
    return r'C:\BSP\BSP_Source' if IS_WIN else os.path.expanduser('~/BSP_Source')


def _walk_up(d):
    for _ in range(8):
        if os.path.isfile(os.path.join(d, 'tools', 'build', 'player.py')) and os.path.isfile(os.path.join(d, 'tools', 'build', 'playing.py')):   # (build.py retired 17/12)
            return d
        nd = os.path.dirname(d)
        if nd == d:
            break
        d = nd
    return None


SRC = _find_source()
MOD = os.path.abspath(os.environ.get('BSPX_MOD') or (r'C:\BSP\Battlestation Pacifics\MOD' if IS_WIN else os.path.expanduser('~/bsp_mod')))


def j(*a):
    return os.path.join(*a)


P = {
    'src': SRC,
    'mod': MOD,
    'build_py': j(SRC, 'tools', 'build', 'product.py'),   # 17/12: THE product build (player.py -> pack_player.py); the old build.py is retired
    'package_py': j(SRC, 'tools', 'package.py'),
    'pack_player_py': j(SRC, 'tools', 'build', 'pack_player.py'),   # player package from a player.py build (G6 layout; --layout old)
    'assets_py': j(SRC, 'tools', 'build', 'assets.py'),
    'playing_py': j(SRC, 'tools', 'build', 'playing.py'),
    'gate_py': j(SRC, 'tools', 'gate.py'),
    'run_py': j(SRC, 'tools', 'run.py'),
    'translated_py': j(SRC, 'tools', 'translated.py'),
    'setup_ps1': j(SRC, 'tools', 'setup', 'setup.ps1'),
    'build_game_ps1': j(SRC, 'tools', 'setup', 'build_game.ps1'),   # the old setup.ps1 (build + place game data), 16/12
    'local_json': j(SRC, 'local.json'),
    'game': j(SRC, 'out', 'game'),
    'replace_ini': j(SRC, 'out', 'game', 'bin', 'clean', 'replace.ini'),
    'logs': j(SRC, 'logs', 'bspx'),
    'bsptool': j(MOD, 'tools', 'bsptool'),
    'bsptool_py': j(MOD, 'tools', 'bsptool', 'bsptool.py'),
    'snapshot_py': j(MOD, 'tools', 'bsptool', 'snapshot.py'),
    'save_guard_py': j(MOD, 'tools', 'bsptool', 'save_guard.py'),
    'install_pkg_sh': j(MOD, 'tools', 'maintenance', 'install_pkg.sh'),
    'apply_off_py': j(MOD, 'tools', 'maintenance', 'apply_off.py'),
    'farm_dir': j(MOD, 'tools', 'farm'),
    'farm_py': j(MOD, 'tools', 'farm', 'farm.py'),
    'farm_hosts': j(MOD, 'tools', 'farm', 'hosts.json'),
    'autotrain': j(MOD, 'agents', 'sub', 'autotrain'),
    'tour_py': j(MOD, 'agents', 'sub', 'autotrain', 'autotrain', 'tour.py'),
    'battle_py': j(MOD, 'agents', 'sub', 'autotrain', 'obj', 'battle.py'),
    'pack_py': j(MOD, 'agents', 'sub', 'autotrain', 'obj', 'pack.py'),
    'playercheck_py': j(MOD, 'agents', 'sub', 'autotrain', 'obj', 'playercheck.py'),
    'twicecheck_py': j(MOD, 'agents', 'sub', 'autotrain', 'obj', 'twicecheck.py'),
    'autocpp': j(MOD, 'agents', 'sub', 'autocpp', 'autocpp'),
    'farmjudge_sh': j(MOD, 'agents', 'sub', 'autocpp', 'autocpp', 'farmjudge.sh'),
    'farmrun_sh': j(MOD, 'agents', 'sub', 'autocpp', 'autocpp', 'farmrun.sh'),
    'farmpart_py': j(MOD, 'agents', 'sub', 'autocpp', 'autocpp', 'farmpart.py'),
    'tools_mmod': j(MOD, 'tools_mmod'),
    'mmodtool': j(MOD, 'migrate', 'mmod', 'mmodtool.exe'),
}


try:                                                     # the game folder of this PC: local.json "game" (as tools/build/assets.py), else out/game
    with open(P['local_json'], encoding='utf-8') as _h:
        _g = json.load(_h).get('game')
    if _g:
        P['game'] = os.path.abspath(_g)
        P['replace_ini'] = j(P['game'], 'bin', 'clean', 'replace.ini')
except (OSError, ValueError, AttributeError):
    pass

if not os.path.isfile(P['farm_hosts']) and os.path.isfile(os.path.expanduser('~/bsp_ci/farm/hosts.json')):
    P['farm_hosts'] = os.path.expanduser('~/bsp_ci/farm/hosts.json')     # Linux queue host: the live copy (numbers only are read)


OWNER_GAME = os.environ.get('BSPX_OWNER_GAME', r'C:\BSP\BSP_Source\out\game')   # the owner's real game folder (MOD logs, save_guard, D:\BSP_backup)


def has_mod():
    """True only for the owner's real install: the MOD folder exists AND the game folder is the owner's real one. Any other tree or game
    folder (a fresh PC, a scratch clone on the owner's PC) keeps its backups and logs beside the game and never writes MOD logs."""
    return os.path.isdir(os.path.join(MOD, 'tools', 'bsptool')) and \
        os.path.normcase(os.path.abspath(P['game'])) == os.path.normcase(os.path.abspath(OWNER_GAME))


def local_settings():
    try:
        with open(P['local_json'], encoding='utf-8') as h:
            return json.load(h)
    except (OSError, ValueError):
        return {}


def bash_exe():
    """Git Bash on Windows (never the WSL bash in System32), plain bash elsewhere."""
    if not IS_WIN:
        return '/bin/bash'
    for c in (os.environ.get('BSPX_BASH'), r'C:\Program Files\Git\bin\bash.exe', r'C:\Program Files\Git\usr\bin\bash.exe'):
        if c and os.path.isfile(c):
            return c
    return None


def powershell_exe():
    return os.path.join(os.environ.get('SystemRoot', r'C:\Windows'), 'System32', 'WindowsPowerShell', 'v1.0', 'powershell.exe')


# ---------------------------------------------------------------- hosts and caps
# Thread / memory caps are not private. Addresses are: they are never stored here.
CAPS = {
    'main':    {'os': 'windows', 'threads': None, 'gb': None, 'priority': None, 'note': 'this PC: build only, never runs the game'},
    'lenovo':  {'os': 'windows', 'threads': 16,   'gb': None, 'priority': None, 'note': 'test laptop: gate runs (autotrain remote "Lap")'},
    'a40':     {'os': 'linux',   'threads': 100,  'gb': None, 'priority': None, 'note': 'farm, shared server'},
    'big':     {'os': 'linux',   'threads': 14,   'gb': None, 'priority': None, 'note': 'farm queue host'},
    'small':   {'os': 'linux',   'threads': None, 'gb': 8,    'priority': None, 'note': 'farm'},
    'win4060': {'os': 'windows', 'threads': 6,    'gb': 8,    'priority': 'idle', 'note': 'somebody works there: idle only, hidden only'},
}
HARD = {'win4060': {'threads': 6, 'gb': 8, 'priority': 'idle'}, 'a40': {'threads': 100}}   # never raised by any config


def host_caps(name):
    """caps for a host: built-in table, refined by the numbers (only) of the private farm hosts.json, then the hard limits."""
    c = dict(CAPS[name])
    try:
        with open(P['farm_hosts'], encoding='utf-8') as h:
            cfg = json.load(h).get(name, {})
        if isinstance(cfg.get('threads'), int) and cfg['threads'] > 0 and c['threads'] is None:
            c['threads'] = cfg['threads']
        if isinstance(cfg.get('gb'), (int, float)) and c['gb'] is None and name != 'big':
            c['gb'] = cfg['gb']
    except (OSError, ValueError, AttributeError):
        pass
    for k, v in HARD.get(name, {}).items():
        if k == 'threads':
            c['threads'] = v if c['threads'] is None else min(c['threads'], v)
        elif k == 'gb':
            c['gb'] = v if c['gb'] is None else min(c['gb'], v)
        else:
            c[k] = v
    if name == 'main' and c['threads'] is None:
        c['threads'] = os.cpu_count() or 4
    return c


# ---------------------------------------------------------------- logging
class Log:
    def __init__(self, command):
        self.path = None
        self.h = None
        try:
            os.makedirs(P['logs'], exist_ok=True)
            stamp = datetime.datetime.now().strftime('%Y%m%d_%H%M%S')
            self.path = j(P['logs'], '%s_%s_%d.log' % (stamp, command or 'bspx', os.getpid()))
            self.h = open(self.path, 'a', encoding='utf-8')
        except OSError:
            self.h = None

    def write(self, text):
        if self.h:
            self.h.write(text if text.endswith('\n') else text + '\n')
            self.h.flush()

    def say(self, text):
        print(text, flush=True)
        self.write('%s %s' % (datetime.datetime.now().strftime('%H:%M:%S'), text))

    def close(self):
        if self.h:
            self.h.close()
            self.h = None


# ---------------------------------------------------------------- context
class Ctx:
    def __init__(self, args, log):
        self.dry = bool(getattr(args, 'dry_run', False))
        self.host = getattr(args, 'host', None) or ('main' if IS_WIN else os.environ.get('BSPX_HOST', 'big'))
        self.log = log
        caps = host_caps(self.host)
        self.caps = caps
        want = getattr(args, 'threads', None)
        if want is not None and want < 1:
            want = 1
        if want is not None and caps['threads'] and want > caps['threads']:
            log.say('note: --threads %d is above the cap of %s, using %d' % (want, self.host, caps['threads']))
            want = caps['threads']
        self.threads = want
        prio = getattr(args, 'priority', None) or 'normal'
        if caps.get('priority') == 'idle' and prio != 'idle':
            log.say('note: host %s allows idle priority only' % self.host)
            prio = 'idle'
        self.priority = prio
        mem = getattr(args, 'mem_gb', None)
        if mem is not None and mem <= 0:
            mem = None
        if caps.get('gb') and (mem is None or mem > caps['gb']):
            if mem is not None:
                log.say('note: --mem-gb %s is above the cap of %s, using %s' % (mem, self.host, caps['gb']))
            mem = caps['gb']
        self.mem_gb = mem          # enforced in run(): Windows job object for the whole tree, Linux RLIMIT_AS per process

    def threads_or(self, default):
        n = self.threads if self.threads is not None else default
        if self.caps['threads']:
            n = min(n, self.caps['threads'])
        return max(1, int(n))


def show(cmd):
    if IS_WIN:
        return subprocess.list2cmdline(cmd)
    return ' '.join(shlex.quote(c) for c in cmd)


# ---------------------------------------------------------------- the game guard
class Refused(Exception):
    pass


def game_state():
    """-> ('closed' | 'running' | 'unknown', detail). Asks tools/build/playing.py: exit 1 = game closed, 0 = running, 2 = playing.py failed. Only exactly 1 (and no stderr) is 'closed'."""
    if not IS_WIN:
        return 'unknown', 'not Windows: the game folder lives on the Windows PC'
    if not os.path.isfile(P['playing_py']):
        return 'unknown', 'missing ' + P['playing_py']
    try:
        r = subprocess.run(py(P['playing_py']), cwd=SRC, capture_output=True, timeout=60,
                           creationflags=CREATE_NO_WINDOW)
    except (OSError, subprocess.TimeoutExpired, Refused) as e:
        return 'unknown', str(e)
    out = r.stdout.decode('utf-8', 'replace').strip()
    err = r.stderr.decode('utf-8', 'replace').strip()
    if r.returncode == 2 or (r.returncode == 1 and err):     # 2 = playing.py's own error (e.g. no local.json in a worktree); old copies crashed with 1 + stderr: NOT "closed"
        return 'unknown', 'playing.py failed: ' + (err.splitlines()[-1][:160] if err else 'exit 2')
    if r.returncode == 1:
        return 'closed', out
    if r.returncode == 0:
        return 'running', out or 'playing.py: running or not sure'
    return 'unknown', 'playing.py exit %d %s' % (r.returncode, (out + r.stderr.decode('utf-8', 'replace'))[-200:])


def guard(ctx, what):
    """Refuse when the game runs (or its state is unknown) before anything writes into out\\game or assets\\."""
    st, detail = game_state()
    if st == 'closed':
        ctx.log.say('guard: game closed, %s may write' % what)
        return
    msg = 'refused: %s writes into out\\game or assets\\ and the game is %s (%s)' % (what, st, detail.splitlines()[0][:160] if detail else '')
    raise Refused(('DRY-RUN ' if ctx.dry else '') + msg)


# ---------------------------------------------------------------- running children
def run(ctx, cmd, cwd=None, env=None, what=None, writes_game=False):
    """Start one child: hidden (no console window), at the chosen priority, output to the console and the log.
    --dry-run prints the command and starts nothing (the guard is still asked, it only reads the process list)."""
    if writes_game:
        guard(ctx, what or cmd[0])
    e = dict(os.environ)
    e['BSPX_HOST'] = ctx.host
    e['PYTHONIOENCODING'] = 'utf-8'
    if ctx.threads is not None:
        e['BSPX_THREADS'] = str(ctx.threads)
    if ctx.mem_gb:
        e['BSPX_MEM_GB'] = str(ctx.mem_gb)          # informative; the cap itself is enforced below
    if env:
        e.update(env)
    extra = ' '.join('%s=%s' % kv for kv in (env or {}).items())
    ctx.log.say('%s: %s%s%s' % ('DRY-RUN would run' if ctx.dry else 'run', (extra + ' ') if extra else '', show(cmd),
                               ('   (in %s)' % cwd) if cwd else ''))
    if ctx.dry:
        return 0
    kw = {}
    jb = None
    mem_mb = int(ctx.mem_gb * 1024) if ctx.mem_gb else None
    use_job = IS_WIN and (mem_mb or ctx.priority == 'idle')   # only then: a job also ends whatever the child left running
    if IS_WIN:
        # CREATE_SUSPENDED when a job object is used: the child is put into the job before its first instruction
        kw['creationflags'] = CREATE_NO_WINDOW | (IDLE_PRIORITY_CLASS if ctx.priority == 'idle' else NORMAL_PRIORITY_CLASS) | (0x4 if use_job else 0)
    else:
        kw['preexec_fn'] = _linux_limits(ctx.priority == 'idle', mem_mb)
    try:
        p = subprocess.Popen(cmd, cwd=cwd, env=e, stdin=subprocess.DEVNULL, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, **kw)
    except OSError as ex:
        ctx.log.say('error: cannot start: %s' % ex)
        return 127
    if use_job:
        from . import winproc
        try:
            jb = winproc.job(mem_mb, winproc.IDLE if ctx.priority == 'idle' else None)
            winproc.assign_and_resume(jb, p)
        except OSError as ex:
            ctx.log.say('error: job object: %s' % ex)
            try:
                p.kill()
            except OSError:
                pass
            return 127
        if mem_mb:
            ctx.log.write('job object: whole tree capped at %d MB' % mem_mb)
    elif mem_mb:
        ctx.log.write('ulimit: address space of every process capped at %d MB' % mem_mb)
    for raw in iter(p.stdout.readline, b''):
        try:
            line = raw.decode('utf-8')
        except UnicodeDecodeError:
            line = raw.decode('mbcs' if IS_WIN else 'latin-1', 'replace')
        sys.stdout.write(line)
        sys.stdout.flush()
        ctx.log.write(line.rstrip('\r\n'))
    rc = p.wait()
    if jb:
        from . import winproc
        pk = winproc.peak_mb(jb)
        winproc.close(jb)                                   # KILL_ON_JOB_CLOSE: nothing it started stays behind
        if pk is not None:
            ctx.log.write('job peak memory %d MB' % pk)
    ctx.log.say('exit %d' % rc)
    return rc


def _linux_limits(idle, mem_mb):
    """preexec_fn for Linux: nice 19 for idle, and `ulimit -v` (RLIMIT_AS) when a memory cap is set. RLIMIT_AS is per process
    (each child inherits the same cap); there is no tree-wide cap without cgroups, which need more than a plain user."""
    def f():
        if idle:
            os.nice(19 - os.nice(0))
        if mem_mb:
            import resource
            m = int(mem_mb) << 20
            resource.setrlimit(resource.RLIMIT_AS, (m, m))
    return f


_PY = None


def python_exe():
    """-> [interpreter...] that runs the wrapped .py scripts. From source / bspx.pyz: this python. Inside bspx.exe sys.executable is
    bspx.exe, so: BSPX_PYTHON, then the py launcher (-3), then python3 / python on PATH (never the Store stub in WindowsApps)."""
    global _PY
    if _PY is not None:
        return list(_PY)
    if not FROZEN:
        _PY = [sys.executable]
    elif os.environ.get('BSPX_PYTHON'):        # a path, or a command with arguments such as "py -3"
        v = os.environ['BSPX_PYTHON']
        _PY = [v] if os.path.isfile(v) else shlex.split(v, posix=not IS_WIN)
    else:
        import shutil
        launcher = (shutil.which('py') or os.path.join(os.environ.get('SystemRoot', r'C:\Windows'), 'py.exe')) if IS_WIN else None
        if launcher and os.path.isfile(launcher) and 'windowsapps' not in launcher.lower():
            _PY = [launcher, '-3']
        else:
            found = [w for w in (shutil.which('python3'), shutil.which('python')) if w and 'windowsapps' not in w.lower()]
            if not found:
                raise Refused('bspx.exe needs a python for the wrapped scripts: set BSPX_PYTHON')
            _PY = [found[0]]
    return list(_PY)


def py(script, *args):
    return [*python_exe(), '-B', script, *args]


def ps1(script, *args):
    return [powershell_exe(), '-NoProfile', '-NonInteractive', '-ExecutionPolicy', 'Bypass', '-File', script, *args]


def sh(script, *args):
    b = bash_exe()
    if not b:
        raise Refused('Git Bash not found (set BSPX_BASH to bash.exe)')
    return [b, script, *args]
