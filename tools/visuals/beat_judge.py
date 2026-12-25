"""beat_judge.py RUN [--from FRAME] - does something in the renderer make the game stutter at a fixed distance of frames? Reads the renderer's own slow-frame lines
("hitch: frame N .. ms") of a GPU-bound, uncapped flight (job F1_P4*: PW02, 3840 x 2160, msaa=8, [limiter] fps=0) from frame 1400 on (loading is over).
FAIL = at least 6 slow frames in a row lie the same number of frames apart (+-1, 5 .. 300). Measured 25.12 on the A40: foam threshold read by GetData or Map: every 30th frame,
90 .. 600 ms; without that read (ocean_v5_foam=50): none. INCONCLUSIVE: fewer than 600 frames after the start frame, or a fault. One line."""
import os, re, sys
a = sys.argv[1:]; lo = int(a[a.index('--from') + 1]) if '--from' in a else 1400; d = a[0]
t = open(os.path.join(d, 'run', 'bsp_r4lib.log'), encoding='utf-8', errors='replace').read()
H = [(int(n), float(m)) for n, m in re.findall(r'hitch: frame (\d+) ([\d.]+) ms', t) if int(n) >= lo]; last = max([int(x) for x in re.findall(r'\bframe (\d+), draws', t)] + [n for n, _ in H] + [0])
def beat(F):   # (length of the longest chain, its step)
    S, best = set(F), (0, 0, 0)
    for step in range(5, 301):
        for s in F:
            if s - step in S: continue
            n, x, off = 1, s, 0
            while True:
                y = next((x + step + e for e in (0, 1, -1) if x + step + e in S), None)
                if y is None: break
                n, x, off = n + 1, y, off + abs(y - x - step)
            best = max(best, (n, -off, -step))
    return best[0], -best[2]
n, step = beat([f for f, _ in H]); med = sorted(m for _, m in H)[len(H) // 2] if H else 0
st = 'INCONCLUSIVE' if last - lo < 600 else 'FAIL' if n >= 6 else 'PASS'
print('BEAT %s %s | %s | %d slow frames (median %.0f ms) in frames %d .. %d' % (st, os.path.basename(os.path.normpath(d)), 'a slow frame every %d frames, %d in a row' % (step, n) if n >= 6 else 'no fixed beat (longest chain %d)' % n, len(H), med, lo, last))
sys.exit({'PASS': 0, 'FAIL': 1}.get(st, 2))
