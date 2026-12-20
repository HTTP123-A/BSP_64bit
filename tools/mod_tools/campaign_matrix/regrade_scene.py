#!/usr/bin/env python
"""Regrade campaign_matrix runs for "no 3D scene" and "fps too low" from saved shots + host logs (auto-test 12/12).
usage: regrade_scene.py RUN [RUN ...] | --all      prints one line per case
flat  = share of the picture (HUD areas cut out) that is one colour (+-3), worst of shots 2..n
fps   = median of frames/second over the host's log windows inside the case, first 60 s skipped"""
import sys, os, re, json, glob, datetime as dt
import numpy as np
from PIL import Image
MOD = r'C:\BSP\Battlestation Pacifics\MOD'; CM = os.path.join(MOD, 'analysis', 'campaign_matrix'); R = os.path.join(MOD, 'pipeline', 'reports')
FLAT, FPS = 0.97, 8.0
def flat(p):
    a = np.asarray(Image.open(p).convert('RGB').resize((480, 270), Image.NEAREST)).astype(int)
    m = np.ones((270, 480), bool); m[:80, 380:] = 0; m[165:, 360:] = 0; m[:35, :120] = 0; m[45:70, 150:330] = 0; m[115:155, 215:265] = 0
    v = a[m]; q = v // 4; key = q[:, 0] * 4096 + q[:, 1] * 64 + q[:, 2]; c = np.bincount(key).argmax()
    ref = v[key == c].mean(0); return float((np.abs(v - ref).max(1) <= 3).mean()), tuple(int(x) for x in ref)
_h = {}
def windows(h):
    if h not in _h:
        day = dt.datetime.strptime(re.search(r'_(20\d{6})_\d{6}_', os.path.basename(h)).group(1), '%Y%m%d'); L = []
        for l in open(h, encoding='utf-8', errors='replace'):
            m = re.match(r'\[(\d\d):(\d\d):(\d\d)', l); n = re.search(r'ms/frame over (\d+) frames', l)
            if m and n: L.append((day + dt.timedelta(hours=int(m[1]), minutes=int(m[2]), seconds=int(m[3])), int(n[1])))
        _h[h] = L
    return _h[h]
def fps(run, a, b):
    best = None
    for h in glob.glob(os.path.join(R, '*_r4host.log')):
        if not os.path.basename(h).lower().startswith(run.lower() + '_2'): continue
        w = [x for x in windows(h) if a + dt.timedelta(seconds=60) <= x[0] <= b]
        f = [n / (t - t0).total_seconds() for (t0, _), (t, n) in zip(w, w[1:]) if 5 <= (t - t0).total_seconds() <= 30]
        if f: best = float(np.median(f))
    return best
def growth(run, a, b):
    """median growth of the host's world + underwater draw counter per 10 s, over the last 60 s of the case (the counter runs per host process)"""
    for h in sorted(glob.glob(os.path.join(R, '*_r4host.log')), reverse=True):
        if not os.path.basename(h).lower().startswith(run.lower() + '_2'): continue
        day = dt.datetime.strptime(re.search(r'_(20\d{6})_\d{6}_', os.path.basename(h)).group(1), '%Y%m%d'); L = []
        for l in open(h, encoding='utf-8', errors='replace'):
            if 'r7 S0 by pass class' not in l: continue
            m = re.match(r'\[(\d\d):(\d\d):(\d\d)', l); n = re.findall(r' (?:world|underwater) (\d+)/', l)   # a submarine scene counts as underwater, not world
            if m and n:
                t = day + dt.timedelta(hours=int(m[1]), minutes=int(m[2]), seconds=int(m[3]))
                if a + dt.timedelta(seconds=60) <= t <= b: L.append((t, sum(map(int, n))))
        L = [x for x in L if x[0] >= L[-1][0] - dt.timedelta(seconds=60)] if L else L
        g = [10 * (n - n0) / (t - t0).total_seconds() for (t0, n0), (t, n) in zip(L, L[1:]) if t > t0 and n >= n0]
        if g: return float(np.median(g))
    return None
PER_FRAME = 6   # 12/12: broken USN21 = 3 per frame (a fixed set), weakest good run (USN07, open sky) = 13
def main(runs):
    bad = 0
    for run in runs:
        for cj in sorted(glob.glob(os.path.join(CM, run, 'cases', '*.json'))):
            d = json.load(open(cj, encoding='utf-8-sig')); st = os.path.basename(cj)[:-5]
            try: a, b = (dt.datetime.fromisoformat(d[k]) for k in ('start', 'end'))
            except Exception: a = b = None
            F = [flat(p) for p in sorted(glob.glob(os.path.join(CM, run, 'shots', st + '_[0-9].png'))) if not p.endswith('_1.png')]
            f = fps(run, a, b) if a else None; w = growth(run, a, b) if a else None; why = []
            if F and min(x[0] for x in F) >= FLAT: why.append('no 3D scene')
            if f is not None and f < FPS: why.append('fps too low')
            pf = w / (10 * f) if w is not None and f else None   # scene draws per FRAME: does not depend on fps (DX11 12/12)
            if pf is not None and pf < PER_FRAME: why.append('almost no scene draws')
            if not F: why.append('no shot 2+ to judge')
            if a and f is None: why.append('no frames from our 64-bit renderer (host late: old D3D9 path drew it?)')   # 12/12 A21 IJN01 on a busy main
            ng = 'FAIL' if ('no 3D scene' in why or 'fps too low' in why or 'almost no scene draws' in why) else '?' if why else 'ok'
            flag = ' <== FALSE PASS' if d['verdict'] == 'PASS' and ng == 'FAIL' else ''; bad += bool(flag)
            print(f"{run:34} {st:30} old={d['verdict']:12} new={ng:4} flat={'/'.join(f'{x[0]:.2f}' for x in F) or '-':10} fps={'-' if f is None else f'{f:.1f}':6} per_frame={'-' if pf is None else f'{pf:.1f}':7} scene/10s={'-' if w is None else int(w):<8} {', '.join(why)}{flag}", flush=True)
    print('FALSE PASS:', bad)
if __name__ == '__main__':
    r = sys.argv[1:]
    if r == ['--all']: r = sorted((os.path.basename(x.rstrip('\\/')) for x in glob.glob(os.path.join(CM, '*', ''))), key=lambda x: os.path.getmtime(os.path.join(CM, x)))
    main(r)
