"""log_retention.py - one retention rule for run logs/evidence on every machine (owner storage policy 24.12, D:\\BSP_work\\ops\\STORAGE_POLICY.md).

A RUN is one folder (or file) directly inside a configured logs root (log_roots.json: machines.<name>.roots).
Rule, per run:
  - touched in the last `quiet_hours`, or used by a process (cwd/cmdline; on Windows also a rename test) -> kept (busy)
  - RECORDED = its name is in a record source (train MANIFEST / train_results / REPORT / release logs) or in the index.
    Kept until `keep_rounds` (2) train rounds have ended after max(recorded time, last change of the run).
  - not recorded (orphan) and older than `orphan_days` -> treated as recorded (log says 'orphan').
  - then: IMPORTANT -> packed into the outbox (tar + .sha256, verified against the source listing), source removed, outbox shipped to
           QNAP Legacy_Stuffs/BSP/<machine>/logs/<date>/ by --ship (sha256 read-back) ;  everything else -> deleted.
    IMPORTANT = a KEEP.txt (any case) in the run folder (write why: first evidence of a new fault, before/after proof, owner pictures),
                or the name matches important_patterns, or the name is listed in keep_list (one name per line).
Dry run by default; --apply acts. One log line per action (and per kept group) in the machine's log file and on stdout.

  python -B tools/ops/log_retention.py [--machine NAME] [--apply]          retention pass (conductor: after every train)
  python -B tools/ops/log_retention.py --round-done train2                 append a finished train round to the ledger (conductor)
  python -B tools/ops/log_retention.py --export-index FILE                 main PC: rounds + recorded names + keep list for machines without the records
  python -B tools/ops/log_retention.py --machine pctest --index FILE ...   use that index (copied there by the conductor)
  python -B tools/ops/log_retention.py --disk                              free space per volume; exit 3 when one is under min_free_gb (heartbeat)
  python -B tools/ops/log_retention.py --ship [--apply]                    send the outbox to QNAP (push over ssh / local mount) and pull remote outboxes
  python -B tools/ops/log_retention.py --machine NAME --light --apply  POST-FLIGHT (w4060_run.sh, 24.12): only SLIM finished runs + old pkg_* builds;
                                                                       no run is deleted or packed (that stays with the after-train pass)
  python -B tools/ops/log_retention.py --machine NAME --folders              owner 24.12 'few top-level folders': every folder of ours (folders.match) in
                                                                       folders.scan that is not in folders.allowed -> one STRAY line (report only; also in every pass)
  python -B tools/ops/log_retention.py --selftest                          scratch tree with a planted IMPORTANT run that must reach 'QNAP' and never be lost
"""
import argparse, fnmatch, glob, hashlib, json, os, re, shutil, socket, subprocess, sys, tarfile, tempfile, time

HERE = os.path.dirname(os.path.abspath(__file__))
WIN = os.name == 'nt'
HIDDEN = 0x08000000 if WIN else 0
TOKEN = re.compile(r'[A-Za-z0-9][A-Za-z0-9_.\-]{3,}')
LOGF = None
MACHINE = '?'


def log(action, path='', extra=''):
    line = '%s %s %s %s %s' % (time.strftime('%Y-%m-%d %H:%M:%S'), MACHINE, action, path, extra)
    print(line.rstrip(), flush=True)
    if LOGF:
        os.makedirs(os.path.dirname(LOGF) or '.', exist_ok=True)
        with open(LOGF, 'a', encoding='utf-8') as f: f.write(line.rstrip() + '\n')


def ex(p):
    return os.path.expanduser(os.path.expandvars(p))


def load_config(path, machine):
    cfg = json.load(open(path, encoding='utf-8'))
    d = dict(cfg.get('defaults', {}))
    host = socket.gethostname().lower()
    name = machine
    if not name:
        for n, m in cfg['machines'].items():
            if host in [h.lower() for h in m.get('hosts', [])]: name = n; break
    if not name or name not in cfg['machines']: sys.exit('log_retention: unknown machine (host %s); pass --machine, one of %s' % (host, ', '.join(cfg['machines'])))
    d.update(cfg['machines'][name]); d['name'] = name
    return d


# ---------- tree facts ----------
def tree(p):
    """(bytes, files, newest mtime) of a file or folder (symlinks not followed)"""
    st = os.lstat(p)
    if not os.path.isdir(p) or os.path.islink(p): return st.st_size, 1, st.st_mtime
    b = n = 0; new = st.st_mtime
    for r, ds, fs in os.walk(p):
        for x in ds + fs:
            try: s = os.lstat(os.path.join(r, x))
            except OSError: continue
            new = max(new, s.st_mtime)
            if x in fs: b += s.st_size; n += 1
    return b, n, new


def proc_lines():
    """command lines (and on Linux cwd) of all processes, lower case, '/' separators"""
    out = []
    if WIN:
        r = subprocess.run(['powershell', '-NoProfile', '-Command', 'Get-CimInstance Win32_Process | % { $_.CommandLine }'],
                           capture_output=True, text=True, errors='replace', creationflags=HIDDEN)
        out = r.stdout.splitlines()
    else:
        me = str(os.getpid())
        for d in glob.glob('/proc/[0-9]*'):
            if d.endswith('/' + me): continue
            try: out.append(os.readlink(d + '/cwd') + '/')
            except OSError: pass
            try: out.append(open(d + '/cmdline', 'rb').read().replace(b'\0', b' ').decode('utf-8', 'replace'))
            except OSError: pass
    return [l.lower().replace('\\', '/') for l in out if l]


def busy(path, procs):
    p = os.path.abspath(path).lower().replace('\\', '/')
    for l in procs:
        # a scanner naming many runs at once (find/du over the root) does not make every run busy
        if l.count(os.path.dirname(p) + '/') > 3: continue
        if p + '/' in l or l.rstrip().endswith(p) or (p + ' ') in l or (p + '"') in l: return True
    return False


# ---------- records ----------
def read_ledger(cfg):
    rounds = []
    led = ex(cfg.get('ledger', ''))
    if led and os.path.isfile(led):
        for l in open(led, encoding='utf-8'):
            f = l.rstrip('\n').split('\t')
            if len(f) >= 2:
                try: rounds.append((f[0], time.mktime(time.strptime(f[1], '%Y-%m-%dT%H:%M:%S'))))
                except ValueError: pass
    if not rounds:   # no ledger yet: every train_results/<train>/MANIFEST.md is one ended round
        for tr in cfg.get('train_results', []):
            for m in glob.glob(os.path.join(ex(tr), '*', 'MANIFEST.md')):
                rounds.append((os.path.basename(os.path.dirname(m)), os.path.getmtime(m)))
    return sorted(rounds, key=lambda r: r[1])


def build_records(cfg):
    """{token: earliest mtime of a record file naming it}"""
    rec = {}
    files = []
    for pat in cfg.get('recorded', []):
        pat = ex(pat)
        if os.path.isdir(pat):
            for r, ds, fs in os.walk(pat):
                files += [os.path.join(r, f) for f in fs]
        else:
            files += glob.glob(pat, recursive=True)
    for f in files:
        if not f.lower().endswith(('.md', '.txt', '.log', '.tsv', '.json', '.html', '.csv', '.console')): continue
        try:
            if os.path.getsize(f) > 20e6: continue
            t = os.path.getmtime(f)
            for tok in set(TOKEN.findall(open(f, encoding='utf-8', errors='replace').read())):
                if tok not in rec or rec[tok] > t: rec[tok] = t
        except OSError: pass
    return rec


def keep_names(cfg):
    out = set()
    for k in cfg.get('keep_list', []):
        k = ex(k)
        if os.path.isfile(k): out |= {l.strip() for l in open(k, encoding='utf-8') if l.strip() and not l.startswith('#')}
    return out


def run_keys(name):
    """the names a record may use for a run: itself, without .old_*/.tar/.MOVED suffixes and without a trailing _HHMMSS stamp"""
    k = re.sub(r'(\.old_\d+|\.tar|\.zip|\.console|\.log|\.txt)$', '', name)
    ks = {name, k}
    m = re.match(r'(.+?)_\d{6}$', k)
    if m and len(m[1]) >= 6: ks.add(m[1])
    return ks


# ---------- actions ----------
def remove(path):
    """rename first (fails on Windows while a process holds a file inside), then delete"""
    tmp = path + '.ret_del'
    os.rename(path, tmp)
    if os.path.isdir(tmp) and not os.path.islink(tmp): shutil.rmtree(tmp, ignore_errors=True)
    else: os.remove(tmp)
    return not os.path.exists(tmp)


def sha256_file(p):
    h = hashlib.sha256()
    with open(p, 'rb') as f:
        for b in iter(lambda: f.read(1 << 20), b''): h.update(b)
    return h.hexdigest()


def pack(run, outbox, n_src):
    """tar the run into outbox/<date>/<name>.tar, verify entry count of files == n_src, write .sha256; return tar path"""
    d = os.path.join(outbox, time.strftime('%Y-%m-%d')); os.makedirs(d, exist_ok=True)
    tp = os.path.join(d, os.path.basename(run) + '.tar')
    with tarfile.open(tp + '.part', 'w') as t: t.add(run, arcname=os.path.basename(run))
    with tarfile.open(tp + '.part') as t: n = sum(1 for m in t.getmembers() if not m.isdir())
    if n != n_src: os.remove(tp + '.part'); raise RuntimeError('tar has %d files, source %d' % (n, n_src))
    os.replace(tp + '.part', tp)
    open(tp + '.sha256', 'w').write(sha256_file(tp) + '  ' + os.path.basename(tp) + '\n')
    return tp


def retention(cfg, apply, index=None, light=False):
    now = time.time()
    if index:
        ix = json.load(open(index, encoding='utf-8'))
        rounds = [tuple(r) for r in ix['rounds']]; rec = ix['recorded']; keep = set(ix.get('keep', []))
    else:
        rounds = read_ledger(cfg); rec = build_records(cfg); keep = keep_names(cfg)
    pats = [re.compile(p) for p in cfg.get('important_patterns', [])]
    kr, od, qh = cfg.get('keep_rounds', 2), cfg.get('orphan_days', 3), cfg.get('quiet_hours', 1)
    outbox = ex(cfg['outbox'])
    procs = proc_lines()
    log('START', '', '%s%s rounds=%d (%s) records=%d keep_rounds=%d orphan_days=%s' % ('apply' if apply else 'dry-run', ' light' if light else '', len(rounds), ','.join(r[0] for r in rounds[-3:]), len(rec), kr, od))
    tot = {'del': 0, 'qnap': 0, 'slim': 0}
    folders(cfg)   # report only
    for root in cfg.get('roots', []):
        rp = ex(root['path'] if isinstance(root, dict) else root)
        if not os.path.isdir(rp): log('NOROOT', rp); continue
        kept = {}
        for e in sorted(os.scandir(rp), key=lambda e: e.name):
            if e.name.endswith(('.ret_del', '.MOVED.txt', '.MOVED_TO_QNAP.txt')) or e.name in ('KEEP.txt',): continue
            if isinstance(root, dict) and root.get('match') and not fnmatch.fnmatch(e.name, root['match']): continue
            try: b, n, new = tree(e.path)
            except OSError as x: log('ERROR', e.path, str(x)); continue
            if now - new < qh * 3600: kept['recent'] = kept.get('recent', 0) + 1; continue
            if busy(e.path, procs): log('KEEP-BUSY', e.path, 'a process uses it'); continue
            # SLIM: a finished run keeps its logs/shots/verdict but not its copy of the package (the same files stay in pkg_<sha> / the release)
            sl = [os.path.join(e.path, x) for x in cfg.get('slim', []) if os.path.isdir(os.path.join(e.path, x)) and not os.path.islink(os.path.join(e.path, x))]
            if sl and now - new >= cfg.get('slim_hours', 12) * 3600:
                sb = sum(tree(x)[0] for x in sl)
                if not apply: log('WOULD-SLIM', e.path, '%.1fMB of %s' % (sb / 1e6, ','.join(cfg['slim']))); tot['slim'] += sb
                else:
                    try:
                        for x in sl: remove(x)
                        m = os.path.join(e.path, 'SLIMMED.txt'); open(m, 'w').write('%s log_retention removed %s (package copy, %.1f MB); logs kept\n' % (time.strftime('%Y-%m-%d %H:%M'), ','.join(cfg['slim']), sb / 1e6))
                        os.utime(m, (new, new)); os.utime(e.path, (new, new))   # the run keeps its age
                        b, n, _ = tree(e.path); tot['slim'] += sb; log('SLIM', e.path, '%.1fMB of %s' % (sb / 1e6, ','.join(cfg['slim'])))
                    except OSError as x: log('KEEP-BUSY', e.path, 'slim failed: %s' % x)
            if light: continue   # post-flight pass: slim + builds only, runs themselves wait for the after-train pass
            hit = [rec[k] for k in run_keys(e.name) if k in rec]
            if hit:
                since = max(min(hit), new); why = 'recorded'
            elif now - new > od * 86400:
                since = new; why = 'orphan>%sd' % od
            else:
                kept['unrecorded'] = kept.get('unrecorded', 0) + 1; continue
            after = sum(1 for r in rounds if r[1] > since)
            if after < kr and not why.startswith('orphan'):   # an orphan has no record to wait for: its age is the rule
                kept['rounds<%d' % kr] = kept.get('rounds<%d' % kr, 0) + 1; continue
            imp = os.path.isdir(e.path) and any(os.path.isfile(os.path.join(e.path, k)) for k in ('KEEP.txt', 'keep.txt', 'KEEP'))
            imp = imp or e.name in keep or any(p.search(e.name) for p in pats)
            what = '%.1fMB %d files, %s, %d rounds after' % (b / 1e6, n, why, after)
            if imp:
                if not apply: log('WOULD-QNAP', e.path, what); tot['qnap'] += b; continue
                try:
                    tp = pack(e.path, outbox, n)
                    if not remove(e.path): log('LEFTOVER', e.path + '.ret_del')
                    log('TO-QNAP', e.path, what + ' -> ' + tp); tot['qnap'] += b
                except Exception as x: log('FAIL-QNAP', e.path, str(x))
            else:
                if not apply: log('WOULD-DEL', e.path, what); tot['del'] += b; continue
                try:
                    ok = remove(e.path)
                    log('DEL', e.path, what + ('' if ok else ' (leftover .ret_del)')); tot['del'] += b
                except OSError as x: log('KEEP-BUSY', e.path, 'rename failed: %s' % x)
        if kept: log('KEPT', rp, ' '.join('%s=%d' % kv for kv in sorted(kept.items())))
    for bd in cfg.get('builds', []):   # builds: only current + previous are kept (keep_newest by last change), never one younger than min_age_hours or in use
        bp = ex(bd['path'])
        if not os.path.isdir(bp): continue
        # '.part_': a package being staged by a flight (kit slots 24.12: pkg_<sha>.part_<machine>_<pid>, renamed when complete) is never a build to prune
        items = sorted((e for e in os.scandir(bp) if fnmatch.fnmatch(e.name, bd.get('match', '*')) and not e.name.endswith('.ret_del') and '.part_' not in e.name), key=lambda e: -e.stat().st_mtime)
        for e in items[bd.get('keep_newest', 2):]:
            if now - e.stat().st_mtime < bd.get('min_age_hours', 18) * 3600: continue
            if busy(e.path, procs): log('KEEP-BUSY', e.path, 'build in use'); continue
            b = tree(e.path)[0]
            if not apply: log('WOULD-DEL-BUILD', e.path, '%.2f GB, not among the %d newest' % (b / 1e9, bd.get('keep_newest', 2))); tot['del'] += b; continue
            try: ok = remove(e.path); log('DEL-BUILD', e.path, '%.2f GB, not among the %d newest%s' % (b / 1e9, bd.get('keep_newest', 2), '' if ok else ' (leftover)')); tot['del'] += b
            except OSError as x: log('KEEP-BUSY', e.path, 'rename failed: %s' % x)
    log('END', '', '%s deleted %.2f GB, slimmed %.2f GB, to QNAP outbox %.2f GB' % ('apply' if apply else 'dry-run (would)', tot['del'] / 1e9, tot['slim'] / 1e9, tot['qnap'] / 1e9))
    return tot


# ---------- folders (owner 24.12: few top-level folders of ours per machine) ----------
def folders(cfg):
    """report only: STRAY = a top-level folder/file of ours (name matches folders.match) in a folders.scan dir that is not folders.allowed"""
    f = cfg.get('folders')
    if not f: return []
    allowed = {os.path.normcase(os.path.normpath(ex(a))) for a in f.get('allowed', [])}
    rx = re.compile(f.get('match', '(?i)^bsp')); stray = []
    for d in f.get('scan', []):
        try: names = sorted(os.listdir(ex(d)))
        except OSError: continue
        for n in names:
            p = os.path.join(ex(d), n)
            if rx.search(n) and os.path.normcase(os.path.normpath(p)) not in allowed: stray.append(p)
    for p in stray: log('STRAY', p, 'not one of the folders allowed on %s: %s (move it inside one, or to QNAP)' % (cfg['name'], ', '.join(f.get('allowed', []))))
    log('FOLDERS', '', '%d stray' % len(stray))
    return stray


# ---------- ship outbox -> QNAP ----------
def role_host(role):
    """ssh alias of a role (linux_build, linux_test): log_hosts.json next to this file (NOT in git: host names stay out of the published tree;
    retention_all.sh kit copies it from <G>/out/log_hosts.json), {"linux_build": "<alias>", "linux_test": "<alias>"}"""
    f = os.path.join(HERE, 'log_hosts.json')
    try: return json.load(open(f, encoding='utf-8'))[role]
    except (OSError, ValueError, KeyError): sys.exit('log_retention: no ssh alias for role %s in %s (untracked, see role_host)' % (role, f))


def ship(cfg, apply):
    q = dict(cfg.get('qnap', {})); outbox = ex(cfg['outbox'])
    if q.get('ssh_file'): q['ssh'] = open(ex(q['ssh_file'])).read().split()[0]   # user@host is kept out of git (privacy check)
    # 1. pull remote outboxes (Linux remotes over ssh: list, stream, compare with their .sha256, remove there)
    for src in q.get('pull', []):
        host, rdir = src.get('ssh') or role_host(src['ssh_role']), src['dir']
        r = subprocess.run(['ssh', '-o', 'BatchMode=yes', '-o', 'ConnectTimeout=15', host, 'cd %s 2>/dev/null && find . -name "*.tar" | sort' % rdir],
                           capture_output=True, text=True, creationflags=HIDDEN)
        for rel in r.stdout.split():
            rel = rel[2:]; loc = os.path.join(outbox, src['name'], rel)
            if not apply: log('WOULD-PULL', '%s:%s/%s' % (host, rdir, rel)); continue
            os.makedirs(os.path.dirname(loc), exist_ok=True)
            want = subprocess.run(['ssh', '-o', 'BatchMode=yes', host, 'cat %s/%s.sha256' % (rdir, rel)], capture_output=True, text=True, creationflags=HIDDEN).stdout.split()[:1]
            with open(loc, 'wb') as f: p = subprocess.run(['ssh', '-o', 'BatchMode=yes', host, 'cat %s/%s' % (rdir, rel)], stdout=f, creationflags=HIDDEN)
            got = sha256_file(loc)
            if p.returncode or not want or want[0] != got: log('FAIL-PULL', '%s:%s' % (host, rel), 'sha %s / %s' % (want, got)); os.remove(loc); continue
            open(loc + '.sha256', 'w').write(got + '  ' + os.path.basename(loc) + '\n')
            subprocess.run(['ssh', '-o', 'BatchMode=yes', host, 'rm -f %s/%s %s/%s.sha256' % (rdir, rel, rdir, rel)], creationflags=HIDDEN)
            log('PULLED', '%s:%s/%s' % (host, rdir, rel), '-> ' + loc)
    # 2. send every outbox tar to QNAP (dest = <qnap dir>/<date>/<name>.tar ; sha256 read back)
    for tp in sorted(glob.glob(os.path.join(outbox, '**', '*.tar'), recursive=True)):
        rel = os.path.relpath(tp, outbox).replace('\\', '/')
        want = open(tp + '.sha256').read().split()[0] if os.path.isfile(tp + '.sha256') else sha256_file(tp)
        if not apply: log('WOULD-SHIP', tp, '-> QNAP %s/%s' % (q.get('dir'), rel)); continue
        dst = '%s/%s' % (q['dir'], rel)
        if q.get('ssh'):
            ssh = ['ssh', '-o', 'BatchMode=yes', '-o', 'ServerAliveInterval=30', q['ssh']]
            subprocess.run(ssh + ['mkdir -p "%s"' % os.path.dirname(dst).replace('~/', '$HOME/')], creationflags=HIDDEN)
            with open(tp, 'rb') as f: p = subprocess.run(ssh + ['cat > "%s.part"' % dst.replace('~/', '$HOME/')], stdin=f, creationflags=HIDDEN)
            got = subprocess.run(ssh + ['sha256sum "%s.part" | cut -d" " -f1' % dst.replace('~/', '$HOME/')], capture_output=True, text=True, creationflags=HIDDEN).stdout.strip()
            ok = p.returncode == 0 and got == want
            if ok: subprocess.run(ssh + ['mv "{0}.part" "{0}" && echo "{1}  {2}" >> "$(dirname "{0}")/SHA256SUMS.txt"'.format(dst.replace('~/', '$HOME/'), want, os.path.basename(dst))], creationflags=HIDDEN)
        else:
            d = ex(dst); os.makedirs(os.path.dirname(d), exist_ok=True)
            shutil.copyfile(tp, d + '.part'); got = sha256_file(d + '.part'); ok = got == want
            if ok:
                os.replace(d + '.part', d)
                with open(os.path.join(os.path.dirname(d), 'SHA256SUMS.txt'), 'a') as f: f.write('%s  %s\n' % (want, os.path.basename(d)))
        if not ok: log('FAIL-SHIP', tp, 'sha %s / %s' % (want, got)); continue
        os.remove(tp)
        if os.path.isfile(tp + '.sha256'): os.remove(tp + '.sha256')
        log('SHIPPED', tp, '-> QNAP %s sha256 %s' % (dst, want[:16]))


# ---------- disk ----------
def disk(cfg):
    low = 0; mn = cfg.get('min_free_gb', 30)
    for v in cfg.get('volumes', ['/']):
        try: u = shutil.disk_usage(ex(v))
        except OSError as x: log('DISK', v, 'error %s' % x); continue
        free = u.free / 1e9
        flag = 'LOW' if free < mn else 'ok'
        low |= free < mn
        log('DISK', v, 'free %.1f GB of %.0f GB (%s, min %s)' % (free, u.total / 1e9, flag, mn))
    return 3 if low else 0


def export_index(cfg, path):
    ix = {'made': time.strftime('%Y-%m-%dT%H:%M:%S'), 'rounds': read_ledger(cfg), 'recorded': build_records(cfg), 'keep': sorted(keep_names(cfg))}
    json.dump(ix, open(path, 'w', encoding='utf-8'))
    log('INDEX', path, 'rounds=%d records=%d keep=%d' % (len(ix['rounds']), len(ix['recorded']), len(ix['keep'])))


def round_done(cfg, name):
    led = ex(cfg['ledger'])
    with open(led, 'a', encoding='utf-8') as f: f.write('%s\t%s\n' % (name, time.strftime('%Y-%m-%dT%H:%M:%S')))
    log('ROUND', led, name)


# ---------- selftest ----------
def selftest():
    """Scratch tree: the planted IMPORTANT run must end on 'QNAP' (sha-verified) and never be deleted; recent/young runs stay; old ones go."""
    global LOGF, MACHINE
    base = tempfile.mkdtemp(prefix='logret_selftest_'); MACHINE = 'selftest'; LOGF = os.path.join(base, 'log_retention.log')
    runs = os.path.join(base, 'runs'); rec = os.path.join(base, 'train_results'); q = os.path.join(base, 'QNAP')
    old = time.time() - 5 * 86400

    def mk(name, age=old, files=3, keep=None):
        d = os.path.join(runs, name); os.makedirs(d)
        for i in range(files):
            p = os.path.join(d, 'f%d.log' % i); open(p, 'w').write('x' * 1000 * (i + 1)); os.utime(p, (age, age))
        if keep: p = os.path.join(d, 'KEEP.txt'); open(p, 'w').write(keep); os.utime(p, (age, age))
        os.utime(d, (age, age))
    mk('B30_smoke_101010')                                   # recorded, 2 rounds after -> DEL
    mk('B30_usn10_101011', keep='first evidence of fault X')  # recorded + KEEP.txt -> QNAP
    mk('B30_owner_pics')                                     # recorded + name pattern -> QNAP
    mk('B31_msl3_111111', age=time.time() - 3 * 3600)       # recorded in the newest round only -> KEEP (rounds<2)
    mk('stray_old', age=time.time() - 9 * 86400)            # orphan > 3 days -> DEL
    mk('stray_young', age=time.time() - 1 * 86400)          # orphan, young -> KEEP, but its package copy BSP64 goes (SLIM)
    mk('live_now', age=time.time())                         # touched now -> KEEP (recent)
    for n in ('stray_young', 'B30_usn10_101011', 'live_now'):
        d = os.path.join(runs, n, 'BSP64', 'bin'); os.makedirs(d); p = os.path.join(d, 'game.exe'); open(p, 'wb').write(b'MZ' * 5000); open(os.path.join(d, 'game.pdb'), 'wb').write(b'P' * 99); os.utime(os.path.join(d, 'game.pdb'), (old, old))
        a = time.time() if n == 'live_now' else (time.time() - 86400 if n == 'stray_young' else old)
        for q_ in (p, d, os.path.dirname(d), os.path.join(runs, n)): os.utime(q_, (a, a))
    for i, (t, txt) in enumerate([('train8', 'PASS B30_smoke_101010\nPASS B30_usn10_101011\nB30_owner_pics'), ('train9', 'x'), ('train10', 'PASS B31_msl3_111111')]):
        d = os.path.join(rec, t); os.makedirs(d); p = os.path.join(d, 'MANIFEST.md'); open(p, 'w').write(txt)
        ts = time.time() - (4 - i) * 86400 if t != 'train10' else time.time() - 3600
        if t == 'train8': ts = old + 600
        os.utime(p, (ts, ts))
    cfg = {'name': 'selftest', 'roots': [runs], 'recorded': [rec], 'train_results': [rec], 'outbox': os.path.join(base, 'outbox'),
           'qnap': {'dir': q + '/selftest/logs'}, 'slim': ['BSP64'], 'slim_hours': 12, 'important_patterns': ['(?i)owner'], 'keep_rounds': 2, 'orphan_days': 3, 'quiet_hours': 1}
    # train8 ends after the B30 runs; train9 and train10 end after train8's record time -> B30 runs have 2 rounds after
    for t in ('train9',):
        p = os.path.join(rec, t, 'MANIFEST.md'); ts = time.time() - 2 * 86400; os.utime(p, (ts, ts))
    # rec times: B30 names first seen in train8 (old+600); rounds after = train9, train10 -> 2 ; B31 seen in train10 -> 0 after
    dry = retention(cfg, False)
    bad = []
    if sorted(os.listdir(runs)) != sorted(['B30_smoke_101010', 'B30_usn10_101011', 'B30_owner_pics', 'B31_msl3_111111', 'stray_old', 'stray_young', 'live_now']): bad.append('dry run changed the tree')
    retention(cfg, True)
    left = sorted(os.listdir(runs))
    if left != sorted(['B31_msl3_111111', 'stray_young', 'live_now']): bad.append('after apply the runs left are %s' % left)
    tars = sorted(os.path.basename(t) for t in glob.glob(os.path.join(cfg['outbox'], '*', '*.tar')))
    if tars != ['B30_owner_pics.tar', 'B30_usn10_101011.tar']: bad.append('outbox has %s' % tars)
    ship(cfg, True)
    shipped = sorted(os.path.basename(t) for t in glob.glob(os.path.join(q, 'selftest', 'logs', '*', '*.tar')))
    if shipped != ['B30_owner_pics.tar', 'B30_usn10_101011.tar']: bad.append('QNAP has %s' % shipped)
    else:
        with tarfile.open(glob.glob(os.path.join(q, 'selftest', 'logs', '*', 'B30_usn10_101011.tar'))[0]) as t:
            names = t.getnames()
            if 'B30_usn10_101011/KEEP.txt' not in names or 'B30_usn10_101011/f2.log' not in names: bad.append('important run incomplete on QNAP: %s' % names)
    if glob.glob(os.path.join(cfg['outbox'], '*', '*.tar')): bad.append('outbox not emptied after verified ship')
    if os.path.exists(os.path.join(runs, 'stray_young', 'BSP64')) or not os.path.isfile(os.path.join(runs, 'stray_young', 'f2.log')): bad.append('stray_young not slimmed to its logs')
    if not os.path.isdir(os.path.join(runs, 'live_now', 'BSP64')): bad.append('a live run lost its package copy')
    if time.time() - tree(os.path.join(runs, 'stray_young'))[2] < 20 * 3600: bad.append('slimming made the run look new')
    # a corrupted outbox tar must NOT be shipped/removed
    d = os.path.join(cfg['outbox'], 'bad'); os.makedirs(d); open(os.path.join(d, 'z.tar'), 'wb').write(b'abc'); open(os.path.join(d, 'z.tar.sha256'), 'w').write('0' * 64 + '  z.tar\n')
    ship(cfg, True)
    if not os.path.isfile(os.path.join(d, 'z.tar')): bad.append('a tar whose sha256 did not match was removed from the outbox')
    # no train round ended yet (new machine, no ledger): an orphan older than orphan_days still goes, a recorded run stays
    runs2 = os.path.join(base, 'runs2'); os.makedirs(runs2); norec = os.path.join(base, 'norec'); os.makedirs(norec)
    for n in ('orphan_no_rounds', 'B30_smoke_101010'):
        d = os.path.join(runs2, n); os.makedirs(d); p = os.path.join(d, 'a.log'); open(p, 'w').write('x'); os.utime(p, (old, old)); os.utime(d, (old, old))
    retention(dict(cfg, roots=[runs2], train_results=[norec], recorded=[rec]), True)
    if sorted(os.listdir(runs2)) != ['B30_smoke_101010']: bad.append('with no rounds: %s left (want only the recorded run)' % sorted(os.listdir(runs2)))
    # --light (post-flight): an old orphan keeps its logs (only its BSP64 goes), a live run keeps everything, pkg_* beyond the 4 newest go
    runs3 = os.path.join(base, 'runs3'); bld = os.path.join(base, 'builds3'); os.makedirs(bld)
    for n, age in (('old_orphan', time.time() - 9 * 86400), ('live3', time.time())):
        d = os.path.join(runs3, n, 'BSP64'); os.makedirs(d); open(os.path.join(d, 'g.exe'), 'wb').write(b'MZ' * 100); open(os.path.join(runs3, n, 'v.txt'), 'w').write('PASS')
        for q_ in (os.path.join(d, 'g.exe'), d, os.path.join(runs3, n, 'v.txt'), os.path.join(runs3, n)): os.utime(q_, (age, age))
    for i in range(6):
        d = os.path.join(bld, 'pkg_%02d' % i); os.makedirs(d); open(os.path.join(d, 'x'), 'w').write('x'); t_ = time.time() - (10 - i) * 3600; os.utime(d, (t_, t_))
    retention(dict(cfg, roots=[runs3], builds=[{'path': bld, 'match': 'pkg_*', 'keep_newest': 4, 'min_age_hours': 3}], slim_hours=3), True, light=True)
    if not os.path.isfile(os.path.join(runs3, 'old_orphan', 'v.txt')) or os.path.isdir(os.path.join(runs3, 'old_orphan', 'BSP64')): bad.append('--light: the old orphan was not just slimmed (deleted, or BSP64 kept)')
    if not os.path.isdir(os.path.join(runs3, 'live3', 'BSP64')): bad.append('--light: a live run lost its package copy')
    if sorted(os.listdir(bld)) != ['pkg_02', 'pkg_03', 'pkg_04', 'pkg_05']: bad.append('--light: builds left %s (want the 4 newest)' % sorted(os.listdir(bld)))
    # folders: a planted stray top-level folder of ours is reported, the allowed ones and foreign ones are not
    top = os.path.join(base, 'top'); [os.makedirs(os.path.join(top, n)) for n in ('bsp_ci', 'bsp_release', 'bsp_stray_plant', 'Steam')]
    st = folders(dict(cfg, folders={'scan': [top], 'match': '(?i)^bsp', 'allowed': [os.path.join(top, 'bsp_ci'), os.path.join(top, 'bsp_release')]}))
    if [os.path.basename(x) for x in st] != ['bsp_stray_plant']: bad.append('folders: stray report %s (want only the planted bsp_stray_plant)' % st)
    lines = open(LOGF, encoding='utf-8').read().splitlines()
    if not any(' DEL ' in l and 'stray_old' in l and 'orphan' in l for l in lines): bad.append('no DEL line for the orphan')
    if not any(' TO-QNAP ' in l and 'B30_usn10_101011' in l for l in lines): bad.append('no TO-QNAP line for the planted KEEP.txt run')
    print('SELFTEST', 'FAIL: ' + '; '.join(bad) if bad else 'PASS (planted important run on QNAP, sha verified; recent/young kept; old deleted; bad tar kept; --light only slims + prunes builds; planted stray folder reported)', base)
    if not bad: shutil.rmtree(base, ignore_errors=True)
    return 1 if bad else 0


def main():
    global LOGF, MACHINE
    a = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    a.add_argument('--config', default=os.path.join(HERE, 'log_roots.json'))
    a.add_argument('--machine'); a.add_argument('--apply', action='store_true')
    a.add_argument('--index'); a.add_argument('--export-index'); a.add_argument('--round-done')
    a.add_argument('--disk', action='store_true'); a.add_argument('--ship', action='store_true'); a.add_argument('--selftest', action='store_true')
    a.add_argument('--folders', action='store_true', help='only report stray top-level folders of ours')
    a.add_argument('--light', action='store_true', help='post-flight: only slim finished runs and prune old pkg_* builds')
    o = a.parse_args()
    if o.selftest: return selftest()
    cfg = load_config(o.config, o.machine); MACHINE = cfg['name']; LOGF = ex(cfg.get('log', '')) or None
    if o.round_done: round_done(cfg, o.round_done); return 0
    if o.export_index: export_index(cfg, o.export_index); return 0
    if o.disk: return disk(cfg)
    if o.folders: return 3 if folders(cfg) else 0
    if o.ship: ship(cfg, o.apply); return 0
    retention(cfg, o.apply, o.index, o.light)
    return 0


if __name__ == '__main__':
    sys.exit(main())
