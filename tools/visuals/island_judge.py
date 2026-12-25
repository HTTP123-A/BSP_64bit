"""island_judge.py RUN - island life (keys island_wind, island_birds), judged in still-camera pictures at Fiji (IJN20).
Sway: share of the palm / bush pixels that change by > 25 between two pictures of the same camera (-6560 12 9900), median; gate 0.8 % (wind on 2.1 .. 2.8 %, off 0.00 %),
while the beach in the same pictures stays still (< 0.2 %: the camera did not move). Birds: specks of a few pixels in the sky that are
in one picture and neither in the one before nor after it (camera -6441 86 9844, 2 s apart), mean per picture; gate 1.0 (birds on 2.3 .. 3.2, off 0.0 .. 0.2). (Until 22:15 on 24.12 the count was
"specks elsewhere in the next picture", gate 6: it also counted cloud texture, 3 with the birds off.) Scatter: only the game's own count can show it: "N fleeing now" of the island_life line (every 3600 pictures)."""
from feat_common import *
BIRDS = 1.0
def mean(a, r):
    a = np.pad(a.astype(np.float64), ((r + 1, r), (r + 1, r)), 'edge'); c = a.cumsum(0).cumsum(1); k = 2 * r + 1; return (c[k:, k:] - c[:-k, k:] - c[k:, :-k] + c[:-k, :-k]) / k / k
def birds(a, p, n, k=6):
    """specks that are in picture a and neither in the one before nor in the one after (sky rows 8 .. 440), so clouds and palm tips do not count"""
    e = [a - q - mean(a - q, 6) for q in (p, n, (p + n) / 2)]; b = (np.minimum(np.abs(e[0]), np.abs(e[1])) > k * .8) & (np.abs(e[2]) > k); b[440:] = False; b[:8] = False; out = 0
    b &= mean(b.astype(float), 14) * 841 < 40   # a plane or a splash is bigger
    for y, x in zip(*np.nonzero(b.copy())):
        if b[y, x]: b[max(0, y - 7):y + 8, max(0, x - 7):x + 8] = False; out += 1
        if out > 400: break
    return out
if __name__ == '__main__':
    r = Run(sys.argv[1]); inc, bad = [], r.base(); m = re.search(r'island life: wind for the foliage (on|off).*birds (on|off)', r.r4)
    if not m: inc.append('no "island life" line of the renderer')
    else:
        for i, k in ((1, 'island_wind'), (2, 'island_birds')):
            if (m.group(i) == 'on') != (r.asked.get(k, '1') != '0'): inc.append('%s=%s asked, the renderer says %s' % (k, r.asked.get(k, '1'), m.group(i)))
    im = [rgb(f) for _, f in r.at((-6560, 12, 9900))]; sk = [rgb(f).mean(2) for _, f in r.at((-6441, 86, 9844))][:23]
    if len(im) < 2 or len(sk) < 8: inc.append('pictures: %d of the trees (2 needed), %d of the sky (8)' % (len(im), len(sk))); say('ISLAND', r, inc, bad, '-')
    leaf = (im[0][..., 1] > im[0][..., 2] + 8) & (im[0][..., 1] >= im[0][..., 0]); leaf[430:] = False; D = [np.abs(a - b).max(2) > 25 for a, b in zip(im, im[1:])]
    sway = 100 * float(np.median([(d & leaf).sum() / max(leaf.sum(), 1) for d in D])); still = 100 * float(np.median([d[500:].mean() for d in D])); fly = float(np.mean([birds(*t) for t in zip(sk[1:], sk, sk[2:])]))
    if leaf.sum() < 50000: inc.append('only %d leaf pixels in the picture' % leaf.sum())
    if still > 0.2: inc.append('the camera moved (beach %.2f %%)' % still)
    if sway < 0.8: bad.append('palms and bushes stand still (%.2f %% of the leaf pixels move, need 0.8)' % sway)
    if fly < BIRDS: bad.append('no birds in the sky (%.1f flying specks a picture, need %.1f)' % (fly, BIRDS))
    f = re.findall(r'island_life: (\d+) packets.*?(\d+) fleeing now, (\d+) bursts seen', r.guest); d = re.search(r'(\d+) bird draws, ([\d.]+) birds each', r.r4)
    say('ISLAND', r, inc, bad, 'leaves moving %.2f %% (beach %.2f %%), flying specks a picture %.1f, log: %s bird draws of %s birds, %s' % (sway, still, fly, *(d.groups() if d else ('0', '0')),
        'scatter ' + ', '.join('%s fleeing after %s bursts at picture %s' % (b, c, a) for a, b, c in f) if f else 'scatter not counted (no 3600-picture line)'))
