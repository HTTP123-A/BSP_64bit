"""pctest.py - the one way from the main PC to pctest (Linux test machine, RTX 2080 Ti) for the flight scripts (flight_linux 24.12).

  python -B pctest.py run CMD                    runs CMD in bash on pctest; stdin, stdout, exit code go through
  python -B pctest.py put RDIR FILE...           files -> ~/RDIR on pctest (sha256 compared there; .sh / .py lose a CR)
  python -B pctest.py get RDIR LDIR NAME...      files / folders of ~/RDIR -> LDIR; a missing NAME is named on stderr, exit 1
  python -B pctest.py kit NAME FILE...           the tools FILE... once per machine: ~/bsp_kit/kit/current/NAME (STORAGE_POLICY.md); prints that path
  python -B pctest.py machine NAME               exit 2 with the reason unless NAME is pctest
  python -B pctest.py selftest                   with a fake ssh: quoting, the machine test, refusals, a lost connection (7 plants)

big (the ssh jump host) is the owner's play machine: NOTHING is stored or started there. This PC's key is not known on pctest, so a plain ProxyJump
is refused; the call is  ssh <jump> "ssh pctest ...", the data go through stdin / stdout of that one connection. CMD travels as base64 and tests the
machine's name first: a quoting slip cannot leave a part of it running on the jump host. tools/checks/big_write_check.py keeps other ways out.
Jump host: first word of <G>/out/big_ssh.txt or a40_ssh.txt (G = flight tree, default C:/BSP/g2d_wt; not in git, never printed).
"""
import base64, hashlib, io, os, shlex, subprocess, sys, tarfile, time

HOST, WRONG = 'pctest', 97
OPTS = ['-o', 'BatchMode=yes', '-o', 'ConnectTimeout=20', '-o', 'ServerAliveInterval=30', '-o', 'LogLevel=ERROR']
SSH = ['ssh']                                      # selftest: a fake
KIT = 'bsp_kit/kit/current'
PAUSE = 15                                         # seconds between two tries of a lost connection


def jump():
    out = os.path.join(os.environ.get('G') or 'C:/BSP/g2d_wt', 'out')
    for f in ('big_ssh.txt', 'a40_ssh.txt'):
        p = os.path.join(out, f)
        if os.path.exists(p):
            w = open(p).read().split()
            if w: return w[0]
    raise SystemExit('pctest: no jump host (out/big_ssh.txt of the flight tree)')


def refuse(name):
    """'' for pctest, else why not"""
    if name == HOST: return ''
    if name == 'big': return "REFUSED: big is the owner's play machine: nothing is stored or started there (ssh jump host only). Use pctest."
    return "REFUSED: machine '%s': these flights run on pctest only" % name


def command(cmd):
    guard = '[ "$(hostname)" = %s ] || { echo "REFUSED: this is $(hostname), not %s" >&2; exit %d; }; cd ~ || exit %d\n' % (HOST, HOST, WRONG, WRONG)
    b = base64.b64encode((guard + cmd.replace('\r\n', '\n')).encode()).decode()
    return SSH + OPTS + [jump(), 'ssh %s %s \'bash -c "$(echo %s | base64 -d)"\'' % (' '.join(OPTS), HOST, b)]


def run(cmd, data=None, capture=False, **kw):
    """CompletedProcess; data = bytes for stdin (None: this process's stdin)"""
    if data is not None: kw['input'] = data
    return subprocess.run(command(cmd), stdout=subprocess.PIPE if capture else None, stderr=subprocess.PIPE if capture else None, **kw)


def steady(cmd, data=b'', tries=4):
    """run() for a step that may be done twice (test, copy): a lost connection (ssh exit 255) is tried again. Never for a flight: it could start two games"""
    for i in range(tries):
        r = run(cmd, data, True)
        if r.returncode != 255: break
        if i < tries - 1: time.sleep(PAUSE)
    return r


def content(p):
    b = open(p, 'rb').read()
    return b.replace(b'\r\n', b'\n') if p.endswith(('.sh', '.py')) else b


def put(rdir, files, tries=3):
    """0, or the exit code of the last try. pctest's memory is not reliable (rt_lane_pctest.sh): compared by sha256, sent again when different"""
    buf, sums = io.BytesIO(), ''
    names = [os.path.basename(f) for f in files]
    if len(set(names)) != len(names): raise SystemExit('pctest put: two files of one name')
    with tarfile.open(fileobj=buf, mode='w') as tf:
        for f, n in zip(files, names):
            b = content(f); ti = tarfile.TarInfo(n); ti.size = len(b); ti.mode = 0o755 if n.endswith('.sh') else 0o644
            tf.addfile(ti, io.BytesIO(b)); sums += '%s  %s\n' % (hashlib.sha256(b).hexdigest(), n)
    q = shlex.quote(rdir)
    for _ in range(tries):
        r = steady('mkdir -p %s && tar -xmf - -C %s && cd %s && printf %%s %s | sha256sum -c --quiet' % (q, q, q, shlex.quote(sums)), buf.getvalue())
        if r.returncode in (0, WRONG): break
    if r.returncode: sys.stderr.write((r.stdout + r.stderr).decode('utf-8', 'replace')[-600:])
    return r.returncode


def get(rdir, ldir, names):
    """[names that are not there]; anything else wrong = SystemExit"""
    os.makedirs(ldir, exist_ok=True)
    r = steady('cd %s || exit 3; L=(); for n in %s; do [ -e "$n" ] && L+=("$n"); done; [ ${#L[@]} = 0 ] || tar -cf - "${L[@]}"' % (shlex.quote(rdir), ' '.join(map(shlex.quote, names))))
    if r.returncode: raise SystemExit('pctest get %s: exit %d %s' % (rdir, r.returncode, r.stderr.decode('utf-8', 'replace')[-300:]))
    if r.stdout:
        with tarfile.open(fileobj=io.BytesIO(r.stdout)) as tf: tf.extractall(ldir, filter='data')
    return [n for n in names if not os.path.exists(os.path.join(ldir, n))]


def kit(name, files):
    """the tool folder NAME of the machine's kit = exactly FILES; replaced only when it differs (a running flight keeps the old files: rename)"""
    new = '%s/.%s.new%d' % (KIT, name, os.getpid())
    r = steady('test -d %s/' % KIT)
    if r.returncode: raise SystemExit('pctest kit: exit %d, no ~/%s? %s' % (r.returncode, KIT, r.stderr.decode('utf-8', 'replace')[-300:]))
    if put(new, files): raise SystemExit('pctest kit: copy failed')
    n = shlex.quote(name)
    r = steady('cd %s && N=%s && T=%s && if [ -d "$N" ] && diff -rq -x __pycache__ "$N" "$T" > /dev/null; then rm -r "$T"; else [ ! -d "$N" ] || mv "$N" "$T.old"; mv "$T" "$N" && rm -rf "$T.old"; fi'
            % (KIT, n, shlex.quote(os.path.basename(new))))
    if r.returncode: raise SystemExit('pctest kit: %s' % r.stderr.decode('utf-8', 'replace')[-300:])
    return '%s/%s' % (KIT, name)


def selftest():
    """a fake ssh = python that runs the inner command in the local bash with a fake hostname; the outer call must hold nothing but the inner ssh"""
    import re, shutil, tempfile
    global SSH, jump, PAUSE
    bash = next((b for b in ('C:/Program Files/Git/bin/bash.exe', shutil.which('bash') or '') if b and os.path.exists(b)), None)
    if not bash: print('pctest selftest: no bash'); return 1
    keep, bad = (SSH, jump, PAUSE), []; d = tempfile.mkdtemp(prefix='pctest_self_'); home = os.path.join(d, 'home').replace('\\', '/'); os.makedirs(home + '/' + KIT)
    fake = os.path.join(d, 'fake.py')
    open(fake, 'w').write('''import os, subprocess, sys
a = sys.argv[1:]; host = [x for i, x in enumerate(a) if not (x == '-o' or (i and a[i - 1] == '-o'))]
down = int(os.environ.get('FAKE_DOWN') or 0); n = os.path.join(os.environ['FAKE_HOME'], '..', 'calls')
open(n, 'a').write('x')
if os.path.getsize(n) <= down: sys.exit(255)
assert len(host) == 2 and host[0] == 'JUMP', host
name, inner = os.environ['FAKE_NAME'], host[1]
import re
m = re.fullmatch(r"ssh (?:-o \\S+ )+pctest '(.*)'", inner)
if not m: print('OUTER', inner); sys.exit(98)
e = dict(os.environ, HOME=os.environ['FAKE_HOME'])
sys.exit(subprocess.run([os.environ['FAKE_BASH'], '-c', 'hostname() { echo %s; }; export -f hostname; ' % name + m.group(1)], env=e).returncode)
''')
    try:
        PAUSE = 0; SSH = [sys.executable, '-B', fake]; jump = lambda: 'JUMP'
        os.environ.update(FAKE_NAME='pctest', FAKE_HOME=home, FAKE_BASH=bash)
        nasty = "printf '%s|' \"a b\" 'c;d' \"it's\" '$HOME' \"$((1+1))\" 'x\ny' '\"q\"' \\; '&& rm'"
        r = run(nasty, b'', True)
        if r.stdout != b"a b|c;d|it's|$HOME|2|x\ny|\"q\"|;|&& rm|": bad.append('quoting: %r %r' % (r.stdout, r.stderr[-200:]))
        if run('cat; exit 5', b'\x00\xff\n', True).returncode != 5: bad.append('exit code')
        if run('cat', b'\x00\xff\n', True).stdout != b'\x00\xff\n': bad.append('stdin')
        a = os.path.join(d, 'a.sh'); open(a, 'wb').write(b'echo 1\r\n'); b = os.path.join(d, 'b.bin'); open(b, 'wb').write(b'\r\n\x00')
        if put('x/y z', [a, b]) or open(home + '/x/y z/a.sh', 'rb').read() != b'echo 1\n' or open(home + '/x/y z/b.bin', 'rb').read() != b'\r\n\x00': bad.append('put')
        if get('x/y z', os.path.join(d, 'back'), ['b.bin', 'none']) != ['none'] or not os.path.exists(os.path.join(d, 'back', 'b.bin')): bad.append('get')
        kit('t', [a]); kit('t', [a]); kit('t', [b])
        if os.listdir(home + '/' + KIT) != ['t'] or os.listdir(home + '/' + KIT + '/t') != ['b.bin']: bad.append('kit %s' % os.listdir(home + '/' + KIT))
        # plants
        P = {}; calls = os.path.join(d, 'calls'); os.environ['FAKE_DOWN'] = '2'; os.remove(calls)
        P['connection lost twice'] = put('down', [b]) == 0 and os.path.getsize(calls) == 3
        os.environ['FAKE_DOWN'] = '1'; os.remove(calls); P['a flight is not repeated'] = run('true', b'', True).returncode == 255 and os.path.getsize(calls) == 1
        os.environ['FAKE_DOWN'] = '0'
        os.environ['FAKE_NAME'] = 'jumphost'
        r = run('touch %s/ran_here' % home, b'', True); P['wrong machine'] = r.returncode == WRONG and not os.path.exists(home + '/ran_here')
        P['put on the wrong machine'] = put('w', [a]) == WRONG and not os.path.exists(home + '/w')
        os.environ['FAKE_NAME'] = 'pctest'
        c = content; globals()['content'] = lambda p: b'A' * 4
        real = hashlib.sha256; hashlib.sha256 = lambda b=b'': real(b + b'!')
        try: P['broken copy'] = put('v', [b], 1) != 0
        finally: hashlib.sha256 = real; globals()['content'] = c
        P['target big'] = 'play machine' in refuse('big'); P['target main'] = bool(refuse('main')) and not refuse('pctest')
        for n, ok in P.items(): print('  plant %-26s %s' % (n, 'caught' if ok else 'MISSED')); bad += [] if ok else ['plant ' + n]
    finally:
        (SSH, jump, PAUSE) = keep; os.environ.pop('FAKE_DOWN', None); shutil.rmtree(d, ignore_errors=True)
    for x in bad: print('FAIL', x)
    print('pctest selftest: %s (quoting, exit code, stdin, put, get, kit, %d plants)' % ('FAIL' if bad else 'PASS', len(P))); return 1 if bad else 0


def main(a):
    if not a or a[0] not in ('run', 'put', 'get', 'kit', 'machine', 'selftest') or (a[0] in ('put', 'kit') and len(a) < 3) or (a[0] == 'get' and len(a) < 4): print(__doc__); return 2
    if a[0] == 'run':
        r = steady(':')                            # the way is open and leads to pctest; then CMD once
        if r.returncode: sys.stderr.write(r.stderr.decode('utf-8', 'replace')[-300:]); return r.returncode
        return run(' '.join(a[1:])).returncode
    if a[0] == 'put': return put(a[1], a[2:])
    if a[0] == 'get':
        miss = get(a[1], a[2], a[3:])
        if miss: print('pctest get: not there: ' + ' '.join(miss), file=sys.stderr)
        return 1 if miss else 0
    if a[0] == 'kit': print('~/' + kit(a[1], a[2:])); return 0
    if a[0] == 'machine':
        why = refuse(a[1] if len(a) > 1 else '')
        if why: print(why)
        return 2 if why else 0
    return selftest()


if __name__ == '__main__': sys.exit(main(sys.argv[1:]))
