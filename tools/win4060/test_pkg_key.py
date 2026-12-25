"""test_pkg_key.py - the name of a flight package (pkg_key.py), and no command of a shell script behind a '#'. Temp folders only; every system.

  python -B tools/win4060/test_pkg_key.py      exit 0 = every rule holds
  content   two packages with the same SHA256.txt and file names: another script, boot file, .ini or file name = another key; a log elsewhere = the same key
  one       w4060_run.sh and the release kit (flights.py pkg_id) ask pkg_key.py: the same key
  cache     kitv 24.12: a big file changed with a new mtime = a new key (from the cache path); PLANT a big file changed with its OLD size and mtime: the
            cached key misses it, --full catches it, and w4060_run.sh runs --full before it stages; a script of user/scripts with its old mtime: caught always
  swallowed no line of a .sh in the tree has an assignment VAR=$(...) at the end of a comment that follows a command; plant: the line of 0f8aaf459"""
import os, re, shutil, subprocess, sys, tempfile
HERE = os.path.dirname(os.path.abspath(__file__)); ROOT = os.path.normpath(os.path.join(HERE, '..', '..')); sys.path.insert(0, HERE); import pkg_key
TMP = tempfile.mkdtemp(prefix='pkg_key_'); bad = []
SWALLOWED = re.compile(r'''^[^#]*\S\s+#.*?(?<![\w`'"])[A-Za-z_]\w*=\$\(\S+ .*\)\s*(?:$|;|&&)''')
PLANT = '''VAR=$(cd "$PK/BSP64" && { find user -type f; });   # one cd: bin/*.ini left the key VAR=$(cd "$PK/BSP64" && printf '%s\\n' "$VAR" | sort -u)'''


def check(ok, what): print('%s %s' % ('ok  ' if ok else 'FAIL', what)); ok or bad.append(what)
def package(name, **change):
    files = {'SHA256.txt': 'x', 'BSP64/' + pkg_key.EXE: 'exe', 'BSP64/user/scripts/m.lua': 'a', 'BSP64/user/B.txt': '', 'BSP64/bin/boot/live.ini': '1', 'BSP64/bin/a.ini': '1', 'BSP64/bin/test/test.ini': '1'}
    files.update(change)
    for f, t in files.items():
        p = '%s/%s/%s' % (TMP, name, f); os.makedirs(os.path.dirname(p), exist_ok=True)
        with open(p, 'w', newline='') as h: h.write(t)
    return TMP + '/' + name


def main():
    p = package('p'); k = pkg_key.key(p); check(len(k) == 12 and pkg_key.key(package('same')) == k, 'content: equal packages, one key ' + k)
    for i, f in enumerate(('user/scripts/m.lua', 'bin/boot/live.ini', 'bin/a.ini', 'bin/test/test.ini', 'user/new.txt')):
        check(pkg_key.key(package('v%d' % i, **{'BSP64/' + f: 'other'})) != k, 'content: another %s = another key' % f)
    check(pkg_key.key(package('log', **{'BSP64/bin/test/x.log': 'y'})) == k, 'content: a file that is none of the variant = the same key')
    q = package('noexe'); os.remove(q + '/SHA256.txt'); a = pkg_key.key(q)
    with open(q + '/BSP64/' + pkg_key.EXE, 'w') as f: f.write('exe2')
    check(pkg_key.key(q) != a, 'content: without SHA256.txt the exe counts')
    with open(HERE + '/w4060_run.sh', encoding='utf-8') as f: run = [l for l in f if l.startswith('H=')]
    bash = next((b for b in ('C:/Program Files/Git/bin/bash.exe', 'C:/Program Files/Git/usr/bin/bash.exe') if os.path.exists(b)), 'bash')   # Git Bash, never WSL's
    r = subprocess.run([bash, '-c', 'say() { echo "$*"; }; python() { "$PY" "$@"; }\n%s\necho "$H"' % ''.join(run).split('; RP=')[0]], capture_output=True, text=True,
                       env=dict(os.environ, HERE=HERE.replace('\\', '/'), PK=p.replace('\\', '/'), PY=sys.executable.replace('\\', '/')))
    check(len(run) == 1 and r.stdout.strip() == k, 'one: w4060_run.sh names it %s %s' % (r.stdout.strip(), r.stderr[-200:]))
    sys.path.insert(0, ROOT + '/tools/release'); import flights
    check(flights.pkg_id(p) == k, 'one: flights.py names it ' + flights.pkg_id(p))
    big = 'BSP64/user/data/big.bin'; c = package('cache', **{big: 'a' * (pkg_key.ALWAYS + 10)}); f = c + '/' + big; k1 = pkg_key.key(c)
    check(os.path.exists(c + '/.pkg_key_cache.json') and pkg_key.key(c) == k1, 'cache: written beside the package, the same key from it')
    st = os.stat(f)
    with open(f, 'w', newline='') as h: h.write('b' * (pkg_key.ALWAYS + 10))
    os.utime(f, ns=(st.st_atime_ns, st.st_mtime_ns + 2_000_000_000)); k2 = pkg_key.key(c)
    check(k2 != k1, 'cache: a big file with other content and a new mtime = a new key')
    st = os.stat(f)
    with open(f, 'w', newline='') as h: h.write('c' * (pkg_key.ALWAYS + 10))
    os.utime(f, ns=(st.st_atime_ns, st.st_mtime_ns)); k3 = pkg_key.key(c); k4 = pkg_key.key(c, full=True)
    check(k3 == k2 and k4 not in (k2, k1), 'cache: PLANT big file changed with its old size + mtime: the cache misses it (%s), --full catches it (%s)' % (k3, k4))
    with open(HERE + '/w4060_run.sh', encoding='utf-8') as h: runsh = h.read()
    check('pkg_key.py" --full "$PK"' in runsh, 'cache: w4060_run.sh runs pkg_key --full before it stages a package')
    s = c + '/BSP64/user/scripts/m.lua'; st = os.stat(s); k5 = pkg_key.key(c)
    with open(s, 'w', newline='') as h: h.write('z')
    os.utime(s, ns=(st.st_atime_ns, st.st_mtime_ns)); check(pkg_key.key(c) != k5, 'cache: a script of user/scripts changed with its old mtime: caught without --full')
    check(bool(SWALLOWED.match(PLANT)), 'swallowed: plant caught'); n = 0
    for f in subprocess.run(['git', '-C', ROOT, 'ls-files', '*.sh'], capture_output=True, text=True).stdout.splitlines():
        if not os.path.isfile(ROOT + '/' + f): continue
        n += 1
        with open(ROOT + '/' + f, encoding='utf-8', errors='replace') as h:
            for i, l in enumerate(h, 1):
                if SWALLOWED.match(l.rstrip('\r\n')): check(False, 'swallowed: %s:%d a command behind a #' % (f, i))
    check(n > 50, 'swallowed: %d shell scripts read' % n)
    print('test_pkg_key: ' + ('FAIL (%d)' % len(bad) if bad else 'PASS')); return 1 if bad else 0


if __name__ == '__main__':
    try: rc = main()
    finally: shutil.rmtree(TMP, ignore_errors=True)
    sys.exit(rc)
