"""kit_select.py - the VERSIONED flight kit (kitv 24.12, TRAIN.md rule 15). The kit can change while flights run, without waiting for a quiet moment.

<kit> = D:/BSP_work/kit (BSP_KIT; the folder of this file when it holds 'current' or 'v'):
  <kit>/v/<commit>/    ONE complete kit version: tools/, src/x64/test, src/x64/proto, docs/ of that commit + the kit's untracked machine files. Put in place
                       ONCE by `install` and never changed: read-only files + the hash list KIT_FILES.sha256. Its out/ is a junction to <kit>/out (the shared
                       state of every version: ssh files, ssh_rate, testdll, results).
  <kit>/current        one line: the name of the active version.
  <kit>/kit_select.py  a copy of this file; the entry stubs call it.
  <kit>/tools/...      the ENTRY scripts are stubs (see ENTRIES). Each one reads `current` once at start, checks that version, and then runs the same script of
                       that version by its full path. A bash script is run with exec, the sourced machine.sh is sourced, and a python script is run in the
                       same process, also when it is imported. Everything a version runs then comes from its own folder. Every other file at <kit>/tools/...
                       is the last kit before versions (2f3d0b36c); it stays for the flights that started from it.
Commands (python -B kit_select.py ...):
  path REL             the full path of REL in the current version (checked). REFUSED (exit 2, with a clear message) when `current` is missing, when it
                       names a missing version, or when that version was changed after it was put in place.
  dir                  the current version's folder (checked)
  status               current, the versions, their check, and the processes running from each
  install COMMIT [--repo R] [--extras-from DIR]   add v/<short commit>; refused when it exists (a new commit = a new version)
  use NAME             check NAME in full (every hash), then replace `current` atomically. Going back = `use` the old name.
  gc [--keep N] [--apply]   keep the current version and the newest N-1 others (default N=2), delete the rest. Never deleted: a version that was current in the last
                       12 h (BSP_KIT_GRACE_S), or one that a process runs from.
  stubs [--apply]      write the stubs over the kit's entry scripts: a new file beside the old one, then Git Bash `mv -f` over it. Proven 24.12 on D: a
                       running Git Bash script keeps reading its old file, and a running python is not touched. Python's os.replace is REFUSED on a file
                       that a running bash holds, so it is never used for this.
  verify NAME          full hash check of one version
The check of `path` / `dir` hashes only the files whose size or time changed since the last good check (<kit>/v/.<name>.ok.json), so it stays fast."""
import hashlib, io, json, os, re, shutil, stat, subprocess, sys, tarfile, time

SPARSE = ('tools', 'src/x64/test', 'src/x64/proto', 'docs')
LIST, INFO = 'KIT_FILES.sha256', 'KIT_VERSION.txt'
CODE = ('.py', '.sh', '.ps1', '.psm1', '.lua', '.bat', '.cmd', '.env')     # an ADDED file of these kinds refuses a version (other added files are ignored)
GRACE_S = int(os.environ.get('BSP_KIT_GRACE_S', str(12 * 3600)))
# (path in the kit, kind): x = bash script run as a program, src = bash file that is sourced, py = python (run or imported)
ENTRIES = [('tools/win4060/w4060_run.sh', 'x'), ('tools/win4060/fly_any.sh', 'x'), ('tools/win4060/fly_queue.sh', 'x'), ('tools/win4060/w4060_sync.sh', 'x'),
           ('tools/win4060/flights/*.sh', 'x'), ('tools/win4060/machine.sh', 'src'), ('tools/win4060/win4060_lock.py', 'py'),
           ('tools/win4060/machines_status.py', 'py'), ('tools/win4060/main_gate.py', 'py'), ('tools/lenovo/lenovo_lock.py', 'py')]
MARK = 'KIT STUB (kitv 24.12'
MV = next((m for m in ('C:/Program Files/Git/usr/bin/mv.exe', 'C:/Program Files/Git/bin/mv.exe') if os.path.exists(m)), 'mv')


class Refused(Exception): pass


def refuse(msg):
    sys.stderr.write('kit: REFUSED: %s (TRAIN.md rule 15)\n' % msg); sys.stderr.flush(); sys.exit(2)


def kitroot():
    here = os.path.dirname(os.path.abspath(__file__))
    if os.path.exists(os.path.join(here, 'current')) or os.path.isdir(os.path.join(here, 'v')): return here.replace('\\', '/')
    return (os.environ.get('BSP_KIT') or 'D:/BSP_work/kit').replace('\\', '/')


def versions(k):
    d = os.path.join(k, 'v')
    return sorted(n for n in os.listdir(d) if not n.startswith('.') and os.path.isdir(os.path.join(d, n))) if os.path.isdir(d) else []


def current(k):
    f = os.path.join(k, 'current'); have = ', '.join(versions(k)) or 'none'
    try:
        with open(f, encoding='utf-8') as h: n = h.read().strip()
    except OSError: raise Refused('%s/current is missing: there is no active kit version. Versions here: %s' % (k, have))
    if not re.fullmatch(r'[0-9A-Za-z._-]{1,64}', n): raise Refused('%s/current does not name a version (%r). Versions here: %s' % (k, n[:40], have))
    if not os.path.isdir(os.path.join(k, 'v', n)):
        raise Refused("%s/current names the version '%s', but %s/v/%s does not exist. Versions here: %s. Put one of them in current: "
                      "python -B %s/kit_select.py use NAME" % (k, n, k, n, have, k))
    return n


def scan(vd):
    """{rel: (size, mtime_ns)} of every file of a version folder; out/ (the junction to the shared state) and __pycache__ are skipped"""
    r, todo = {}, ['']
    while todo:
        rel = todo.pop()
        with os.scandir(os.path.join(vd, rel) if rel else vd) as it:
            for e in it:
                p = rel + '/' + e.name if rel else e.name
                if e.is_dir(follow_symlinks=False) or e.is_junction():
                    if p != 'out' and e.name != '__pycache__' and not e.is_junction(): todo.append(p)
                elif p not in (LIST, INFO):
                    s = e.stat(follow_symlinks=False); r[p] = (s.st_size, s.st_mtime_ns)
    return r


def sha(p):
    h = hashlib.sha256()
    with open(p, 'rb') as f:
        for b in iter(lambda: f.read(1 << 20), b''): h.update(b)
    return h.hexdigest()


def load_list(vd):
    f = os.path.join(vd, LIST)
    if not os.path.exists(f): raise Refused('%s has no %s: it is not a version put in place by kit_select.py install' % (vd, LIST))
    L = {}
    with open(f, encoding='utf-8') as h:
        for l in h:
            if l.strip(): x, size, rel = l.rstrip('\n').split(' ', 2); L[rel] = (x, int(size))
    return L


def check(k, n, full=False):
    """(folder, files, hashed now) or Refused: every listed file there with its size and hash, no added code file"""
    vd = os.path.join(k, 'v', n).replace('\\', '/'); L = load_list(vd); have = scan(vd); bad = 'version %s was changed after it was put in place: ' % n
    miss = sorted(set(L) - set(have))
    if miss: raise Refused(bad + '%d file(s) missing (%s)' % (len(miss), ', '.join(miss[:3])))
    extra = sorted(p for p in set(have) - set(L) if p.lower().endswith(CODE))
    if extra: raise Refused(bad + '%d file(s) added (%s)' % (len(extra), ', '.join(extra[:3])))
    cf = os.path.join(k, 'v', '.%s.ok.json' % n); cache = {}
    if not full:
        try:
            with open(cf) as h: cache = json.load(h)
        except (OSError, ValueError): cache = {}
    good, hashed = {}, 0
    for rel, (x, size) in L.items():
        s = list(have[rel])
        if s[0] != size: raise Refused(bad + '%s (size %d, the hash list says %d)' % (rel, s[0], size))
        if cache.get(rel) != s:
            if sha(os.path.join(vd, rel)) != x: raise Refused(bad + '%s (its hash is not the one in %s)' % (rel, LIST))
            hashed += 1
        good[rel] = s
    if hashed:
        try:
            t = cf + '.%d' % os.getpid()
            with open(t, 'w') as h: json.dump(good, h)
            os.replace(t, cf)
        except OSError: pass
    return vd, len(L), hashed


def target(k=None, rel=None):
    """the checked full path of rel (None = the folder) in the current version; exit 2 REFUSED otherwise (the stubs call this)"""
    k = (k or kitroot()).replace('\\', '/')
    try: n = current(k); vd = check(k, n)[0]
    except Refused as e: refuse(str(e))
    p = vd + '/' + rel if rel else vd
    if rel and not os.path.isfile(p): refuse("the kit version %s has no %s" % (n, rel))
    return p


def git(repo, *a):
    return subprocess.run(['git', '-C', repo, *a], stdout=subprocess.PIPE, stderr=subprocess.PIPE, text=True, check=True).stdout.strip()


def history(k, what, n):
    with open(os.path.join(k, 'v', 'history.txt'), 'a', encoding='utf-8') as h: h.write('%d %s %s %s\n' % (time.time(), time.strftime('%Y-%m-%d_%H:%M:%S'), what, n))


def install(k, commit, repo, extras):
    full = git(repo, 'rev-parse', '--verify', commit + '^{commit}'); n = git(repo, 'rev-parse', '--short=9', full)
    vd = os.path.join(k, 'v', n)
    if os.path.exists(vd): raise Refused('the version %s is already in place; a version is never changed (a new commit = a new version)' % n)
    os.makedirs(os.path.join(k, 'out'), exist_ok=True); tmp = os.path.join(k, 'v', '.inst_%s_%d' % (n, os.getpid())); os.makedirs(tmp)
    data = subprocess.run(['git', '-C', repo, 'archive', '--format=tar', full, *SPARSE], stdout=subprocess.PIPE, check=True).stdout
    with tarfile.open(fileobj=io.BytesIO(data)) as t: t.extractall(tmp, filter='data')
    got = []
    if extras:      # the kit's untracked files that flights need (machines/lenovo.env, src/x64/proto/env64.txt)
        for rel in git(extras, 'ls-files', '--others', '--ignored', '--exclude-standard', '--', *SPARSE).splitlines():
            if '__pycache__' in rel or rel.endswith('.pyc') or os.path.exists(os.path.join(tmp, rel)): continue
            os.makedirs(os.path.dirname(os.path.join(tmp, rel)), exist_ok=True); shutil.copy2(os.path.join(extras, rel), os.path.join(tmp, rel)); got.append(rel)
    r = subprocess.run(['cmd', '/c', 'mklink', '/J', os.path.join(tmp, 'out').replace('/', '\\'), os.path.join(k, 'out').replace('/', '\\')],
                       stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True)
    if r.returncode: raise Refused('no out junction: ' + r.stdout.strip())
    files = scan(tmp)
    with open(os.path.join(tmp, LIST), 'w', encoding='utf-8', newline='\n') as h:
        for rel in sorted(files): h.write('%s %d %s\n' % (sha(os.path.join(tmp, rel)), files[rel][0], rel))
    with open(os.path.join(tmp, INFO), 'w', encoding='utf-8', newline='\n') as h:
        h.write('version %s\ncommit %s\ninstalled %s\nfrom %s\nextras %s\nfiles %d\n' % (n, full, time.strftime('%Y-%m-%d %H:%M:%S'), repo, ' '.join(got) or '-', len(files)))
    for rel in list(files) + [LIST, INFO]: os.chmod(os.path.join(tmp, rel), stat.S_IREAD)
    os.rename(tmp, vd); history(k, 'install', n)
    print('installed %s: %d files (%s), extras: %s' % (vd.replace('\\', '/'), len(files), full[:12], ' '.join(got) or 'none')); return n


def use(k, n):
    check(k, n, full=True)
    old = None
    try: old = current(k)
    except Refused: pass
    t = os.path.join(k, 'current.new.%d' % os.getpid())
    with open(t, 'w', encoding='utf-8', newline='\n') as h: h.write(n + '\n')
    for i in range(100):                       # a reader that has `current` open for a moment makes the rename fail: try again
        try: os.replace(t, os.path.join(k, 'current')); break
        except PermissionError: time.sleep(0.1)
    else: os.remove(t); raise Refused('could not replace %s/current (kept open by a reader?)' % k)
    history(k, 'use', n); print('current: %s (was %s)' % (n, old or 'none'))


def cmdlines():
    """the command lines of every process, or None = UNKNOWN. RULE (kitv 24.12, the kit_move watcher moved the kit at 20:29 under ~69 running
    scripts because one look returned nothing): a process query that fails, times out or returns nothing is UNKNOWN, never 'nobody runs'. A real list
    always holds at least this python and the powershell that asks. BSP_KIT_PLANT_NOPS=1 (plant) = a query that returned nothing."""
    if os.environ.get('BSP_KIT_PLANT_NOPS'): return None
    try:
        r = subprocess.run(['powershell', '-NoProfile', '-NonInteractive', '-Command',
                            "Get-CimInstance Win32_Process | ForEach-Object { '' + $_.ProcessId + ' ' + $_.CommandLine }"],
                           stdout=subprocess.PIPE, stderr=subprocess.DEVNULL, text=True, errors='replace', creationflags=0x08000000, timeout=120)
    except subprocess.TimeoutExpired: return None
    lines = [l for l in (r.stdout or '').splitlines() if l.strip()]
    me = str(os.getpid())
    return lines if r.returncode == 0 and any(l.split(' ', 1)[0] == me for l in lines) else None


def users(k, n, lines):
    """processes whose command line names a file of the version n (both slash kinds, /d/... too)"""
    a = os.path.abspath(os.path.join(k, 'v', n)).replace('\\', '/').lower(); forms = {a, '/' + a[0] + a[2:]}
    forms |= {f.replace('/', '\\') for f in forms}
    return [l for l in lines if any(f + s in l.lower() for f in forms for s in ('/', '\\', '"', ' ')) or any(l.lower().endswith(f) for f in forms)]


def periods(k):
    """{name: (installed, last time it stopped being current or None = current now)}"""
    ins, cur, end = {}, None, {}
    try:
        with open(os.path.join(k, 'v', 'history.txt'), encoding='utf-8') as h: H = [l.split() for l in h if l.strip()]
    except OSError: H = []
    for t, _, what, n in H:
        t = float(t)
        if what == 'install': ins[n] = t
        if what == 'use':
            if cur and cur != n: end[cur] = t
            end.pop(n, None); cur = n
    return ins, end, cur


def gc(k, keep, apply):
    ins, end, _ = periods(k); cur = None
    try: cur = current(k)
    except Refused: pass
    vs = sorted(versions(k), key=lambda n: -ins.get(n, os.path.getmtime(os.path.join(k, 'v', n))))
    lines = cmdlines(); out = 0; others = [n for n in vs if n != cur]
    if lines is None: print('keep   all: the process list is UNKNOWN (the query failed or returned nothing): nothing is deleted'); return 0
    for n in vs:       # keep = the current version + the newest (keep - 1) others ("keep the last two": current + the one before)
        why = 'current' if n == cur else 'one of the newest %d' % keep if others.index(n) < keep - 1 else None
        if not why and n not in end and n in ins: why = 'was current, end unknown'
        if not why and n in end and time.time() - end[n] < GRACE_S: why = 'current until %d min ago (grace %d h)' % ((time.time() - end[n]) / 60, GRACE_S // 3600)
        u = [] if why else users(k, n, lines)
        if u: why = '%d process(es) run from it, e.g. %s' % (len(u), u[0][:120])
        if why: print('keep   %s: %s' % (n, why)); continue
        if not apply: print('delete %s (dry run: --apply deletes)' % n); continue
        vd = os.path.join(k, 'v', n); o = os.path.join(vd, 'out')
        if os.path.lexists(o):
            if not (os.path.isjunction(o) or os.path.islink(o)): print('keep   %s: its out is not the junction, not touched' % n); continue
            os.rmdir(o)                          # the junction only; <kit>/out is not touched
        for root, dirs, fs in os.walk(vd):
            for f in fs: os.chmod(os.path.join(root, f), stat.S_IWRITE | stat.S_IREAD)
        shutil.rmtree(vd); history(k, 'delete', n); print('deleted %s' % n); out += 1
    return out


def stub_text(rel, kind):
    up = '/'.join(['..'] * rel.count('/'))
    if kind == 'py':
        return ('# %s, TRAIN.md rule 15): the real %s is in the kit version that <kit>/current names. This stub finds it ONCE at start\n'
                '# (checked: kit_select.py) and runs it in this process: as __main__, or as the module when it is imported. kit_select.py status shows the versions.\n'
                'import os as _o, sys as _s\n_s.dont_write_bytecode = True\n'
                "_k = _o.path.normpath(_o.path.join(_o.path.dirname(_o.path.abspath(__file__)), '%s'))\n"
                '_s.path.insert(0, _k)\ntry: import kit_select as _ks\nfinally: _s.path.remove(_k)\n'
                "_f = _ks.target(_k, '%s')\n"
                "if __name__ == '__main__':\n    _s.argv[0] = _f; _s.path[0] = _o.path.dirname(_f)\n    import runpy as _r; _r.run_path(_f, run_name='__main__')\n"
                'else:\n    import importlib.util as _u\n'
                '    _sp = _u.spec_from_file_location(__name__, _f); _m = _u.module_from_spec(_sp); _s.modules[__name__] = _m; _sp.loader.exec_module(_m)\n'
                % (MARK, rel, up, rel))
    end = 'return' if kind == 'src' else 'exit'
    head = '' if kind == 'src' else '#!/bin/bash\n'
    run = '. "$_kt"; unset _kd _kt\n' if kind == 'src' else 'exec bash "$_kt" "$@"\n'
    return (head + '# %s, TRAIN.md rule 15): the real %s is in the kit version that <kit>/current names. This stub finds it ONCE at start\n'
            '# (checked: kit_select.py) and %s it by its full path. python -B <kit>/kit_select.py status shows the versions.\n'
            '_kd=$(cd "$(dirname "${BASH_SOURCE[0]}")/%s" && pwd) || %s 2\n'
            '_kt=$(python -B "$_kd/kit_select.py" path %s) || %s 2\n' % (MARK, rel, 'sources' if kind == 'src' else 'runs', up, end, rel, end) + run)


def swap(new, old):
    """put the file new in the place of old by RENAME (Git Bash mv -f): a process that has old open keeps reading the old content"""
    r = subprocess.run([MV, '-f', new, old], stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True)
    if r.returncode: raise Refused('mv -f %s %s: %s' % (new, old, r.stdout.strip()))


def stubs(k, apply):
    n = current(k); vd = check(k, n)[0]; todo = []
    import glob
    for pat, kind in ENTRIES:
        for p in sorted(glob.glob(os.path.join(vd, pat))):
            if '*' in pat and not os.path.basename(p)[:1].isupper(): continue    # flights/*.sh: the flights (NAME.sh), not their helpers (pwpolish_lx_run.sh may go to a Linux host)
            rel = os.path.relpath(p, vd).replace('\\', '/'); dst = os.path.join(k, rel); text = stub_text(rel, kind)
            try:
                with open(dst, 'rb') as h: same = h.read() == text.encode()
            except OSError: same = False
            if not same: todo.append((dst, text.encode()))
    src = os.path.join(vd, 'tools', 'kit', 'kit_select.py'); me = os.path.join(k, 'kit_select.py')
    with open(src, 'rb') as h: ks = h.read()
    try:
        with open(me, 'rb') as h: same = h.read() == ks
    except OSError: same = False
    if not same: todo.insert(0, (me, ks))              # first: a stub must find kit_select.py
    for dst, b in todo:
        print(('replace ' if os.path.exists(dst) else 'add     ') + dst.replace('\\', '/'))
        if not apply: continue
        os.makedirs(os.path.dirname(dst), exist_ok=True); t = dst + '.kitstub_new'
        with open(t, 'wb') as h: h.write(b)
        if os.path.exists(dst): swap(t, dst)
        else: os.rename(t, dst)
    print('%d file(s) %s' % (len(todo), 'replaced' if apply else 'to replace (dry run: --apply)')); return len(todo)


def status(k):
    ins, end, _ = periods(k); cur = None
    try: cur = current(k); print('current: %s' % cur)
    except Refused as e: print('current: REFUSED: %s' % e)
    lines = cmdlines()
    for n in versions(k):
        try: _, nf, _ = check(k, n); c = 'OK (%d files)' % nf
        except Refused as e: c = 'REFUSED: %s' % e
        print('%s %s  installed %s  %s  processes: %s' % ('*' if n == cur else ' ', n, time.strftime('%d.%m %H:%M', time.localtime(ins[n])) if n in ins else '?',
                                                       c, 'UNKNOWN' if lines is None else len(users(k, n, lines))))


def main(a):
    opt = lambda f, d: a[a.index(f) + 1] if f in a and a.index(f) + 1 < len(a) else d
    cmd = a[0] if a else 'status'; k = (opt('--kit', None) or kitroot()).replace('\\', '/')
    try:
        if cmd == 'path': print(target(k, a[1])); return 0
        if cmd == 'dir': print(target(k)); return 0
        if cmd == 'status': status(k); return 0
        if cmd == 'verify': print('%s OK: %d files, %d hashed' % check(k, a[1], full=True)); return 0
        if cmd == 'install': install(k, a[1], opt('--repo', 'C:/BSP/BSP_Source'), opt('--extras-from', None)); return 0
        if cmd == 'use': use(k, a[1]); return 0
        if cmd == 'gc': gc(k, int(opt('--keep', 2)), '--apply' in a); return 0
        if cmd == 'stubs': stubs(k, '--apply' in a); return 0
    except Refused as e: refuse(str(e))
    print(__doc__); return 2


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
