"""test_police_rules.py - review4: whom a release / train build suspends (player.py police(), heavy_queue.py), without a real process: it runs on every system.

  python -B tools/build/test_police_rules.py      exit 0 = every rule holds
  builds    'player.py names abi --changed origin/main' (the checks before a push) is no full build: never suspended
  slot      a build that would keep the last I/O slot (gen / core step), or waits for a slot, is not suspended: the release build would wait for it for ever
  yield     a train build beside a build it has suspended itself (both hold a slot) does not pause for a release build while no slot is left
  reap      a waiter that gets the lock removes its own file: another build that just listed the folder must go on"""
import ctypes, os, sys, tempfile, types
HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
if os.name != 'nt': sys.modules.setdefault('msvcrt', types.SimpleNamespace(LK_NBLCK=2, LK_UNLCK=0, locking=lambda *a: None))
import heavy_queue as Q
if os.name != 'nt': Q.start_of = lambda pid: 1
sys.argv = ['player.py', 'link']; import player
bad = []; d = tempfile.mkdtemp(prefix='police_'); ME = os.getpid()
player.WAITDIR, player.LOCKFILE, player.OUT = d + '/bsp_heavy_build.wait', d + '/bsp_heavy_build.lock', d; os.makedirs(player.WAITDIR)
player.log = lambda *a: None


def check(ok, what): print('%s %s' % ('ok  ' if ok else 'FAIL', what)); ok or bad.append(what)


def builds():
    p = r'"C:\py\python.exe" -B C:\w\tools\build\player.py'
    cmd = {1: (0, p), 2: (0, p + ' --experiment --jobs 6'), 3: (0, 'python tools/build/player.py gen'), 4: (0, p + ' names link'), 5: (0, p + ' names abi --changed origin/main'),
           6: (0, p + ' compare'), 7: (0, p + ' --only link_'), 8: (0, p + ' --help'), 9: (0, 'python tools/build/farm.py')}
    got = Q.full_builds(cmd); check(sorted(got) == [1, 2, 3, 4], 'builds: full = %s' % got)
    check(set(getattr(Q, 'HEAVY_STEPS', ())) | set(getattr(Q, 'OTHER_STEPS', ())) == set(player.ALL_STEPS), 'builds: heavy_queue knows every step of player.py')


def slots(held, waits=()):
    """the machine's two I/O slots held by these pids, more pids waiting for one"""
    io = player.io_slots; io.N = 2; io._live = lambda p: int(p[-6]) < len(held); io._read = lambda p: 'experiment gen x pid %d since' % held[int(p[-6])]
    io.waiters = lambda: [((1, 0.0), w, 'experiment 0 x') for w in waits]


def look(outside, held, waits=()):
    """pids that one look of the police suspends"""
    out = []; player.KIND, player.TRAIN = 'product', False; player._policed.clear(); player._stop[0] = False
    for p in Q.os.listdir(d + '/bsp_heavy_build.paused') if os.path.isdir(d + '/bsp_heavy_build.paused') else []: os.remove(d + '/bsp_heavy_build.paused/' + p)
    slots(held, waits); player.heavy_queue.unlocked_builds = lambda *a: outside; player._pause_tree = lambda p: out.append(p) or [p]
    player.police(once=True); return out


def slot():
    check(look([11], []) == [11], 'slot: a build outside the lock is suspended')
    check(look([11], [11]) == [11], 'slot: also with a slot, while the other one is free')
    check(look([11, 12], [11, 12]) == [11], 'slot: two builds hold both slots: one of them runs on')
    check(look([11], [], waits=[11]) == [], 'slot: a build that waits for a slot runs on')
    check(look([11, 12], [11, ME]) == [11, 12], 'slot: our own slot is one we can use')


def yields():
    slots([11, ME]); w = lambda p: types.SimpleNamespace(pid=p); player.heavy_queue.queue = lambda *a, **k: [w(99)]
    os.makedirs(d + '/bsp_heavy_build.paused', exist_ok=True)
    with open(d + '/bsp_heavy_build.paused/11.txt', 'w') as f: f.write('pauser %d 1 start 1\n' % ME)
    check(player._slot_left() is False, 'yield: the other slot belongs to a build we froze: no pause now')
    os.remove(d + '/bsp_heavy_build.paused/11.txt'); check(player._slot_left() is True, 'yield: the other slot belongs to a running build: pause')


def reap():
    w = d + '/wait2'; os.makedirs(w); p = w + '/4321.txt'
    with open(p, 'w') as f: f.write('#product')
    held, start = Q.held, Q.start_of
    def leaves(path): os.remove(path); return False                            # Place.leave() of a build that has just got the lock, between our listing and our look
    Q.held, Q.start_of = leaves, lambda pid: 1                                  # that build lives on
    try: n = Q.reap(w); check(n == 0, 'reap: a waiter that left meanwhile is no error')
    except OSError as e: check(False, 'reap: %s: %s (the build that asked for the lock would end here)' % (type(e).__name__, e))
    finally: Q.held, Q.start_of = held, start


if __name__ == '__main__':
    for f in (builds, slot, yields, reap):
        try: f()
        except Exception as e: check(False, '%s: %s: %s' % (f.__name__, type(e).__name__, e))
    import shutil; shutil.rmtree(d, ignore_errors=True)
    print('test_police_rules: ' + ('FAIL (%d)' % len(bad) if bad else 'PASS')); sys.exit(1 if bad else 0)
