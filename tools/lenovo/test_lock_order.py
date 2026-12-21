# test_lock_order.py : the machine lock goes to the one who waits longest; a waiter that died (no fresh file for 60 s) does not block. Local files only, no machine.
import os, sys, tempfile, time
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); import lenovo_lock as L
L.WAITERS = tempfile.mkdtemp().replace('\\', '/')
def w(n): p = L.WAITERS + '/' + n + '.txt'; open(p, 'w').write(n); time.sleep(0.05); return p
a, b, c = w('zz_first'), w('mm_second'), w('aa_third')
open(a, 'w').write('again')                                                      # the refresh of every 20 s keeps the place
bad = []
def ok(t, v):
    if not v: bad.append(t)
def run():
    bad.clear(); ok('first may take', not L.older_waiter(a)); ok('second waits', L.older_waiter(b)); ok('third waits', L.older_waiter(c))
    old = time.time() - 120; os.utime(a, (old, old)); ok('a dead first does not block', not L.older_waiter(b)); ok('third still waits', L.older_waiter(c)); os.utime(a)
    return list(bad)
r = run(); real = L.older_waiter; L.older_waiter = lambda wf: False; planted = run(); L.older_waiter = real     # plant: nobody yields
print('lock order', 'PASS' if not r and planted else 'FAIL', r, 'plant caught' if planted else 'plant NOT caught'); sys.exit(1 if r or not planted else 0)
