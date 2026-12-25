"""test_heavy_fifo.py - the queue of the heavy-build lock (24.12, t14; tools/build/heavy_queue.py + player.py heavy_lock).
Every waiter is a process of its own that runs the real player.heavy_lock on a temporary folder (never the real lock). "Old" waiters run the real older
player.py out of git. In every scenario: never two builds at once, everybody is served.   python -B tools/build/test_heavy_fifo.py [scenario ...]
  order      3 experiments wait (one with its clock a day ahead, one a day behind), then a train, then a release build: release, train, 1, 2, 3
  crash      the holder is killed; a waiter was killed; a ticket of a dead process with the pid of a live waiter lies there as a release build
  old        old-version release build and experiment among new ones: release, train, old experiment (it came first), new experiment
  mixed      old versions and the new one take the lock again and again: only "never two at once" and "all served"
  suspended  the first in line is suspended: the next goes on after TURN_S, the suspended one is served when it wakes
  bypass     two release builds behind a suspended holder: only one goes on without the lock, takes the lock when the holder dies, then the other
  yield      an experiment gives the lock to a waiting train at a unit boundary and goes on before the experiment that waited longer
  tickets    48 tickets made at once by 12 threads: 48 numbers
Plants (each must make its scenario fail): see PLANTS."""
import os, subprocess, sys, tempfile, threading, time
HERE = os.path.dirname(os.path.abspath(__file__)); REPO = os.path.dirname(os.path.dirname(HERE)); sys.path.insert(0, HERE)
OLD = ('b949de222', '0c0ff907e')                                          # train2 before this change (stalled-holder rule); b20rel of 24.12 (without it)
PLANTS = [('order', 'pollfirst', 'whoever polls first wins (before 24.12)'), ('crash', 'pidonly', 'a ticket counts as live when its pid runs, start time not looked at'),
          ('old', 'noadopt', 'waiters of old versions get no ticket'), ('suspended', 'noturn', 'no limit for a first in line that does not take the free lock'),
          ('bypass', 'freebypass', 'every release build may go on without the lock'), ('yield', 'noresume', 'an interrupted experiment queues at the back'),
          ('tickets', 'replace', 'a ticket number can be taken twice')]


def plant_in(hq, player, name):
    if name == 'pollfirst': hq.Place.look = lambda s: ([], [])
    if name == 'pidonly': hq.same_process = lambda pid, start: hq.start_of(pid) is not None
    if name == 'noadopt': q = hq.queue; hq.queue = lambda d, change=True: [w for w in q(d, False) if not w.old]
    if name == 'noturn': player.TURN_S = 1e9
    if name == 'freebypass': player.bypass = lambda holders, text: True
    if name == 'noresume': P = hq.Place; hq.Place = lambda *a, resumed=False: P(*a)
    if name == 'replace': hq.os = type('os', (), dict(vars(os), rename=staticmethod(os.replace)))


def worker(d, name, kind, version, plant, clock, times, hold):
    """waits for <name>.go, then (times x) takes the lock, holds it until <name>.free exists (hold = 0) or for hold s, gives it back"""
    real = time.time; sys.argv = ['player.py', 'link'] + ([] if kind == 'product' else ['--experiment'])
    os.environ.pop('TRAIN', None)
    if kind == 'train': os.environ['TRAIN'] = '1'
    if version == 'new': import player
    else:
        src = subprocess.run(['git', 'show', version + ':tools/build/player.py'], cwd=REPO, capture_output=True).stdout
        if not src: sys.exit('no old player.py %s in this repository' % version)
        import types; player = types.ModuleType('player'); player.__file__ = HERE + '/player.py'; exec(compile(src, player.__file__, 'exec'), player.__dict__)
    fast = types_time(1.0 if version == 'new' else 0.1, clock); player.time = fast          # an old version sleeps 5 s between looks: 0.5 s here
    player.COMMON, player.WAITDIR, player.LOCKFILE, player.OUT = d, d + '/wait', d + '/lock', d
    player.POLL, player.TURN_S = 0.25, 2.5 if os.path.exists(d + '/turn') else 1e9
    player.STALL_S, player.STALL_LOOK = (2.0, 0.3) if os.path.exists(d + '/stall') else (1e9, 1.0)
    player.log = lambda *a: open(d + '/%s.log' % name, 'a', encoding='utf-8').write('%.2f %s\n' % (real(), ' '.join(map(str, a))))
    event = lambda sign: open(d + '/events_%s' % name, 'a').write('%f %s\n' % (real(), sign))
    if version == 'new': import heavy_queue; plant_in(heavy_queue, player, plant)
    lock, unlock = player.heavy_lock, player._unlock
    def take(*a, **k): f = lock(*a, **k); event('+'); return f
    def give(f):
        if f is player._lockf[0]: event('-')
        unlock(f)
    player.heavy_lock, player._unlock = take, give
    open(d + '/%s.ready' % name, 'w').write(str(os.getpid()))
    until(d + '/%s.go' % name, 120)
    for i in range(times):
        player.heavy_lock(); t = real()
        while not os.path.exists(d + '/%s.free' % name) if not hold else real() - t < hold:
            player.unit_boundary() if os.path.exists(d + '/boundaries') else None
            sum(range(200000)); time.sleep(0.02)                                # a build that works uses CPU (the stall rule looks at it)
        if player._lockf[0] is not None: player._unlock(player._lockf[0]); player._lockf[0].close(); player._lockf[0] = None
        else: event('-')                                                  # went on without the lock and never got it


def types_time(scale, clock):
    class T: pass
    t = T(); t.__dict__.update({k: v for k, v in vars(time).items() if not k.startswith('__')})
    t.sleep = lambda s: time.sleep(s * scale); t.time = lambda: time.time() + clock; t.strftime = lambda f: time.strftime(f, time.localtime(time.time() + clock)); return t


def until(path, limit):
    t = time.time()
    while not os.path.exists(path):
        if time.time() - t > limit: return False
        time.sleep(0.03)
    return True


class Scene:
    def __init__(s, plant='', **flags):
        s.d = tempfile.mkdtemp(prefix='bsp_fifo_').replace('\\', '/'); s.plant, s.p, s.bad = plant, {}, []; os.makedirs(s.d + '/wait')
        for k in flags: open(s.d + '/' + k, 'w')
    def new(s, *defs):
        """(name, kind, version, clock, times, hold): start them, wait until all have loaded player.py"""
        for name, kind, *o in defs:
            version, clock, times, hold = o + ['new', 0, 1, 0.3][len(o):]
            s.p[name] = subprocess.Popen([sys.executable, '-B', __file__, 'worker', s.d, name, kind, version, s.plant or '-', str(clock), str(times), str(hold)], creationflags=0x08000000)
        for name, *_ in defs:
            if not until(s.d + '/%s.ready' % name, 90): raise SystemExit('worker %s did not start' % name)
    def pid(s, name): return int(open(s.d + '/%s.ready' % name).read())
    def go(s, *names):
        """each is in the queue before the next one starts"""
        for n in names:
            open(s.d + '/%s.go' % n, 'w'); pid = s.pid(n)
            if not s.wait(lambda: os.path.exists(s.d + '/wait/%d.txt' % pid) and os.path.getsize(s.d + '/wait/%d.txt' % pid) > 1 or s.events(n), 20): s.bad.append('%s never queued' % n)
            time.sleep(0.6)
    def free(s, n): open(s.d + '/%s.free' % n, 'w')
    def wait(s, f, limit):
        t = time.time()
        while time.time() - t < limit:
            if f(): return True
            time.sleep(0.05)
        return False
    def events(s, n):
        try: return [(float(a), b, n) for a, b in (l.split() for l in open(s.d + '/events_%s' % n))]
        except OSError: return []
    def done(s, names, limit=12):
        """names have all had the lock and given it back"""
        if not s.wait(lambda: all(s.p[n].poll() is not None for n in names), limit): s.bad.append('not served within %d s: %s' % (limit, ' '.join(n for n in names if s.p[n].poll() is None)))
    def end(s, order=None, ignore=()):
        """never two at once; order = who got it, one after the other"""
        for p in s.p.values():
            if p.poll() is None: p.kill()
            p.wait()
        ev = sorted(e for n in s.p if n not in ignore for e in s.events(n)); on = set()
        for t, sign, n in ev:
            if sign == '+' and on: s.bad.append('TWO BUILDS AT ONCE: %s beside %s' % (n, ' '.join(on)))
            on.add(n) if sign == '+' else on.discard(n)
        got = [n for _, sign, n in ev if sign == '+']
        if order and got != order.split(): s.bad.append('order %s, expected %s' % (' '.join(got), order))
        import shutil; shutil.rmtree(s.d, ignore_errors=True)
        return s.bad, ' '.join(got)


def order(plant=''):
    s = Scene(plant); s.new(('holder', 'experiment', 'new', 0, 1, 0), ('e1', 'experiment', 'new', 86400), ('e2', 'experiment', 'new', -86400), ('e3', 'experiment'), ('train', 'train'), ('release', 'product'))
    s.go('holder', 'e1', 'e2', 'e3', 'train', 'release'); s.free('holder'); s.done(['e1', 'e2', 'e3', 'train', 'release'])
    return s.end('holder release train e1 e2 e3')


def crash(plant=''):
    import heavy_queue as hq
    s = Scene(plant); s.new(('holder', 'experiment', 'new', 0, 1, 0), ('dead', 'product'), ('e1', 'experiment'), ('e2', 'experiment'))
    s.go('holder'); pid = s.pid('e1')
    hq.new_ticket(s.d + '/wait', 'product C:/x pid %d waiting since long ago' % pid, 0, pid, hq.start_of(pid) - 1)      # its process is gone, e1 got the pid
    s.go('e1', 'dead', 'e2'); s.p['dead'].kill(); s.p['dead'].wait(); s.p['holder'].kill()
    s.done(['e1', 'e2'])
    if any(hq.TICKET.fullmatch(n) for n in os.listdir(s.d + '/wait')): s.bad.append('tickets left: %s' % os.listdir(s.d + '/wait'))
    open(s.d + '/events_holder', 'a').write('%f -\n' % (s.events('holder')[0][0] + 0.001))      # killed: it wrote no end
    return s.end('holder e1 e2')


def old(plant=''):
    s = Scene(plant); s.new(('holder', 'experiment', 'new', 0, 1, 0), ('oldexp', 'experiment', OLD[1], 0, 1, 1.0), ('e1', 'experiment'), ('oldrelease', 'product', OLD[0], 0, 1, 1.0), ('train', 'train'))
    s.go('holder', 'oldexp', 'e1', 'oldrelease', 'train'); s.free('holder'); s.done(['oldexp', 'e1', 'oldrelease', 'train'], 20)
    return s.end('holder oldrelease train oldexp e1')


def mixed(plant=''):
    s = Scene(plant); w = [('o1', 'experiment', OLD[0]), ('o2', 'product', OLD[1]), ('o3', 'experiment', OLD[1]), ('n1', 'experiment', 'new'), ('n2', 'product', 'new'), ('n3', 'train', 'new')]
    s.new(*[x + (0, 4, 0.15) for x in w])
    for n, *_ in w: open(s.d + '/%s.go' % n, 'w')
    s.done([n for n, *_ in w], 60); return s.end()


def suspended(plant=''):
    import player
    s = Scene(plant, turn=1); s.new(('holder', 'experiment', 'new', 0, 1, 0), ('release', 'product'), ('e1', 'experiment'))
    s.go('holder', 'release', 'e1'); pid = s.pid('release'); player._pause([pid], True); s.free('holder'); s.done(['e1'], 9); player._pause([pid], False); s.done(['release'])
    return s.end('holder e1 release')


def bypass(plant=''):
    import heavy_queue as hq, player
    s = Scene(plant, stall=1); s.new(('holder', 'experiment', 'new', 0, 1, 0), ('r1', 'product', 'new', 0, 1, 0), ('r2', 'product'))
    s.go('holder'); player._pause([s.pid('holder')], True); s.go('r1', 'r2')
    if not s.wait(lambda: s.events('r1'), 12): s.bad.append('no release build went on beside the suspended holder')
    time.sleep(4.5)                                                        # r2 waits longer than twice the stall time: it must see that r1 works
    s.p['holder'].kill(); s.p['holder'].wait(); time.sleep(1.5); text = hq.text_of(s.d + '/lock') or ''
    if not hq.held(s.d + '/lock') or 'pid %d ' % s.pid('r1') not in text: s.bad.append('r1 did not take the lock after the holder died (%s)' % text)
    if s.events('r2'): s.bad.append('r2 went on too: ' + open(s.d + '/r2.log').read()[-300:].replace('\n', ' / '))
    s.free('r1'); s.done(['r1', 'r2']); return s.end('r1 r2', ignore=('holder',))


def yields(plant=''):
    s = Scene(plant, boundaries=1); s.new(('holder', 'experiment', 'new', 0, 1, 0), ('e1', 'experiment'), ('train', 'train'))
    s.go('holder', 'e1', 'train'); s.wait(lambda: len(s.events('holder')) > 2, 8); s.free('holder'); s.done(['holder', 'e1', 'train'])
    return s.end('holder train holder e1')


def tickets(plant=''):
    import heavy_queue as hq
    s = Scene(); real = hq.os; plant_in(hq, None, plant); got = []; b = threading.Barrier(12)
    def make(i):
        b.wait()
        for k in range(4): got.append(hq.new_ticket(s.d + '/wait', 'experiment t%d' % i, 3, i, 1))
    t = [threading.Thread(target=make, args=(i,)) for i in range(12)]; [x.start() for x in t]; [x.join() for x in t]; hq.os = real
    left = len(os.listdir(s.d + '/wait'))
    if len(set(got)) != 48 or left != 48: s.bad.append('48 tickets: %d different numbers, %d files' % (len(set(got)), left))
    return s.end()


SCENES = dict(order=order, crash=crash, old=old, mixed=mixed, suspended=suspended, bypass=bypass, tickets=tickets); SCENES['yield'] = yields


def main(only):
    sys.argv = ['player.py', 'link']; import player, heavy_queue as hq, io_slots
    t0 = time.time(); bad = []
    for r, want in (('C:/BSP/w/train', 1), ('C:\\BSP\\w\\train2', 1), ('C:/BSP/w/train2b', 1), ('C:/BSP/w/train_x', 1), ('C:/BSP/w/trainrow', 0), ('C:/BSP/w/hoses', 0), ('D:/train', 0)):
        if hq.is_train(r, {}) != bool(want): bad.append('is_train(%s)' % r)
    if not hq.is_train('C:/x', {'TRAIN': '1'}) or hq.is_train('C:/x', {'TRAIN': '0'}): bad.append('is_train TRAIN=')
    # a paused core step keeps its I/O slot: we (slot 0) may only pause while slot 1 is not held by another paused (= waiting) build
    io_slots.DIR = tempfile.mkdtemp(prefix='bsp_fifo_'); q = hq.queue; fs = [open(io_slots.DIR + '/slot%d.lock' % i, 'a+b') for i in (0, 1)]; n, io_slots.N = io_slots.N, 2
    for f, pid in zip(fs, (os.getpid(), 4)): hq.try_lock(f); hq.write_text(f, b'experiment core x C:/x pid %d since now' % pid)
    for waits, want in (([], True), ([hq.Waiter(3, 1, 4, 1, '', False)], False)):
        hq.queue = lambda d, change=True: waits
        if player._slot_left() != want: bad.append('_slot_left with %d paused builds holding a slot: %s' % (len(waits), not want))
    hq.queue = q; io_slots.N = n; [f.close() for f in fs]
    jobs = [(n, '') for n in SCENES if not only or n in only] + [(n, p) for n, p, _ in PLANTS if not only or n in only]; res = {}; gate = threading.Semaphore(4)
    def run(n, p):
        with gate:
            try: res[n, p] = SCENES[n](p)
            except BaseException as e: res[n, p] = (['the test itself failed: %r' % e], 'ERROR')
    serial = [j for j in jobs if j[0] == 'tickets']                         # it changes the module of this process
    th = [threading.Thread(target=run, args=j) for j in jobs if j not in serial]; [x.start() for x in th]; [x.join() for x in th]; [run(*j) for j in serial]
    for n, p in jobs:
        b, got = res[n, p]
        if not p: print('%-9s %s: %s' % (n, 'FAILED' if b else 'ok', '; '.join(b) or got or 'ok')); bad += ['%s: %s' % (n, x) for x in b]
        else:
            what = [w for a, q, w in PLANTS if q == p][0]
            print('  plant %-10s %s (%s): %s' % (p, 'caught' if b and got != 'ERROR' else 'NOT CAUGHT', what, '; '.join(b)[:200])); bad += [] if b and got != 'ERROR' else ['plant not caught: ' + p]
    print('test_heavy_fifo: %s, %.0f s' % ('FAILED: ' + '; '.join(bad) if bad else 'ok', time.time() - t0)); return 1 if bad else 0


if __name__ == '__main__':
    a = sys.argv[1:]
    if a[:1] == ['worker']: worker(a[1], a[2], a[3], a[4], '' if a[5] == '-' else a[5], float(a[6]), int(a[7]), float(a[8]))
    else: sys.exit(main(a))
