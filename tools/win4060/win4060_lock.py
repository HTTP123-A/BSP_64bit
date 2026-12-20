"""win4060_lock.py - ONE lock for everything that drives the game on win4060, the second Windows test machine (17/12, lane B).
Same commands and behaviour as tools/lenovo/lenovo_lock.py (acquire / release / refresh / status / waiters), the same code:
only the transport (ssh through the jump host, never directly), the lock folder (D:\\test\\w4060\\w4060.lock: win4060 allows D:\\test only),
the waiters folder (out/win4060_waiters) and the token variable (W4060_LOCK_TOKEN, so one script can hold both machines) differ.
The jump host and the alias come from out/win4060_ssh.txt ("user@jump alias", kept out of git) or W4060_SSH.
  python -B tools/win4060/win4060_lock.py acquire OWNER [--wait S] [--stale S] | release TOKEN | refresh TOKEN | status
"""
import base64, os, subprocess, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', 'lenovo'))
os.environ.setdefault('LENOVO_SSH', 'unused')            # lenovo_lock reads its own host at import; win4060 never uses it
import lenovo_lock as L

JUMP, ALIAS = (os.environ.get('W4060_SSH') or open(next(f for f in (os.path.join(HERE, '../../out/win4060_ssh.txt'), 'C:/BSP/g2d_wt/out/win4060_ssh.txt') if os.path.exists(f))).read()).split()[:2]
ROOT = r'D:\test\w4060'
L.DIR = ROOT + r'\w4060.lock'
L.WAITERS = 'C:/BSP/g2d_wt/out/win4060_waiters'


def ps(script, timeout=None, tries=2):   # lenovo_lock (lockfix 20/12) calls ps(script, tries=1): same signature, win4060's own bounded transport
    script = script.replace(r"New-Item -ItemType Directory -Path 'D:\BSP_test' -Force", "New-Item -ItemType Directory -Path '%s' -Force" % ROOT).replace("'lenovo.lock.stale_'", "'w4060.lock.stale_'")
    enc = base64.b64encode(script.encode('utf-16-le')).decode()
    r = subprocess.run(['ssh', '-o', 'BatchMode=yes', '-o', 'ConnectTimeout=15', JUMP, 'ssh -o BatchMode=yes %s "powershell -NoProfile -EncodedCommand %s"' % (ALIAS, enc)],
                       stdin=subprocess.DEVNULL, capture_output=True, text=True, timeout=timeout or 90)
    return r.returncode, '\n'.join(l for l in (r.stdout or '').splitlines() if not l.startswith('#< CLIXML') and not l.startswith('<Objs')).strip()


L.ps = ps
if __name__ == '__main__':
    t = os.environ.get('W4060_LOCK_TOKEN')                # lenovo_lock's re-entry reads LENOVO_LOCK_TOKEN: give it ours
    if t: os.environ['LENOVO_LOCK_TOKEN'] = t
    else: os.environ.pop('LENOVO_LOCK_TOKEN', None)
    sys.exit(L.main(sys.argv[1:]))
