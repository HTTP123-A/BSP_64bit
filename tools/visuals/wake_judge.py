"""wake_judge.py RUN - smooth read of the wake foam history (key ocean_v5_wake_smooth), judged in pictures of the raw history (ocean_v5_debug=17: r near foam, g breaking, b thick)
45 m over the wash of the battleship Kii (22 px a metre, the 2 m texel = 44 px). Texel lines = kinks of the foam at a fixed 44 px step in the world: the brightness
over x, mean over the rows and all pictures (the camera's x is fixed), its bend |second difference|, and how much of that bend sits on a 42 .. 46 px grid (phase
coherence, 0 .. 1). Gate 0.12 (smooth 0.04 .. 0.07, bilinear read 0.19 .. 0.29; Linux 24/12). The final pictures cannot tell the two reads apart (bubbles and
light hide the kinks: 0.05 in both), so a flight without debug=17 is INCONCLUSIVE here. Hidden Windows flights: the desktop of session 0 is 1024 x 768, the game
projects for 4 : 3 and the 16 : 9 picture is 4/3 too wide (wash of Kii 290 against 215 pixels, same height), so there the grid is 4/3 x 44 = 59 px."""
from feat_common import *
r = Run(sys.argv[1]); inc, bad = [], r.base(); m = re.search(r'ship wake: ready.*smooth read (\d)', r.r4); want = r.asked.get('ocean_v5_wake_smooth', '1')
if not m: inc.append('no "ship wake: ready" line')
elif m.group(1) != want: inc.append('smooth=%s asked, the renderer runs smooth %s' % (want, m.group(1)))
raw = r.asked.get('ocean_v5_debug') == '17'
if not raw: inc.append('final pictures: they cannot separate the two reads, fly with ocean_v5_debug=17')
fs = [f for p in r.poses if p['on'] == 'nil' and p['cam'][1] == 45 and p['cam'][0] == -3000 for _, f in r.at(p['cam'], tol=0.5)]
if len(fs) < 6: inc.append('%d pictures over the wash (6 needed)' % len(fs)); say('WAKE', r, inc, bad, '-')
h = os.path.join(r.dir, 'hidden_run.txt'); hx = 4 / 3 if os.path.exists(h) and 'Resolution 1024 768' in open(h, encoding='utf-8', errors='replace').read() else 1.0
P = np.mean([rgb(f)[60:660].mean(0) for f in fs], 0); o = []
for ch in (1, 2):
    s = round(11 * hx); D = np.abs(P[2 * s:, ch] - 2 * P[s:-s, ch] + P[:-2 * s, ch])[250 - s:1030 - s]; x = np.arange(250, 1030) - 639.5
    o.append(max(abs((D * np.exp(-2j * np.pi * x / T / hx)).sum()) / max(D.sum(), 1e-6) for T in (42, 43, 44, 45, 46)))
top = float(P[250:1030, 2].max()); low = float(P[:, 2].min())
if raw and top - low < 40: inc.append('no wash under the camera (thick foam %.0f .. %.0f)' % (low, top))
if max(o) > 0.12: bad.append('the foam bends on the 2 m texel grid (%.3f > 0.12): blocks / jaggies' % max(o))
say('WAKE', r, inc, bad, 'bend on the 2 m grid: breaking foam %.3f, thick foam %.3f (gate 0.12), foam level %.0f .. %.0f, %d pictures, grid %.0f px, log smooth read %s' % (*o, low, top, len(fs), 44 * hx, m.group(1) if m else '?'))
