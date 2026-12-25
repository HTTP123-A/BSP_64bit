"""bigplay.py - Windows side of the play guard of big (the owner's Ubuntu desktop machine): asks big's playing_linux.py over ssh.
  python -B tools/build/bigplay.py [status]    prints big's answer; exit 0 = the owner plays (or no clean answer), 1 = free, 2 = unknown
  python -B tools/build/bigplay.py deploy      copies playing_linux.py + playwatch_linux.py to ~/bsp_ci/playguard/ on big, starts the watcher
state() -> ('playing' | 'free' | 'unknown', text). 'unknown' (ssh failed, guard missing, exit 2) counts as playing: only 'free' lets work start.
big's ssh address: the "big" entry of local.json "helpers" (this checkout, then the main checkout), else T= of <MOD>/tools/autotest/ub.sh
(machine names stay out of git)."""
import json, os, re, subprocess, sys
HERE = os.path.dirname(os.path.abspath(__file__)); REPO = os.path.dirname(os.path.dirname(HERE))
REMOTE = '~/bsp_ci/playguard'
GUARD = 'python3 -B %s/playing_linux.py --ensure-watcher' % REMOTE
FILES = ('playing_linux.py', 'playwatch_linux.py')
HIDDEN = 0x08000000 if os.name == 'nt' else 0


def _main_checkout():
    try: return os.path.dirname(subprocess.run(['git', 'rev-parse', '--path-format=absolute', '--git-common-dir'], cwd=REPO, capture_output=True, text=True,
                                               timeout=60, creationflags=HIDDEN).stdout.strip())
    except (OSError, subprocess.TimeoutExpired): return ''


def ssh_cmd():
    """['ssh', ..., 'user@big'] of big"""
    for d in (REPO, _main_checkout()):
        f = os.path.join(d, 'local.json') if d else ''
        if f and os.path.exists(f):
            try: h = next((h for h in json.load(open(f)).get('helpers', []) if h.get('name') == 'big'), None)
            except ValueError: h = None
            if h: return ['ssh', '-o', 'BatchMode=yes', '-o', 'ConnectTimeout=15', h['ssh'][-1]]   # the helper's ssh line ends with big's address
    mod = os.environ.get('MOD') or os.environ.get('BSP_MOD') or 'C:/BSP/Battlestation Pacifics/MOD'
    try: m = re.search(r'^T=([^;\s]+)', open(mod + '/tools/autotest/ub.sh', encoding='utf-8').read(), re.M)
    except OSError: m = None
    if not m: raise RuntimeError('no address of big: no "big" helper in local.json and no T= in %s/tools/autotest/ub.sh' % mod)
    return ['ssh', '-o', 'BatchMode=yes', '-o', 'ConnectTimeout=15', m[1]]


def state(timeout=90, ensure=True):
    try:
        r = subprocess.run(ssh_cmd() + [GUARD if ensure else GUARD.replace(' --ensure-watcher', '')], capture_output=True, text=True, timeout=timeout,
                           stdin=subprocess.DEVNULL, creationflags=HIDDEN, encoding='utf-8', errors='replace')
    except (OSError, RuntimeError, subprocess.TimeoutExpired) as x:
        return 'unknown', 'big did not answer (%s: %s): treated as playing' % (type(x).__name__, x)
    t = ((r.stdout or '') + (r.stderr or '')).strip()
    if r.returncode == 1: return 'free', t
    if r.returncode == 0: return 'playing', t
    return 'unknown', 'no clean answer from big (exit %d): treated as playing. %s' % (r.returncode, t[-300:])


def refusal(what, st=None):
    """None when big is free, else the text of the refusal for `what`"""
    s, t = st or state()
    if s == 'free': return None
    last = [l for l in t.splitlines() if l.strip()]
    return '%s refused: the owner plays on big (%s). %s' % (what, s, ' | '.join(l for l in last if l.startswith(('PLAYING', 'no clean', 'big did not')))[:500] or (last[-1] if last else ''))


def play_guard(c, run=subprocess.run):
    """23.12 (owner plays on big tonight): a helper with "play_guard" (a command run there over its ssh, e.g. "python3 -B ~/bsp_ci/playguard/playing_linux.py
    --quiet --ensure-watcher") is used only when it answers exit 1 = nobody plays on its desktop; 0 (plays), 2, a failed ssh or no answer in 60 s
    skip it (the build goes to the other helpers and compiles here). Returns None (use it) or why not. The worker on big refuses by itself too."""
    if not c.get('play_guard'): return None
    try: r = run(c['ssh'] + [c['play_guard']], capture_output=True, timeout=60, stdin=subprocess.DEVNULL, creationflags=HIDDEN)
    except (OSError, subprocess.TimeoutExpired) as e: return 'play guard gave no answer (%s): the owner may play there' % type(e).__name__
    if r.returncode == 1: return None
    t = [l for l in (r.stdout + r.stderr).decode('utf-8', 'replace').splitlines() if l.strip()]
    return 'owner plays there (play guard exit %d: %s)' % (r.returncode, (t[-1] if t else 'no text')[:200])


def deploy():
    ok = True
    for f in FILES:
        with open(os.path.join(HERE, f), 'rb') as fh: data = fh.read()
        r = subprocess.run(ssh_cmd() + ['mkdir -p %s && cat > %s/%s.part && mv %s/%s.part %s/%s && sha256sum %s/%s | cut -c1-16' % ((REMOTE,) + (REMOTE, f) * 4)],
                           input=data, capture_output=True, timeout=120, creationflags=HIDDEN)
        print('%s -> big %s/%s: %s' % (f, REMOTE, f, (r.stdout + r.stderr).decode('utf-8', 'replace').strip())); ok &= r.returncode == 0
    s, t = state(); print(t); print('big: %s' % s)
    return 0 if ok else 2


def main(av):
    if av and av[0] == 'deploy': return deploy()
    s, t = state(ensure=False); print(t); print('big: %s' % s)               # a question only: nothing is started on big
    return {'playing': 0, 'free': 1}.get(s, 2)


if __name__ == '__main__': sys.exit(main(sys.argv[1:]))
