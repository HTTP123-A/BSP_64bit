"""Local setup for U4."""
import os, shutil
import judge_host

def find_bash():
    if os.name != 'nt': return shutil.which('bash')
    dirs = [d for d in os.environ.get('PATH', '').split(os.pathsep) if d]
    for root in (os.environ.get('ProgramFiles', r'C:\Program Files'),
                 os.environ.get('ProgramFiles(x86)', r'C:\Program Files (x86)'),
                 os.path.join(os.environ.get('LOCALAPPDATA', ''), 'Programs')):
        dirs.extend(os.path.join(root, 'Git', sub) for sub in ('usr/bin', 'bin'))
    for d in dirs:
        p = os.path.realpath(os.path.join(d.strip('"'), 'bash.exe'))
        if not p.lower().endswith(r'\system32\bash.exe') and os.path.isfile(p): return p

def clean_env(env):
    env.pop('BSP_SRC', None); return env   # 25.12: U1p of the gate process sets it to the judge's folder; port.py then found no source at all, gen.tgz was empty and U4 failed as "build" without having judged anything

def selftest():
    assert 'BSP_SRC' not in clean_env({'BSP_SRC': 'planted', 'PATH': 'x'}), 'planted: BSP_SRC of the gate process reached linux_sim.sh'
    print('gate_linux ok: 1 plant caught'); return 0

def run(tree, sh):
    bash = find_bash()
    if not bash: return 2, 'bash not found'
    lx = os.path.abspath(os.path.join(tree, 'src/x64/clean/linux/linux_sim.sh'))
    if not os.path.isfile(lx): return 2, 'missing linux_sim.sh'
    game = os.path.join(tree, 'out/game')
    if not os.path.isdir(game):
        try: r = sh(['git', '-C', tree, 'rev-parse', '--path-format=absolute', '--git-common-dir'])
        except OSError as e: return 2, str(e)
        if r.returncode: return 2, 'cannot locate main checkout'
        game = os.path.join(os.path.dirname(r.stdout.strip()), 'out/game').replace('\\', '/')
    if not os.path.isfile(os.path.join(game, 'scripts/datatables/autoload/vehicleclasses.lua')):
        return 2, 'no game data in ' + game
    env = dict(os.environ, GAME=os.path.abspath(game).replace('\\', '/'), LH_HOST=os.environ.get('LH_HOST') or 'judge', LH_J=os.environ.get('LH_J') or str(min(14, judge_host.threads())),
               LH_EXTRA=os.environ.get('LH_EXTRA') or 'player')   # 25.12: the judge machine, not the owner's play machine; every source of the player: the short list of linux_sim.sh no longer links (37 functions missing since B20.12)
    clean_env(env)
    bindir = os.path.dirname(bash)
    usr = os.path.join(os.path.dirname(bindir), 'usr', 'bin')
    env['PATH'] = os.pathsep.join([bindir, usr, env.get('PATH', '')])
    try: r = sh([bash, lx, 'gate'], cwd=tree, env=env)
    except OSError as e: return 2, 'bash not runnable: %s' % e
    last = (r.stdout.strip() or r.stderr.strip() or 'exit %s' % r.returncode).splitlines()[-1][:200]
    if r.returncode not in (0, 1): last = next((l for l in reversed(r.stdout.splitlines()) if 'INFRA' in l and 'no verdict' not in l), last)[:200]   # the reason, not the closing line
    return (r.returncode if r.returncode in (0, 1) else 2), last
