"""run.py - the judge of the Linux input flight (linux/boot/m3_check.py) on real flights and on planted ones.
  python -B src/x64/clean/tests/m3_judge/run.py            exit 0 = every flight gets its verdict
  python -B src/x64/clean/tests/m3_judge/run.py trim BOOT.txt NAME   cut a flight's log down to flights/NAME.txt (the lines the judge reads, the meter from the mission on)
24.12: a good flight of train 2 failed at 'rudder right +1.8 deg' (limit 2): the net change over the window still held the swing left over from the A key before.
Measuring from the extreme of the window has its own danger: a plane that only swings back, no rudder at work, must not pass. So:
  GOOD    the same scenario, real flights (A40, pctest), the one that failed among them: PASS
  DEAD    real flights without some keys (no D / no A and D / no W / no S and W): FAIL, and at the axis itself, also when the key state says 'pressed'
          (the key arrives, the game does nothing: the keyboard state cannot be what saves the judge)
  PLANTS  a real log changed: the largest swing-back seen (3.2 degrees) twice as fast, a turn to the wrong side, a bank left over, one fault line, a dropped event"""
import os, re, sys
HERE = os.path.dirname(os.path.abspath(__file__)); LOGS = os.path.join(HERE, 'flights')
sys.path.insert(0, os.path.join(os.path.dirname(os.path.dirname(HERE)), 'linux', 'boot'))
import m3_check as J
GOOD = ('train2_first', 'train2_rerun2', 'l2011b_pctest', 'a40_1224')
DEAD = {'no_d': ('rudder right',), 'no_a_d': ('rudder left', 'rudder right'), 'no_w': ('speed up',), 'no_s_w': ('slow down', 'speed up')}
KEY = {'slow down': '1F', 'speed up': '11', 'rudder left': '1E', 'rudder right': '20'}
KEEP = re.compile(r'INPUT (mark|meter|state 13|unit there)|QUIT: code|test: linked driver')


def read(name): return open(os.path.join(LOGS, name + '.txt'), encoding='utf-8').read()


def trim(src, name):
    out = []; there = False
    for l in open(src, encoding='utf-8', errors='replace').read().splitlines():
        there = there or 'INPUT mark in the mission' in l
        if (KEEP.search(l) and (there or 'INPUT meter' not in l)) or J.BAD.search(l): out.append(re.sub(r' (actions held|pressed|press2|enabled) .*? pad ', ' pad ', l).rstrip())
    open(os.path.join(LOGS, name + '.txt'), 'w', encoding='utf-8', newline='\n').write('\n'.join(out) + '\n')


def window(text, mark, fn):
    """fn(i, n, line) on each of the n meter lines of one mark's window"""
    lines = text.split('\n'); a = next(i for i, l in enumerate(lines) if 'INPUT mark ' + mark in l)
    b = next(i for i in range(a + 1, len(lines)) if 'INPUT mark ' in lines[i]); at = [i for i in range(a, b) if J.M.search(lines[i])]
    for n, i in enumerate(at): lines[i] = fn(n, len(at), lines[i])
    return '\n'.join(lines)


def pressed(text, mark): return window(text, mark, lambda i, n, l: re.sub(r'di kb \d+/(\d+)(?: \[[^\]]*\])?', r'di kb \1/\1 [%s]' % KEY[mark], l))


def headings(text, mark, deg):
    """the window's headings = the last one before it + deg(i, n)"""
    order = list(J.parse(text)); base = J.last_step(J.parse(text)[order[order.index(mark) - 1]])['heading']
    return window(text, mark, lambda i, n, l: re.sub(r'heading -?[\d.]+', 'heading %.1f' % ((base + deg(i, n) + 180) % 360 - 180), l))


def main():
    bad = []
    def want(name, text, ok, axes=()):
        got, facts, why = J.verdict(text)
        missing = [a for a in axes if not any(w.startswith(a + ':') and 'DIK' not in w for w in why)]
        right = got == ok and not missing
        print('%-4s %-26s %s %s' % ('ok' if right else 'BAD', name, 'PASS' if got else 'FAIL', ', '.join(facts[:4]) if got else '; '.join(why)[:150]))
        if not right: bad.append(name + (': nothing against ' + ', '.join(missing) if missing else ''))
    for g in GOOD: want(g, read(g), True)
    for d, axes in DEAD.items():
        t = read(d); want(d, t, False, axes)
        for a in axes: t = pressed(t, a)
        want(d + ', key state on', t, False, axes)
    g = read('a40_1224')
    # after a turn to the left: 5 degrees more, then the plane swings back 3.2 degrees by itself within the window
    want('swing back right', headings(g, 'rudder right', lambda i, n: (-4, -5, -1.8)[min(i, 2)]), False, ('rudder right',))
    want('swing back left', headings(g, 'rudder left', lambda i, n: (4, 5, 1.8)[min(i, 2)]), False, ('rudder left',))
    want('turned left on D', headings(g, 'rudder right', lambda i, n: -8 * (i + 1)), False, ('rudder right',))
    want('turned right on A', headings(g, 'rudder left', lambda i, n: 8 * (i + 1)), False, ('rudder left',))
    want('bank left over', headings(g, 'rudder left', lambda i, n: -1.5 * (i + 1)), False, ('rudder left',))
    want('swing, then still', headings(g, 'rudder right', lambda i, n: (-6, 0, 0)[min(i, 2)]), False, ('rudder right',))
    want('fault line', g + '\nguest fault at 0\n', False)
    want('dropped event', re.sub(r'dropped 0(?![\s\S]*dropped 0)', 'dropped 1', g), False)
    print('M3 JUDGE ' + ('PASS' if not bad else 'FAIL ' + '; '.join(bad)))
    return 1 if bad else 0


if __name__ == '__main__':
    if len(sys.argv) == 4 and sys.argv[1] == 'trim': trim(sys.argv[2], sys.argv[3]); sys.exit(0)
    sys.exit(main())
