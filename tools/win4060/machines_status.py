"""machines_status.py - lock status of every test machine in one table (23/12, workflow review). Reads only: it never takes, frees or moves a lock.

  python -B tools/win4060/machines_status.py            every machines/*.env (win4060_lock.py status) + the shared Lenovo lock (lenovo_lock.py status)
  python -B tools/win4060/machines_status.py lenovo lg  only these

Each line ends with the rule for that state (lenovo_lock.verdict): STALE = the next acquire takes it over by itself, run your flight;
LONG HOLD = the holder still beats after 2 h, stop that job's own process if it is over. A flight agent does not need to ask anyone.
Exit 0 always (UNKNOWN = the machine does not answer; that is a state, not an error of this script)."""
import os, subprocess, sys
from concurrent.futures import ThreadPoolExecutor
HERE = os.environ.get('BSP_FLIGHT_TOOLS') or os.path.dirname(os.path.abspath(__file__))   # BSP_FLIGHT_TOOLS: run the lock scripts of another tree (the release tree holds the untracked machine files)
HIDDEN = 0x08000000 if os.name == 'nt' else 0


def one(name):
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
    names = a or sorted(f[:-4] for f in os.listdir(os.path.join(HERE, 'machines')) if f.endswith('.env')) + ['lenovo-shared']
    with ThreadPoolExecutor(len(names)) as ex:
        for n, t in ex.map(one, names): print('%-14s %s' % (n, t))
    return 0


if __name__ == '__main__': sys.exit(main(sys.argv[1:]))
