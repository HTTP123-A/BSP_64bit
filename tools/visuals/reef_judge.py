"""reef_judge.py RUN - sea colour by region + shallow tint (keys ocean_v5_region, ocean_v5_shore), judged in the pictures of two still cameras at Fiji (IJN20).
Deep water, camera 35 m up: blue / green of the sea >= 1.28 (tropical preset 1.43 .. 1.47, the old single sea 1.11 .. 1.14). Lagoon, camera 5 m up: blue / green >= 1.0
and green >= 131 (turquoise 1.02 .. 1.04 and 139 .. 142; old sea 0.94 .. 0.98 and 115 .. 124: its own refraction is a greyer green). Measured 24/12, Linux."""
from feat_common import *
r = Run(sys.argv[1]); inc, bad = [], r.base(); off = [k for k in ('ocean_v5_region', 'ocean_v5_shore') if r.asked.get(k) == '0']
reg, shore = 'sea: scene' in r.r4, 'shore on' in r.r4
if ('ocean_v5_region' in off) == reg: inc.append('region=%s asked, but the log %s a sea preset' % ('0' if reg else '1', 'has' if reg else 'has not'))
if r.asked.get('ocean_v5_debug', '0') != '0': inc.append('a debug picture flight')
deep = [np.median(box(rgb(f), (300, 500, 1000, 700)), 0) for _, f in r.at((-6700, 35, 9830))]; low = [np.median(box(rgb(f), (500, 560, 1100, 700)), 0) for _, f in r.at((-6620, 5, 10048))]
if len(deep) < 2 or len(low) < 2: inc.append('pictures: %d deep, %d lagoon (2 each needed)' % (len(deep), len(low))); say('REEF', r, inc, bad, '-')
d = float(np.median([m[2] / m[1] for m in deep])); s = float(np.median([m[2] / m[1] for m in low])); g = float(np.median([m[1] for m in low]))
if d < 1.28: bad.append('deep sea is not the tropical blue (b/g %.2f < 1.28)' % d)
if s < 1.0 or g < 131: bad.append('lagoon is not turquoise (b/g %.2f, green %.0f; need 1.00, 131)' % (s, g))
say('REEF', r, inc, bad, 'deep b/g %.3f (%d pictures), lagoon b/g %.3f green %.0f (%d pictures), log: preset %s, shore %s' % (d, len(deep), s, g, len(low), (re.findall(r'-> preset (\w+)', r.r4) or ['none'])[0], 'on' if shore else 'off'))
