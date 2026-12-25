"""a40_tour.py TRAIN NAME [--copy] "ini;..." step step ...  - tour.py's twin for the A40 server (17/12, lane B).
Wine/DXVK - LOGIC ONLY: captures, call counts, guest faults, STOP/K3 lines, Lua errors, behaviour logs. Never judge fps or pictures
from an A40 run and never compare its images with the Lenovo (owner 17/12): every run folder carries LABEL.txt saying so.
Same arguments as autotrain/tour.py: ini keys mission/play/end/dump/fixed/speed go to bin\\test\\test.ini, the rest to boot.ini;
steps are probe.exe steps (probe.exe runs inside Wine and presses keys into the game's own window on a hidden Xvfb display).
  --copy  ships obj/trains/TRAIN/BSP64 to the A40 (pkgs/TRAIN); without it the copy already there is used.
Captures (capture_calls.txt in the train's logs/boot) stay on the A40 in ~/bsp_farm/bspgame/runs/NAME/captures (faultsim runs there);
A40_FETCH_CAPS=1 also brings them here. A40_SLOW (default 3) multiplies 'until:TEXT:SECONDS' waits and limit=.
Env: A40_PKGDIR = a BSP64 folder to ship instead of the train's; BSP_COUNT_KEEP=1 keeps the train's count_calls.txt;
     A40_TIMEOUT (s, default 2400); A40_LOCK_WAIT (s, default 3600: one flight at a time on the A40, flock there).
Results -> autotrain obj/tour/NAME (guest64.log, engine.log, probe.txt, calls.txt, shots, a40.txt, LABEL.txt), like tour.py.
The ssh hop is in out/a40_ssh.txt (two words: jump host, A40 alias), kept out of git (privacy).
"""
_OPS = (__import__('os').environ.get('BSP_OPS_ROOT') or ('C:/BSP/ops' if __import__('os').path.isdir('C:/BSP/ops/agents') else 'C:/BSP/Battlestation Pacifics/MOD'))   # agent state root (MOD consolidate 19/12); old MOD\agents is a junction to <ops>/agents
import os, shlex, shutil, subprocess, sys
HERE = os.path.dirname(os.path.abspath(__file__))
AT = _OPS + '/agents/sub/autotrain'
JUMP, A40 = open(os.path.join(HERE, '../../out/a40_ssh.txt')).read().split()[:2]
TAR = r'C:\Windows\System32\tar.exe'
TK = ('mission', 'play', 'end', 'dump', 'fixed', 'speed')


def remote(script, stdin=None, out=None):
    """runs a bash script on the A40 through the jump host (script on stdin of the inner ssh, so no quoting of steps)"""
    cmd = ['ssh', '-o', 'BatchMode=yes', JUMP, 'ssh -o BatchMode=yes %s bash -s' % A40]
    if stdin is None:
        return subprocess.run(cmd, input=script, capture_output=out is None, text=True, stdout=out)
    raise ValueError


def ship(src, dst):
    """tar of the folder BSP64 in src -> ~/bsp_farm/bspgame/<dst>/BSP64 on the A40 (old copy replaced)"""
    tar = subprocess.Popen([TAR, '-cf', '-', '-C', src, 'BSP64'], stdout=subprocess.PIPE)
    r = subprocess.run(['ssh', '-o', 'BatchMode=yes', JUMP, "ssh -o BatchMode=yes %s 'bash ~/bsp_farm/bin/disk_guard.sh fly && cd ~/bsp_farm/bspgame && rm -rf %s/BSP64 && mkdir -p %s && tar -xf - -C %s && echo SHIPPED'" % (A40, dst, dst, dst)],
                       stdin=tar.stdout, capture_output=True, text=True)
    tar.wait()
    if 'SHIPPED' not in r.stdout:
        raise SystemExit('a40_tour.py: INFRA: copy to the A40 failed: %s' % r.stderr[-400:])


def main(words):
    copy = '--copy' in words
    train, name, ini, *steps = [w for w in words if w != '--copy']
    if not steps:
        raise SystemExit('a40_tour.py: no probe steps given')
    pkg = 'pkgs/' + train
    slow = float(os.environ.get('A40_SLOW', '3'))     # the A40 plays at ~0.3-0.55x real time (shared GPU, captures): 'until' waits and limit= are stretched
    steps = [('%s:%s:%d' % (s.rsplit(':', 2)[0].split(':', 1)[0], s.split(':', 1)[1].rsplit(':', 1)[0], int(float(s.rsplit(':', 1)[1]) * slow))
              if s.startswith('until:') and s.count(':') >= 2 and s.rsplit(':', 1)[1].isdigit() else s) for s in steps]
    ini = ';'.join(('limit=%d' % int(float(x.split('=')[1]) * slow)) if x.startswith('limit=') else x for x in ini.split(';'))
    if copy:
        ship(os.environ.get('A40_PKGDIR', AT + '/obj/trains/' + train + '/BSP64').rsplit('/BSP64', 1)[0], pkg)
    test = ';'.join(x for x in ini.split(';') if x.split('=')[0] in TK)
    boot = ';'.join(x for x in ini.split(';') if x and x.split('=')[0] not in TK)
    env = ' '.join('%s=%s' % (k, shlex.quote(os.environ[k])) for k in ('A40_TIMEOUT', 'A40_LOCK_WAIT', 'A40_TESTALWAYS') if k in os.environ)
    if os.environ.get('BSP_COUNT_KEEP'):
        env += ' A40_COUNT_KEEP=1'
    script = 'cd ~/bsp_farm/bspgame && A40_PKG=%s %s bash ./a40_fly.sh %s %s %s %s\n' % (pkg, env, shlex.quote(name), shlex.quote(test), shlex.quote(boot), ' '.join(shlex.quote(s) for s in steps))
    r = remote(script)
    print(r.stdout[-3000:], r.stderr[-1500:], flush=True)
    near = AT + '/obj/tour/' + name
    shutil.rmtree(near, ignore_errors=True); os.makedirs(near)
    get = subprocess.Popen(['ssh', '-o', 'BatchMode=yes', JUMP, "ssh -o BatchMode=yes %s 'cd ~/bsp_farm/bspgame/runs/%s && tar -chf - --exclude=./out %s.'" % (A40, name, '' if os.environ.get('A40_FETCH_CAPS') else '--exclude=./captures ')], stdout=subprocess.PIPE)
    subprocess.run([TAR, '-xf', '-', '-C', near], stdin=get.stdout); get.wait()
    print(open(near + '/a40.txt').read() if os.path.exists(near + '/a40.txt') else 'a40_tour.py: INFRA: no a40.txt fetched')
    return 0 if 'INFRA' not in r.stdout else 2


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
