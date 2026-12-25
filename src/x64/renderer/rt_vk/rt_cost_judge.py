"""rt_cost_judge.py - judge of a pair of game flights, rt=off and rt=on (same mission, machine, size), Windows or Linux: is RT really on, are its
shadows where the atlas has them, does it freeze the game, what does it cost. Needs only the run's guest64.log + bsp_r4lib.log (run it where they are).

  python -B rt_cost_judge.py OFF_RUN ON_RUN [--dyn] [--max-cpu 0.30]     last line RT COST PASS | FAIL
  python -B rt_cost_judge.py --selftest                                  rules against made-up logs; each plant must be caught
--dyn: the flight had rt_dyn=1, the ship flags must be in the traced scene. --max-cpu: renderer-thread ms a frame RT may add.
Real plants: a flight with rt_plant=1 (transposed matrices) fails "wrong place"; a flight of the train 3 Linux package fails "freeze" (it freed
~530 meshes with ~2,000 vkFreeMemory calls in one frame).
"""
import os, re, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from rt_fly_judge import judge, FAULT
FREEZE = 25.0      # ms of RT work in one frame after the first log period (loading); the wait for the D3D11 queue is not in it: the slowest frame shows that

NOTHING = 'INCONCLUSIVE: the check frame has no shadow to compare'

def find(run, name):
    for d in ('', 'run', 'analysis', 'logs'):
        p = os.path.join(run, d, name)
        if os.path.exists(p): return open(p, encoding='utf-8', errors='replace').read()
    return ''
RING = re.compile(r'slowest ([\d.]+), ([\d.]+) ms of it in the renderer, [\d.]+ waiting for its thread \(([\d.]+) busy\).*?mission clock ([\d.]+)')
def periods(guest, start=25): return [m for m in RING.findall(guest) if start <= float(m[3]) < 500]   # the mission after its loading, not the menu
def renderer(guest):   # ms a frame of the renderer's own work: its thread's busy time (Windows, render_thread=1) or its time inside the game's thread
    v = [max(float(m[1]), float(m[2])) for m in periods(guest)]
    return sum(v) / len(v) if v and max(v) > 0 else None
def longest(guest, check=0):   # check: the frame of rt_check; only the log period that holds it is left out (its read-backs take 0.1 s)
    v = []; last = -1
    for f, ms, clock in re.findall(r'ring: frame (\d+):.*?slowest ([\d.]+),.*?mission clock ([\d.]+)', guest):
        if 25 <= float(clock) < 500 and not last < check <= int(f): v.append(float(ms))
        last = int(f)
    return max(v) if v else None

def rules(goff, lon, gon, dyn, cap):   # -> (what is wrong, the numbers)
    bad = judge('on', re.sub(r'(RT shadows on: quality )\d', r'\g<1>1', lon), gon); say = []
    if FAULT.search(goff) or 'MISSION RESULT' not in goff: bad.append('the rt=off flight itself is no good')
    for at, a, i in re.findall(r'RT GAME CHECK .*?(?:atlas shadow ([\d.]+)%.*?)?agreement ([\d.]+)%, shadow IoU ([\d.]+)%', lon):
        if at and float(at) < 0.2:   # 24.12: a Windows flight at frame 1500 = the mission's first second, nothing in shadow: a good build and a plant look the same
            bad.append(NOTHING + ' (atlas shadow %s %%): fly again with a later rt_check' % at); continue
        say.append('agreement %s %%, IoU %s %%' % (a, i))
        if float(a) < 95 or float(i) < 15: bad.append('shadows in the wrong place (agreement %s %%, IoU %s %%)' % (a, i))
    fr = [float(x) for x in re.findall(r'longest frame of RT work ([\d.]+) ms', lon)][1:]
    if fr:
        say.append('longest frame of RT work %.1f ms' % max(fr))
        if max(fr) > FREEZE: bad.append('freeze: %.1f ms of RT work in one frame' % max(fr))
    c = re.search(r'RT GAME CHECK frame (\d+)', lon); a, b = longest(goff), longest(gon, int(c[1]) if c else 0)
    if a and b:
        say.append('slowest frame after 25 s %.0f -> %.0f ms' % (a, b))
        if b > a + 60: bad.append('freeze: the slowest frame after 25 s of mission grows from %.0f to %.0f ms' % (a, b))
    a, b = renderer(goff), renderer(gon)
    if a is None or b is None: bad.append('no renderer-thread times')
    else:
        say.append('renderer thread %.2f -> %.2f ms (+%.2f)' % (a, b, b - a))
        if cap is not None and b - a > cap: bad.append('RT adds %.2f ms to the renderer thread (at most %.2f)' % (b - a, cap))
    if dyn:
        d = re.findall(r'dynamic VB: .*? ([\d.]+) decoded \(([\d.]+) BLAS, (\d+) triangles a frame, pool full (\d+)\)', lon)[1:]
        if not d or not all(float(x[0]) > 0 and int(x[2]) > 0 for x in d) or int(d[-1][3]): bad.append('flags (dynamic buffers) are not in the traced scene')
        else: say.append('flags: %s draws, %s triangles a frame' % (d[-1][0], d[-1][2]))
    return bad, say

def selftest():
    ring = lambda r, l: ''.join('ring: frame %d: 59.6 frames a second, 16.77 ms a frame, slowest %.1f, %.2f ms of it in the renderer, 0.00 waiting for its thread (0.00 busy), x, mission clock %d.0\n' % (600 * k, l if k == 4 else 20, r, 10 * k) for k in range(1, 7))
    g = lambda r, l: ring(r, l) + 'MISSION RESULT IJN11: 70 s game time, longest frame 800 ms, entities\n'
    lib = 'RT probe: X (code 0) -> available\nRT shadows on: quality 1 + temporal\nRT GAME CHECK frame 1500: x, atlas shadow 1.67%, RT shadow 2.58%, agreement 99.00%, shadow IoU 42.6%, 1\n' + ''.join(
        'RT shadows: last 600 frames: GPU blas 0.0 + tlas 0.1 + trace 0.3 ms, CPU x, 1200 instances\nRT CPU: early flush 0 ms; dynamic VB: 2.9 draws a frame recorded (1 KB copied), 2.9 decoded (1.0 BLAS, 2588 triangles a frame, pool full 0), capped\n'
        'RT CPU: longest frame of RT work %.1f ms (x)\nRT RACE CHECK: 600 traces checked, 0 with x -> ok\n' % f for f in (180, 3, 4))
    good = (g(3.03, 91), lib, g(3.30, 92)); fail = 0
    bad, say = rules(*good, True, 0.30); print('good pair: %s (%s)' % ('ok' if not bad else 'FAIL ' + '; '.join(bad), ', '.join(say))); fail += bool(bad)
    sw = lambda i, a, b: tuple(x.replace(a, b) if k == i else x for k, x in enumerate(good))
    for what, l, want in (('freeze (meter)', sw(1, 'RT work 4.0', 'RT work 212.0'), 'freeze'), ('freeze (old package: no meter)', (good[0], re.sub(r'RT CPU: longest.*\n', '', lib), g(3.30, 230)), 'freeze'),
                          ('freeze (waiting, not work)', (good[0], lib, g(3.30, 230)), 'freeze'),
                          ('too expensive', (good[0], lib, g(3.70, 92)), 'renderer thread'), ('transposed matrices', sw(1, 'IoU 42.6', 'IoU 0.0'), 'wrong place'), ('empty check frame', sw(1, 'atlas shadow 1.67', 'atlas shadow 0.00'), 'INCONCLUSIVE'), ('no flags', sw(1, '2.9 decoded', '0.0 decoded'), 'flags'),
                          ('RT never started', sw(1, 'RT shadows on', 'x'), 'RT shadows on'), ('race', sw(1, '0 with x -> ok', '3 with x -> FAIL'), 'race'), ('fault', sw(2, 'MISSION', 'guest fault\nMISSION'), 'fault'),
                          ('no times', (good[0], lib, 'MISSION RESULT'), 'no renderer-thread')):
        bad, _ = rules(*l, True, 0.30); hit = any(want in b for b in bad); fail += not hit; print('  plant %s: %s' % (what, 'caught' if hit else 'MISSED ' + str(bad)))
    print('rt_cost_judge selftest: ' + ('ok' if not fail else 'FAIL')); return fail

if __name__ == '__main__':
    if '--selftest' in sys.argv: sys.exit(1 if selftest() else 0)
    a = sys.argv[1:]; cap = None
    if '--max-cpu' in a: i = a.index('--max-cpu'); cap = float(a[i + 1]); del a[i:i + 2]
    dyn = '--dyn' in a; a = [x for x in a if x != '--dyn']
    bad, say = rules(find(a[0], 'guest64.log'), find(a[1], 'bsp_r4lib.log'), find(a[1], 'guest64.log'), dyn, cap)
    print('%s against %s: %s' % (os.path.basename(a[1]), os.path.basename(a[0]), ', '.join(say)))
    only = bad and all(b.startswith('INCONCLUSIVE') for b in bad)   # exit code 2: neither a pass nor a caught plant
    for b in bad: print('  ' + (b if b.startswith('INCONCLUSIVE') else 'FAIL: ' + b))
    print('RT COST ' + ('PASS' if not bad else 'INCONCLUSIVE' if only else 'FAIL')); sys.exit(0 if not bad else 2 if only else 1)
