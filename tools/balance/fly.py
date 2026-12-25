"""fly.py - hidden auto-play flights of missions on the A40, with the numbers a balance change is judged by: won / lost, how fast, what was left.
  python -B fly.py VARIANT RUNS ID [ID ..] [--speed 4] [--fresh]    VARIANT = folder WORK/var/VARIANT with the changed game files ('before' = none)
  python -B fly.py VARIANT --table                                   the verdict lines again
  python -B fly.py --setup                                           once: package copy and data layer on the A40
A flight that has its verdict is kept (start again to go on; --fresh = all of this VARIANT's named missions again). Results: WORK/flights/VARIANT/.
Tools on the A40 in /dev/shm/ng2bal (a40_run.py). The jump host only passes the connection on: nothing is stored or started there."""
import base64, io, os, re, subprocess, sys, tarfile, time
HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
WORK = os.environ.get('BAL_WORK', 'D:/BSP_work/ng2_balance'); LAYER = os.environ.get('BAL_LAYER', 'D:/BSP_work/ultra_t3data')
GAME = 'C:/BSP/BSP_Source/out/game'; ROOT = '/dev/shm/ng2bal'; A40 = 'PowerEdge-R760xa'


def remote(cmd, data=b'', timeout=600):
    jump, a40 = open('C:/BSP/g2d_wt/out/a40_ssh.txt').read().split()[:2]
    guard = '[ "$(hostname)" = %s ] || { echo "REFUSED: this is $(hostname)" >&2; exit 97; }; cd ~ || exit 97\n' % A40
    b = base64.b64encode((guard + cmd).encode()).decode(); o = '-o BatchMode=yes -o ConnectTimeout=20 -o ServerAliveInterval=30 -o LogLevel=ERROR'
    r = subprocess.run(['ssh', *o.split(), jump, 'ssh %s %s \'bash -c "$(echo %s | base64 -d)"\'' % (o, a40, b)], input=data, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, timeout=timeout)
    return r.returncode, r.stdout.decode('utf-8', 'replace')


def must(cmd, data=b''):
    rc, out = remote(cmd, data)
    if rc: raise SystemExit('A40: exit %d %s' % (rc, out[-500:]))
    return out


def find(rel, roots):
    """rel under the first root that has it, whatever the case of its letters"""
    for r in roots:
        p = r
        for part in rel.split('/'):
            hit = [x for x in (os.listdir(p) if os.path.isdir(p) else []) if x.lower() == part.lower()]
            if not hit: break
            p += '/' + hit[0]
        else: return p, p[len(r) + 1:]
    raise SystemExit('fly: no %s' % rel)


def add(tf, name, b):
    ti = tarfile.TarInfo(name); ti.size = len(b); ti.mode = 0o644; ti.mtime = int(time.time()); tf.addfile(ti, io.BytesIO(b))


def setup():
    buf = io.BytesIO(); base = LAYER + '/quick_overlay'
    with tarfile.open(fileobj=buf, mode='w:gz') as tf:
        for l in open(LAYER + '/quick_changes.tsv', encoding='utf-8').read().splitlines()[1:]: tf.add(base + '/' + l.split('\t')[1], 'base/' + l.split('\t')[1])
    print(must('mkdir -p %s && cd %s && tar xzf - && { [ -d pkg ] || cp -a /dev/shm/sweep146/fixpkg pkg; } && ./pkg/bsp.sh --selftest 2>&1 | tail -1; du -sh %s' % (ROOT, ROOT, ROOT), buf.getvalue()))


def main():
    a = sys.argv[1:]
    if a == ['--setup']: return setup()
    speed = 4
    if '--speed' in a: i = a.index('--speed'); speed = int(a[i + 1]); del a[i:i + 2]
    fresh = '--fresh' in a; a = [x for x in a if x != '--fresh']; var = a[0]
    if not re.fullmatch(r'[A-Za-z0-9_.-]+', var): raise SystemExit('VARIANT: letters, digits, _ . -')
    job = '%s/jobs/%s' % (ROOT, var); out = '%s/flights/%s' % (WORK, var)
    if a[1:] != ['--table']:
        from missions import M
        runs = int(a[1]); ids = a[2:]; vd = '%s/var/%s' % (WORK, var); os.makedirs(vd, exist_ok=True); buf = io.BytesIO(); play = ','.join(str(M[i]['play']) for i in ids)
        with tarfile.open(fileobj=buf, mode='w:gz') as tf:
            add(tf, 'a40_run.py', open(HERE + '/a40_run.py', 'rb').read().replace(b'\r\n', b'\n')); add(tf, 'var/.v', b'')
            for d, _, fs in os.walk(vd):
                for f in fs: p = os.path.join(d, f).replace('\\', '/'); add(tf, 'var/' + p[len(vd) + 1:], open(p, 'rb').read())
            bot = open(HERE + '/autoplay.lua', 'rb').read()
            for i in ids:
                p, rel = find(M[i]['script'], [vd, LAYER + '/quick_overlay', GAME])
                add(tf, 'tail/%s/%s' % (i, rel), open(p, 'rb').read() + ('\r\nBAL = { id = "%s", %s }\r\n' % (i, M[i]['bal'])).encode() + bot)
        drop = 'rm -rf ' + ' '.join('%s/out/%s_r*' % (job, i) for i in ids) + ';' if fresh else ''
        tag = '%s_%d' % ('_'.join(ids)[:60], os.getpid())
        must('mkdir -p %s && cd %s && %s rm -rf var && tar xzf - && (setsid nohup python3 -I a40_run.py %s %s %d %d %s > log_%s.txt 2>&1 &) ; sleep 1' % (job, job, drop, job, play, speed, runs, ' '.join(ids), tag), buf.getvalue())
        while True:
            time.sleep(20); rc, t = remote('cat %s/log_%s.txt; pgrep -f "[a]40_run.py %s .*%s" > /dev/null || echo ENDED' % (job, tag, job, ' '.join(ids)), timeout=90)
            if rc == 0 and ('finished' in t or 'ENDED' in t): break
        if 'finished' not in t: print('RUNNER STOPPED:', t[-800:])
    os.makedirs(out, exist_ok=True)
    must('cd %s/out && tar czf - --ignore-failed-read */done.txt */out.txt */hits.txt 2>/dev/null | base64 -w0 > ../r.b64; true' % job)
    b = must('cat %s/r.b64' % job)
    with tarfile.open(fileobj=io.BytesIO(base64.b64decode(b))) as tf: tf.extractall(out, filter='data')
    for d in sorted(os.listdir(out)):
        p = '%s/%s/done.txt' % (out, d)
        if os.path.exists(p): print(open(p).read().strip())


if __name__ == '__main__': main()
