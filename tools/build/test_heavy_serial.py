# test_heavy_serial.py - lockfix 24.12 (owner: ONE build per cycle). Temporary folders only, never the real lock; never touches a real build.
#   python -B tools/build/test_heavy_serial.py      exit 0 = every check held and every plant was caught
# 1 order: a full build takes the heavy-build lock BEFORE gen (static, on player.py's main block); plant: slots' player.py (gen first) must fail.
# 2 police: a release build that holds the lock suspends a full build running outside it, resumes it at its end; plant: no policing -> it keeps running.
# 3 orphans: a build recorded as paused by a dead pauser is resumed by the next player.py start (resume_orphans).
# 4 reap: the waiter files of dead processes go, a live waiter's file stays (493 dead files lay in the real folder on 24.12).
# 5 BSP_HEAVY_NO_WAIT=1: an --experiment build is refused while a release build holds the lock.
import os, re, subprocess, sys, tempfile, time
HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
sys.argv = ['player.py', 'link']
os.environ['BSP_HEAVY_POLICE_S'] = '0.5'
import player, heavy_queue as Q
bad, ok = [], []
d = tempfile.mkdtemp(prefix='heavy_serial_'); W = d + '/bsp_heavy_build.wait'; os.makedirs(W)
player.COMMON, player.WAITDIR, player.LOCKFILE, player.OUT = d, W, d + '/bsp_heavy_build.lock', d
msgs = []; player.log = lambda *a: msgs.append(' '.join(map(str, a)))


def order_ok(src):
    m = src[src.index("if __name__ == '__main__':\n    import atexit"):]
    g, h = m.find("if 'gen' in STEPS: gen()"), m.find('heavy_lock(')
    return 0 <= h < g


# 1
if order_ok(open(HERE + '/player.py', encoding='utf-8').read()): ok.append('order: lock before gen')
else: bad.append('order: player.py runs gen before it takes the heavy-build lock')
old = subprocess.run(['git', 'show', 'f02e6daeb:tools/build/player.py'], cwd=HERE, capture_output=True, text=True, encoding='utf-8').stdout
if old and order_ok(old): bad.append('PLANT NOT CAUGHT: the old player.py (gen before the lock) passed the order check')
elif old: ok.append('plant caught: old order (gen first)')
if not player.heavy_first(['gen', 'names'], None) or player.heavy_first(['gen'], re.compile('x')): bad.append('heavy_first: gen of a full build must count, an --only build must not')

# a fake full build of an OLD player.py: its command line names tools/build/player.py, it ticks a file
tick = d + '/ticks.txt'
FAKE = 'import sys,time\nwhile True:\n    open(sys.argv[1],"a").write("x"); time.sleep(0.1)'


def fake():
    return subprocess.Popen([sys.executable, '-c', FAKE, tick, 'tools/build/player.py', '--experiment'], creationflags=0x08000000)


def grows(s=1.5):
    a = os.path.getsize(tick) if os.path.exists(tick) else 0; time.sleep(s); return (os.path.getsize(tick) if os.path.exists(tick) else 0) > a


REAL_CMDLINES = Q._cmdlines
def only(p):   # the test sees ONLY its own fake: a real build of this PC must never be suspended by a test
    return lambda: {k: v for k, v in REAL_CMDLINES().items() if k in (p.pid, os.getpid())}


# 2 police (product build holds the lock)
p = fake(); Q._cmdlines = only(p); time.sleep(1)
player.KIND, player.TRAIN = 'product', False
player.heavy_lock(); time.sleep(3)
frozen = not grows()
os.path.exists(Q.pause_dir(player.LOCKFILE) + '/%d.txt' % p.pid) or bad.append('police: no paused record for the suspended build')
player.unpolice(); resumed = grows()
if frozen and resumed: ok.append('police: outside build suspended while the release build held the lock, resumed at its end')
else: bad.append('police: frozen=%s resumed=%s' % (frozen, resumed))
player._unlock(player._lockf[0]); player._lockf[0].close(); player._lockf[0] = None; time.sleep(1)
# plant: an experiment holder does not police -> the outside build keeps running
player.KIND = 'experiment'; player._policed.clear(); player.heavy_lock(); time.sleep(2)
if grows(): ok.append('plant caught: without policing the outside build ran beside the holder')
else: bad.append('PLANT NOT CAUGHT: an experiment holder suspended a build')
player._unlock(player._lockf[0]); player._lockf[0].close(); player._lockf[0] = None
# review4 item 14: a TRAIN build holding the lock must not freeze a release build that is starting (no --experiment); plant: the rule switched off
p.kill(); p.wait(); time.sleep(0.5)
p = subprocess.Popen([sys.executable, '-c', FAKE, tick, 'tools/build/player.py', '--jobs', '8'], creationflags=0x08000000); Q._cmdlines = only(p); time.sleep(1)
player.KIND, player.TRAIN = "experiment", True; player._policed.clear(); msgs.clear(); player.heavy_lock(); time.sleep(7)
runs = grows(); player.unpolice(); player._unlock(player._lockf[0]); player._lockf[0].close(); player._lockf[0] = None; time.sleep(1)
src = open(HERE + '/player.py', encoding='utf-8').read(); rule = "if (TRAIN or KIND != 'product') and '--experiment' not in cmd.get(pid, (0, ''))[1]: continue"
if runs and rule in src and not any('suspended' in m for m in msgs): ok.append('item 14: a train build left a starting release build running')
else: bad.append('item 14: release build frozen by a train build (runs=%s, rule in player.py %s)' % (runs, rule in src))
player.police.__globals__['TRAIN'] = True
_orig = Q._cmdlines; Q._cmdlines = lambda: {k: (v[0], v[1] + ' --experiment') for k, v in _orig().items()}   # plant: the release build looks like an experiment
msgs.clear(); player._policed.clear(); player.heavy_lock(); t14 = time.time()
while time.time() - t14 < 20 and not any('suspended' in m for m in msgs): time.sleep(0.5)
frozen14 = not grows(); player.unpolice(); player._unlock(player._lockf[0]); player._lockf[0].close(); player._lockf[0] = None
Q._cmdlines = _orig; player.TRAIN = False; time.sleep(1)
(ok if frozen14 else bad).append('plant caught: without the rule the train build froze it' if frozen14 else 'PLANT NOT CAUGHT: item 14')

# 3 orphan: suspended by a pauser that is gone -> resumed by resume_orphans
dead = subprocess.Popen([sys.executable, '-c', 'pass']); dead.wait()
player._pause(player._tree(p.pid), True); time.sleep(0.5)
os.makedirs(Q.pause_dir(player.LOCKFILE), exist_ok=True)
open(Q.pause_dir(player.LOCKFILE) + '/%d.txt' % p.pid, 'w').write('pauser %d 1 start 0\n' % dead.pid)
still = not grows(1.0)
got = Q.resume_orphans(player.LOCKFILE, lambda q: player._pause(player._tree(q), False))
if still and got == [p.pid] and grows(): ok.append('orphan: a build paused by a dead release build was resumed')
else: bad.append('orphan: paused=%s resumed=%s' % (still, got))
p.kill()

# 4 reap
for pid in (dead.pid, 999999):
    open('%s/%d.txt' % (W, pid), 'w').write('#experiment C:/x pid %d waiting since 23.12 15:59\n' % pid)
os.utime('%s/%d.txt' % (W, dead.pid), (time.time() - 7200, time.time() - 7200))
live = subprocess.Popen([sys.executable, '-c', 'import msvcrt,os,time; f=open(r"%s/%%d.txt" %% os.getpid(),"a+b"); f.seek(0); msvcrt.locking(f.fileno(), msvcrt.LK_NBLCK, 1); f.write(b"#product C:/x"); f.flush(); time.sleep(8)' % W])
time.sleep(2); n = Q.reap(W); left = sorted(os.listdir(W))
if n == 2 and '%d.txt' % live.pid in left: ok.append('reap: 2 dead waiter files removed, the live one kept')
else: bad.append('reap: removed %d, left %s' % (n, left))
live.kill(); live.wait()

# 5 no-wait: a product build holds the lock -> experiment refused
holder = subprocess.Popen([sys.executable, '-c', 'import msvcrt,time; f=open(r"%s","a+b"); f.seek(0); msvcrt.locking(f.fileno(), msvcrt.LK_NBLCK, 1); f.truncate(1); f.write(b"product C:/BSP/b2012 pid 1 since now"); f.flush(); time.sleep(8)' % player.LOCKFILE])
time.sleep(2); player.KIND = 'experiment'; os.environ['BSP_HEAVY_NO_WAIT'] = '1'
try: player.refuse_if_busy(); bad.append('no-wait: the experiment was not refused while a release build held the lock')
except SystemExit as e: ok.append('no-wait: ' + str(e)[:80])
holder.kill(); holder.wait()
print('\n'.join(['ok   ' + x for x in ok] + ['FAIL ' + x for x in bad]))
bad and print('log:', msgs[-6:])
print('test_heavy_serial: %s' % ('FAIL' if bad else 'PASS (%d checks, plants caught)' % len(ok)))
sys.exit(1 if bad else 0)
