"""io_slots.py - machine-wide slots for the I/O-heavy build steps (23.12: 12 --experiment builds ran gen/name_generated at once on the main PC:
disk queue 11, 600 % disk time). player.py's gen step and core step (core_c.py: gen, k2, compile) each take one slot; at most N run at once on this PC,
N = local.json "io_slots" (main checkout, default 2). The heavy-build lock does not cover gen (it runs before it), hence this.
Fair: waiters queue in <locks>/io_slots/wait/<pid>.txt (kind, ticket); product builds go before train builds (24.12) before experiment builds, then first come first served; a
waiter only takes a free slot while fewer waiters rank before it than slots are free. Slots and waiter files are Windows byte locks: they vanish with
the process (a killed build never keeps a slot).
Also: free_space_guard(paths) - a build refuses to start under local.json "min_free_gb" (default 15) on the drives of out/ and TEMP (followed through
junctions), and under "min_free_gb_repo" (default 5) on the checkout's own drive.
  python -B io_slots.py status          who holds / waits
  python -B io_slots.py selftest        plant: 5 holders at once with N=2 (max 2 concurrent, the product waiter first)
"""
import json, msvcrt, os, shutil, subprocess, sys, time
HERE = os.path.dirname(os.path.abspath(__file__)); REPO = os.path.dirname(os.path.dirname(HERE)).replace('\\', '/')


def _main_checkout():
    c = subprocess.run(['git', 'rev-parse', '--path-format=absolute', '--git-common-dir'], cwd=REPO, capture_output=True, text=True).stdout.strip()
    return os.path.dirname(c).replace('\\', '/') if c else REPO


def settings():
    for d in (REPO, _main_checkout()):
        if os.path.exists(d + '/local.json'):
            try: return json.load(open(d + '/local.json'))
            except ValueError: pass
    return {}


SET = settings()
DIR = os.environ.get('BSP_IO_SLOTS_DIR') or (SET.get('locks') or REPO + '/out/locks') + '/io_slots'
N = int(os.environ.get('BSP_IO_SLOTS') or SET.get('io_slots', 2))


RANK = {'product': 0, 'train': 0.5}                                     # anything else: 1. An older version reads 'train' as an experiment


def _try(f):
    f.seek(0)
    try: msvcrt.locking(f.fileno(), msvcrt.LK_NBLCK, 1); return True
    except OSError: return False


def _unlock(f):
    f.seek(0); msvcrt.locking(f.fileno(), msvcrt.LK_UNLCK, 1)


def _write(f, text):
    """the text after byte 0 (byte 0 is the locked byte; Windows refuses to read a locked range)"""
    if os.fstat(f.fileno()).st_size: f.truncate(1)
    else: f.seek(0); f.write(b'#')
    f.seek(1); f.write(text.encode()); f.flush()


def _read(p):
    try:
        with open(p, 'rb') as f: f.seek(1); return f.read(300).decode('utf-8', 'replace').strip()
    except OSError: return ''


def _live(p):
    """the file is held by a running process (its byte 0 is locked)"""
    if not os.path.exists(p): return False
    try:
        with open(p, 'a+b') as f:
            if _try(f): _unlock(f); return False
            return True
    except OSError: return True


def waiters():
    """[(rank key, pid, text)] of the live waiters, best first: product before experiment, then ticket time"""
    out, d = [], DIR + '/wait'
    for n in os.listdir(d) if os.path.isdir(d) else []:
        p = d + '/' + n
        if not n.endswith('.txt'): continue
        if not _live(p):
            try: os.remove(p)
            except OSError: pass
            continue
        t = _read(p).split(' ')
        try: out.append(((RANK.get(t[0], 1), float(t[1])), int(n[:-4]), ' '.join(t)))
        except (IndexError, ValueError): pass
    return sorted(out)


def free_slots():
    n = 0
    for i in range(N):
        if not _live(DIR + '/slot%d.lock' % i): n += 1
    return n


class Slot:
    def __init__(s, kind, what, log=print, poll=2.0):
        os.makedirs(DIR + '/wait', exist_ok=True)
        s.kind, s.f, t0, said = (kind if kind in RANK else 'experiment'), None, time.time(), ''
        me = DIR + '/wait/%d.txt' % os.getpid(); w = open(me, 'a+b'); _try(w); _write(w, '%s %.3f %s %s' % (s.kind, t0, REPO, what))
        try:
            while True:
                ahead = [x for x in waiters() if x[1] != os.getpid() and x[0] < (RANK.get(s.kind, 1), t0)]
                free = free_slots()
                if len(ahead) < free:
                    for i in range(N):
                        f = open(DIR + '/slot%d.lock' % i, 'a+b')
                        if _try(f): s.f, s.i = f, i; break
                        f.close()
                    if s.f: break
                why = '%d of %d slots busy (%s), %d waiting before us' % (N - free, N, '; '.join(_read(DIR + '/slot%d.lock' % i) for i in range(N) if _live(DIR + '/slot%d.lock' % i)), len(ahead))
                if why != said and time.time() - t0 > 3: log('io slot: %s waits: %s' % (what, why)); said = why
                time.sleep(poll)
        finally:
            _unlock(w); w.close()
            try: os.remove(me)
            except OSError: pass
        _write(s.f, '%s %s %s pid %d since %s' % (s.kind, what, REPO, os.getpid(), time.strftime('%d.%m %H:%M:%S')))
        s.waited = time.time() - t0
        if s.waited > 3: log('io slot %d taken for %s after %.0f s' % (s.i, what, s.waited))

    def release(s):
        if s.f: _unlock(s.f); s.f.close(); s.f = None

    def __enter__(s): return s

    def __exit__(s, *a): s.release()


def free_space_guard(paths, min_gb=None):
    """None, or the reason a build must not start: a drive it writes to has less than min_gb (local.json "min_free_gb", default 15) free"""
    min_gb = float(os.environ.get('BSP_MIN_FREE_GB') or (min_gb if min_gb is not None else SET.get('min_free_gb', 15)))
    seen = {}
    for p in paths:
        q = p
        while q and not os.path.exists(q): q = os.path.dirname(q)
        try: q = os.path.realpath(q)
        except OSError: pass
        drive = os.path.splitdrive(q)[0].upper() or q
        if drive in seen: continue
        seen[drive] = shutil.disk_usage(q).free / 2**30
    low = {d: g for d, g in seen.items() if g < min_gb}
    if not low: return None
    return ('only %s free (a build needs at least %.0f GB on every drive it writes to: local.json "min_free_gb"). Free space first, e.g. old out/ folders of '
            'finished worktrees, out/player/tree*/obj of builds that are done; nothing was built' % (', '.join('%.1f GB on %s' % (g, d) for d, g in sorted(low.items())), min_gb))


def _selftest():
    """6 processes want a slot with N=2 for 3 s each: never more than 2 hold at once; the product one, which came last, and then the train one go before the
    experiment ones that waited longer; plant: N=5 must show 5 at once (the check sees overlap)"""
    import tempfile
    d = tempfile.mkdtemp(prefix='io_slots_'); log = d + '/log.txt'
    def run(n, plant=False):
        env = dict(os.environ, BSP_IO_SLOTS_DIR=d + ('/p' if plant else '/s'), BSP_IO_SLOTS=str(5 if plant else n))
        ps = []
        for k, kind in enumerate(['experiment'] * 4 + ['train', 'product']):
            ps.append(subprocess.Popen([sys.executable, '-B', __file__, 'hold', kind, 'job%d' % k, log + ('p' if plant else '')], env=env)); time.sleep(0.4)
        for p in ps: p.wait()
        ev = sorted((float(a), int(b), c) for a, b, c in (l.split() for l in open(log + ('p' if plant else ''))))
        cur = peak = 0; order = []
        for t, delta, who in ev:
            cur += delta; peak = max(peak, cur)
            if delta > 0: order.append(who)
        return peak, order
    peak, order = run(2); ppeak, _ = run(2, plant=True)
    bad = []
    if peak > 2: bad.append('%d held at once with N=2' % peak)
    if order.index('job5') > 2 or order.index('job4') != order.index('job5') + 1: bad.append('the product build was not first in line and the train build second: %s' % order)
    if ppeak <= 2: bad.append('plant not caught: N=5 never showed more than 2 at once')
    print('io_slots selftest: peak %d with N=2, order %s; plant (N=5) peak %d -> %s' % (peak, ' '.join(order), ppeak, 'FAILED: ' + '; '.join(bad) if bad else 'ok'))
    shutil.rmtree(d, ignore_errors=True)
    return 1 if bad else 0


if __name__ == '__main__':
    a = sys.argv[1:]
    if a[:1] == ['hold']:                                   # selftest worker: hold a slot 3 s, log +1/-1 with times
        kind, what, log = a[1], a[2], a[3]
        with Slot(kind, what, log=lambda *x: None, poll=0.2):
            open(log, 'a').write('%.3f 1 %s\n' % (time.time(), what)); time.sleep(3); open(log, 'a').write('%.3f -1 %s\n' % (time.time(), what))
    elif a[:1] == ['selftest']: sys.exit(_selftest())
    else:
        print('io slots: %d (dir %s)' % (N, DIR))
        for i in range(N): print('  slot %d: %s' % (i, _read(DIR + '/slot%d.lock' % i) if _live(DIR + '/slot%d.lock' % i) else 'free'))
        for k, pid, t in waiters(): print('  waits: pid %d %s' % (pid, t))
