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
CREATE_NO_WINDOW = 0x08000000
IDLE_PRIORITY_CLASS = 0x00000040
NORMAL_PRIORITY_CLASS = 0x00000020


# ---------------------------------------------------------------- paths
def _find_source():
    env = os.environ.get('BSPX_SOURCE')
    if env:
        return os.path.abspath(env)
    d = os.path.dirname(os.path.abspath(__file__))           # works from the source tree and from inside dist/bspx.pyz
    for _ in range(8):
        if os.path.isfile(os.path.join(d, 'build.py')) and os.path.isfile(os.path.join(d, 'tools', 'build', 'playing.py')):
            return d
        nd = os.path.dirname(d)
        if nd == d:
            break
        d = nd
    return r'C:\BSP\BSP_Source' if IS_WIN else os.path.expanduser('~/BSP_Source')


SRC = _find_source()
MOD = os.path.abspath(os.environ.get('BSPX_MOD') or (r'C:\BSP\Battlestation Pacifics\MOD' if IS_WIN else os.path.expanduser('~/bsp_mod')))


def j(*a):
    return os.path.join(*a)


P = {
    'src': SRC,
    'mod': MOD,
    'build_py': j(SRC, 'build.py'),
    'package_py': j(SRC, 'tools', 'package.py'),
    'assets_py': j(SRC, 'tools', 'build', 'assets.py'),
    'playing_py': j(SRC, 'tools', 'build', 'playing.py'),
    'gate_py': j(SRC, 'tools', 'gate.py'),
    'run_py': j(SRC, 'tools', 'run.py'),
    'translated_py': j(SRC, 'tools', 'translated.py'),
    'setup_ps1': j(SRC, 'tools', 'setup', 'setup.ps1'),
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
        self.mem_gb = caps.get('gb')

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
    """-> ('closed' | 'running' | 'unknown', detail). Asks tools/build/playing.py: exit 1 = game closed, 0 = running or not sure."""
    if not IS_WIN:
        return 'unknown', 'not Windows: the game folder lives on the Windows PC'
    if not os.path.isfile(P['playing_py']):
        return 'unknown', 'missing ' + P['playing_py']
    try:
        r = subprocess.run([sys.executable, '-B', P['playing_py']], cwd=SRC, capture_output=True, timeout=60,
                           creationflags=CREATE_NO_WINDOW)
    except (OSError, subprocess.TimeoutExpired) as e:
        return 'unknown', str(e)
    out = r.stdout.decode('utf-8', 'replace').strip()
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
        e['BSPX_MEM_GB'] = str(ctx.mem_gb)
    if env:
        e.update(env)
    extra = ' '.join('%s=%s' % kv for kv in (env or {}).items())
    ctx.log.say('%s: %s%s%s' % ('DRY-RUN would run' if ctx.dry else 'run', (extra + ' ') if extra else '', show(cmd),
                               ('   (in %s)' % cwd) if cwd else ''))
    if ctx.dry:
        return 0
    kw = {}
    if IS_WIN:
        kw['creationflags'] = CREATE_NO_WINDOW | (IDLE_PRIORITY_CLASS if ctx.priority == 'idle' else NORMAL_PRIORITY_CLASS)
    elif ctx.priority == 'idle':
        kw['preexec_fn'] = lambda: os.nice(19)
    try:
        p = subprocess.Popen(cmd, cwd=cwd, env=e, stdin=subprocess.DEVNULL, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, **kw)
    except OSError as ex:
        ctx.log.say('error: cannot start: %s' % ex)
        return 127
    for raw in iter(p.stdout.readline, b''):
        try:
            line = raw.decode('utf-8')
        except UnicodeDecodeError:
            line = raw.decode('mbcs' if IS_WIN else 'latin-1', 'replace')
        sys.stdout.write(line)
        sys.stdout.flush()
        ctx.log.write(line.rstrip('\r\n'))
    rc = p.wait()
    ctx.log.say('exit %d' % rc)
    return rc


def py(script, *args):
    return [sys.executable, '-B', script, *args]


def ps1(script, *args):
    return [powershell_exe(), '-NoProfile', '-NonInteractive', '-ExecutionPolicy', 'Bypass', '-File', script, *args]


def sh(script, *args):
    b = bash_exe()
    if not b:
        raise Refused('Git Bash not found (set BSPX_BASH to bash.exe)')
    return [b, script, *args]
