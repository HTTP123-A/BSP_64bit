"""bspx - one command for the BSP scripts. The old scripts stay where they are; bspx only calls them.

  bspx [global flags] <command> [arguments]      bspx list      bspx doctor      bspx <command> -h

Global flags (put them before the command's own arguments):
  --threads N                 worker threads for the wrapped tool (capped by --host)
  --priority idle|normal      process priority of the child (idle is forced on win4060)
  --host main|lenovo|a40|big|small|win4060    caps: win4060 <= 6 threads, 8 GB, idle; a40 <= 100 threads
  --mem-gb GB                 memory cap: Windows job object for the whole tree, Linux ulimit -v per process
  --dry-run                   print what would run, start nothing
Every call writes a log into BSP_Source\\logs\\bspx\\. Commands that write into out\\game or assets\\ refuse while the game runs.
"""
import argparse
import glob
import os
import platform
import re
import shlex
import shutil
import subprocess
import sys
import tempfile

from . import core
from .core import P, IS_WIN, Refused, py, ps1, sh, run

VERSION = '0.4.1'
HOSTS = list(core.CAPS)

# ---------------------------------------------------------------- what bspx wraps (for `bspx list` and `bspx doctor`)
# (command, path key or absolute path, one line)
WRAPPED = [
    ('build',           'build_py',        'THE product build: tools/build/product.py = player.py + pack_player.py (--install: bspx install)'),
    ('setup',           'setup_ps1',       'fresh-clone setup and checks (-CheckOnly changes nothing)'),
    ('pack',            'package_py',      'player package out/package/BSP64 (--to, --compare)'),
    ('pack --train',    'pack_py',         'autotrain: package of obj/trains/NAME with the start program of tree X'),
    ('check player',    'playercheck_py',  'autotrain: a player package carries no test hook (exit 1 if one is found)'),
    ('check twice',     'twicecheck_py',   'autotrain: offline register test, no address with two own rows on'),
    ('install',         'install_pkg_sh',  'wrapper: install_pkg.sh FOLDER NAME NOTE = bspx install (lock check, backup, rollback)'),
    ('install',         'save_guard_py',   'versioned copy of saves/profiles, taken before every install'),
    ('install --snapshot', 'snapshot_py',  'snapshot of the game folder + saves (one-step rollback)'),
    ('install --package', 'bsptool_py',    'bsptool: install a packages/*.json mod package (backup, logs, rollback)'),
    ('ini on|off|file', 'apply_off_py',    'switch lines ADDRESS=0/1 into out/game/bin/clean/replace.ini (backup, both logs)'),
    ('progress',        'bsptool_py',      'bsptool progress: % exe functions running as C/C++ (dash page + summary)'),
    ('progress --source', 'translated_py', 'docs/TRANSLATED.md from a fn_tools coverage JSON'),
    ('gate lenovo',     'tour_py',         'autotrain: plain start of a train package on the Lenovo (real window there)'),
    ('gate lenovo',     'battle_py',       'autotrain: short/long/truk/cam/menu/fight/water battles on the Lenovo'),
    ('gate source',     'gate_py',         'BSP_Source gate (runs the game locally: printed only, never started by bspx)'),
    ('farm',            'farm_py',         'one job queue for all simulate hosts: put/wait/status/cancel/fill'),
    ('farm judge',      'farmjudge_sh',    'autocpp: judge candidates on the farm'),
    ('farm run',        'farmrun_sh',      'autocpp: pieces of piece.py on the farm'),
    ('farm part',       'farmpart_py',     'autocpp: what a running farm job has so far'),
    ('model make|install', 'tools_mmod',   'tools_mmod make_<name>.ps1 / install_<name>.ps1 (model builders and installers)'),
    ('model tool',      'mmodtool',        'mmodtool.exe: check, roundtrip, dump, json, zones, copy'),
    ('assets',          'assets_py',       'assets/ <-> out/game hard links: check, place, sync, adopt'),
    ('saves',           'save_guard_py',   'save_guard: take, list, back'),
    ('snapshot',        'snapshot_py',     'snapshot take/back of out/game + saves'),
    ('doctor',          'playing_py',      'game guard: exit 1 = game closed'),
    ('lift image|all|more|fns|missed|list|survey', os.path.join(P['src'], 'tools', 'lifter'), 'tools/lifter: image.py, gen_all.py, gen_more.py, gen_fns.py, find_missed.py, x32lift.py, survey.py'),
    ('run',             os.path.abspath(__file__),          'any command under the bspx caps (--mem-gb job object / ulimit, --priority, log); not guarded'),
]


def path_of(key):
    return P.get(key, key)


# ---------------------------------------------------------------- commands
def c_list(ctx, a):
    w = max(len(c) for c, _, _ in WRAPPED)
    for cmd, key, desc in WRAPPED:
        p = path_of(key)
        mark = 'ok ' if os.path.exists(p) else 'MISSING'
        print('%-*s  %-7s %s' % (w, cmd, mark, desc))
        if a.paths:
            print('%-*s          %s' % (w, '', p))
    print('\nnot wrapped yet: farm replay (stub). Old scripts stay; bspx calls them (install is now Python, --sh = old script).')
    return 0


def c_doctor(ctx, a):
    bad = 0

    def line(ok, text):
        nonlocal bad
        if ok is False:
            bad += 1
        print('  %-5s %s' % ({True: 'OK', False: 'ERROR', None: 'note'}[ok], text))

    print('bspx %s  python %s  %s %s' % (VERSION, platform.python_version(), platform.system(), platform.release()))
    print('== paths')
    line(os.path.isdir(P['src']), 'BSP_Source: %s' % P['src'])
    line(os.path.isdir(P['mod']) if IS_WIN else None, 'MOD: %s%s' % (P['mod'], '' if IS_WIN else ' (set BSPX_MOD on Linux)'))
    line(sys.version_info >= (3, 8), 'python >= 3.8 (%s)' % sys.executable)
    s = core.local_settings()
    line(bool(s) if IS_WIN else None, 'local.json %s (keys: %s)' % ('read' if s else 'missing', ', '.join(sorted(s)) if s else '-'))
    missing = [(c, path_of(k)) for c, k, _ in WRAPPED if not os.path.exists(path_of(k))]
    line(not missing if IS_WIN else None, '%d of %d wrapped scripts found' % (len(WRAPPED) - len(missing), len(WRAPPED)))
    for c, p in missing[:12]:
        print('          missing for %s: %s' % (c, p))
    print('== tools')
    line(core.bash_exe() is not None if IS_WIN else None, 'bash: %s' % core.bash_exe())
    eol = os.path.join(P['src'], 'tools', 'build', 'eolcheck.py')
    if os.path.isfile(eol):   # 17/12: a checkout converted by core.autocrlf=true breaks the build (port.py overlay rules)
        r = subprocess.run(core.py(eol), cwd=P['src'], capture_output=True, text=True, errors='replace', creationflags=core.CREATE_NO_WINDOW if IS_WIN else 0)
        line(r.returncode == 0 if r.returncode in (0, 1) else None, (r.stdout.strip() or r.stderr.strip() or 'eolcheck: no answer').replace('\n', ' | ')[:400])
    line(os.path.isfile(core.powershell_exe()) if IS_WIN else None, 'powershell: %s' % (core.powershell_exe() if IS_WIN else 'not on Linux'))
    g = shutil.which('git')
    line(g is not None, 'git: %s' % g)
    ssh = os.path.join(os.environ.get('SystemRoot', r'C:\Windows'), 'System32', 'OpenSSH', 'ssh.exe') if IS_WIN else shutil.which('ssh')
    line(bool(ssh and os.path.exists(ssh)), 'ssh (farm.py uses the Windows OpenSSH): %s' % ssh)
    try:
        import PyInstaller  # noqa: F401
        line(None, 'PyInstaller present: tools/bspx/make.py can build dist/bspx.exe')
    except ImportError:
        line(None, 'PyInstaller not installed: Windows uses dist/bspx.pyz + bspx.cmd (nothing is downloaded)')
    print('== hosts (caps only; addresses stay in the private config)')
    have = {}
    try:
        import json
        with open(P['farm_hosts'], encoding='utf-8') as h:
            have = json.load(h)
        line(True, 'private farm host config readable (%d hosts)' % len(have))
    except (OSError, ValueError):
        line(None, 'private farm host config not readable here (%s)' % P['farm_hosts'])
    for h in HOSTS:
        c = core.host_caps(h)
        print('          %-8s %-7s threads<=%-5s mem<=%-5s prio=%-6s %s%s' % (
            h, c['os'], c['threads'] or '-', ('%s GB' % c['gb']) if c['gb'] else '-', c.get('priority') or 'any', c['note'],
            '' if h in have or h in ('main', 'lenovo') else '  [not in farm config]'))
    print('== game guard')
    st, detail = core.game_state()
    line(None if st != 'unknown' else (None if not IS_WIN else False), 'game %s%s' % (st, (': ' + detail.splitlines()[0][:120]) if detail and st != 'closed' else ''))
    print('== logs')
    line(ctx.log.path is not None, 'log: %s' % ctx.log.path)
    if a.net:
        print('== network (--net)')
        for h in ('big', 'small', 'a40', 'win4060'):
            alias = have.get(h, {}).get('ssh') if h != 'big' else None
            if not alias or not ssh:
                line(None, '%s: no ssh alias in the private config (big is reached by farm.py itself)' % h)
                continue
            if ctx.dry:
                line(None, '%s: DRY-RUN would try a 10 s BatchMode ssh' % h)
                continue
            r = subprocess.run([ssh, '-o', 'BatchMode=yes', '-o', 'ConnectTimeout=10', alias, 'echo ok'], capture_output=True,
                               stdin=subprocess.DEVNULL, creationflags=core.CREATE_NO_WINDOW if IS_WIN else 0)
            line(r.returncode == 0, '%s: ssh %s' % (h, 'reachable' if r.returncode == 0 else 'not reachable'))
    print('\n%s' % ('all checks passed' if not bad else '%d problem(s)' % bad))
    return 1 if bad else 0


def c_build(ctx, a):
    """tools/build/product.py: player.py (all build steps) -> pack_player.py; with --install also bspx install (guarded there)"""
    default = core.local_settings().get('jobs', 6)
    cmd = py(P['build_py'], '--jobs', str(ctx.threads_or(default)), *a.rest)
    return run(ctx, cmd, cwd=P['src'], what='build', writes_game='--install' in a.rest)


def c_setup(ctx, a):
    if not IS_WIN:
        raise Refused('setup is Windows only')
    if a.check:   # tools check of the machine (setup.ps1 changes nothing with -CheckOnly)
        return run(ctx, ps1(P['setup_ps1']) + ['-Mode', 'Builder', '-CheckOnly'], cwd=P['src'], what='setup check')
    cmd = ps1(P['build_game_ps1'])   # 16/12: setup.ps1 became the tool installer; the old build + game data script is build_game.ps1
    if ctx.threads is not None:
        cmd += ['-Jobs', str(ctx.threads)]
    return run(ctx, cmd + a.rest, cwd=P['src'], what='setup', writes_game=True)


def c_pack(ctx, a):
    if a.player:   # coordinator 16/12: player packages come from player.py (tools/build/pack_player.py LABEL); switches = config/game/replace.ini (tracked)
        if a.ini:
            raise Refused('pack --player: --ini is gone, the switches are config/game/replace.ini')
        return run(ctx, py(P['pack_player_py'], a.player, *a.rest), cwd=P['src'], what='pack --player')
    if a.train:
        if len(a.train) != 2:
            raise Refused('pack --train NAME LABEL')
        return run(ctx, py(P['pack_py'], *a.train), cwd=P['autotrain'], what='pack --train')
    cmd = py(P['package_py'])
    if a.to:
        cmd += ['--to', a.to]
    if a.compare:
        cmd += ['--compare', a.compare]
    return run(ctx, cmd + a.rest, cwd=P['src'], what='pack', writes_game=True)   # package.py runs assets.py check and may copy --to anywhere


def c_check(ctx, a):
    if a.kind == 'player':
        return run(ctx, py(P['playercheck_py'], *a.args), cwd=P['autotrain'], what='check player')
    return run(ctx, py(P['twicecheck_py'], *a.args), cwd=P['autotrain'], what='check twice')


def c_install(ctx, a):
    if not IS_WIN:
        raise Refused('install is Windows only (the game folder is on the Windows PC); nothing changed')
    if a.sh:   # 17/12 lane D: install_pkg.sh is now a 3-line wrapper of bspx install, the old scripts are in MOD\\_retired
        raise Refused('install --sh is gone: install_pkg.sh now runs bspx install itself (old scripts: MOD\\_retired\\install_scripts_20261217)')
    if a.package:
        cmd = py(P['bsptool_py'], 'install', a.package, *a.args)
        return run(ctx, cmd, cwd=P['bsptool'], what='bsptool install', writes_game=True)
    if len(a.args) != 3:
        raise Refused('install FOLDER NAME "NOTE"   (FOLDER = a BSP64 package folder)   or   install --package NAME')
    folder, name, note = a.args
    if not (os.path.isfile(os.path.join(folder, 'Battlestations Pacific x64.exe')) and os.path.isfile(os.path.join(folder, 'bin', 'clean', 'replace.ini'))):
        raise Refused('%s is not a BSP64 package (no root exe or bin\\clean\\replace.ini; old and g6 layouts both fine)' % folder)
    scratch = a.game and os.path.normcase(os.path.abspath(a.game)) != os.path.normcase(os.path.abspath(P['game']))
    tag = re.sub(r'[^A-Za-z0-9_.-]', '_', name)
    if not scratch:
        core.guard(ctx, 'install')                       # the real saves; a scratch game gets its own copy of user\ from install.py
        if core.has_mod():
            rc = run(ctx, py(P['save_guard_py'], 'take', 'pre_install_' + tag), cwd=P['bsptool'], what='save_guard take')
            if rc:
                return rc
        else:                                            # a fresh PC: no MOD\save_guard; install.py copies user\ into its backup and never writes it
            ctx.log.say('not the owner\'s main game (or no MOD folder): save_guard skipped; install copies user\\ into its backup beside the game and never writes it')
        if a.snapshot and core.has_mod():
            rc = run(ctx, py(P['snapshot_py'], 'take', 'pre_' + tag, '--game', P['game']), cwd=P['bsptool'], what='snapshot take')
            if rc:
                return rc
    from . import install
    return install.install(ctx, folder, name, note, game=a.game)


ADDR = re.compile(r'^[0-9A-Fa-f]{8}$')


def c_ini(ctx, a):
    if a.mode == 'show':
        try:
            data = open(P['replace_ini'], 'rb').read().decode('latin-1')
        except OSError as e:
            raise Refused('cannot read %s: %s' % (P['replace_ini'], e))
        val = {}
        for l in data.splitlines():
            m = re.match(r'^\s*([0-9A-Fa-f]{8})\s*=\s*([01])', l)
            if m:
                val[m.group(1).upper()] = m.group(2)
        if not a.items:
            on = sum(1 for v in val.values() if v == '1')
            print('%s: %d address lines, %d on, %d off' % (P['replace_ini'], len(val), on, len(val) - on))
        for x in a.items:
            print('%s=%s' % (x.upper(), val.get(x.upper(), '(no line)')))
        return 0
    if not IS_WIN:
        raise Refused('ini %s is Windows only (writes out\\game\\bin\\clean\\replace.ini); nothing changed' % a.mode)
    note = a.note or 'bspx ini %s' % a.mode
    if a.mode == 'file':
        if len(a.items) != 1:
            raise Refused('ini file FILE --note "..."')
        return run(ctx, py(P['apply_off_py'], a.items[0], note), cwd=P['src'], what='ini file', writes_game=True)
    bad = [x for x in a.items if not ADDR.match(x)]
    if bad or not a.items:
        raise Refused('ini %s needs 8-digit hex addresses, got: %s' % (a.mode, ' '.join(bad) or 'nothing'))
    core.guard(ctx, 'ini ' + a.mode)
    v = '1' if a.mode == 'on' else '0'
    tmp = os.path.join(tempfile.gettempdir(), 'bspx_ini_%s_%d.txt' % (a.mode, os.getpid()))   # kept out of the repository
    body = ''.join('%s=%s\n' % (x.upper(), v) for x in a.items)
    if ctx.dry:
        ctx.log.say('DRY-RUN would write %s:\n%s' % (tmp, body.rstrip()))
    else:
        ctx.log.write('switch lines:\n' + body)
        with open(tmp, 'w', encoding='ascii', newline='\n') as h:
            h.write(body)
    return run(ctx, py(P['apply_off_py'], tmp, note), cwd=P['src'], what='ini ' + a.mode, writes_game=True)


def c_progress(ctx, a):
    if a.source:
        return run(ctx, py(P['translated_py'], a.source), cwd=P['src'], what='progress --source')
    return run(ctx, py(P['bsptool_py'], 'progress', *a.rest), cwd=P['bsptool'], what='progress')


START = 'w:4 front until:XUserGetSigninState:90 w:4 key:13 w:7'.split()
MENU_IN = ('key:13 w:3 key:13 w:5 key:13 w:5 key:13 w:5 key:13 w:5 key:13 w:5 key:13 w:30 shot:loaded w:10 key:13 w:5').split()
LEAVE = 'altf4 w:3 key:37 key:13 w:14'.split()
BATTLES = ('short', 'long', 'truk', 'cam', 'menu', 'fight', 'water')


def c_gate(ctx, a):
    if a.where in ('main', 'local', 'source'):
        cmd = py(P['gate_py'], *a.args)
        print('bspx never runs the game on this PC. The BSP_Source gate, for a test machine only:')
        print('  ' + core.show(cmd) + '   (in %s)' % P['src'])
        print('Use: bspx gate lenovo SCENARIO TRAIN [N] [--go]')
        ctx.log.write('gate %s printed only' % a.where)
        return 2 if a.where != 'source' else 0
    if len(a.args) < 2:
        raise Refused('gate lenovo SCENARIO TRAIN [N]   scenarios: plain %s' % ' '.join(BATTLES))
    scen, train = a.args[0], a.args[1]
    n = a.args[2] if len(a.args) > 2 else '1'
    if scen == 'plain':
        cmd = py(P['tour_py'], train, '%s_plain' % train, '--copy', 'box=0;msaa=1', *START, *MENU_IN, 'shot:in', 'w:20', *LEAVE)
        env = {'TOUR_ON': 'Lap'}
    elif scen in BATTLES:
        cmd = py(P['battle_py'], train, scen, n)
        env = {}
    else:
        raise Refused('unknown scenario %s; known: plain %s' % (scen, ' '.join(BATTLES)))
    if not a.go:
        print('Lenovo runner command (runs from this PC, the game starts on the Lenovo only):')
        print('  cd "%s"' % P['autotrain'])
        print('  ' + ' '.join('%s=%s' % kv for kv in env.items()) + (' ' if env else '') + ' '.join(shlex.quote(c.replace('\\', '/')) for c in cmd))
        print('Add --go to dispatch it through bspx (log in logs\\bspx).')
        ctx.log.write('gate lenovo printed: %s' % core.show(cmd))
        return 0
    return run(ctx, cmd, cwd=P['autotrain'], env=env, what='gate lenovo %s' % scen)


def farm_caps():
    """per-host caps of the private farm hosts.json (numbers only) against the hard limits of step10_fast.md -> (rows, bad)"""
    import json
    try:
        with open(P['farm_hosts'], encoding='utf-8') as h:
            cfg = json.load(h)
    except (OSError, ValueError):
        return [], ['farm hosts.json not readable here: %s' % P['farm_hosts']]
    rows, bad = [], []
    for name, c in cfg.items():
        hard = core.HARD.get(name, {})
        rows.append((name, c.get('os', '?'), c.get('threads'), c.get('gb'), hard))
        if 'threads' in hard and (c.get('threads') or 0) > hard['threads']:
            bad.append('%s: hosts.json threads %s > hard cap %d' % (name, c.get('threads'), hard['threads']))
        if 'gb' in hard and (c.get('gb') or 0) > hard['gb']:
            bad.append('%s: hosts.json gb %s > hard cap %d' % (name, c.get('gb'), hard['gb']))
    return rows, bad


def c_farm(ctx, a):
    if a.action == 'replay':
        print('farm replay: stub. No replay runner exists yet in MOD\\tools\\farm or the agents (see bspx_status.txt).')
        return 2
    if a.action == 'caps':
        if not os.path.isfile(P['farm_hosts']):    # a host without the private farm config: only the built-in hard caps apply, nothing is over them
            print('no farm hosts.json on this machine (%s): only the built-in hard caps apply' % P['farm_hosts'])
            for name, hard in core.HARD.items():
                print('%-8s hard: %s' % (name, ', '.join('%s<=%s' % kv for kv in hard.items())))
            return 0
        rows, bad = farm_caps()
        for name, os_, th, gb, hard in rows:
            print('%-8s %-7s threads %-4s gb %-4s hard: %s' % (name, os_, th, gb, ', '.join('%s<=%s' % kv for kv in hard.items()) or '-'))
        for b in bad:
            print('OVER CAP: ' + b)
        return 1 if bad else 0
    rest = list(a.rest)
    if a.action == 'put':
        if ctx.host != 'main' and '--on' not in rest:
            rest += ['--on', ctx.host]
        on = rest[rest.index('--on') + 1].split(',') if '--on' in rest and rest.index('--on') + 1 < len(rest) else []
        cores = int(rest[rest.index('--cores') + 1]) if '--cores' in rest and rest.index('--cores') + 1 < len(rest) else 1
        for h in on:
            cap = core.HARD.get(h, {}).get('threads')
            if cap and cores > cap:
                raise Refused('farm put: --cores %d is above the cap of %s (%d threads)' % (cores, h, cap))
        _, bad = farm_caps()
        if bad and not ctx.dry:
            raise Refused('farm put refused: the farm hosts.json is over the hard caps: ' + '; '.join(bad))
    if not IS_WIN:
        if a.action in ('judge', 'run'):
            return run(ctx, sh(P['farmjudge_sh' if a.action == 'judge' else 'farmrun_sh'], *a.rest), cwd=P['autocpp'], what='farm ' + a.action)
        if a.action == 'part':
            return run(ctx, py(P['farmpart_py'], *a.rest), cwd=P['autocpp'], what='farm part')
        from . import farmlinux
        farm_py, local = farmlinux.find_farm(P['farm_dir'])
        if not farm_py:
            raise Refused('farm: no farm.py found (set BSPX_FARM_DIR, or put MOD/tools/farm under BSPX_MOD)')
        ctx.log.write('farm on Linux: %s, %s' % (farm_py, 'local queue (this host runs farmd)' if local else 'plain ssh to the queue host'))
        me = [sys.executable, '-B', os.path.abspath(sys.argv[0]) if sys.argv[0].endswith('.pyz') else os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), 'bspx.py')]
        return run(ctx, me + ['_farm_shim', farm_py, '1' if local else '0', a.action, *rest], cwd=os.path.dirname(farm_py), what='farm ' + a.action)
    if a.action in ('judge', 'run'):
        return run(ctx, sh(P['farmjudge_sh' if a.action == 'judge' else 'farmrun_sh'], *a.rest), cwd=P['autocpp'], what='farm ' + a.action)
    if a.action == 'part':
        return run(ctx, py(P['farmpart_py'], *a.rest), cwd=P['autocpp'], what='farm part')
    return run(ctx, py(P['farm_py'], a.action, *rest), cwd=P['farm_dir'], what='farm ' + a.action)


def c_model(ctx, a):
    tm = P['tools_mmod']
    if a.action == 'list':
        for kind in ('make', 'install'):
            names = sorted(os.path.basename(f)[len(kind) + 1:-4] for f in glob.glob(os.path.join(tm, kind + '_*.ps1')))
            print('%s (%d): %s' % (kind, len(names), ' '.join(names)))
        return 0
    if a.action == 'tool':
        return run(ctx, [P['mmodtool'], *a.rest], cwd=tm, what='mmodtool')
    if not IS_WIN:
        raise Refused('model make/install are Windows PowerShell scripts')
    if not a.rest:
        raise Refused('model %s NAME [script arguments]' % a.action)
    name, rest = a.rest[0], a.rest[1:]
    script = os.path.join(tm, '%s_%s.ps1' % (a.action, name))
    if not os.path.isfile(script):
        raise Refused('no such script: %s (bspx model list)' % script)
    # make_ scripts of tools_mmod may write into the game too (CONTEXT\TOOLS.md): both are guarded
    return run(ctx, ps1(script, *rest), cwd=tm, what='model %s %s' % (a.action, name), writes_game=True)


def c_assets(ctx, a):
    if not IS_WIN and a.action != 'check':
        raise Refused('assets %s is Windows only (writes out\\game / assets\\); nothing changed' % a.action)
    return run(ctx, py(P['assets_py'], a.action, *a.rest), cwd=P['src'], what='assets ' + a.action, writes_game=a.action != 'check')


def c_saves(ctx, a):
    if not IS_WIN:
        raise Refused('saves are Windows only (the saves live on the Windows PC)')
    return run(ctx, py(P['save_guard_py'], a.action, *a.rest), cwd=P['bsptool'], what='saves ' + a.action, writes_game=a.action == 'back')


def c_snapshot(ctx, a):
    if not IS_WIN:
        raise Refused('snapshot is Windows only (out\\game lives on the Windows PC)')
    return run(ctx, py(P['snapshot_py'], a.action, *a.rest, '--game', P['game']), cwd=P['bsptool'], what='snapshot ' + a.action,
               writes_game=a.action == 'back')


LIFT = {   # action: (script under tools/lifter, fixed arguments, one line)
    'image':  ('patches/image.py', [], 'out/bsp_guest.exe = bsp_hybrid.exe + the run-time patches (--check: exit 1 when stale)'),
    'all':    ('gen_all.py', ['out/gen'], 'translate the WHOLE exe into out/gen as the build does (X32LIFT_BF7420=ftol2; ~1 min; NP = --threads)'),
    'more':   ('gen_more.py', [], 'functions of extra_vas.txt + what they call -> out/gen/g_900.cpp (seconds)'),
    'fns':    ('gen_fns.py', [], 'translate single functions again: VA ... | --with MNEMONIC ...'),
    'missed': ('find_missed.py', [], 'function pointers no translated function covers ([add]: append to extra_vas.txt)'),
    'list':   ('x32lift.py', [], 'LIST OUT_DIR PREFIX: translate the VAs of a list into OUT_DIR'),
    'survey': ('survey.py', [], 'try to translate every function, count why it fails (read only)'),
}


def c_lift(ctx, a):
    """the lifter of BSP_Source (tools/lifter): build.py runs image -> all -> more by itself; these are the same steps by hand."""
    if a.action == 'help' or not a.action:
        for k, (f, fixed, d) in LIFT.items():
            print('  lift %-7s %-22s %s' % (k, f, d))
        return 0
    f, fixed, _ = LIFT[a.action]
    script = os.path.join(P['src'], 'tools', 'lifter', *f.split('/'))
    if not os.path.isfile(script):
        raise Refused('lift %s: missing %s' % (a.action, script))
    env = {'NP': str(ctx.threads_or(core.local_settings().get('jobs', 6)))}
    if a.action == 'all':   # as the build (tools/build/core_c.py gen()): BF7420 as ftol2; without it gen_all writes other files than the build's
        env['X32LIFT_BF7420'] = os.environ.get('X32LIFT_BF7420') or 'ftol2'
    cwd = os.path.join(P['src'], 'tools', 'lifter') if a.action == 'survey' else P['src']   # survey imports its neighbours by plain name
    return run(ctx, py(script, *fixed, *a.rest), cwd=cwd, env=env, what='lift ' + a.action)   # writes obj/ and out/gen only, never the game


def c_run(ctx, a):
    """any command under the caps: --mem-gb (job object / ulimit), --priority, hidden window, the log. Not guarded."""
    if not a.rest:
        raise Refused('run -- COMMAND [ARGS]')
    return run(ctx, a.rest, what='run')


# ---------------------------------------------------------------- read-only tools (Windows and Linux)
TOOL_READ = ('list', 'status', 'verify', 'classdb', 'backup', 'progress', 'dash', 'hosts')   # bsptool subcommands that never write the game


def c_tool(ctx, a, first=None):
    """bsptool passthrough for its read-only subcommands (classdb, backup report, verify, ...); installs go through bspx install."""
    args = ([first] if first else []) + list(a.rest)
    if not args:
        raise Refused('tool SUBCOMMAND [ARGS]   read-only bsptool subcommands: ' + ' '.join(TOOL_READ))
    if args[0] not in TOOL_READ:
        raise Refused('tool %s: not a read-only bsptool subcommand (%s); installs: bspx install' % (args[0], ' '.join(TOOL_READ)))
    if args[:2] == ['hosts', 'sync'] and any(x.startswith('--a') for x in args[2:]):   # --apply and its abbreviations
        raise Refused('tool hosts sync --apply installs on the test laptop: run bsptool itself for that (bspx tool is read only)')
    if args[:2] == ['classdb', 'check'] and not IS_WIN and not any(x.split('=')[0] in ('--dir', '--game', '-h', '--help') for x in args):
        raise Refused('classdb check on Linux needs --dir DATATABLES (the game folder is on the Windows PC)')
    if args[:2] == ['backup', 'report'] and not IS_WIN and not any(x.split('=')[0] in ('--root', '-h', '--help') for x in args):
        raise Refused('backup report on Linux needs --root FOLDER (the game folder is on the Windows PC)')
    if not os.path.isfile(P['bsptool_py']):
        raise Refused('no bsptool here: %s (set BSPX_MOD)' % P['bsptool_py'])
    env = {'BSP_MOD': P['mod']}
    return run(ctx, py(P['bsptool_py'], *args), env=env, what='bsptool ' + ' '.join(args[:2]))   # caller's folder: relative paths stay the caller's


def c_classdb(ctx, a):
    return c_tool(ctx, a, 'classdb')


def c_backup(ctx, a):
    return c_tool(ctx, a, 'backup')


def c_status(ctx, a):
    from . import info
    return info.status(ctx, a)


def c_package(ctx, a):
    from . import info
    return info.package_verify(ctx, a)


FAULTSIM_WIN = ('ingest', 'repro', 'gate')     # they send to the Linux hosts through Git Bash + ub.sh: Windows side only


def c_faultsim(ctx, a):
    """tools/faultsim: list (anywhere), ingest|repro|gate (Windows side; they dispatch to the Linux hosts), fastlist (on the Linux sim host)."""
    fs = os.path.join(P['src'], 'tools', 'faultsim')
    if a.action in FAULTSIM_WIN and not IS_WIN:
        raise Refused('faultsim %s runs from the Windows PC (it sends to the Linux hosts itself); here: list, fastlist' % a.action)
    if a.action == 'fastlist':
        if IS_WIN:
            raise Refused('faultsim fastlist runs on the Linux sim host (in its agents/faultsim folder); from Windows use faultsim gate')
        d = os.environ.get('BSPX_FAULTSIM') or os.path.expanduser('~/bsp_ci/agents/faultsim')
        script = os.path.join(d, 'fastlist.py')
        if not os.path.isfile(script):
            script = os.path.join(fs, 'gate', 'fastlist.py')
        if not os.path.isfile(script):
            raise Refused('no fastlist.py (set BSPX_FAULTSIM)')
        return run(ctx, py(script, *a.rest), cwd=os.path.dirname(script), what="faultsim fastlist")
    if a.action == 'gate':
        gate = os.path.join(fs, 'gate', 'gate.py')
        if not os.path.isfile(gate):
            raise Refused('no %s' % gate)
        return run(ctx, py(gate, *a.rest), cwd=P['src'], what='faultsim gate')
    script = os.path.join(fs, 'faultsim.py')
    if not os.path.isfile(script):
        raise Refused('no %s' % script)
    return run(ctx, py(script, a.action, *a.rest), what='faultsim ' + a.action)   # caller's folder: relative DIR stays the caller's


# ---------------------------------------------------------------- parser
def parser():
    g = argparse.ArgumentParser(add_help=False)
    g.add_argument('--threads', type=int, default=argparse.SUPPRESS, metavar='N', help='worker threads (capped by --host)')
    g.add_argument('--priority', choices=('idle', 'normal'), default=argparse.SUPPRESS, help='child priority')
    g.add_argument('--host', choices=HOSTS, default=argparse.SUPPRESS, help='target host, sets the caps')
    g.add_argument('--mem-gb', type=float, default=argparse.SUPPRESS, metavar='GB',
                   help='memory cap of the child: Windows job object (whole tree), Linux ulimit -v (each process); capped by --host')
    g.add_argument('--dry-run', action='store_true', default=argparse.SUPPRESS, help='print what would run, start nothing')

    p = argparse.ArgumentParser(prog='bspx', description=__doc__.split('\n')[0], parents=[g],
                                formatter_class=argparse.RawDescriptionHelpFormatter,
                                epilog='Global flags go before the command\'s own arguments. bspx list shows every wrapped script.')
    p.add_argument('--version', action='version', version='bspx ' + VERSION)
    sub = p.add_subparsers(dest='command', metavar='command')

    def add(name, fn, help, **kw):
        s = sub.add_parser(name, parents=[g], help=help, description=help, **kw)
        s.set_defaults(fn=fn)
        return s

    s = add('list', c_list, 'every wrapped script with a one-line description')
    s.add_argument('--paths', action='store_true', help='also print the full path of each script')
    s = add('doctor', c_doctor, 'check this machine: python, paths, tools, host caps, game state, logs (read only)')
    s.add_argument('--net', action='store_true', help='also try a 10 s ssh to the farm hosts named in the private config')
    add('status', c_status, 'one screen: version, paths, git head, installed build, game state, last install (read only; Windows and Linux)')
    s = add('package', c_package, 'package verify FOLDER [--against DIR] [--bytes]: read-only check of a BSP64 package (Windows and Linux)')
    s.add_argument('action', choices=('verify',))
    s.add_argument('folder')
    s.add_argument('--against', metavar='DIR', help='count add / replace / same against this folder (e.g. out/game)')
    s.add_argument('--bytes', action='store_true', help='with --against: compare md5, not only sizes')
    s = add('tool', c_tool, 'read-only bsptool subcommands: ' + ' '.join(TOOL_READ))
    s.add_argument('rest', nargs=argparse.REMAINDER)
    s = add('classdb', c_classdb, 'bsptool classdb check|test|... (Linux: check needs --dir DATATABLES)')
    s.add_argument('rest', nargs=argparse.REMAINDER)
    s = add('backup', c_backup, 'bsptool backup report (read only; Linux: needs --root)')
    s.add_argument('rest', nargs=argparse.REMAINDER)
    s = add('faultsim', c_faultsim, 'tools/faultsim: list DIR (anywhere) | ingest|repro|gate (Windows side) | fastlist BUILD [PREV] (Linux sim host)')
    s.add_argument('action', choices=('list', 'ingest', 'repro', 'gate', 'fastlist'))
    s.add_argument('rest', nargs=argparse.REMAINDER)
    s = add('build', c_build, 'THE product build (tools/build/product.py: player.py + pack_player.py); --threads = compiler jobs; '
                              'args: [--label L] [--experiment] [--install [--game DIR]] [--no-pack]')
    s.add_argument('rest', nargs=argparse.REMAINDER)
    s = add('setup', c_setup, 'tools/setup/setup.ps1 (--check: checks only, changes nothing)')
    s.add_argument('--check', action='store_true')
    s.add_argument('rest', nargs=argparse.REMAINDER)
    s = add('pack', c_pack, 'player package (tools/package.py) or, with --train NAME LABEL, the autotrain package')
    s.add_argument('--to')
    s.add_argument('--compare')
    s.add_argument('--train', nargs='+', metavar='NAME LABEL')
    s.add_argument('--player', metavar='LABEL', help='package of out/player/freeze (player.py); switches = config/game/replace.ini')
    s.add_argument('--ini', help='gone (refused): switches are config/game/replace.ini')
    s.add_argument('rest', nargs=argparse.REMAINDER)
    s = add('check', c_check, 'autotrain checks: player TRAIN [log] | twice INI')
    s.add_argument('kind', choices=('player', 'twice'))
    s.add_argument('args', nargs='+')
    s = add('install', c_install, 'install FOLDER NAME "NOTE" (save_guard, lock check, backup, copy, byte compare, rollback) or --package NAME (bsptool)')
    s.add_argument('--snapshot', action='store_true', help='also snapshot.py take of out/game first')
    s.add_argument('--package', metavar='NAME', help='bsptool package (packages/NAME.json) instead of a BSP64 folder')
    s.add_argument('--game', metavar='DIR', help='install into this folder (a scratch copy for tests); side files go to DIR_bspx_side')
    s.add_argument('--sh', action='store_true', help=argparse.SUPPRESS)   # gone 17/12: refused with a message
    s.add_argument('args', nargs=argparse.REMAINDER, help='FOLDER NAME NOTE, or the bsptool arguments after --package NAME')
    s = add('ini', c_ini, 'ini on|off ADDR... | file FILE | show [ADDR...] on out/game/bin/clean/replace.ini')
    s.add_argument('mode', choices=('on', 'off', 'file', 'show'))
    s.add_argument('items', nargs='*')
    s.add_argument('--note', help='text for the install logs')
    s = add('progress', c_progress, 'bsptool progress (or --source COVERAGE.json: docs/TRANSLATED.md)')
    s.add_argument('--source', metavar='COVERAGE.json')
    s.add_argument('rest', nargs=argparse.REMAINDER)
    s = add('gate', c_gate, 'gate lenovo SCENARIO TRAIN [N] [--go]: prints (or with --go dispatches) the Lenovo runner; never runs the game here')
    s.add_argument('where', choices=('lenovo', 'main', 'local', 'source'))
    s.add_argument('args', nargs='*')
    s.add_argument('--go', action='store_true', help='dispatch the Lenovo runner instead of printing it')
    s = add('farm', c_farm, 'farm status|put|wait|cancel|fill|front (farm.py; Linux: plain ssh), caps, judge|run|part (autocpp), replay (stub)')
    s.add_argument('action', choices=('status', 'put', 'wait', 'cancel', 'fill', 'front', 'caps', 'judge', 'run', 'part', 'replay'))
    s.add_argument('rest', nargs=argparse.REMAINDER)
    s = add('model', c_model, 'model list | make NAME | install NAME | tool ARGS (tools_mmod, mmodtool)')
    s.add_argument('action', choices=('list', 'make', 'install', 'tool'))
    s.add_argument('rest', nargs=argparse.REMAINDER)
    s = add('assets', c_assets, 'assets check|place|sync|adopt|scan (tools/build/assets.py)')
    s.add_argument('action', choices=('check', 'place', 'sync', 'adopt', 'scan'))
    s.add_argument('rest', nargs=argparse.REMAINDER)
    s = add('saves', c_saves, 'saves take [TAG] | list | back FOLDER (save_guard.py)')
    s.add_argument('action', choices=('take', 'list', 'back'))
    s.add_argument('rest', nargs=argparse.REMAINDER)
    s = add('snapshot', c_snapshot, 'snapshot take TAG | back FOLDER of out/game (snapshot.py)')
    s.add_argument('action', choices=('take', 'back'))
    s.add_argument('rest', nargs=argparse.REMAINDER)
    s = add('run', c_run, 'run -- COMMAND ...: any command under --mem-gb / --priority / --threads (BSPX_THREADS) with a log; not guarded')
    s.add_argument('rest', nargs=argparse.REMAINDER)
    s = add('lift', c_lift, 'the lifter (tools/lifter): image | all | more | fns VA.. | missed [add] | list LIST OUT PREFIX | survey | help')
    s.add_argument('action', nargs='?', choices=('help',) + tuple(LIFT), default='help')
    s.add_argument('rest', nargs=argparse.REMAINDER)
    return p


def main(argv=None):
    argv = sys.argv[1:] if argv is None else argv
    if argv[:1] == ['_farm_shim']:                 # child of `bspx farm` on Linux (see farmlinux.py)
        from . import farmlinux
        return farmlinux.shim(argv[1:])
    try:
        sys.stdout.reconfigure(encoding='utf-8', errors='replace')
        sys.stderr.reconfigure(encoding='utf-8', errors='replace')
    except AttributeError:
        pass
    p = parser()
    a = p.parse_args(argv)
    if not getattr(a, 'command', None):
        p.print_help()
        return 0
    for k, v in (('threads', None), ('priority', None), ('host', None), ('mem_gb', None), ('dry_run', False)):
        if not hasattr(a, k):
            setattr(a, k, v)
    for k in ('rest',):
        if hasattr(a, k) and a.rest and a.rest[0] == '--':
            a.rest = a.rest[1:]
    log = core.Log(a.command)
    log.write('bspx %s  argv=%r  host=%s threads=%s priority=%s dry=%s' % (VERSION, argv,
                                                                           a.host, a.threads, a.priority, a.dry_run))
    ctx = core.Ctx(a, log)
    try:
        rc = a.fn(ctx, a)
    except Refused as e:
        log.say(str(e))
        rc = 3
    except KeyboardInterrupt:
        log.say('stopped by the user')
        rc = 130
    finally:
        log.close()
    return rc


if __name__ == '__main__':
    sys.exit(main())
