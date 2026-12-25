# test_heavy_stall.py - 23.12: a product build waiting for the heavy-build lock goes on without it when the holder makes no progress (suspended:
# no CPU, no log growth), and keeps waiting while the holder works. Temporary folder, not the real lock.   python -B tools/build/test_heavy_stall.py
# Phases (holder = a process that holds the lock as "experiment ... pid N"):
#   A holder busy (CPU moves)                 -> the product build must still wait after 3x the stall time   (plant against a false "stalled")
#   B holder suspended, stall check disabled  -> still waiting (the old behaviour: a suspended holder held a release build for ever)
#   C holder suspended, stall check on        -> the product build goes on (heavy_lock returns, log says why)
import os, subprocess, sys, tempfile, threading, time
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
sys.argv = ['player.py', 'link']
import player
assert player.KIND == 'product'
d = tempfile.mkdtemp(); player.COMMON = d; player.WAITDIR = d + '/bsp_heavy_build.wait'; player.LOCKFILE = d + '/bsp_heavy_build.lock'; os.makedirs(player.WAITDIR)
msgs = []; player.log = lambda *a: msgs.append(' '.join(map(str, a)))
player.STALL_LOOK = 0.5
hold = ('import msvcrt,os,time; f=open(r"%s","a+b"); f.seek(0); msvcrt.locking(f.fileno(), msvcrt.LK_NBLCK, 1); f.write(b"#experiment C:/nowhere pid %%d since now" %% os.getpid()); f.flush()\n'
        'while True: sum(range(200000))' % player.LOCKFILE)
child = subprocess.Popen([sys.executable, '-c', hold]); time.sleep(2)
def wait_for(limit, secs):
    player.STALL_S = limit; got = []
    t = threading.Thread(target=lambda: got.append(player.heavy_lock()), daemon=True); t.start(); t.join(secs)
    return got, t
bad = []
got, ta = wait_for(2.0, 7.0)
if got: bad.append('A: bypassed a holder that works')
player._pause([child.pid], True)
player.STALL_S = float('inf'); time.sleep(6)                     # the thread of A is still waiting: with no stall limit it must stay
if got: bad.append('B: a suspended holder was bypassed without the stall check')
player.STALL_S = 2.0; ta.join(10)                                # the same waiting build, now with the check (STALL_S is read at every look)
if not got: bad.append('C: the suspended holder kept the product build waiting')
player._pause([child.pid], False); child.kill()
said = [m for m in msgs if 'no progress' in m]
print('A busy holder: waited; B suspended, no check: waited; C suspended, check: %s; log: %s' % ('went on' if got else 'still waiting', said[:1]))
print('\n'.join(bad) or 'test_heavy_stall: ok')
sys.exit(1 if bad else 0)
