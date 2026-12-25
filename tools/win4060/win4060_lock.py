"""win4060_lock.py - ONE lock for everything that drives the game on win4060, the second Windows test machine (17/12, lane B).
Same commands and behaviour as tools/lenovo/lenovo_lock.py (acquire / release / refresh / status / waiters), the same code:
only the transport (ssh through the jump host, never directly), the lock folder (D:\\test\\w4060\\w4060.lock: win4060 allows D:\\test only),
the waiters folder (out/win4060_waiters) and the token variable (W4060_LOCK_TOKEN, so one script can hold both machines) differ.
The jump host and the alias come from out/win4060_ssh.txt ("user@jump alias", kept out of git) or W4060_SSH.
  python -B tools/win4060/win4060_lock.py acquire OWNER [--wait S] [--stale S] | release TOKEN | refresh TOKEN | status
"""
import base64, os, shlex, subprocess, sys, time
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', 'lenovo'))
os.environ.setdefault('LENOVO_SSH', 'unused')            # lenovo_lock reads its own host at import; win4060 never uses it
import lenovo_lock as L


def big_gate(a):
    """W4060_MACHINE=big (23.12): big has no lock file; its gate is the owner's play guard (tools/build/bigplay.py). acquire waits (--wait S,
    polls every 60 s) while the owner plays or big gives no clean answer, then exit 3; free -> prints the token 'big-nolock' (release / refresh: no-op)"""
    import time
    sys.path.insert(0, os.path.join(HERE, '..', 'build')); import bigplay
    cmd = a[0] if a else 'status'
    if cmd in ('release', 'refresh'): print('FREED (big has no lock file)' if cmd == 'release' else ''); return 0
    if cmd not in ('status', 'acquire'): print(__doc__); return 2
    wait = float(a[a.index('--wait') + 1]) if '--wait' in a else 0; t0 = time.time()
    while True:
        st = bigplay.state(ensure=cmd == 'acquire'); why = bigplay.refusal('big ' + cmd, st)
        if cmd == 'status': print('FREE (owner not playing; big has no lock file)' if not why else 'BUSY: ' + why.replace('big status refused: ', '')); return 0
        if not why: print('big-nolock'); return 0
        if time.time() - t0 + 60 > wait: sys.stderr.write('win4060_lock: REFUSED: %s\n' % why); return 3
        time.sleep(60)


if __name__ == '__main__' and os.environ.get('W4060_MACHINE') == 'big': sys.exit(big_gate(sys.argv[1:]))

# 20/12: the machine is data (machines/NAME.env, env W4060_MACHINE, default win4060): root folder, ssh transport (jump host or direct), waiters folder
# lockfix 24.12: W4060_MACHINES_DIR = another folder of machine files (the plants of test_lockfix.py use a fake machine there)
MDIR = os.environ.get('W4060_MACHINES_DIR') or os.path.join(HERE, 'machines')
def _machine():
    name = os.environ.get('W4060_MACHINE') or 'win4060'; v = {}
    for l in open(os.path.join(MDIR, name + '.env'), encoding='utf-8'):
        l = l.split('#')[0].strip()
        if '=' in l: k, x = l.split('=', 1); v[k.strip()] = x.strip().strip("'")
    if v.get('M_MODE') == 'local': return name, v, []                # 23.12 main PC: the lock folder is on this PC, no ssh
    f = next(f for f in (os.path.join('C:/BSP/g2d_wt/out', v['M_SSHFILE']), os.path.join(HERE, '../../out', v['M_SSHFILE']), os.path.join(os.environ.get('G', 'C:/BSP/g2d_wt'), 'out', v['M_SSHFILE'])) if os.path.exists(f))
    return name, v, open(f).read().split()
MNAME, MV, MSSH = _machine()
LOCAL = MV['M_MODE'] == 'local'
if LOCAL: JUMP, ALIAS = None, None
elif MV['M_MODE'] == 'jump': JUMP, ALIAS = (os.environ.get('W4060_SSH') or ' '.join(MSSH)).split()[:2]
else: JUMP, ALIAS = None, MSSH[0]
ROOT = MV.get('M_LOCK_ROOT') or MV['M_ROOT']   # 24.12 main.env: the flight root moved to C:, the lock stayed at M_LOCK_ROOT so trees with the old main.env share it
L.MACHINE = MNAME
L.DIR = ROOT + r'\w4060.lock'                  # the OLD folder: a tombstone after the kit switch; the lock is w4060.lock2
L.GAME_ROOT = MV['M_ROOT']                     # STUCK looks for the game under the flight root
L.WAITERS = L.STATE + '/waiters/' + MNAME
NOISE = ('#< CLIXML', '<Objs', 'quantum', 'store now', 'upgraded', 'openssh.com')


def ps(script, timeout=None, tries=2):
    """lockfix 24.12: EVERY mode bounded (before: subprocess.run(timeout=90) raised TimeoutExpired past the caller, capture_output could hang on a grandchild's
    pipe, jump mode had no ServerAlive). Unreachable after `tries` calls that got no answer."""
    enc = base64.b64encode(script.encode('utf-16-le')).decode(); timeout = timeout or int(os.environ.get('W4060_SSH_TIMEOUT', '60'))
    if LOCAL:                                                    # 23.12 main PC: PowerShell here, no window
        cmd = ['powershell', '-NoProfile', '-NonInteractive', '-EncodedCommand', enc]
    else:
        L.sshguard.take(MV.get('M_RATE') or MNAME, 'lock')    # 22/12: shared rate limit; slots 24.12: M_RATE = the PC's name, its slots share it
        SSH = shlex.split(os.environ.get('W4060_SSH_BIN', 'ssh'), posix=False)            # tests use a fake (may be "python -B fake.py")
        o = ['-o', 'BatchMode=yes', '-o', 'ConnectTimeout=15', '-o', 'ServerAliveInterval=10', '-o', 'ServerAliveCountMax=3']
        cmd = (SSH + o + [JUMP, 'ssh -o BatchMode=yes -o ConnectTimeout=15 -o ServerAliveInterval=10 %s "powershell -NoProfile -EncodedCommand %s"' % (ALIAS, enc)] if JUMP else
               SSH + o + [ALIAS, 'powershell -NoProfile -EncodedCommand ' + enc])
    last = None
    for k in range(tries):
        try:
            rc, out = L._run_bounded(cmd, timeout)
            if LOCAL or rc != 255: return rc, '\n'.join(l for l in out.splitlines() if not any(n in l for n in NOISE)).strip()
            last = L.Unreachable('ssh failed (255): ' + out.strip()[-120:])
        except L.Unreachable as e:
            last = e
        time.sleep(1 + k)
    raise last


L.ps = ps
if __name__ == '__main__':
    t = os.environ.get('W4060_LOCK_TOKEN')                # lenovo_lock's re-entry reads LENOVO_LOCK_TOKEN: give it ours
    if t: os.environ['LENOVO_LOCK_TOKEN'] = t
    else: os.environ.pop('LENOVO_LOCK_TOKEN', None)
    sys.exit(L.main(sys.argv[1:]))
