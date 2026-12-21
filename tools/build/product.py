# product.py - THE product build of BSP_Source, the one path for lane B and for a fresh PC (tools/setup/build_game.ps1, bspx build):
#   player.py (all build steps)  ->  pack_player.py LABEL  ->  [--install] bspx install into the game folder.
#   python -B tools/build/product.py [--jobs N] [--experiment] [--label LABEL] [--gen] [--compare] [--install [--game DIR]] [--no-pack]
# --label   package name (default local_<git short hash>), written to bin\build.txt; package in out/package/LABEL/BSP64 (+ SHA256.txt)
# --gen     also the gen step of player.py (it COMMITS generated files: for lane B only, never on a player's PC)
# --compare also player.py compare (needs the reference freeze of the owner's PC)
# --install bspx install of the package (guarded: refuses while the game runs; nothing is deleted, rollback on error); --game DIR = another folder
# --experiment  player.py yields the heavy-build lock to product builds (tests, trials)
# Before player.py: out/prebuilt/env64.txt (the MSVC environment player.py / core_c.py read) is written from tools/build/toolchain.py when missing,
# so a fresh clone needs nothing copied from another PC except assets\ (assets\ref\bsp_hybrid.exe = BSP_GAME_EXE by default, assets\shaders).
# Exit 0 = built (and installed with --install); anything else = stopped, the message says where.
import json, os, subprocess, sys, time
import sys as _s, os as _o; _s.path.insert(0, _o.path.join(_o.path.dirname(_o.path.abspath(__file__)), '.')); import nowin   # no console windows (tools/build/nowin.py)
REPO = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
sys.path.insert(0, os.path.join(REPO, 'tools', 'build'))
a = sys.argv[1:]
opt = lambda n, d=None: a[a.index(n) + 1] if n in a and a.index(n) + 1 < len(a) else d
JOBS = opt('--jobs')
STEPS = ['names', 'abi', 'guest', 'core', 'stage', 'overlay', 'modules', 'runtime', 'lib', 'renderer', 'films', 'link']


def say(*t):
    print(time.strftime('%H:%M:%S'), 'product:', *t, flush=True)


def git(*args):
    r = subprocess.run(['git', *args], cwd=REPO, capture_output=True, text=True)
    return r.stdout.strip() if r.returncode == 0 else ''


def env64():
    """out/prebuilt/env64.txt = the MSVC x64 environment of THIS PC (player.py stage copies it, core_c.py reads it); made again when VS moved"""
    import toolchain
    e = toolchain.env()
    p = os.path.join(REPO, 'out', 'prebuilt', 'env64.txt')
    text = '\n'.join('%s=%s' % kv for kv in sorted(e.items())) + '\n'
    if os.path.exists(p) and open(p, errors='replace').read() == text:
        return p
    os.makedirs(os.path.dirname(p), exist_ok=True)
    open(p, 'w').write(text)
    say('wrote', p, '(MSVC environment of this PC)')
    return p


def main():
    if not os.path.isfile(os.path.join(REPO, 'local.json')):
        sys.exit('product: no local.json in %s (tools/setup/build_game.ps1 writes it; see local.json.example)' % REPO)
    exe = os.environ.get('BSP_GAME_EXE', os.path.join(REPO, 'assets', 'ref', 'bsp_hybrid.exe'))
    if not os.path.isfile(exe):
        sys.exit('product: the game exe %s is missing (copy assets\\ref\\bsp_hybrid.exe from the old PC, or set BSP_GAME_EXE)' % exe)
    env64()
    steps = (['gen'] if '--gen' in a else []) + STEPS + (['compare'] if '--compare' in a else [])
    cmd = [sys.executable, '-B', os.path.join(REPO, 'tools', 'build', 'player.py'), *steps]
    if JOBS:
        cmd += ['--jobs', JOBS]
    if '--experiment' in a:
        cmd.append('--experiment')
    say('build:', ' '.join(steps), '(log: out/player/player.log)')
    t0 = time.time()
    rc = subprocess.run(cmd, cwd=REPO, env=dict(os.environ, BSP_GAME_EXE=exe)).returncode
    if rc:
        sys.exit('product: player.py failed (exit %d); see out/player/player.log' % rc)
    say('built in %.0f min' % ((time.time() - t0) / 60))
    if '--no-pack' in a:
        return 0
    label = opt('--label') or 'local_' + (git('rev-parse', '--short=9', 'HEAD') or time.strftime('%Y%m%d_%H%M'))
    rc = subprocess.run([sys.executable, '-B', os.path.join(REPO, 'tools', 'build', 'pack_player.py'), label], cwd=REPO).returncode
    if rc:
        sys.exit('product: pack_player.py failed (exit %d)' % rc)
    pkg = os.path.join(REPO, 'out', 'package', label, 'BSP64')
    say('package', pkg)
    open(os.path.join(REPO, 'out', 'package', 'last_product.txt'), 'w').write(pkg + '\n')   # tools/setup/build_game.ps1 installs this one
    if '--install' not in a:
        return 0
    head = git('log', '-1', '--format=%h %s')[:120]
    cmd = [sys.executable, '-B', os.path.join(REPO, 'tools', 'bspx', 'bspx.py'), 'install']
    if opt('--game'):
        cmd += ['--game', opt('--game')]
    cmd += [pkg, label, 'product.py build of %s' % head]
    rc = subprocess.run(cmd, cwd=REPO).returncode
    if rc:
        sys.exit('product: bspx install did not install (exit %d: 3 = refused, game running or unsure; 1 = rolled back, nothing changed)' % rc)
    return 0


if __name__ == '__main__':
    sys.exit(main())
