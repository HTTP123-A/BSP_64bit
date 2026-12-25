"""bow_judge.py RUN [--plant PLANT_RUN] [--job JOBDIR] - bow spray ([heel] spray) and green water over the bow ([sea_fx] green_water), ships/heel.cpp, one run folder
of either platform. One line PASS / FAIL / INCONCLUSIVE. The flight: fxstage_tail.lua in the storm IJN23 with FXS.ships = {73, 73, 59}, runs = {59}, still = {73}
(two Fubuki and a Yamato into the waves, a Fubuki at rest) and burst pictures of the first Fubuki from ahead (rho 18) and from the side (rho 62).
 PASS  rough sea (Hs > 1.25 m): >= 3 sprays; in Hs > 3.5 m the filmed destroyer ships green water at least every 30 s; the ship at rest never; a battleship at most a fifth as often as
       a destroyer; effects loaded; with the plant (green_water=0 spray=0) also seen in the pictures over the forecastle; mission, 0 Lua errors, 0 faults, frame time as in the plant.
       calm sea: a ship ran fast into it and nothing was asked for at all.
 FAIL  anything of that missing; the plant flight fails, and so does the old program: no "green water summary" line.
 INCONCLUSIVE  the spray setting asked in job.env is not the one in the log, no such line, no mission, or no ship ran fast into the sea (nothing could start).
Pictures (needs numpy and PIL: on the A40 by fx_lx.sh judge): the share of white water in the box over the forecastle in the 0.3 .. 1.4 s after each start on the filmed
ship, against the same clock of the plant flight; lightning frames are left out. A start is seen when it has SEEN more white than the plant.
Water, not smoke (25.12; the side view, where the thrown water stands before the open sea ahead of the stem, and nothing else is white there but foam):
 - the brightest white of the 3 pictures with the most of it against the foam of the plant flight in the same place: at most MOST_GLOW times, by the storm's light and
   again in the lightning frames (said when no lightning frame had water in it). Before: 1.5 and 1.4 (it had no light of the scene), now 1.1
 - how long white stays over the deck: the mean of the 3 longest at most MOST_STAY s. Before 1.7 s, now about 1 s
 Plant: a flight with the particle files or the program of before (job BW_FLASH_BOW_REF) must FAIL."""
import bisect
import glob
import os
import re
import sys
from fx_judge_common import Run, args, verdict

BOX = {18: (0.25, 0.46, 0.45, 0.60), 62: (0.07, 0.40, 0.33, 0.49)}           # over the deck before the bridge, by the rho of the pose; share of width and height
SEEN = 0.05                                                                  # of the box
AHEAD = (0.0, 0.42, 0.075, 0.58)                                             # the sea ahead of the stem at rho 62
MOST_GLOW, MOST_STAY = 1.25, 1.4
HEAVY = 3.5                                                                  # m of Hs: below it (IJN15 2.8 m) a destroyer ships green water only now and then


def clock_of(r):
    """the log's seconds -> game clock, from the lines that carry both"""
    pairs = sorted({(float(a), float(b)) for a, b in re.findall(r'(?m)^\[ *([\d.]+) [^\]]*\] lua: FXS (?:t|pose \d+ t) ([\d.]+) ', r.log)})
    if len(pairs) < 2: return None
    def at(x):
        i = min(max(bisect.bisect(pairs, (x, 0)), 1), len(pairs) - 1); (a, b), (c, d) = pairs[i - 1], pairs[i]
        return b + (x - a) * (d - b) / (c - a) if c > a else b
    return at


def tracks(r):
    """{ship number: (class, [(log seconds, x, z)])}"""
    out = {}
    for s, n, cls, x, z in re.findall(r'(?m)^\[ *([\d.]+) [^\]]*\] lua: FXS t \d+ ship (\d+) FXS (\d+)_\d+ at (-?\d+) (-?\d+) ', r.log):
        out.setdefault(int(n), (int(cls), []))[1].append((float(s), float(x), float(z)))
    return out


def owner(tr, still, t, x, z):
    """which ship took it: the nearest track (moved on at its own speed) within 160 m, 'still' = the one at rest"""
    best = (160.0, None)
    for n, (_, p) in tr.items():
        if len(p) < 2: continue
        i = min(max(bisect.bisect(p, (t, 0, 0)), 1), len(p) - 1); a, b = p[i - 1], p[i]; k = (t - a[0]) / (b[0] - a[0])
        best = min(best, (((a[1] + k * (b[1] - a[1]) - x) ** 2 + (a[2] + k * (b[2] - a[2]) - z) ** 2) ** 0.5, n), key=lambda v: v[0])
    for a, b in still: best = min(best, (((a - x) ** 2 + (b - z) ** 2) ** 0.5, 'still'), key=lambda v: v[0])
    return best[1]


def whites(d, poses):
    """[(clock, share of white in the box, brightness)] of the burst pictures"""
    import numpy as np
    from PIL import Image
    out = []
    for p in sorted(glob.glob(os.path.join(d, 'shots', 'frame_*_clock*.png'))):
        c = int(re.search(r'clock(\d+)', p)[1]) / 10; rho = [q for t, q in poses if t + 1.0 < c]
        if not rho or rho[-1] not in BOX: continue
        im = Image.open(p).convert('RGB'); w, h = im.size; b = BOX[rho[-1]]
        a = np.asarray(im.crop((int(b[0] * w), int(b[1] * h), int(b[2] * w), int(b[3] * h)))).astype(int)
        out.append((c, float(((a.min(2) > 105) & (a.max(2) - a.min(2) < 40)).mean()), float(np.median(np.asarray(im.resize((96, 54))).mean(2)))))
    lit = sorted(v[2] for v in out)[len(out) // 2] if out else 0
    return [v for v in out if v[2] < 1.35 * lit]                             # no lightning


def glow(d, poses):
    """{'storm' | 'flash': [(share of white ahead of the stem, its 95th percentile)]} of the burst pictures from the side"""
    import numpy as np
    from PIL import Image
    from concurrent.futures import ThreadPoolExecutor
    def one(p):
        a = np.asarray(Image.open(p).convert('RGB')).astype(int); h, w, _ = a.shape; b = AHEAD
        q = a[int(b[1] * h):int(b[3] * h), int(b[0] * w):int(b[2] * w)].reshape(-1, 3); white = q[(q.min(1) > 105) & (q.max(1) - q.min(1) < 30)].mean(1)
        return float(np.median(a[::8, ::8].mean(2))), len(white) / len(q), float(np.percentile(white, 95)) if len(white) > 0.01 * len(q) else 0.0
    side = []
    for p in sorted(glob.glob(os.path.join(d, 'shots', 'frame_*_clock*.png'))):
        c = int(re.search(r'clock(\d+)', p)[1]) / 10; rho = [q for t, q in poses if t + 1.0 < c]
        if rho and rho[-1] == 62: side.append(p)
    with ThreadPoolExecutor(8) as pool: out = list(pool.map(one, side))
    lit = sorted(v[0] for v in out)[len(out) // 2] if out else 0
    return {'storm': [v[1:] for v in out if v[0] < 1.15 * lit and v[2]], 'flash': [v[1:] for v in out if v[0] >= 1.3 * lit and v[2]]}


def longest(white):
    """mean of the 3 longest times (s) that the box over the deck stays whiter than it is without water"""
    out = []
    for part in ([v for v in white if v[0] < 66.5], [v for v in white if v[0] >= 66.5]):   # the two poses
        if len(part) < 20: continue
        base = sorted(v[1] for v in part)[len(part) * 3 // 10]; first = last = None
        for c, w, _ in part + [(1e9, 0.0, 0)]:
            if w > base + 0.03 and (last is None or c - last < 0.5): first = c if first is None else first; last = c
            elif last is not None: out.append(last - first); first = last = c if w > base + 0.03 else None
    return sum(sorted(out)[-3:]) / 3


def water(r, plant, white):
    """(problems, text): is it as bright as foam and gone as fast as water?"""
    poses = [(float(t), int(q)) for t, q in re.findall(r'FXS pose \d+ t ([\d.]+) .*? rho (\d+):', r.log)]; bad, said = [], []
    a, b = glow(r.dir, poses), glow(plant.dir, poses)
    for light in ('storm', 'flash'):
        mine = sorted(a[light])[-3:]; foam = sorted(v[1] for v in b[light])
        if len(foam) < 3 or not mine or (light == 'flash' and mine[-1][0] < 0.12): said.append('no water before the sea in a %s picture' % light); continue
        x = max(v[1] for v in mine) / foam[len(foam) // 2]; said.append('%s x %.2f' % (light, x))
        if x > MOST_GLOW: bad.append('the thrown water is brighter than the foam (%s x %.2f)' % (light, x))
    stay = longest(white); said.append('stays %.1f s' % stay)
    if stay > MOST_STAY: bad.append('white hangs over the deck for %.1f s: smoke, not water' % stay)
    return bad, 'water against foam: ' + ', '.join(said)


def pictures(r, plant, starts):
    """(problem or None, text, whites of the run): of the starts on the filmed ship, how many are seen against the plant"""
    poses = [(float(t), int(q)) for t, q in re.findall(r'FXS pose \d+ t ([\d.]+) .*? rho (\d+):', r.log)]
    a, b = whites(r.dir, poses), whites(plant.dir, poses)
    if not a or not b: return 'no burst pictures to compare', '', a
    seen = []
    for t in starts:
        mine = [v[1] for v in a if t + 0.3 <= v[0] <= t + 1.4]; other = [v[1] for v in b if t + 0.3 <= v[0] <= t + 1.4]
        if mine and other: seen.append(max(mine) - max(other))
    n = sum(s > SEEN for s in seen); text = 'pictures: %d of %d starts seen over the forecastle (%s %% more white than the plant)' % (n, len(seen), ' '.join('%.0f' % (100 * s) for s in seen))
    return ('green water is not seen in the pictures' if len(seen) < 3 or n < 0.7 * len(seen) else None), text, a


def judge(d, plant=None, job=None):
    r = Run(d, job); log = r.log; bad, f = r.base()
    m = re.search(r'hydro: sea spray (\d) \(needs sea=1\)', log)
    if not m: return verdict('BOW', r, 'INCONCLUSIVE', 'no "hydro: sea spray" settings line', '')
    asked = r.asked('heel.spray')
    if asked is not None and asked != m[1]: return verdict('BOW', r, 'INCONCLUSIVE', 'asked spray=%s, the game has %s' % (asked, m[1]), '')
    if 'mean' not in f: return verdict('BOW', r, 'INCONCLUSIVE', '; '.join(bad), 'spray ' + m[1])
    s = re.findall(r'sea spray summary at (\d+) s: ships feel Hs ([\d.]+) m; (\d+) plunges, (\d+) of them .*?fastest bow down ([\d.]+) m/s.*?, (\d+) asks, (\d+) started, (\d+) farther .*?, (\d+) over the cap', log)
    g = re.findall(r'green water summary at (\d+) s: ships feel Hs ([\d.]+) m; within \d+ m of .*? (\d+) asked, (\d+) started, (\d+) refused by the cap of (\d+); (\d+) farther', log)
    ran = max([float(v) for v, c in re.findall(r'FXS t \d+ ship .* ([\d.]+) m/s cos to the waves (-?[\d.]+)', r.text) if float(c) < -0.3] or [0.0])
    facts = ['spray ' + m[1]]
    if m[1] == '1' and not s: return verdict('BOW', r, 'INCONCLUSIVE', 'spray 1 but no summary line (it is written at 60 s game time: fly longer than 60 s)', '')
    if m[1] == '0': bad.append('spray 0')
    if s: facts.append('at %s s: Hs %s m, fastest bow down %s m/s, head-sea plunges %s, sprays asked %s started %s' % (s[-1][0], s[-1][1], s[-1][4], s[-1][3], s[-1][5], s[-1][6]))
    if ran < 8 and s: return verdict('BOW', r, 'INCONCLUSIVE', 'no fast ship in a head sea', ' | '.join(facts))
    if not g: bad.append('no green water summary line: green water off, or a program from before it was counted')
    for what in set(re.findall(r'hydro: ((?:green water|sea spray): effect .*?) is not loaded', log)): bad.append(what + ' not loaded')
    if g and s:
        t, hs, near, started, refused, cap, far = g[-1]; near, started, refused, far = map(int, (near, started, refused, far))
        facts.append('green water within 3 km: asked %d started %d refused %d (cap %s), farther %d' % (near, started, refused, cap, far))
        if float(hs) <= 1.25:
            facts.append('calm sea')
            if near or far: bad.append('%d green water asked for in a calm sea' % (near + far))
            if int(s[-1][5]): bad.append('%s sprays in a calm sea' % s[-1][5])
        else:
            if int(s[-1][6]) < 3: bad.append('%s sprays started' % s[-1][6])
            tr = tracks(r); still = [(float(x), float(z)) for x, z in re.findall(r'FXS at rest .*? at (-?\d+) -?\d+ (-?\d+)', log)]; at = clock_of(r); took = {}; first = []
            for ts, x, z in re.findall(r'(?m)^\[ *([\d.]+) [^\]]*\] hydro: green water \d+ at (-?\d+) -?\d+ (-?\d+), ship', log):
                n = owner(tr, still, float(ts), float(x), float(z)); took[n] = took.get(n, 0) + 1
                if n == 1 and at: first.append(at(float(ts)))
            big = sum(took.get(n, 0) for n, (c, _) in tr.items() if c == 59); film = took.get(1, 0)
            seconds = f['secs'] - 30                                         # the ships are there from 26 s on
            facts.append('filmed destroyer %d in %d s, Yamato %s, at rest %s' % (film, seconds, big if any(c == 59 for c, _ in tr.values()) else '-', took.get('still', 0) if still else '-'))
            if float(hs) > HEAVY and (film < 1 or seconds / film > 30): bad.append('the filmed destroyer hardly ships any green water')
            if took.get('still'): bad.append('green water over a ship at rest')
            if 5 * big > film: bad.append('a battleship ships it like a destroyer')
            if plant:
                why, text, white = pictures(r, Run(plant), first); facts.append(text)
                if why: bad.append(why)
                if film and float(hs) > HEAVY: more, text = water(r, Run(plant), white); bad += more; facts.append(text)
    cost = 'frame %.1f / worst 10 s %.1f ms' % (f['mean'], f['worst'])
    if plant:
        slow, cost = r.cost(Run(plant))
        if slow: bad.append(slow)
    facts += ['fastest ship into the waves %.1f m/s' % ran, cost, 'Lua errors %d, faults %d' % (f['lua'], f['fault'])]
    return verdict('BOW', r, 'FAIL' if bad else 'PASS', '; '.join(bad), ' | '.join(x for x in facts if x))


if __name__ == '__main__': d, p, j = args(sys.argv[1:], __doc__); sys.exit(judge(d, p, j))
