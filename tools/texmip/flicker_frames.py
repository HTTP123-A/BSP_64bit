r"""flicker_frames.py - frame-to-frame luminance flicker of ships in a burst of consecutive game frames (flicker_scene.py + W4060_BURST=C:S:1).
  python -B flicker_frames.py SHOTS_DIR --box NAME=x0,y0,x1,y1 [--box ...] [--json OUT] [--from S --to S] [--sheet OUT.png]
Per box, only ship pixels (not sea / sky: blue-dominant pixels, b > r + 12 and b >= g, in the first frame are left out):
  t2     = mean |L_t - (L_t-1 + L_t+1) / 2|   temporal 2nd difference of 8-bit luma; slow motion (bobbing, camera follow) cancels,
                                               a pixel that changes back and forth (shimmer, sparkle, acne) does not
  spark  = share of pixels (%%) with |2nd difference| > 6 in a frame (mean over frames): how much of the ship sparkles
  d1     = mean |L_t - L_t-1| (all change, motion included)
Box coordinates are pixels of the frames (as the PNGs are written). No box: the whole frame (ship mask applies).
--gate NAME=t2,spark (repeatable): the check - that box must stay at or under those numbers (FAIL otherwise, exit 1).
--plant: the same frames with a 2-texel checker that flips every frame on 3 %% of the first gated box's ship pixels (a shimmer of the size
         the owner sees) must FAIL that gate, and the frames as they are must PASS."""
import argparse, glob, json, os, re, sys
import numpy as np
from PIL import Image


def frames(d, lo=-1e9, hi=1e9):
    F = []
    for f in glob.glob(os.path.join(d, 'frame_*.png')):
        m = re.search(r'frame_(\d+)(?:_clock(\d+))?\.png$', f)
        if m and (m[2] is None or lo <= int(m[2]) / 10 <= hi): F.append((int(m[1]), f))
    F.sort(); return F


def luma(img): return img[..., :3].astype(np.float32) @ np.array([0.299, 0.587, 0.114], np.float32)


def measure(paths, boxes):
    L, first = [], None
    for _, f in paths:
        im = np.asarray(Image.open(f).convert('RGB'))
        if first is None: first = im
        L.append(luma(im))
    L = np.stack(L); r, g, b = (first[..., i].astype(int) for i in range(3)); ship = ~((b > r + 12) & (b >= g))
    out = {}
    for name, (x0, y0, x1, y1) in boxes.items():
        m = ship[y0:y1, x0:x1]; s = L[:, y0:y1, x0:x1][:, m]
        if s.shape[1] == 0 or len(s) < 3: out[name] = None; continue
        d2 = np.abs(s[1:-1] - 0.5 * (s[:-2] + s[2:]))
        out[name] = dict(px=int(s.shape[1]), frames=len(s), t2=round(float(d2.mean()), 3), spark=round(float((d2 > 6).mean() * 100), 3),
                         d1=round(float(np.abs(np.diff(s, axis=0)).mean()), 3), mean=round(float(s.mean()), 1))
    return out


def gate(res, gates):
    bad = []
    for n, (t2, sp) in gates.items():
        r = res.get(n)
        if r is None: bad.append('%s: no ship pixels' % n)
        elif r['t2'] > t2 or r['spark'] > sp: bad.append('%s: t2 %.3f (max %.2f), spark %.2f %% (max %.2f)' % (n, r['t2'], t2, r['spark'], sp))
    return bad


def planted(paths, box):
    """the burst with a flipping checker on 3 % of the box's pixels (every 33rd pixel of the box, +-12 luma, sign flips each frame)"""
    import tempfile
    d = tempfile.mkdtemp(prefix='flk_plant_'); x0, y0, x1, y1 = box; out = []
    for k, (n, f) in enumerate(paths):
        im = np.asarray(Image.open(f).convert('RGB')).astype(np.int16).copy(); sub = im[y0:y1, x0:x1]
        yy, xx = np.mgrid[0:y1 - y0, 0:x1 - x0]; m = ((yy * (x1 - x0) + xx) % 33 == 0)
        sub[m] += np.int16(12 if (k % 2) else -12); p = os.path.join(d, 'frame_%d.png' % n)
        Image.fromarray(np.clip(im, 0, 255).astype(np.uint8)).save(p); out.append((n, p))
    return out


def main():
    ap = argparse.ArgumentParser(); ap.add_argument('dir'); ap.add_argument('--box', action='append', default=[]); ap.add_argument('--json')
    ap.add_argument('--gate', action='append', default=[]); ap.add_argument('--plant', action='store_true')
    ap.add_argument('--from', dest='lo', type=float, default=-1e9); ap.add_argument('--to', dest='hi', type=float, default=1e9); ap.add_argument('--sheet')
    a = ap.parse_args(); P = frames(a.dir, a.lo, a.hi)
    if len(P) < 3: print('FLICKER no burst in', a.dir); return 2
    boxes = {}
    for b in a.box:
        n, c = b.split('='); boxes[n] = tuple(int(v) for v in c.split(','))
    if not boxes:
        w, h = Image.open(P[0][1]).size; boxes['frame'] = (0, 0, w, h)
    res = measure(P, boxes)
    for n, v in res.items(): print('%-12s %s' % (n, v))
    if a.sheet:
        im = Image.open(P[0][1]).convert('RGB'); from PIL import ImageDraw; dr = ImageDraw.Draw(im)
        for n, (x0, y0, x1, y1) in boxes.items(): dr.rectangle((x0, y0, x1, y1), outline=(255, 0, 0), width=2); dr.text((x0 + 3, y0 + 3), n, fill=(255, 0, 0))
        im.save(a.sheet)
    gates = {}
    for g in a.gate:
        n, v = g.split('='); t2, sp = (float(x) for x in v.split(',')); gates[n] = (t2, sp)
    bad = gate(res, gates); rc = 0
    if gates:
        print('flicker gate: %s%s' % ('FAIL ' if bad else 'PASS', '; '.join(bad))); rc = 1 if bad else 0
    if a.plant and gates:
        n0 = next(iter(gates)); pb = gate(measure(planted(P, boxes[n0]), {n0: boxes[n0]}), {n0: gates[n0]})
        print('flicker gate plant (checker on %s): %s' % (n0, 'caught' if pb else 'MISSED')); rc |= 0 if pb else 1
    if a.json: json.dump(dict(dir=a.dir, frames=len(P), first=P[0][0], last=P[-1][0], boxes=boxes, result=res, gates=gates, gate_faults=bad), open(a.json, 'w'), indent=1)
    return rc


if __name__ == '__main__':
    sys.exit(main())
