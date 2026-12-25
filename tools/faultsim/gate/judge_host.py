"""judge_host.py - the machine that judges (builds the judge, runs the sweeps) and the way to it, for every tool of the gate.  (25.12)
Why: until B20.10 the judge ran on the owner's Ubuntu PC. That is his play machine now: it may forward a connection, nothing of ours runs there. The way is a list of hops,
the last one is the judge machine, the others only forward (ssh inside ssh: the account of the judge machine knows the key of the hop, not the one of this PC).
Set outside git, faultsim_data/judge_host.env (or the same names in the environment):
  BSP_JUDGE=user@jump > alias        the hops, '>' between them
  BSP_JUDGE_THREADS=16               most threads of all steps together
  BSP_JUDGE_NICE=19                  how much the sweeps give way to other people's jobs (19 = most)
  BSP_JUDGE_RATE=5                   MB/s, most of any copy through the hops
  BSP_JUDGE_MIN_FREE=40              GB that stay free on its disk (it is shared)
  BSP_JUDGE_SSH_CONFIG=file          optional: an ssh config of our own (ssh -F), e.g. with ProxyCommand once the last hop takes the key of this PC
BSP_FORWARD_ONLY (default: big and the host of faultsim_data/bsp_big.env): machines that may never be the LAST hop.
  python -B judge_host.py show | selftest | run "COMMAND" | put DIR FILE... | job NAME PATH... (the command on stdin)"""
import gzip, io, os, re, shlex, subprocess, sys, tarfile, threading, time
_OPS = (os.environ.get('BSP_OPS_ROOT') or ('C:/BSP/ops' if os.path.isdir('C:/BSP/ops/agents') else 'C:/BSP/Battlestation Pacifics/MOD'))
ENVFILE = _OPS + '/agents/sub/faultsim_data/judge_host.env'
R = '~/bsp_ci/agents/faultsim'
class NoHost(Exception): pass
def _file(path=None):
    try: return dict(l.strip().split('=', 1) for l in open(path or ENVFILE, encoding='utf-8') if '=' in l and l[0] != '#')
    except OSError: return {}
def setting(name, default=None, path=None): return os.environ.get(name) or _file(path).get(name) or default
def hops(text=None):
    text = setting('BSP_JUDGE') if text is None else text
    h = [x.strip() for x in (text or '').split('>') if x.strip()]
    if not h: raise NoHost('no judge machine is set (BSP_JUDGE in %s)' % ENVFILE)
    last = h[-1].split('@')[-1].lower()
    old = _file(os.path.join(os.path.dirname(ENVFILE), 'bsp_big.env')).get('BSP_BIG') or os.environ.get('BSP_BIG') or ''   # the judge machine before 25.12, his play machine now
    if last in [x.strip().lower() for x in setting('BSP_FORWARD_ONLY', 'big,' + old.split('@')[-1]).split(',')]: raise NoHost('%s only forwards (the owner plays there), it cannot be the judge machine' % h[-1])
    return h
def threads(): return int(setting('BSP_JUDGE_THREADS', '16'))
def nice(): return int(setting('BSP_JUDGE_NICE', '19'))
def rate(): return float(setting('BSP_JUDGE_RATE', '5'))
def min_free(): return float(setting('BSP_JUDGE_MIN_FREE', '40'))
def argv(inner, h=None):
    """the ssh command line that runs INNER (one plain word list, no quotes needed) on the last hop"""
    h = h or hops(); cmd = inner
    for x in reversed(h[1:]): cmd = 'ssh -o BatchMode=yes -o ConnectTimeout=20 -o ServerAliveInterval=30 %s %s' % (x, shlex.quote(cmd))
    cfg = setting('BSP_JUDGE_SSH_CONFIG')
    return ['ssh'] + (['-F', cfg] if cfg else []) + ['-o', 'BatchMode=yes', '-o', 'ConnectTimeout=20', '-o', 'ServerAliveInterval=30', h[0], cmd]
def script(cmd):   # the command goes in on stdin: no quoting through the hops, no length limit; the braces make bash read all of it before it runs, so nothing in it can eat the rest
    return 'export PATH=$HOME/bsp_ci/agents/faultsim/toolbin:$PATH NICE=%d\n{\n%s\n} < /dev/null\n' % (nice(), cmd)
def ssh(cmd, timeout=None, h=None):
    """runs CMD (bash) on the judge machine; returncode 255 = a hop is not reachable"""
    return _text(argv('bash -s', h), script(cmd), timeout)
def _text(a, text, timeout):
    r = subprocess.run(a, input=text.encode('utf-8'), capture_output=True, timeout=timeout)
    return subprocess.CompletedProcess(a, r.returncode, r.stdout.decode('utf-8', 'replace').replace('\r\n', '\n'), r.stderr.decode('utf-8', 'replace').replace('\r\n', '\n'))
class _Slow(io.RawIOBase):
    """a pipe that takes at most RATE MB/s"""
    def __init__(self, f, mbs): self.f, self.bps, self.t0, self.n = f, mbs * 1e6, time.monotonic(), 0
    def writable(self): return True
    def write(self, b):
        for i in range(0, len(b), 65536):
            part = bytes(b[i:i + 65536]); self.f.write(part); self.n += len(part); d = self.n / self.bps - (time.monotonic() - self.t0)
            if d > 0: time.sleep(d)
        return len(b)
def put(files, folder, h=None, mbs=None):
    """copies files and folders (paths, or (path, name there)) into FOLDER of the judge machine: one packed stream at most BSP_JUDGE_RATE MB/s, nothing is stored on a hop"""
    items = [(f, os.path.basename(f)) if isinstance(f, str) else f for f in files]
    try: a = argv('mkdir -p %s && tar -xzP -C %s' % (folder, folder), h)
    except NoHost as e: return subprocess.CompletedProcess([], 2, '', str(e))
    p = subprocess.Popen(a, stdin=subprocess.PIPE, stdout=subprocess.PIPE, stderr=subprocess.PIPE); err = ''; said = []
    th = threading.Thread(target=lambda: said.append(p.stderr.read()), daemon=True); th.start()
    try:
        gz = gzip.GzipFile(fileobj=_Slow(p.stdin, mbs or rate()), mode='wb', compresslevel=1)
        with tarfile.open(fileobj=gz, mode='w|') as t:
            for path, name in items:
                for q, n in [(path, name)] if not os.path.isdir(path) else [(os.path.join(d, f), name + '/' + os.path.relpath(os.path.join(d, f), path).replace('\\', '/')) for d, _, fs in os.walk(path) for f in sorted(fs)]:
                    i = t.gettarinfo(q, arcname=n); i.name = n; i.mode = 0o755
                    with open(q, 'rb') as fh: t.addfile(i, fh)
        gz.close(); p.stdin.close()
    except OSError as e: err = 'the copy broke off: %r ' % (e,)
    p.stdout.read(); rc = p.wait(); th.join(10)
    return subprocess.CompletedProcess(a, rc or (1 if err else 0), '', err + (said[0] if said else b'').decode('utf-8', 'replace'))
def job(name, cmd, paths, timeout=None):
    """what ub.sh did for one host: PATHS go to ~/bsp_ci/agents/NAME of the judge machine, CMD runs there (nice 19); the output comes as it is made; returns the exit code"""
    if not re.fullmatch(r'\w+', name): raise ValueError(name)
    d = '~/bsp_ci/agents/' + name; r = put(paths, d) if paths else None
    if r and r.returncode: print('INFRA: upload to %s: %s' % (where(), r.stderr[-300:])); return 91
    p = subprocess.Popen(argv('bash -s'), stdin=subprocess.PIPE)
    try: p.stdin.write(script('cd %s || exit 92\nrenice -n $NICE $$ > /dev/null\n%s' % (d, cmd.replace('\r', ''))).encode('utf-8')); p.stdin.close()
    except OSError: pass
    return p.wait(timeout)
def where():
    try: return hops()[-1]
    except NoHost as e: return 'no judge machine'
def selftest():
    os.environ['BSP_FORWARD_ONLY'] = 'play,big'
    a = argv('bash -s', ['me@jump', 'far'])
    assert a[-2] == 'me@jump' and a[-1].split()[0] == 'ssh' and a[-1].endswith("far 'bash -s'"), a
    assert argv('bash -s', ['far'])[-2:] == ['far', 'bash -s']
    three = argv('x y', ['a', 'b', 'c'])[-1]; assert shlex.split(shlex.split(three)[-1])[-1] == 'x y', three
    for t in ('me@play', 'x > big', '', None if not setting('BSP_JUDGE') else ' > '):
        try: hops(t); raise AssertionError('planted: %r must be refused' % t)
        except NoHost: pass
    assert hops('u@play > far') == ['u@play', 'far']
    class F:
        n = 0
        def write(self, b): F.n += len(b)
    t0 = time.monotonic(); _Slow(F(), 1).write(b'x' * 500000); assert 0.45 < time.monotonic() - t0 and F.n == 500000, 'planted: 0.5 MB at 1 MB/s must take half a second'
    print('judge_host selftest ok: 1, 2 and 3 hops; 4 plants refused (the play machine as judge, no host); the copy speed holds')
if __name__ == '__main__':
    a = sys.argv[1:]
    if a[:1] == ['selftest']: selftest()
    elif a[:1] == ['show']: print('%s; %d threads, %g MB/s, %g GB stay free' % (' > '.join(hops()), threads(), rate(), min_free()))
    elif a[:1] == ['run'] and len(a) == 2: r = ssh(a[1]); sys.stdout.write(r.stdout); sys.stderr.write(r.stderr); sys.exit(r.returncode)
    elif a[:1] == ['put'] and len(a) > 2: r = put(a[2:], a[1]); sys.stderr.write(r.stderr); sys.exit(r.returncode)
    elif a[:1] == ['job'] and len(a) > 1:
        try: sys.exit(job(a[1], sys.stdin.buffer.read().decode('utf-8'), a[2:]))
        except NoHost as e: print('INFRA: %s' % e); sys.exit(2)
    else: print(__doc__); sys.exit(2)
