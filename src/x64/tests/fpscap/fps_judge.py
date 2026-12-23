"""fps_judge.py - fpscap: game speed of one M5 run (fps_run_big.sh -> boot.txt). PASS = game time / real time = 1.000 +- 0.5 % over the longest stretch of 'MISSION played'
lines without a hitch (a frame > 0.05 s loses game time by design: Game_ScaleFrameDelta clamps dt at 0.05 s), and >= 60 s measured.
  python3 fps_judge.py boot.txt [...]      python3 fps_judge.py --plant boot.txt   (game time x2 must FAIL: CAUGHT)"""
import re, sys
LINE = re.compile(r'MISSION played ([\d.]+) s game time, (\d+) frames, ([\d.]+) s real')

def judge(text):
    rows = [(float(g), int(f), float(r)) for g, f, r in LINE.findall(text)]
    segs, cur = [], []
    for row in rows:   # split where real time ran ahead of game time (a hitch); the longest clean stretch is measured
        if cur and (row[2] - row[0]) - (cur[-1][2] - cur[-1][0]) > 0.15:
            segs.append(cur); cur = []
        cur.append(row)
    segs.append(cur); best = max(segs, key=lambda s: s[-1][2] - s[0][2] if len(s) > 1 else 0)
    if len(best) < 2 or best[-1][2] - best[0][2] < 60:
        return False, 'less than 60 s between hitches'
    g = best[-1][0] - best[0][0]; f = best[-1][1] - best[0][1]; r = best[-1][2] - best[0][2]; ratio = g / r
    return abs(ratio - 1) <= 0.005, f'{g:.1f} s game in {r:.1f} s real = {ratio:.4f}, {f / r:.0f} fps (clean stretch from {best[0][2]:.0f} s)'

def main(a):
    if a and a[0] == '--plant':
        t = open(a[1], errors='replace').read()
        bad = LINE.sub(lambda m: f'MISSION played {float(m.group(1)) * 2:.1f} s game time, {m.group(2)} frames, {m.group(3)} s real', t)
        ok, why = judge(bad); print('PLANT dt x2:', 'MISSED' if ok else 'CAUGHT', '-', why); return 1 if ok else 0
    rc = 0
    for p in a:
        ok, why = judge(open(p, errors='replace').read()); print(p, 'PASS' if ok else 'FAIL', why); rc |= not ok
    return rc

if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
