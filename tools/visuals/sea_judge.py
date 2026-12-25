"""sea_judge.py RUN [--v] - the look of the open sea in the pictures of a flight (Linux or Windows): burnt-out white, dark lines, foam that does not fit the sea.
One line: PASS / FAIL / INCONCLUSIVE. Flights: TRN9 (calm, high sun), IJN23 (storm with lightning; burst shots, so that flash frames are among them).
Sea = the part of the picture below 57 % of its height, without HUD boxes, only pixels a sea has: no red / brown ship decks, no black hull (colour test).
  white   = share of sea pixels with every channel >= 236 (the tone curve's white is ~241, so 250 would never be reached). Worst picture:
            at most 0.35 % on a calm sea (log: sea fold < 0.5), 6 % in a storm (a flash may light crests; before: 85 %).
            Not for a camera that looks into a low sun (PW02): its glitter path is white by right and counts here.
  specks  = dark lines and grain: share of sea pixels whose brightness is below 0.72 x the lower of its two neighbours at 2 pixels on BOTH sides, left / right
            or above / below (a wave's dark face is wide, a line is not). Median of the pictures: at most 1.0 % on a calm sea,
            5 % in a storm (rain streaks and steep small waves; before: 9 %).
  foam    = the log's own numbers: the cover the renderer aims at must follow the sea (target <= 1.5 x 4 % x (fold / 0.65) ^ 3.4 on a calm sea). No such line in the
            log = a renderer that covers every sea alike = FAIL."""
import glob, os, re, sys
import numpy as np
from PIL import Image

def text(d, n):
    for p in (os.path.join(d, n), os.path.join(d, 'run', n), os.path.join(d, 'analysis', n)):
        if os.path.isfile(p): return open(p, encoding='utf-8', errors='replace').read()
    return ''
def measure(path):
    a = np.asarray(Image.open(path).convert('RGB')).astype(np.int16); h, w = a.shape[:2]; a = a[int(h * .57):int(h * .97), int(w * .04):int(w * .74)]
    r, g, b = a[..., 0], a[..., 1], a[..., 2]; white = a.min(2) >= 236; sea = (b >= r - 6) & (a.max(2) > 12) | white
    y = a.sum(2) / 3.0; c = y[2:-2, 2:-2]; l = np.minimum(y[2:-2, :-4], y[2:-2, 4:]); v = np.minimum(y[:-4, 2:-2], y[4:, 2:-2])
    s = sea[2:-2, 2:-2] & sea[2:-2, :-4] & sea[2:-2, 4:]; n = max(int(s.sum()), 1)
    return sea.mean(), 100.0 * white.sum() / max(sea.sum(), 1), 100.0 * (s & (c < .72 * np.maximum(l, v)) & (np.maximum(l, v) > 24)).sum() / n, y[sea].mean() if sea.any() else 0
def main():
    d = sys.argv[1]; inc, bad = [], []; r4, el = text(d, 'bsp_r4lib.log'), text(d, 'engine.log') + text(d, 'guest64.log')
    if not r4: inc.append('no renderer log')
    if 'QUIT: code 0' not in el + text(d, 'out.txt') + text(d, 'remote.txt') and 'MISSION RESULT' not in el: inc.append('the mission did not end by itself')
    for t in ('guest fault', 'LUA ERR'): bad += [t] if t in el else []
    f = sorted(glob.glob(os.path.join(d, 'shots', '*.png')) + glob.glob(os.path.join(d, '*.png')), key=lambda p: int((re.findall(r'frame_(\d+)', p) or ['0'])[-1])); m = [(p,) + measure(p) for p in f]
    m = [x for x in m if x[1] > .45 and x[4] > 8]   # enough sea, and not the black screen before the mission
    if len(m) < 5: inc.append('%d pictures with enough sea (5 needed)' % len(m))
    q = re.findall(r'foam ([\d.]+)% of tile \(target ([\d.]+)%, sea fold ([\d.]+)\)', r4); old = re.findall(r'foam ([\d.]+)% of tile \(target ([\d.]+)%\)', r4)
    fold = float(np.median([float(x[2]) for x in q[len(q) // 2:]])) if q else None; aim = float(np.median([float(x[1]) for x in q[len(q) // 2:]])) if q else float(old[-1][1]) if old else -1
    p1 = [1 - float(x) for x in re.findall(r'wave tile J p0\.1 \S+ p1 ([\d.-]+)', r4)]; sea = fold if fold is not None else float(np.median(p1[len(p1) // 2:])) if p1 else -1
    if sea < 0: inc.append('no wave tile line in the renderer log')
    calm = sea < .5; w = max((x[2] for x in m), default=0); wp = os.path.basename(max(m, key=lambda x: x[2])[0]) if m else '-'; k = float(np.median([x[3] for x in m])) if m else 0
    top = .35 if calm else 6.0
    if m and w > top: bad.append('burnt-out white on %.2f %% of the sea in %s (at most %.2f)' % (w, wp, top))
    kt = 1.0 if calm else 5.0
    if m and k > kt: bad.append('dark lines / grain on %.2f %% of the sea (at most %.1f)' % (k, kt))
    if sea >= 0 and calm and aim > 1.5 * 4 * (sea / .65) ** 3.4: bad.append('foam cover %.2f %% wanted on a calm sea (fold %.2f: at most %.2f)' % (aim, sea, 6 * (sea / .65) ** 3.4))
    if '--v' in sys.argv:
        for x in m: print('  %-32s sea %.2f white %.2f %% specks %.2f %% brightness %.0f' % (os.path.basename(x[0]), *x[1:]))
    print('SEA_LOOK %s %s | %s | white %.2f %% (worst, %s), dark specks %.2f %%, foam target %.2f %%, sea fold %.2f (%s), %d pictures' % (
        'INCONCLUSIVE' if inc else 'FAIL' if bad else 'PASS', os.path.basename(os.path.normpath(d)), '; '.join(inc + bad) or 'no fault', w, wp, k, aim, sea, 'calm' if calm else 'rough', len(m)))
    return 2 if inc else 1 if bad else 0
sys.exit(main())
