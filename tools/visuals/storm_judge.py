"""storm_judge.py RUN --ref OFF_RUN [--v] - rain on the sea (rain_rings, rain_sea) and the lightning flash (lightning_fx) in a flight of a STORM_* job, on Linux or
Windows. One line: PASS / FAIL / INCONCLUSIVE. OFF_RUN = the same job with rain_rings=0 rain_sea=0 lightning_fx=0 (either platform, same picture size).
Pictures of one held camera pose (mission clock 20 .. 59 s, a burst of 4 a second):
  sky lift    = brightness of the upper third / its median over the flight, 95th percentile of the pictures. The feature lifts the sky and the exposure while a flash
                burns: RUN >= 1.06 and at least 0.04 more than OFF_RUN (moving clouds alone). Until 25.12 the judge looked for strikes in a SEA of 2 x its median: that
                was the game's own flash burning the sea white (fault, fixed 24.12), so the fixed sea had no such picture and nothing could be judged.
  sea lift    = the same of the lower third: the flash is seen in the sea too, but never as a white-out: RUN >= 1.03 and the brightest picture <= 3 x the median.
  clouds in a flash = the 4 pictures with the brightest sky: share of the upper third that is one white sheet (>= 235 of 255) at most 0.35, and the shape of the
                clouds (mean step between neighbours on a 48 x 12 grid) at least 0.5 of a median picture's. Until 25.12 a strong flash left 0.8 .. 0.9 white and 0.2 .. 0.3 of
                the shape. Strikes come when they come: a job with flash_force=90 and burst_every=13 has pictures at the top of the flash for certain
                (jobs BW_FLASH_FORCE_*; the program of before 25.12, BW_FLASH_FORCE_REF, must FAIL).
  sea detail  = mean fine detail (picture - Gauss sigma 1 px, clipped at 10) of the sea in front (lowest fifth), without flash shots, RUN / OFF_RUN >= 1.12:
                rings and rain chop together. Falling drops are in both runs. Rings and chop are not told apart.
Log (bsp_r4lib.log): the exit line "weather fx: keys ..": frames with rain, frames with a flash, sea draws with b5, sky kicks. A counter shows that values were sent
to the draws, not that anything looks right. The line is missing when all keys are 0.
"sea detail" at this camera is the rougher rain sea, NOT the rings: those are 2-3 cm wide and only drawn within ~10-20 m (STORM_RING / STORM_NORING, 24.12: +3-5 % detail in the nearest rows).
NOT judged here: the thunder delay (guest64.log: 'storm: strike N, .. m away: thunder in .. s' and 'storm: thunder N'; its logic: src/x64/clean/tests/weather_fx) and the look of
falling rain and rings (rain_judge.py)."""
import os, re, sys
from concurrent.futures import ThreadPoolExecutor
import numpy as np
from PIL import Image, ImageFilter
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from sun_judge import text, options, health, shots

def measure(d):
    def one(cp):
        m = Image.open(cp[1]).convert('RGB'); w = np.array([.299, .587, .114], np.float32); a = np.asarray(m, np.float32); H = a.shape[0]; k = H * 4 // 5
        b = np.asarray(m.filter(ImageFilter.GaussianBlur(1)), np.float32); f = np.minimum(np.abs((a[k:] - b[k:]) @ w), 10).mean(); L = a @ w; g = np.asarray(Image.fromarray(L[:H // 3]).resize((48, 12), Image.BOX))
        return cp[0], float(L[:H // 3].mean()), float(L[H * 2 // 3:].mean()), float(f), a.shape[:2], float((L[:H // 3] >= 235).mean()), float(np.abs(np.diff(g, axis=1)).mean())
    with ThreadPoolExecutor(8) as x: R = list(x.map(one, [(c, p) for c, p in sorted(shots(d).items()) if 200 <= c < 590]))
    if len(R) < 20: return None
    sky, sea = np.median([r[1] for r in R]), np.median([r[2] for r in R]); fl = [(r[0], r[1] / sky, r[2] / sea) for r in R if r[1] >= 1.06 * sky]; dry = [r[3] for r in R if r[2] < 1.3 * sea and r[1] < 1.02 * sky]
    top = sorted(R, key=lambda r: -r[1])[:4]; shape = float(np.median([r[6] for r in R]))
    return dict(white=float(np.mean([r[5] for r in top])), clouds=float(np.mean([r[6] for r in top])) / shape, n=len(R), size=R[0][4], flash=fl, lift=float(np.percentile([r[1] for r in R], 95) / sky), sealift=float(np.percentile([r[2] for r in R], 95) / sea), seamax=float(max(r[2] for r in R) / sea), detail=float(np.median(dry)), sea=float(sea))

def main():
    a = sys.argv[1:]; v = '--v' in a; a = [x for x in a if x != '--v']
    if len(a) != 3 or a[1] != '--ref': print(__doc__); return 2
    d, ref = a[0], a[2]; nm = lambda p: os.path.basename(os.path.normpath(p)); w, inc = health(d); wr, ir = health(ref); inc += ['ref: ' + x for x in wr + ir]
    m = re.search(r'weather fx: keys rain_rings (\d+) rain_sea (\d+) lightning_fx (\d+) lightning_kick (\d+); (\d+) packets \((\d+) bad\), (\d+) frames with rain, (\d+) with a flash \(peak [\d.]+, (\d+) flashes\); sea draws (\d+), (\d+) with b5; kicks final (\d+) sky (\d+)', text(d, 'bsp_r4lib.log'))
    if m:
        k = [int(x) for x in m.groups()]
        if not k[6]: inc.append('no rain in this flight')
        if not k[8]: inc.append('no strike in this flight')
        if k[0] + k[1] and not k[10]: w.append('rain never reached the sea draw')
        if k[2] and not k[12]: w.append('no sky kick')
        log = '%d frames with rain, %d flashes, %d sea draws with b5, %d sky kicks' % (k[6], k[8], k[10], k[12])
    else: log = 'no weather line (all keys 0)'; w.append('the feature is off')
    A, B = measure(d), measure(ref); lift = det = float('nan'); n = 0
    if not A or not B: inc.append('too few pictures')
    elif A['size'] != B['size']: inc.append('picture sizes differ')
    else:
        lift, n, det = A['lift'], len(A['flash']), A['detail'] / B['detail']
        if v: print('  flash shots clock:sky/sea', ' '.join('%d:%.2f/%.1f' % f for f in A['flash'])); print('  detail %.3f / %.3f, sea %.1f / %.1f, pictures %d / %d' % (A['detail'], B['detail'], A['sea'], B['sea'], A['n'], B['n']))
        if not (lift >= 1.06 and lift >= B['lift'] + 0.04): w.append('the sky does not light up in a flash (x %.2f, without the feature x %.2f)' % (lift, B['lift']))
        if not A['sealift'] >= 1.03: w.append('the flash is not seen in the sea (x %.2f)' % A['sealift'])
        if A['seamax'] > 3: w.append('a flash burns the sea white (x %.1f)' % A['seamax'])
        if A['white'] > 0.35: w.append('a flash burns the sky to one white sheet (%.0f %% of it)' % (100 * A['white']))
        if A['clouds'] < 0.5: w.append('the clouds lose their shape in a flash (%.2f of it left)' % A['clouds'])
        if not det >= 1.12: w.append('no rain detail on the sea (x %.2f)' % det)
    if A: log += ', in the brightest flash %.0f %% of the sky white, %.2f of the clouds\' shape left' % (100 * A['white'], A['clouds'])
    o = options(d) or {}; st = 'INCONCLUSIVE' if inc else 'FAIL' if w else 'PASS'
    print('STORM_FX %s %s [against %s] | %s | sky in a flash x %.2f (without x %.2f; %d bright pictures), sea x %.2f, at most x %.1f, sea detail x %.2f | %s | %s' % (st, nm(d), nm(ref), '; '.join(inc + w) or '0 Lua errors, no fault', lift, B['lift'] if B else float('nan'), n, A['sealift'] if A else float('nan'), A['seamax'] if A else float('nan'), det, log,
          ' '.join('%s=%s' % (k, o.get(k)) for k in ('rain_rings', 'rain_sea', 'lightning_fx'))))
    return 2 if inc else 1 if w else 0
if __name__ == '__main__': sys.exit(main())
