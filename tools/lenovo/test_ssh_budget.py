# test_ssh_budget.py [plant|selfcheck]  (22/12, after the sshd flood on the Lenovo): offline, in virtual time, no ssh at all.
#   1 a lock held for 10 minutes: acquire --wait 700 must start <= 20 ssh connections (was ~60: two calls every 20 s)
#   2 the shared rate limit: 200 connections asked in a burst never put more than 30 into any 60 s window
#   3 an older waiter in front of us: waiting costs no connection at all
#   plant: the old tight loop is put back (poll every 1 s): scenario 1 must FAIL.   selfcheck: normal PASS and planted FAIL -> exit 0
import os, subprocess, sys, tempfile, types
HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
PLANT = len(sys.argv) > 1 and sys.argv[1] == 'plant'
if len(sys.argv) > 1 and sys.argv[1] == 'selfcheck':
    a = subprocess.run([sys.executable, '-B', __file__], capture_output=True, text=True); b = subprocess.run([sys.executable, '-B', __file__, 'plant'], capture_output=True, text=True)
    print(a.stdout.strip()[-300:]); print('plant:', b.stdout.strip()[-300:]); sys.exit(0 if a.returncode == 0 and b.returncode != 0 else 1)
os.environ['LENOVO_SSH'] = 't@fake'; os.environ['SSHGUARD_DIR'] = tempfile.mkdtemp(prefix='sshguard_t_')
import sshguard, lenovo_lock as L

class Clock:
    t = 1_000_000.0
    def time(self): return self.t
    def sleep(self, s): self.t += max(0, s)
    strftime = staticmethod(lambda *a: '00:00:00'); localtime = staticmethod(lambda *a: None)
C = Clock(); sshguard._now, sshguard._sleep = C.time, C.sleep
L.time = C
if PLANT: sshguard.backoff = lambda n, lo=10, hi=120: 1.0          # the tight loop

def expect(c, m):
    if not c: raise AssertionError(m)

def s_held_ten_minutes():
    calls = []; start = C.t
    def fake(cmd, timeout):
        calls.append(C.t); now = int(C.t)
        if C.t - start < 600: return 0, 'BUSY\nHELD tok other host 1 %d %d\nNOW %d' % (start, now, now)      # held, heartbeat fresh
        return 0, 'TAKEN'
    L._run_bounded = fake; L.HOST = 't@fake'
    wf = os.path.join(tempfile.mkdtemp(), 'w.txt'); L.WAITERS = os.path.dirname(wf)
    rc = L.wait_loop('abc', 'test', 700, 1800, C.t, wf)
    expect(rc == 0, 'lock not taken after the holder left, rc %s' % rc)
    expect(len(calls) <= 20, 'a 10 minute wait used %d ssh calls (limit 20)' % len(calls))
    print('lock held 10 min: %d ssh invocations (first gaps %s s)' % (len(calls), [round(b - a) for a, b in zip(calls, calls[1:])][:8]))

def s_rate_limit():
    ts = []
    for i in range(200):
        sshguard.take('m1', 't'); ts.append(C.t)
    worst = max(sum(1 for u in ts if t0 <= u < t0 + 60) for t0 in ts)
    expect(worst <= 30, '%d connections inside one minute (limit 30)' % worst)
    print('burst of 200: at most %d in any 60 s, took %d s' % (worst, ts[-1] - ts[0]))

def s_older_waiter_no_ssh():
    d = tempfile.mkdtemp(); L.WAITERS = d; calls = []
    L._run_bounded = lambda cmd, timeout: (calls.append(1), (0, 'BUSY'))[1]
    # an older waiter file (real mtime now, created before ours)
    import time as rt
    open(os.path.join(d, 'a.txt'), 'w').write('x'); os.utime(os.path.join(d, 'a.txt'), (rt.time() - 5, rt.time()))
    # our file is newer; virtual clock makes the other file "old" only when > 60 s virtual: refresh it by pinning real time
    L.time = types.SimpleNamespace(time=lambda: rt.time(), sleep=lambda s: C.sleep(s) or (_ for _ in ()).throw(StopIteration) if C.t > 1_000_000 + 400 else C.sleep(s),
                                   strftime=Clock.strftime, localtime=Clock.localtime)
    wf = os.path.join(d, 'z.txt')
    try: L.wait_loop('zzz', 'test', 5, 1800, rt.time(), wf)
    except StopIteration: pass
    expect(len(calls) == 0, 'waiting behind an older waiter made %d ssh calls' % len(calls))
    print('behind an older waiter: 0 ssh invocations')

ok = True
for f in (s_held_ten_minutes, s_rate_limit, s_older_waiter_no_ssh):
    try: f(); print('PASS', f.__name__)
    except Exception as e: ok = False; print('FAIL', f.__name__, e)
sys.exit(0 if ok else 1)
