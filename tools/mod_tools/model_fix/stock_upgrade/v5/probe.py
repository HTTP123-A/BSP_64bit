import sys as _s4, os as _o4; _s4.path.insert(0, _o4.path.dirname(_o4.path.abspath(__file__))) if '__file__' in dir() else None
from paths5 import R, WORK, OVL, TAG, T4, merged
import sys, numpy as np
u = sys.argv[1]; q = np.load(WORK + '%s/raw.npz' % u); V = q['V']
lo, hi = V.min(0), V.max(0); print(u, 'box', lo.round(3), hi.round(3))
low = V[V[:, 2] < 0.04]
h, e = np.histogram(low[:, 1], bins=60, range=(lo[1], hi[1]))
print(' '.join('%.2f:%d' % ((e[i] + e[i + 1]) / 2, h[i]) for i in range(60) if h[i]))
for sgn in (-1, 1):
    s = low[np.sign(low[:, 0]) == sgn]; print('side', sgn, 'x range', s[:, 0].min().round(3) if len(s) else None, s[:, 0].max().round(3) if len(s) else None)
