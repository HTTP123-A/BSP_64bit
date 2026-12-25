# searchlight_judge.py - is a searchlight beam in a picture see-through, does it light the ship, is it free of blocks?  (owner 24.12: "foggy, the ship
# in front cannot be seen, coarse squares").  Measures over a picture + masks / boxes: used by tools/checks/searchlight_look.py on its made-up scene
# and by the flights on game captures (the picture of the renderer's back buffer).
#   python -B searchlight_judge.py PIC --ship x0,y0,x1,y1 [--ring x0,y0,x1,y1] [--border x0,y0,x1,y1] [--edge x0,y0,x1,y1] [--off PIC2 [--same 1]]
#     --ship    box inside the lit part of the enemy ship     --ring    beam beside / above the ship (default: the ship box grown 60 %, without it)
#     --border  box over a border of the cone, sky behind it  --off     the same view without the beam (dark), if there is one
#     --edge    box over an edge of the beam, sea or sky behind it: no upright strips (24.12: 6 pixels wide, float digits missing 47 km from the origin)
#     --same 1  PIC2 is the same moment, pixel for pixel (not another flight, where the ship lies elsewhere): the ship's own paint is judged too
#   Coordinates in pixels, or fractions of the picture (all values <= 1).  One line per measure, last line "SEARCHLIGHT PASS|FAIL ...", exit 0 / 1.
import sys
import numpy as np

# limits: set between the old and the new shader as measured 24.12 on the made-up scene (searchlight_look.py), the same on captures:
#   contrast old 0.270 / new 0.432, veil 0.323 / 0.129, lit without surface light 1.05 / 4.42, own paint under flat white light 0.114 / 0.265 (old 0.202: not told apart), grain 1.81 / 0.87,
#   steps 3.90 / 1.00, rough 0.139 / 0.009
CONTRAST_MIN = 0.33      # ship against the beam around it, (ship - ring) / (ship + ring)
VEIL_MAX = 0.20          # most the air of the beam may add to the picture (0..1)
LIT_MIN = 2.0            # the ship in the beam against the same ship without it
DETAIL_MIN = 0.18        # its own texture: relative detail in the beam against without it
GRAIN_MAX = 1.0          # the same measure in the binoculars: more fine detail than the paint has = stripes and squares made by the pass
STEPS_MAX = 1.5          # brightness edges a line meets on its way across one border of the cone (a soft edge = 1)
STRIPS_MAX = 0.60        # flights 24.12: the shader with strips 0.75 / 0.73 (Windows / Linux), final 0.46 / 0.48; the old beam 0.56 / 0.51: its noise hides them, veil and burnt catch it
BURNT_MAX = 0.20         # share of the ship burnt out (a channel >= 250): flights 24.12 old 0.72-0.90, first new shader 0.44-0.73 (every measure above passed it), final 0.01-0.12
ROUGH_MAX = 0.05         # pixel noise / squares on the border, part of the beam's height

def colours(path):
    from PIL import Image
    return np.asarray(Image.open(path).convert('RGB'), np.float32)
def load(path): return gray(colours(path))
def gray(rgb): return (rgb[..., 0] * .299 + rgb[..., 1] * .587 + rgb[..., 2] * .114) / 255.0
def box_mask(shape, b):
    h, w = shape; x0, y0, x1, y1 = [v * s if max(b) <= 1 else v for v, s in zip(b, (w, h, w, h))]
    m = np.zeros(shape, bool); m[int(y0):int(y1), int(x0):int(x1)] = True; return m
def blur(a, r):
    if r < 1: return a
    for ax in (0, 1):                                                     # running sums: the time does not depend on r
        c = np.cumsum(np.pad(a.astype(np.float64), [(r + 1, r) if i == ax else (0, 0) for i in (0, 1)], 'edge'), ax); n = 2 * r + 1
        a = (np.take(c, np.arange(n, c.shape[ax]), ax) - np.take(c, np.arange(0, c.shape[ax] - n), ax)) / n
    return a
def grow(m, r): return blur(m.astype(np.float32), r) > 1e-4

def contrast(pic, ship, ring):
    a, b = float(np.median(pic[ship])), float(np.median(pic[ring])); return (a - b) / max(a + b, 1e-3)
def lit(pic, off, ship, ring):
    """how many times brighter the ship itself is than without the beam: the light of the air in front of it (seen beside the ship) taken off first"""
    return float((pic[ship].mean() - np.median((pic - off)[ring])) / max(off[ship].mean(), 1e-3))
def paint_kept(pic, off, ship, ring):
    """the ship's OWN paint: how much of the fine detail of the dark ship is found again in the lit one, relative to the brightness (white light
    laid over the ship brings brightness and no paint); the light of the air in front, seen beside the ship, is taken off first as in lit().
    Pixel against pixel: only for two pictures of the same moment"""
    a, b = (pic - blur(pic, 2))[ship], (off - blur(off, 2))[ship]
    return float((a * b).sum() / max((b * b).sum(), 1e-12) * off[ship].mean() / max(pic[ship].mean() - np.median((pic - off)[ring]), 1e-3))
def grain(pic, off, ship):
    """all fine detail on the ship, relative to the brightness, in the beam against without it: above 1 = the pass made some"""
    rel = lambda p: float(np.abs(p - blur(p, 2))[ship].mean() / max(p[ship].mean(), 1e-3)); return rel(pic) / max(rel(off), 1e-6)
def burnt(rgb, ship): return float((rgb[ship].max(-1) >= 250).mean())
def veil(pic, off, where): return float(np.percentile((pic - off)[where], 99.5))
def border(pic):
    """pic = a box (2D) across the beam (or across one border of it) with a plain background: (steps, roughness, height).
    steps: the slopes (up or down, >= 12 % of the beam's height, a standstill or a turn ends one) a line across meets per border of the cone: a soft
    edge = 1; bands, squares and holes give more. roughness: what a small blur removes, part of the height (noise that the upscaler makes squares of)"""
    lo, hi = np.percentile(pic, 2), np.percentile(pic, 99); span = float(hi - lo)
    if span < 0.012: return 0.0, 0.0, span
    rough = float(np.abs(pic - blur(pic, 2)).mean() / span); n = []
    for y in range(0, pic.shape[0] - 7, 8):
        p = np.convolve(pic[y:y + 8].mean(0), np.ones(7) / 7, 'valid'); high = float(p.max() - p.min())
        if high < 0.35 * span: continue                                   # this line does not cross the beam
        g = np.diff(p) / high; cut = 0.25 * np.percentile(np.abs(g), 97); runs = []; now, sign = 0.0, 0
        for v in np.append(g, 0):
            s = 0 if abs(v) <= cut else (1 if v > 0 else -1)
            if s != sign:
                if abs(now) >= 0.12: runs.append(now)
                now, sign = 0.0, s
            now += v
        borders = int(p[0] - p.min() < 0.3 * high) + int(p[-1] - p.min() < 0.3 * high)
        n.append(len(runs) / max(borders, 1))
    return float(np.mean(n)) if n else 0.0, rough, span

def strips(pic, rows=12, win=48, top=8):
    """share of the left-right change of brightness that sits on the 8 strongest of 48 pixel steps, mean over the places where the beam's edge
    crosses: a soft slope spreads it, strips and squares put it on their borders"""
    o = []
    for y in range(0, pic.shape[0] - rows + 1, rows // 2):
        p = np.median(pic[y:y + rows], 0); g = np.abs(np.diff(p))
        for x in range(0, len(g) - win, win // 2):
            if abs(p[x + win] - p[x]) >= 0.03: s = np.sort(g[x:x + win]); o.append(s[-top:].sum() / s.sum())
    return float(np.mean(o)) if len(o) >= 5 else float('nan')             # nan = no edge of a beam in the box: fails

def judge(values):
    """values: name -> number (missing = not measured); (failed names, text)"""
    rule = {'contrast': (CONTRAST_MIN, 1), 'veil': (VEIL_MAX, -1), 'lit': (LIT_MIN, 1), 'detail': (DETAIL_MIN, 1), 'grain': (GRAIN_MAX, -1), 'steps': (STEPS_MAX, -1), 'rough': (ROUGH_MAX, -1), 'burnt': (BURNT_MAX, -1), 'strips': (STRIPS_MAX, -1)}
    bad = [k for k, v in values.items() if k in rule and not (v - rule[k][0]) * rule[k][1] >= 0]
    return bad, ', '.join('%s %.3f (%s %.2f)' % (k, v, 'min' if rule[k][1] > 0 else 'max', rule[k][0]) for k, v in values.items() if k in rule)

def main(a):
    if not a or a[0].startswith('--'): sys.exit(__doc__ or 'searchlight_judge.py PIC --ship x0,y0,x1,y1 ...')
    o = dict(zip(a[1::2], a[2::2])); bad = [k for k in o if k not in ('--ship', '--ring', '--border', '--edge', '--off', '--same')]
    if bad or len(a) % 2 == 0: sys.exit('unknown or incomplete arguments: %s' % ' '.join(a[1:]))
    boxes = {k: [float(v) for v in o[k].split(',')] for k in ('--ship', '--ring', '--border', '--edge') if k in o}
    rgb = colours(a[0]); pic = gray(rgb); off = load(o['--off']) if '--off' in o else None; v = {}
    if off is not None and off.shape != pic.shape: sys.exit('the two pictures differ in size')
    if '--ship' in boxes:
        ship = box_mask(pic.shape, boxes['--ship']); x0, y0, x1, y1 = boxes['--ship']; dx, dy = (x1 - x0) * .6, (y1 - y0) * .6
        ring = box_mask(pic.shape, boxes['--ring']) if '--ring' in boxes else box_mask(pic.shape, [max(x0 - dx, 0), max(y0 - dy, 0), x1 + dx, y1 + dy]) & ~ship
        v['contrast'] = contrast(pic, ship, ring); v['burnt'] = burnt(rgb, ship)
        if off is not None: v['lit'] = lit(pic, off, ship, ring); v['veil'] = veil(pic, off, ring)
        if off is not None and o.get('--same') == '1': v['detail'] = paint_kept(pic, off, ship, ring)
    if '--border' in boxes:
        m = box_mask(pic.shape, boxes['--border']); ys, xs = np.where(m); part = pic[ys.min():ys.max() + 1, xs.min():xs.max() + 1]
        v['steps'], v['rough'], span = border(part)
        if span < 0.012: print('the border box shows no beam (height %.3f)' % span); v['steps'] = float('nan')
    if '--edge' in boxes:
        m = box_mask(pic.shape, boxes['--edge']); ys, xs = np.where(m); v['strips'] = strips(pic[ys.min():ys.max() + 1, xs.min():xs.max() + 1])
    if not v: sys.exit('nothing to measure: give --ship, --border and / or --edge')
    bad, text = judge(v); print('SEARCHLIGHT %s %s%s' % ('FAIL' if bad else 'PASS', text, ' | failed: ' + ' '.join(bad) if bad else '')); return 1 if bad else 0

if __name__ == '__main__': sys.exit(main(sys.argv[1:]))
