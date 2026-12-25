# test_heavy_lock.py - the heavy-build lock's priority (17/12): an --experiment build does not take the lock while a product build waits, and takes it
# when that waiter is gone. Uses a temporary folder, not the real lock.   python -B tools/build/test_heavy_lock.py   (exit 0 = ok)
import os, subprocess, sys, tempfile, threading, time
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
sys.argv = ['player.py', 'link', '--experiment']
import player
d = tempfile.mkdtemp(); player.COMMON = d; player.WAITDIR = d + '/bsp_heavy_build.wait'; os.makedirs(player.WAITDIR)
player.LOCKFILE = d + '/bsp_heavy_build.lock'                              # 23.12: before, the test took the REAL lock (and waited behind real builds)
player.OUT = d; msgs = []; player.log = lambda *a: msgs.append(' '.join(map(str, a)))
# a "product build" waiting: another process holds its waiter file for 12 s
# 23.12: the waiter file is named by the child's own pid (waiters() skips files of dead pids; 999999 never ran, so the old test only passed because it
# also used the real lock, which other builds held)
cmd = [sys.executable, '-c', 'import msvcrt,os,time; f=open(r"%s/%%d.txt" %% os.getpid(),"a+b"); f.seek(0); msvcrt.locking(f.fileno(), msvcrt.LK_NBLCK, 1); f.write(b"#product C:/x pid %%d waiting since now\\n" %% os.getpid()); f.flush(); time.sleep(12)' % player.WAITDIR]
child = subprocess.Popen(cmd)
time.sleep(2); got = []
threading.Thread(target=lambda: got.append((player.heavy_lock(), time.time())), daemon=True).start()
t0 = time.time(); time.sleep(8); early = bool(got)
child.wait(); time.sleep(8); late = bool(got)
print('taken while the product build waited: %s; taken after it left: %s; log: %s' % (early, late, msgs[:2]))
# yield: the experiment holds the lock, a product build starts waiting -> at the next unit boundary the lock is free for it
child = subprocess.Popen(cmd); time.sleep(2); y = threading.Thread(target=player.unit_boundary, daemon=True); y.start(); time.sleep(4)
probe = open(d + '/bsp_heavy_build.lock', 'a+b'); freed = player._try(probe)
if freed: player._unlock(probe)
probe.close(); child.wait(); y.join(40); back = player._lockf[0] is not None and not y.is_alive()
print('yielded to the product build: %s; lock back after it: %s' % (freed, back))
sys.exit(0 if not early and late and any('before us: product' in m for m in msgs) and freed and back else 1)
