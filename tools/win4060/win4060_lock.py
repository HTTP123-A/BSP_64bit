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

# 20/12: the machine is data (machines/NAME.env, env W4060_MACHINE, default win4060): root folder, ssh transport (jump host or direct), waiters folder
def _machine():
    name = os.environ.get('W4060_MACHINE') or 'win4060'; v = {}
    for l in open(os.path.join(HERE, 'machines', name + '.env'), encoding='utf-8'):
        l = l.split('#')[0].strip()
        if '=' in l: k, x = l.split('=', 1); v[k.strip()] = x.strip().strip("'")
    if v.get('M_MODE') == 'local': return name, v, []                # 23.12 main PC: the lock folder is on this PC, no ssh
    f = next(f for f in (os.path.join('C:/BSP/g2d_wt/out', v['M_SSHFILE']), os.path.join(HERE, '../../out', v['M_SSHFILE'])) if os.path.exists(f))
    return name, v, open(f).read().split()
MNAME, MV, MSSH = _machine()
LOCAL = MV['M_MODE'] == 'local'
if LOCAL: JUMP, ALIAS = None, None
elif MV['M_MODE'] == 'jump': JUMP, ALIAS = (os.environ.get('W4060_SSH') or ' '.join(MSSH)).split()[:2]
else: JUMP, ALIAS = None, MSSH[0]
ROOT = MV['M_ROOT']
L.DIR = ROOT + r'\w4060.lock'
L.WAITERS = 'C:/BSP/g2d_wt/out/' + MV['M_WAITERS']


def ps(script, timeout=None, tries=2):   # lenovo_lock (lockfix 20/12) calls ps(script, tries=1): same signature, win4060's own bounded transport
    script = script.replace(r"New-Item -ItemType Directory -Path 'D:\BSP_test' -Force", "New-Item -ItemType Directory -Path '%s' -Force" % ROOT).replace("'lenovo.lock.stale_'", "'w4060.lock.stale_'")
    enc = base64.b64encode(script.encode('utf-16-le')).decode()
    if LOCAL:                                                    # 23.12 main PC: PowerShell here, no window
        r = subprocess.run(['powershell', '-NoProfile', '-NonInteractive', '-EncodedCommand', enc], stdin=subprocess.DEVNULL, capture_output=True, text=True,
                           timeout=timeout or 90, creationflags=0x08000000 if os.name == 'nt' else 0)
        return r.returncode, '\n'.join(l for l in (r.stdout or '').splitlines() if not l.startswith('#< CLIXML') and not l.startswith('<Objs')).strip()
    L.sshguard.take(MNAME, 'lock')                         # 22/12: shared rate limit (30 connections/min/machine)
    SSH = os.environ.get('W4060_SSH_BIN', 'ssh')            # tests use a fake
    cmd = ([SSH, '-o', 'BatchMode=yes', '-o', 'ConnectTimeout=15', JUMP, 'ssh -o BatchMode=yes %s "powershell -NoProfile -EncodedCommand %s"' % (ALIAS, enc)] if JUMP else
           [SSH, '-o', 'BatchMode=yes', '-o', 'ConnectTimeout=15', ALIAS, 'powershell -NoProfile -EncodedCommand ' + enc])
    r = subprocess.run(cmd,
                       stdin=subprocess.DEVNULL, capture_output=True, text=True, timeout=timeout or 90)
    return r.returncode, '\n'.join(l for l in (r.stdout or '').splitlines() if not l.startswith('#< CLIXML') and not l.startswith('<Objs') and 'quantum' not in l and 'store now' not in l and 'upgraded' not in l and 'openssh.com' not in l).strip()


L.ps = ps
if __name__ == '__main__':
    t = os.environ.get('W4060_LOCK_TOKEN')                # lenovo_lock's re-entry reads LENOVO_LOCK_TOKEN: give it ours
    if t: os.environ['LENOVO_LOCK_TOKEN'] = t
    else: os.environ.pop('LENOVO_LOCK_TOKEN', None)
    sys.exit(L.main(sys.argv[1:]))
