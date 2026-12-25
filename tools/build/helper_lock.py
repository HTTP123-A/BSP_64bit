"""helper_lock.py - a compile helper that is also a test machine (23.12: the Lenovo) is used by a build only while its flight locks are free.
local.json helper entry ("tool": below this repository or absolute, e.g. the main checkout whose machines/lenovo.env is kept out of git):
  "locks": [{"tool": "tools/win4060/win4060_lock.py", "env": {"W4060_MACHINE": "lenovo"}}, {"tool": "tools/lenovo/lenovo_lock.py"}]
  - every lock is taken BEFORE the worker starts, waiting at most spec "wait" s (default 60: the laptop's sshd drops some connections, the lock tool
    tries again meanwhile); a flight that holds one, or waits for one first, wins: the build compiles at home;
  - while the build uses the helper the locks are held, so fly_any.sh / fly_queue.sh / lenovo_hold see the machine busy and wait or fly elsewhere;
  - heartbeat every 5 min (the locks go stale after 30 min without one); released when the helper is closed or its stream breaks
    (released in a separate process: an unreachable laptop must not hold the build; a release that never arrives goes stale by itself).
"""
import os, subprocess, sys, threading
HERE = os.path.dirname(os.path.abspath(__file__)); REPO = os.path.normpath(os.path.join(HERE, '..', '..'))
HIDDEN = 0x08000000 if os.name == 'nt' else 0
BEAT_S = 300
WAIT = int(os.environ.get('BSP_FARM_LOCK_WAIT', '0'))          # tests / a build that may queue behind the flights (seconds)


def _env(spec):
    e = dict(os.environ); e.pop('LENOVO_LOCK_TOKEN', None); e.pop('W4060_LOCK_TOKEN', None)   # never re-enter somebody else's hold
    e.update(spec.get('env', {})); return e


def _cmd(spec, *a):
    # kitfix 24.12 (review4 item 13): a lock tool given relative to the repository is taken from the kit (BSP_KIT, TRAIN.md rule 15) when the kit has it:
    # the copy of this tree is REFUSED by the locks; an absolute "tool" stays as it is
    t = spec['tool']; k = os.path.join(os.environ.get('BSP_KIT') or 'D:/BSP_work/kit', t)
    p = t if os.path.isabs(t) else k if os.path.exists(k) else os.path.join(REPO, t)
    return [sys.executable, '-B', p.replace('/', os.sep)] + list(a)


class Locks:
    def __init__(s, specs, owner):
        s.held, s.why, s.stop = [], None, threading.Event()
        for spec in specs:
            try:
                r = subprocess.run(_cmd(spec, 'acquire', owner, '--wait', str(WAIT or spec.get('wait', 60))), env=_env(spec), capture_output=True, text=True, timeout=(WAIT or spec.get('wait', 60)) + 240,
                                   stdin=subprocess.DEVNULL, creationflags=HIDDEN)
                tok = r.stdout.strip().splitlines()[-1].strip() if r.returncode == 0 and r.stdout.strip() else None
            except (subprocess.TimeoutExpired, OSError) as e:
                tok, r = None, None
            if not tok:
                s.why = ('lock tool REFUSED (%s, not the kit\'s copy?): ' if r is not None and r.returncode == 2 else 'flight lock busy or laptop not answering (%s: ') % os.path.basename(spec['tool']) + ((r.stderr if r else '') or 'timeout').strip()[-160:] + ('' if r is not None and r.returncode == 2 else ')')
                s.release(); return
            s.held.append((spec, tok))
        threading.Thread(target=s.beat, daemon=True).start()

    def beat(s):
        while not s.stop.wait(BEAT_S):
            for spec, tok in list(s.held):
                try: subprocess.run(_cmd(spec, 'refresh', tok), env=_env(spec), capture_output=True, timeout=120, stdin=subprocess.DEVNULL, creationflags=HIDDEN)
                except (subprocess.TimeoutExpired, OSError): pass

    def release(s, wait=False):
        """wait=True (the step is over): released before we go on (23.12: a release started in the background died with the build process
        and left the LG lock held until it went stale); wait=False (stream broken, the laptop may be gone): in the background"""
        s.stop.set()
        while s.held:
            spec, tok = s.held.pop()
            try:
                if wait: subprocess.run(_cmd(spec, 'release', tok), env=_env(spec), stdin=subprocess.DEVNULL, capture_output=True, timeout=180, creationflags=HIDDEN)
                else: subprocess.Popen(_cmd(spec, 'release', tok), env=_env(spec), stdin=subprocess.DEVNULL, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL, creationflags=HIDDEN)
            except (OSError, subprocess.TimeoutExpired): pass
