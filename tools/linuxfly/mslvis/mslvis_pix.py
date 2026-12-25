#!/usr/bin/env python3
"""mslvis_pix.py RUNDIR [--jobs 8] [--crops 60] - can the missile be SEEN in the saved pictures? Works with every program: needs only the lines
MSLVIS pos / cam of mslvis_tail.lua (run/guest64.log) and the pictures shots/frame_<n>_clock<tenths>.png.
For each picture and each missile in front of the camera the place of the missile is projected to the screen. A picture's clock is known to 0.1 s only, so
the missile is looked for in the box its projected path covers in that time, and the same measure is taken in 24 boxes of the same size around it (controls):
  body    strongest small spot of the box: |3x3 mean - median of the surroundings|, in levels 0..255. seen = above every control, 1.35 times + 3 levels
  flame   bright warm pixels of the box (red > 200 and 35 over blue). In pix.tsv only: red paint
          of a missile counts too
  trail   the strip behind the missile (where it was 0.3 .. 2.5 s before): brighter or darker than the strips beside it, in levels. In pix.tsv only: near the
          horizon it finds trails where none are
Restless surroundings (a ship behind the missile) are 'clutter', not 'unseen': nobody can tell there. Writes pix.tsv, pic/*.jpg (marked enlarged crops)
and a table per missile class and distance."""
import glob, math, os, re, sys
os.environ.setdefault('OMP_NUM_THREADS', '1'); os.environ.setdefault('OPENBLAS_NUM_THREADS', '1')   # the A40 is shared: one thread per process
from multiprocessing import Pool
import numpy as np
from PIL import Image, ImageDraw

FOV = math.radians(40.0)            # vertical; measured on the Tomahawk's flame far off the axis: 40 degrees 0 px beside it in 14 of 14 pictures, 39 5 px, 41 13 px, 45 40 px
BINS = [0, 150, 300, 600, 1200, 2500, 5000, 1e9]
TRAIL_AGES = np.linspace(0.3, 2.5, 45)

def read_log(run):
    """shots: id -> dict(vehicle, job, born, end, t[], xyz[]); cams: list of (t, xyz, pitch, yaw, zoom, stage); first clock"""
    shots, cams, clock0 = {}, [], None
    path = next((p for p in (run + '/run/guest64.log', run + '/guest64.log') if os.path.isfile(p)), None)
    if not path: raise SystemExit('no guest64.log in ' + run)
    for line in open(path, errors='replace'):
        k = line.find('MSLVIS ')
        if k < 0: continue
        w = line[k + 7:].split()
        try:
            if w[0] == 'pos': s = shots.setdefault(w[1], dict(v=0, job='-', born=float(w[3]), end=None, t=[], p=[])); s['t'].append(float(w[3])); s['p'].append([float(x) for x in w[4:7]])
            elif w[0] == 'new': shots[w[1]] = dict(v=int(w[3]), job=w[5], born=float(w[7]), end=None, t=[], p=[])
            elif w[0] == 'gone' and w[1] in shots: shots[w[1]]['end'] = float(w[3])
            elif w[0] == 'cam': cams.append((float(w[2]), [float(x) for x in w[3:6]], float(w[7]), float(w[8]), float(w[11]), w[13]))
        except (ValueError, IndexError): continue        # a line cut off at the end of the log
    for s in shots.values(): s['t'], s['p'] = np.array(s['t']), np.array(s['p']).reshape(-1, 3)
    return shots, cams

def place(s, t):
    """the missile at time t, between two ticks; None outside its life"""
    T = s['t']
    if len(T) < 2 or t < T[0] - 0.02 or t > T[-1] + 0.12: return None
    if t > T[-1]: return s['p'][-1] + (s['p'][-1] - s['p'][-2]) / max(0.01, T[-1] - T[-2]) * (t - T[-1])
    return np.array([np.interp(t, T, s['p'][:, i]) for i in range(3)])

def project(cam, p, W, H):
    """screen place (x, y, metres along the axis) of a world place; Rotation.x = 360 - pitch up, Rotation.y = clockwise from +Z"""
    down, yaw = math.radians(cam[2]), math.radians(cam[3]); d = np.asarray(p) - np.array(cam[1])
    f = np.array([math.sin(yaw) * math.cos(down), -math.sin(down), math.cos(yaw) * math.cos(down)])
    r = np.array([math.cos(yaw), 0.0, -math.sin(yaw)]); u = np.cross(f, r)
    z = float(d @ f)
    if z < 1.0: return None
    k = H / 2 / math.tan(FOV / 2) * cam[4]
    return W / 2 + k * float(d @ r) / z, H / 2 - k * float(d @ u) / z, z

def boxmean(a, n):
    c = np.cumsum(np.cumsum(np.pad(a, ((1, 0), (1, 0))), 0), 1)
    return (c[n:, n:] - c[:-n, n:] - c[n:, :-n] + c[:-n, :-n]) / (n * n)

def spot(lum, x0, y0, x1, y1):
    """strongest small spot of the box: levels away from the median of the box and its border"""
    H, W = lum.shape; x0, y0, x1, y1 = max(0, x0), max(0, y0), min(W, x1), min(H, y1)
    if x1 - x0 < 6 or y1 - y0 < 6: return None
    b = lum[y0:y1, x0:x1]; m = float(np.median(b)); s = boxmean(b, 3) - m; k = int(np.abs(s).argmax()); yy, xx = divmod(k, s.shape[1])
    return abs(float(s.flat[k])), x0 + xx + 1, y0 + yy + 1, m, float(s.flat[k])

def one(job):
    path, clock, run, shots, cams, wantcrop = job
    out = []
    todo = [(i, s) for i, s in shots.items() if len(s['t']) > 1 and s['t'][0] <= clock + 0.1 and s['t'][-1] >= clock]
    if not todo: return out
    im = Image.open(path).convert('RGB'); a = np.asarray(im).astype(np.float32); lum = a @ np.array([0.299, 0.587, 0.114], np.float32); H, W = lum.shape
    ct = np.array([c[0] for c in cams]); near = [c for c in cams if clock - 0.12 <= c[0] <= clock + 0.32] or [cams[int(np.abs(ct - clock).argmin())]]
    blank = float(lum.std()) < 1.0
    for sid, s in todo:
        # a cam line at tick t is the pose that was in force before t: of the poses around the clock none can be ruled out
        pts = [q for c in near for q in (project(c, p, W, H) for p in (place(s, clock + d) for d in (0.0, 0.05, 0.1)) if p is not None) if q]
        c = near[len(near) // 2]; p = place(s, clock + 0.05); p = place(s, float(np.clip(clock + 0.05, s['t'][0], s['t'][-1]))) if p is None else p
        dist = float(np.linalg.norm(p - np.array(c[1]))); age = clock + 0.05 - s['born']
        row = dict(pic=os.path.basename(path), clock=clock, shot=sid, vehicle=s['v'], job=s['job'], age=age, stage=c[5], dist=dist)
        pts = [q for q in pts if -5000 < q[0] < W + 5000 and -5000 < q[1] < H + 5000]
        if not pts or not any(20 <= q[0] < W - 20 and 20 <= q[1] < H - 20 for q in pts): out.append(dict(row, state='offscreen')); continue
        half = 6 + min(60, 6.0 * (H / 2 / math.tan(FOV / 2)) / max(dist, 1) / 2)              # half a missile of 6 m
        x0, x1, y0, y1 = (int(min(q[0] for q in pts) - half), int(max(q[0] for q in pts) + half), int(min(q[1] for q in pts) - half), int(max(q[1] for q in pts) + half))
        x0, x1, y0, y1 = max(0, x0), min(W, x1), max(0, y0), min(H, y1); w, h = x1 - x0, y1 - y0
        row.update(x=(x0 + x1) // 2, y=(y0 + y1) // 2, box='%dx%d' % (w, h))
        if blank: out.append(dict(row, state='blank')); continue
        # a missile that is just entering or leaving the picture (2 % border, as mslvis_judge.py inside() for the log): a step of 0.05 s decides if it is in it
        if not (0.02 * W < row['x'] < 0.98 * W and 0.02 * H < row['y'] < 0.98 * H): out.append(dict(row, state='edge')); continue
        if w > W // 3 or h > H // 2: out.append(dict(row, state='unsure')); continue          # the camera turned within the 0.1 s: no place to look at
        # the brightest and darkest wanted: the box itself against boxes beside it, at the same height first (haze and sea change with the height)
        # a box beside it with another missile in it says nothing about the background
        others = [q for i2, s2 in todo if i2 != sid for p2 in [place(s2, clock + 0.05)] if p2 is not None for q in [project(c, p2, W, H)] if q]
        me = spot(lum, x0, y0, x1, y1); ctl = []
        for dx in (-5, -4, -3, -2, 2, 3, 4, 5):
            for dy in (-0.6, 0, 0.6):
                X, Y = int(x0 + dx * (w + 6)), int(y0 + dy * h)
                if X < 0 or X + w > W or Y < 0 or Y + h > H: continue
                if any(X - 10 < q[0] < X + w + 10 and Y - 10 < q[1] < Y + h + 10 for q in others): continue
                r = spot(lum, X, Y, X + w, Y + h); ctl.append(r[0])
        if len(ctl) < 6: out.append(dict(row, state='edge')); continue
        cs = np.sort(ctl); top = float(cs[int(0.92 * (len(cs) - 1))]); mid = float(np.median(cs))
        seen = me[0] > 1.35 * top + 3; state = 'seen' if seen else 'clutter' if top > 28 else 'unseen'
        b = a[y0:y1, x0:x1]; bl = lum[y0:y1, x0:x1]; warm = (b[..., 0] - b[..., 2] > 35) & (bl > me[3] + 25)
        flame = int((warm & (b[..., 0] > 200)).sum())
        # the trail: where the missile was, seen by the camera of this picture
        tr, sg, n = trail(lum, s, c, clock, W, H)
        # size of the thing: pixels that differ from the surroundings by half of the strongest spot
        # a flame beside the box, none in it: is the place itself wrong? (a wrong view angle once made every missile 'unseen')
        X0, Y0, X1, Y1 = max(0, x0 - 150), max(0, y0 - 150), min(W, x1 + 150), min(H, y1 + 150); red = boxmean(a[Y0:Y1, X0:X1, 0] - a[Y0:Y1, X0:X1, 2], 3)
        alone = sum(1 for i2, s2 in todo if i2 != sid) == 0
        beside = int(not seen and alone and red.max() > 25 and float((b[..., 0] - b[..., 2]).max()) < 12)
        size = int((np.abs(bl - me[3]) > max(4, me[0] / 2)).sum()) if seen else 0
        row.update(state=state, spot=me[0], sign='+' if me[4] > 0 else '-', control=mid, ctop=top, px=size, flame=flame, beside=beside, trail=tr, tsig=sg, tn=n, sx=me[1], sy=me[2])
        out.append(row)
        if wantcrop: crop(im, run, row, (x0, y0, x1, y1))
    return out

def trail(lum, s, cam, clock, W, H):
    """mean difference (levels) of the path behind the missile to the lines beside it, how many times that of the lines beside, and the points on the screen"""
    path = [(place(s, clock - g)) for g in TRAIL_AGES]; q = [project(cam, p, W, H) if p is not None else None for p in path]; q = [k[:2] for k in q if k and 30 <= k[0] < W - 30 and 30 <= k[1] < H - 30]
    if len(q) < 6: return 0.0, 0.0, len(q)
    if math.dist(q[0], q[-1]) < 60: return 0.0, 0.0, 0                                 # seen end on: no line to compare
    q = np.array(q); d = np.gradient(q, axis=0); l = np.hypot(d[:, 0], d[:, 1]); ok = l > 0.05
    if ok.sum() < 6: return 0.0, 0.0, 0
    q, nrm = q[ok], np.stack([-d[ok, 1], d[ok, 0]], 1) / l[ok, None]
    def along(o):
        xy = np.clip(np.rint(q + nrm * o).astype(int), 1, [W - 2, H - 2]); return sum(lum[xy[:, 1] + j, xy[:, 0] + i] for i in (-1, 0, 1) for j in (-1, 0, 1)) / 9
    band = lambda c, g: g([along(c + o) for o in (-6, -3, 0, 3, 6)], 0)
    # against the mean of both sides: an even slope of the light (haze over the horizon) falls out
    diff = lambda c, g: float(np.median(band(c, g) - (band(c + 26, g) + band(c - 26, g)) / 2))
    v = max((diff(0, g) for g in (np.max, np.min)), key=abs); side = max(abs(diff(c, g)) for c in (-60, 60) for g in (np.max, np.min))
    return v, abs(v) / (side + 1.0), len(q)

def crop(im, run, row, box):
    os.makedirs(run + '/pic', exist_ok=True); W, H = im.size; r = max(110, (box[2] - box[0]) // 2 + 60); x, y = row['x'], row['y']; b = (max(0, x - r), max(0, y - r), min(W, x + r), min(H, y + r))
    k = 880 / (2 * r); c = im.crop(b); c = c.resize((int(c.width * k), int(c.height * k)), Image.LANCZOS); d = ImageDraw.Draw(c)
    d.rectangle([(box[0] - b[0]) * k, (box[1] - b[1]) * k, (box[2] - b[0]) * k, (box[3] - b[1]) * k], outline=(255, 230, 0)); seen = row['state'] == 'seen'; X, Y = (row['sx'] - b[0]) * k, (row['sy'] - b[1]) * k
    if seen: d.ellipse([X - 26, Y - 26, X + 26, Y + 26], outline=(0, 255, 0))
    d.rectangle([0, 0, c.width, 30], fill=(0, 0, 0))
    d.text((6, 8), '%s vehicle %d age %.1f s dist %.0f m stage %s %s spot %.0f (controls %.0f) %d px' % (row['job'], row['vehicle'], row['age'], row['dist'], row['stage'], row['state'], row['spot'], row['ctop'], row['px']), fill=(255, 255, 255))
    c.save('%s/pic/%s_%s_%04.0f_%05dm.jpg' % (run, row['job'], row['shot'], row['clock'] * 10, row['dist']), quality=88)

def table(rows):
    """per class and distance: pictures that could be judged, share seen, median spot against controls"""
    lines = ['%-8s %-13s %-12s %5s %5s %6s %8s %6s' % ('vehicle', 'job', 'distance m', 'pics', 'seen', 'spot', 'controls', 'px')]; use = [r for r in rows if r['state'] in ('seen', 'unseen')]
    for v, j in sorted({(r['vehicle'], r['job']) for r in rows}):
        for lo, hi in zip(BINS, BINS[1:]):
            g = [r for r in use if r['vehicle'] == v and r['job'] == j and lo <= r['dist'] < hi]
            if not g: continue
            m = lambda k: float(np.median([r[k] for r in g]))
            lines.append('%-8d %-13s %5.0f-%-6s %5d %4.0f%% %6.1f %8.1f %6.0f' % (v, j, lo, '%.0f' % hi if hi < 1e8 else '..', len(g), 100 * np.mean([r['state'] == 'seen' for r in g]), m('spot'), m('ctop'), m('px')))
    return lines

KEYS = ['pic', 'clock', 'shot', 'vehicle', 'job', 'age', 'stage', 'dist', 'state', 'x', 'y', 'box', 'spot', 'sign', 'control', 'ctop', 'px', 'flame', 'beside', 'trail', 'tsig', 'tn', 'sx', 'sy']
def main(argv):
    run = argv[0].rstrip('/'); opt = lambda k, d: int(argv[argv.index(k) + 1]) if k in argv else d
    shots, cams = read_log(run); pics = []
    for f in glob.glob(run + '/shots/*.png'):
        m = re.search(r'_clock(-?\d+)\.png$', f)
        if m: pics.append((int(m.group(1)) / 10, f))
    pics.sort(); air = [(c, f) for c, f in pics if any(len(s['t']) > 1 and s['t'][0] <= c + 0.1 and s['t'][-1] >= c for s in shots.values())]
    print('pictures %d, with a missile in the air %d, missiles %d, camera lines %d' % (len(pics), len(air), len(shots), len(cams)))
    if not air or not cams: print('PIX NOT MEASURED: no picture with a missile or no camera line'); return 1
    every = max(1, math.ceil(len(air) / max(1, opt('--crops', 60))))
    work = [(f, c, run, shots, cams, i % every == 0) for i, (c, f) in enumerate(air)]; n = opt('--jobs', 8)
    if n == 1: rows = [r for w in work for r in one(w)]
    else:
        with Pool(n) as pool: rows = [r for l in pool.imap(one, work, 4) for r in l]
    with open(run + '/pix.tsv', 'w') as o:
        o.write('\t'.join(KEYS) + '\n')
        for r in rows: o.write('\t'.join(('%.2f' % r[k] if isinstance(r.get(k), float) else str(r.get(k, ''))) for k in KEYS) + '\n')
    print('states: ' + ', '.join('%s %d' % (k, sum(r['state'] == k for r in rows)) for k in ('seen', 'unseen', 'clutter', 'offscreen', 'edge', 'unsure', 'blank')))
    n = sum(r.get('beside', 0) for r in rows); u = sum(r['state'] == 'unseen' for r in rows)
    print('a flame beside the box but none in it: %d of %d unseen%s' % (n, u, ' - THE PLACES ARE WRONG, nothing is measured' if u >= 8 and n > u / 4 else ''))
    print('\n'.join(table(rows))); return 0

if __name__ == '__main__': sys.exit(main(sys.argv[1:]))
