"""machines_status.py - lock status of every test machine in one table (23/12, workflow review). Reads only: it never takes, frees or moves a lock.

  python -B tools/win4060/machines_status.py            every machines/*.env (win4060_lock.py status) + the shared Lenovo lock (lenovo_lock.py status)
  python -B tools/win4060/machines_status.py lenovo lg  only these

lockfix 24.12 (lock v2, tools/lenovo/lenovo_lock.py): each line = holder, its Windows pid (alive / GONE), how long, last PROGRESS (the flight's game or log),
lease left, game processes; then the state and what happens: STUCK (no game, no progress for 10 min) of our own flight = the next acquire kills it and
takes the lock; LEASE OVER + HOLDER GONE = the next acquire takes it; '| old lock: kit only' = old tool copies are locked out. Run it from the kit.
big (23.12): no lock file, the owner's desktop: "busy: owner playing" while big's playing_linux.py sees the owner's game (tools/build/bigplay.py;
no clean answer = "UNKNOWN ... treated as playing"), else "free: owner not playing". Hidden runs on big need no lock; they must not start while it is busy.
Exit 0 always (UNKNOWN = the machine does not answer; that is a state, not an error of this script)."""
import os, subprocess, sys
from concurrent.futures import ThreadPoolExecutor
HERE = os.environ.get('BSP_FLIGHT_TOOLS') or os.path.dirname(os.path.abspath(__file__))   # BSP_FLIGHT_TOOLS: run the lock scripts of another tree (the release tree holds the untracked machine files)
HIDDEN = 0x08000000 if os.name == 'nt' else 0


def big_line():
    sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'build')); import bigplay
    s, t = bigplay.state(ensure=False)                            # reads only: starts no watcher
    if s == 'free': return 'free: owner not playing (play guard; hidden runs need no lock)'
    pl = [l for l in t.splitlines() if l.startswith('PLAYING')]
    if s == 'playing': return 'busy: owner playing - nothing may start on big (%s)' % (pl[0][:150] if pl else t.splitlines()[-1][:150])
    return 'UNKNOWN, treated as busy: owner may be playing (%s)' % t[-150:].replace('\n', ' ')


def one(name):
    if name == 'big': return name, big_line()
    if name == 'lenovo-shared':
        cmd, env = [sys.executable, '-B', os.path.join(HERE, '..', 'lenovo', 'lenovo_lock.py'), 'status'], dict(os.environ)
    else:
        cmd, env = [sys.executable, '-B', os.path.join(HERE, 'win4060_lock.py'), 'status'], dict(os.environ, W4060_MACHINE=name)
    try:
        r = subprocess.run(cmd, env=env, capture_output=True, text=True, timeout=150, stdin=subprocess.DEVNULL, creationflags=HIDDEN)
        t = (r.stdout or '').strip() or (r.stderr or '').strip()[-200:] or 'no answer (exit %d)' % r.returncode
    except subprocess.TimeoutExpired:
        t = 'UNKNOWN (no answer in 150 s)'
    return name, t.splitlines()[-1] if t else '?'


def main(a):
    names = a or sorted(f[:-4] for f in os.listdir(os.path.join(HERE, 'machines')) if f.endswith('.env')) + ['lenovo-shared', 'big']
    with ThreadPoolExecutor(len(names)) as ex:
        for n, t in ex.map(one, names): print('%-14s %s' % (n, t))
    return 0


if __name__ == '__main__': sys.exit(main(sys.argv[1:]))
