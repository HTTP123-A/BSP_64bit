# test_build_priority.py - 23.12: a single-threaded build step (gen.py / name_generated, core_c's gen and k2) must not starve. On 23.12 an Idle gen step
# got ~0 CPU for an hour. Now: experiment builds run them at BelowNormal, product builds at Normal (player.ONE_THREAD, core_c.ONE_THREAD).
#   python -B tools/build/test_build_priority.py
# Starved step: every logical CPU busy with Idle-priority work (what N other builds' compilers are) for 8 s; a counting step at the build's
# priority must get far more done than the same step at Idle (plant: both at Idle -> the check must see no gain and fail).
import os, subprocess, sys, time
HERE = os.path.dirname(os.path.abspath(__file__)); NOWIN, IDLE, BELOW, NORMAL = 0x08000000, 0x40, 0x4000, 0x20
COUNT = 'import time,sys\nn=0; end=time.time()+float(sys.argv[1])\nwhile time.time()<end: n+=1\nprint(n)'
BURN = 'import time,sys\nend=time.time()+float(sys.argv[1])\nwhile time.time()<end: pass'
def race(prio_a, prio_b, secs=8.0):
    burn = [subprocess.Popen([sys.executable, '-c', BURN, str(secs + 1)], creationflags=NOWIN | IDLE) for _ in range(os.cpu_count() or 8)]
    time.sleep(0.5)
    a = subprocess.Popen([sys.executable, '-c', COUNT, str(secs)], stdout=subprocess.PIPE, creationflags=NOWIN | prio_a)
    b = subprocess.Popen([sys.executable, '-c', COUNT, str(secs)], stdout=subprocess.PIPE, creationflags=NOWIN | prio_b)
    na, nb = int(a.communicate()[0] or 0), int(b.communicate()[0] or 0)
    for p in burn: p.wait()
    return na, nb
def prio_of(kind):
    code = 'import sys; sys.argv=["player.py","gen"%s]; sys.path.insert(0,r"%s"); import player; print(player.ONE_THREAD)' % (', "--experiment"' if kind == 'experiment' else '', HERE)
    return int(subprocess.run([sys.executable, '-B', '-c', code], capture_output=True, text=True).stdout.strip().splitlines()[-1])
bad = []
pe, pp = prio_of('experiment'), prio_of('product')
if (pe, pp) != (BELOW, NORMAL): bad.append('player.ONE_THREAD: experiment %#x product %#x (want BelowNormal 0x4000 / Normal 0x20)' % (pe, pp))
src = open(os.path.join(HERE, 'player.py'), encoding='utf-8').read()
if "gen.py'], cwd=REPO, capture_output=True, creationflags=HIDDEN | ONE_THREAD)" not in src: bad.append('player.py gen() does not run gen.py at ONE_THREAD')
if open(os.path.join(HERE, 'core_c.py'), encoding='utf-8').read().count('creationflags=ONE_THREAD') < 2: bad.append('core_c.py gen/k2 not at ONE_THREAD')
nb_, ni = race(BELOW, IDLE)
pi1, pi2 = race(IDLE, IDLE)
gain, pgain = nb_ / max(ni, 1), pi1 / max(pi2, 1)
if gain < 2: bad.append('BelowNormal step did only %.1fx the work of an Idle one under Idle load' % gain)
plant_caught = pgain < 2
if not plant_caught: bad.append('plant not caught: two Idle steps differed %.1fx' % pgain)
print('under %d Idle burners: BelowNormal step %d vs Idle step %d (%.1fx); plant Idle vs Idle %.1fx (caught: %s); ONE_THREAD experiment %#x product %#x'
      % (os.cpu_count(), nb_, ni, gain, pgain, plant_caught, pe, pp))
print('\n'.join(bad) or 'test_build_priority: ok')
sys.exit(1 if bad else 0)
