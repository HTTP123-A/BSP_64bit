"""test_kitv.py - kitv 24.12: the versioned kit (kit_select.py) on a TEMP kit (never D:/BSP_work/kit itself, never a real machine or lock).

  python -B tools/kit/test_kitv.py [scenario ...]     exit 0 = all good (about 2 min, light: two git archives, a fake local machine)

The temp kit is laid out like the real one: its tools/... = the last kit before versions (OLD, default 2f3d0b36c), then v/<this commit> is installed,
`use`d and the stubs are put over the entry scripts with kit_select.py stubs --apply.
  rename    a running Git Bash script and a running python keep their OLD content when kit_select.swap renames a new file over them
            (Python's os.replace on the bash script is refused by Windows, shown for the record)
  stubs     the entry stubs run the version: bash (exec), sourced machine.sh, python as __main__ and as an imported module; a worktree copy re-execs
            through the stub into the version (no 're-exec loop' refusal)
  both      old and new code side by side on ONE machine lock (fake local machine): old holder -> new waiter BUSY, then gets it; new holder -> old
            waiter BUSY, then gets it; an old token released by the new code
  plants    PLANT a file of the version changed / a code file added -> REFUSED; PLANT current names a missing version / current missing -> REFUSED
            with a clear message; repaired -> runs again
  versions  a second version (OLD) installed and used (stubs run it), back to the new one with use; gc keeps current + the newest, keeps a
            version a process runs from, then deletes it; the shared out/ (junction target) survives"""
import os, shutil, stat, subprocess, sys, tempfile, time
HERE = os.path.dirname(os.path.abspath(__file__)); TREE = os.path.normpath(os.path.join(HERE, '..', '..')).replace('\\', '/')
sys.path.insert(0, HERE); import kit_select as KS
OLD = os.environ.get('KITV_OLD', '2f3d0b36c')
RBASE = 'D:/BSP_work/ops' if os.path.isdir('D:/BSP_work/ops') else None       # the rename proof: on the disk of the real kit
TMP = tempfile.mkdtemp(prefix='kitv_').replace('\\', '/'); K = TMP + '/kit'; W = lambda p: p.replace('/', '\\')   # the temp kit: on the faster temp disk
BASH = next((b for b in ('C:/Program Files/Git/bin/bash.exe', 'C:/Program Files/Git/usr/bin/bash.exe') if os.path.exists(b)), 'bash')
NEW = KS.git(TREE, 'rev-parse', '--short=9', 'HEAD')
bad, ok = [], []
def check(c, good, badmsg): (ok if c else bad).append(good if c else badmsg); print(('  ok   ' if c else '  BAD  ') + (good if c else badmsg), flush=True)


def archive(commit, dst, *paths):
    os.makedirs(dst, exist_ok=True)
    a = subprocess.run(['git', '-C', TREE, 'archive', '--format=tar', commit, *paths], stdout=subprocess.PIPE, check=True).stdout
    subprocess.run(['tar', '-xf', '-', '-C', dst], input=a, check=True)


os.makedirs(TMP + '/machines'); os.makedirs(TMP + '/state'); os.makedirs(TMP + '/g/out')
open(TMP + '/machines/plantl.env', 'w').write("M_NAME=plantl\nM_ROOT='%s'\nM_MODE=local\nM_SSHFILE=plantl_ssh.txt\nM_WAITERS=plantl_waiters\nM_GUARD=0\nM_PY=1\n" % W(TMP + '/root_plantl'))
ENV = dict(os.environ, BSP_KIT=K, BSP_LOCK_STATE=TMP + '/state', W4060_MACHINES_DIR=TMP + '/machines', W4060_MACHINE='plantl', G=TMP + '/g', SSHGUARD_OFF='1', PYTHONUTF8='1')
for k in ('W4060_LOCK_TOKEN', 'LENOVO_LOCK_TOKEN', 'BSP_KIT_REEXEC', 'BSP_TESTDLL_TREE'): ENV.pop(k, None)


def sh(*a, env=None, timeout=120, inp=None):
    r = subprocess.run(list(a), env=env or ENV, capture_output=True, text=True, timeout=timeout, stdin=subprocess.DEVNULL if inp is None else None, input=inp,
                       errors='replace', creationflags=0x08000000)
    return r.returncode, (r.stdout or '').strip(), (r.stderr or '').strip()


def ks(*a, **kw): return sh(sys.executable, '-B', K + '/kit_select.py', *a, **kw)
def lock(tool, *a): return sh(sys.executable, '-B', tool, *a)
STUB = K + '/tools/win4060/win4060_lock.py'


def setup():
    t0 = time.time()
    archive(OLD, K, 'tools', 'src/x64/test', 'src/x64/proto')                               # the kit before versions (its tools/... stay for running flights)
    archive(OLD, K + '/old', 'tools/win4060', 'tools/lenovo', 'tools/build')                # an OLD copy that keeps running beside the new one
    os.makedirs(K + '/out'); open(K + '/out/marker.txt', 'w').write('shared state\n')
    n = KS.install(K, 'HEAD', TREE, None); KS.use(K, n)
    rc, o, e = sh(sys.executable, '-B', HERE + '/kit_select.py', 'stubs', '--apply', '--kit', K)
    check(rc == 0 and 'replaced' in o, 'setup: v/%s installed, used, %s (%.0f s)' % (n, o.splitlines()[-1], time.time() - t0), 'setup: stubs rc %d %s %s' % (rc, o[-300:], e[-300:]))


def s_rename():
    d = tempfile.mkdtemp(prefix='tmp_kitv_rename_', dir=RBASE).replace('\\', '/')
    body = '#!/bin/bash\necho "OLD-1"\nsleep 3\necho "OLD-2"\n' + ''.join('x%d="padding %d ......................................................"\n' % (i, i) for i in range(400)) + 'sleep 2\necho "OLD-3 end"\n'
    open(d + '/run.sh', 'w', newline='\n').write(body); open(d + '/tool.py', 'w').write('import time\nprint("PY-1", flush=True)\ntime.sleep(4)\nprint("PY-2 end", flush=True)\n')
    pb = subprocess.Popen([BASH, d + '/run.sh'], stdout=open(d + '/run.out', 'w'), stderr=subprocess.STDOUT, creationflags=0x08000000)
    pp = subprocess.Popen([sys.executable, '-B', d + '/tool.py'], stdout=open(d + '/tool.out', 'w'), stderr=subprocess.STDOUT, creationflags=0x08000000)
    time.sleep(1.5)
    open(d + '/run.new', 'w', newline='\n').write('#!/bin/bash\necho "NEW must never print in the running process"\n')
    try: os.replace(d + '/run.new', d + '/run.sh'); osr = 'os.replace WORKED'
    except PermissionError: osr = 'os.replace refused (access denied) as expected'
    if os.path.exists(d + '/run.new'): KS.swap(d + '/run.new', d + '/run.sh')
    open(d + '/tool.new', 'w').write('print("NEW PY")\n'); KS.swap(d + '/tool.new', d + '/tool.py')
    pb.wait(30); pp.wait(30); ob = open(d + '/run.out').read(); op = open(d + '/tool.out').read(); now = open(d + '/run.sh').read()
    check('OLD-3 end' in ob and 'NEW' not in ob and 'NEW must' in now, 'rename: running bash kept its old file to the end, the path holds the new one (%s)' % osr,
          'rename: bash out %r, file now %r, %s' % (ob[-120:], now[:60], osr))
    check('PY-2 end' in op and 'NEW' not in op, 'rename: running python not touched', 'rename: python out %r' % op)
    shutil.rmtree(d, ignore_errors=True)


def s_stubs():
    n = NEW; v = '/v/%s/' % n
    rc, o, e = sh(BASH, K + '/tools/win4060/w4060_run.sh')
    check(rc != 0 and v + 'tools/win4060/w4060_run.sh' in e.replace('\\', '/'), 'stubs: bash stub execs the version (w4060_run.sh of %s)' % n, 'stubs: bash stub: rc %d %s' % (rc, e[-200:]))
    rc, o, e = sh(BASH, '-c', 'cd "%s/tools/win4060" && . ./machine.sh && declare -f kit_reexec | grep -c "/v/" ; echo "HERE=$HERE"' % K)
    check(rc == 0 and o.startswith('1') and v + 'tools/win4060' in o, 'stubs: sourced machine.sh = the version\'s (HERE in the version)', 'stubs: sourced: rc %d %r %s' % (rc, o, e[-200:]))
    rc, o, e = lock(STUB, 'status')
    check(rc == 0 and o.startswith('FREE'), 'stubs: python stub as __main__: status %s' % o[:40], 'stubs: python stub: rc %d %r %s' % (rc, o, e[-200:]))
    rc, o, e = sh(sys.executable, '-B', '-c', "import sys; sys.path.insert(0, r'%s/tools/win4060'); import win4060_lock as w; print(w.__file__); print(w.L.__file__)" % K)
    f = o.replace('\\', '/').splitlines()
    check(rc == 0 and len(f) == 2 and all(v in x for x in f), 'stubs: python stub imported as a module = the version\'s module (and its lenovo_lock)', 'stubs: import: rc %d %r %s' % (rc, o, e[-200:]))
    rc, o, e = sh(BASH, TREE + '/tools/win4060/w4060_run.sh', 'KITV_X', TMP + '/nopkg', env=dict(ENV, BSP_OPS_ROOT=TMP + '/ops'))   # a worktree copy: kit_reexec -> stub -> version
    e2 = (o + e).replace('\\', '/')
    check('REFUSED' not in e2 and "running the kit's" in e2 and 'no BSP64 in' in e2, 'stubs: a worktree copy re-execs through the stub into the version', 'stubs: worktree copy: rc %d %s' % (rc, e[-300:]))


def s_both():
    oldt = K + '/old/tools/win4060/win4060_lock.py'; me = str(os.getpid())
    rc, o, e = lock(STUB, 'switch'); check(rc == 0, 'both: switched (new code)', 'both: switch rc %d %s %s' % (rc, o, e[-200:]))
    rc, t1, e = lock(oldt, 'acquire', 'OLDHOLD', '--wait', '0', '--holder', me, '--lease', '600')
    check(rc == 0 and t1, 'both: OLD code took the lock', 'both: old acquire rc %d %r %s' % (rc, t1, e[-200:]))
    rc, o, e = lock(STUB, 'acquire', 'NEWWAIT', '--wait', '6', '--holder', me)
    check(rc == 3, 'both: NEW waiter BUSY while the OLD holder holds', 'both: new acquire while old holds: rc %d %r' % (rc, o))
    rc, o, e = lock(oldt, 'release', t1); rc2, t2, e2 = lock(STUB, 'acquire', 'NEWHOLD', '--wait', '6', '--holder', me)
    check(rc == 0 and rc2 == 0 and t2, 'both: OLD released, NEW took it', 'both: old release rc %d, new acquire rc %d %s' % (rc, rc2, e2[-200:]))
    rc, o, e = lock(oldt, 'acquire', 'OLDWAIT', '--wait', '6', '--holder', me)
    check(rc == 3, 'both: OLD waiter BUSY while the NEW holder holds', 'both: old acquire while new holds: rc %d %r' % (rc, o))
    rc, o, e = lock(STUB, 'release', t2); rc2, t3, e2 = lock(oldt, 'acquire', 'OLDHOLD2', '--wait', '6', '--holder', me)
    check(rc == 0 and rc2 == 0 and t3, 'both: NEW released, OLD took it', 'both: new release rc %d, old acquire rc %d %s' % (rc, rc2, e2[-200:]))
    rc, o, e = lock(STUB, 'release', t3); s = lock(STUB, 'status')[1]
    check(rc == 0 and s.startswith('FREE'), 'both: an OLD token released by the NEW code (an old runner calls the stub): FREE', 'both: cross release rc %d, status %r' % (rc, s))


def s_plants():
    vd = K + '/v/' + NEW; f = vd + '/tools/win4060/pkg_key.py'; keep = open(f, 'rb').read()
    os.chmod(f, stat.S_IWRITE | stat.S_IREAD); open(f, 'ab').write(b'# changed\n')
    rc, o, e = lock(STUB, 'status'); rc2, o2, e2 = sh(BASH, K + '/tools/win4060/w4060_run.sh', 'X', 'Y')
    check(rc == 2 and rc2 == 2 and 'changed after it was put in place' in e and 'pkg_key.py' in e2, 'plants: CHANGED file -> REFUSED (python and bash stub): %s' % e.splitlines()[-1][:150],
          'plants: changed file: rc %d/%d %s | %s' % (rc, rc2, e[-200:], e2[-200:]))
    open(f, 'wb').write(keep); os.chmod(f, stat.S_IREAD)
    rc, o, e = lock(STUB, 'status'); check(rc == 0, 'plants: file put back -> runs again', 'plants: put back: rc %d %s' % (rc, e[-200:]))
    open(vd + '/tools/win4060/evil.py', 'w').write('print(1)\n'); rc, o, e = lock(STUB, 'status'); os.remove(vd + '/tools/win4060/evil.py')
    check(rc == 2 and 'added' in e, 'plants: ADDED code file -> REFUSED', 'plants: added: rc %d %s' % (rc, e[-200:]))
    open(K + '/current', 'w').write('deadbeef0\n'); rc, o, e = lock(STUB, 'status'); rc2, o2, e2 = sh(BASH, K + '/tools/win4060/w4060_run.sh', 'X', 'Y')
    check(rc == 2 and rc2 == 2 and "names the version 'deadbeef0'" in e and 'does not exist' in e2 and NEW in e, 'plants: current names a MISSING version -> REFUSED: %s' % e.splitlines()[-1][:170],
          'plants: missing version: rc %d/%d %s' % (rc, rc2, e[-300:]))
    os.remove(K + '/current'); rc, o, e = lock(STUB, 'status')
    check(rc == 2 and 'current is missing' in e, 'plants: current MISSING -> REFUSED', 'plants: no current: rc %d %s' % (rc, e[-200:]))
    KS.use(K, NEW); rc, o, e = lock(STUB, 'status'); check(rc == 0, 'plants: use %s -> runs again' % NEW, 'plants: after use: rc %d %s' % (rc, e[-200:]))


def s_versions():
    o_ = KS.install(K, OLD, TREE, None); KS.use(K, o_)
    rc, o, e = sh(sys.executable, '-B', '-c', "import sys; sys.path.insert(0, r'%s/tools/win4060'); import win4060_lock as w; print(w.__file__)" % K)
    check(rc == 0 and '/v/%s/' % o_ in o.replace('\\', '/'), 'versions: use %s -> the stubs run it' % o_, 'versions: after use old: %r %s' % (o, e[-200:]))
    KS.use(K, NEW); rc, o, e = lock(STUB, 'status')
    check(rc == 0 and KS.current(K) == NEW, 'versions: going back = use %s' % NEW, 'versions: back: rc %d %s' % (rc, e[-200:]))
    p = subprocess.Popen([sys.executable, '-B', '-c', 'import time; time.sleep(120)', K + '/v/%s/tools/win4060/w4060_run.sh' % o_], creationflags=0x08000000)
    env = dict(ENV, BSP_KIT_GRACE_S='0'); time.sleep(1)
    rc, o, e = sh(sys.executable, '-B', K + '/kit_select.py', 'gc', '--keep', '1', '--apply', env=env)
    check(rc == 0 and 'keep   %s: 1 process' % o_ in o and os.path.isdir(K + '/v/' + o_), 'versions: gc keeps %s while a process runs from it' % o_, 'versions: gc with a user: %s %s' % (o, e[-200:]))
    rc, o, e = sh(sys.executable, '-B', K + '/kit_select.py', 'gc', '--keep', '1', '--apply')
    check(rc == 0 and 'grace' in o and os.path.isdir(K + '/v/' + o_), 'versions: gc keeps a version that was current minutes ago (grace)', 'versions: gc grace: %s' % o)
    rc, o, e = sh(sys.executable, '-B', K + '/kit_select.py', 'gc', '--keep', '1', '--apply', env=dict(env, BSP_KIT_PLANT_NOPS='1'))
    check(rc == 0 and 'UNKNOWN' in o and os.path.isdir(K + '/v/' + o_), 'versions: PLANT the process query returns nothing -> UNKNOWN, nothing deleted (never "quiet")',
          'versions: gc with no process list: %s %s' % (o, e[-200:]))
    p.kill(); p.wait(); time.sleep(1)
    rc, o, e = sh(sys.executable, '-B', K + '/kit_select.py', 'gc', '--keep', '1', '--apply', env=env)
    check(rc == 0 and 'deleted %s' % o_ in o and not os.path.exists(K + '/v/' + o_) and os.path.isdir(K + '/v/' + NEW) and os.path.exists(K + '/out/marker.txt'),
          'versions: gc deleted %s (no process), kept current %s, the shared out/ survives' % (o_, NEW), 'versions: gc: %s %s' % (o, e[-200:]))


def cleanup():
    for d in (K + '/v/' + n for n in KS.versions(K)):
        if os.path.lexists(d + '/out'): os.rmdir(d + '/out')       # the junction first: never through it
    for root, ds, fs in os.walk(TMP):
        for f in fs:
            try: os.chmod(os.path.join(root, f), stat.S_IWRITE | stat.S_IREAD)
            except OSError: pass
    shutil.rmtree(TMP, ignore_errors=True)


if __name__ == '__main__':
    want = sys.argv[1:] or ['rename', 'stubs', 'both', 'plants', 'versions']
    try:
        setup()
        for s in want: print('== ' + s, flush=True); globals()['s_' + s]()
    except Exception as x:
        import traceback; traceback.print_exc(); bad.append('exception %r' % x)
    finally:
        if os.environ.get('KITV_KEEP'): print('kept ' + TMP)
        else: cleanup()
    print('\n%d ok, %d BAD' % (len(ok), len(bad)))
    for b in bad: print('  BAD ' + b)
    sys.exit(1 if bad else 0)
