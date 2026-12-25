"""a40.py - the one way from the main PC to the A40 server for the flights of tools/bigmap (sister of tools/linuxfly/pctest.py, whose code it uses).

  python -B a40.py run CMD                    runs CMD in bash on the A40; stdin, stdout, exit code go through
  python -B a40.py put RDIR FILE...           files -> RDIR, absolute or from the home folder (compared by sha256; .sh / .py lose a CR)
  python -B a40.py get RDIR LDIR NAME...      files / folders of ~/RDIR -> LDIR; a missing NAME is named on stderr, exit 1
  python -B a40.py selftest                   fake ssh: a command never runs on a machine with another name or too few threads

big (the ssh jump host) is the owner's play machine: NOTHING is stored or started there. The A40 is the SECOND word of <G>/out/a40_ssh.txt (not in git,
never printed), big the first. Each command travels as base64 and first tests machine name and threads (PowerEdge-R760xa, 112): exit 97 on anything else.
"""
import base64, os, sys
HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, os.path.join(HERE, '..', '..', 'linuxfly'))
import pctest as P
NAME, CPUS = 'PowerEdge-R760xa', 112


def words():
    p = os.path.join(os.environ.get('G') or 'C:/BSP/g2d_wt', 'out', 'a40_ssh.txt'); w = open(p).read().split()
    if len(w) < 2: raise SystemExit('a40: out/a40_ssh.txt has no second word')
    return w


def command(cmd):
    j, h = words()[:2]
    guard = ('[ "$(hostname)" = %s ] && [ "$(nproc --all)" = %d ] || { echo "REFUSED: this is $(hostname), not the A40" >&2; exit %d; }; cd ~ || exit %d\n' % (NAME, CPUS, P.WRONG, P.WRONG))
    b = base64.b64encode((guard + cmd.replace('\r\n', '\n')).encode()).decode()
    return P.SSH + P.OPTS + [j, 'ssh %s %s \'bash -c "$(echo %s | base64 -d)"\'' % (' '.join(P.OPTS), h, b)]


P.command = command                                 # run / steady / put / get of pctest.py now go to the A40
run, steady, put, get = P.run, P.steady, P.put, P.get


def selftest():
    import re, subprocess, tempfile
    global words; words = lambda: ['JUMP', 'A40']; bad = 0
    bash = next(b for b in ('C:/Program Files/Git/bin/bash.exe', '/bin/bash') if os.path.exists(b))
    for name, n, want in ((NAME, CPUS, 0), ('phuonglps', CPUS, 97), ('pctest', 16, 97), (NAME, 16, 97)):
        inner = re.search(r"'(bash -c .*)'$", command('echo RAN')[-1])[1]
        r = subprocess.run([bash, '-c', 'hostname() { echo %s; }; nproc() { echo %d; }; export -f hostname nproc; %s' % (name, n, inner)], capture_output=True, text=True)
        ok = r.returncode == want and ('RAN' in r.stdout) == (want == 0); bad += not ok; print('ok  ' if ok else 'FAIL', name, n, '-> exit', r.returncode)
    print('a40 selftest: %s (3 plants)' % ('FAIL' if bad else 'PASS')); return 1 if bad else 0


if __name__ == '__main__':
    a = sys.argv[1:]
    if a[:1] == ['selftest']: sys.exit(selftest())
    if len(a) < 2 or a[0] not in ('run', 'put', 'get'): print(__doc__); sys.exit(2)
    if a[0] == 'run':
        r = steady(':')
        if r.returncode: sys.stderr.write(r.stderr.decode('utf-8', 'replace')[-300:]); sys.exit(r.returncode)
        sys.exit(run(' '.join(a[1:])).returncode)
    if ':' in a[1]: sys.exit('a40: RDIR %s has a drive in it: Git Bash rewrote the path (MSYS_NO_PATHCONV=1)' % a[1])
    if a[0] == 'put': sys.exit(put(a[1], a[2:]))
    m = get(a[1], a[2], a[3:])
    if m: print('a40 get: not there: ' + ' '.join(m), file=sys.stderr)
    sys.exit(1 if m else 0)
