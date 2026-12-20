"""Local setup for U4."""
import os, shutil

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
    env = dict(os.environ, GAME=os.path.abspath(game).replace('\\', '/'))
    bindir = os.path.dirname(bash)
    usr = os.path.join(os.path.dirname(bindir), 'usr', 'bin')
    env['PATH'] = os.pathsep.join([bindir, usr, env.get('PATH', '')])
    try: r = sh([bash, lx, 'gate'], cwd=tree, env=env)
    except OSError as e: return 2, 'bash not runnable: %s' % e
    last = (r.stdout.strip() or r.stderr.strip() or 'exit %s' % r.returncode).splitlines()[-1][:200]
    return (r.returncode if r.returncode in (0, 1) else 2), last
