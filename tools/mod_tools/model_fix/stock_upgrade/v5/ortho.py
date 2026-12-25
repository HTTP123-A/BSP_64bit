"""quick ortho views of a body npz (game frame P,T,UV + texture) with a 10 cm grid: python ortho.py unit [npz] -> _work3/<u>/ortho_<view>.png"""
import sys as _s4, os as _o4; _s4.path.insert(0, _o4.path.dirname(_o4.path.abspath(__file__))) if '__file__' in dir() else None
from paths5 import R, WORK, OVL, TAG, T4, merged
import sys, numpy as np, matplotlib; matplotlib.use('Agg'); import matplotlib.pyplot as plt
from matplotlib.collections import PolyCollection
from PIL import Image
R = 'D:/BSP_work/vehtex/'; u = sys.argv[1]; W = WORK + u
q = np.load(sys.argv[2] if len(sys.argv) > 2 else W + '/body_lod0.npz'); P, T, UV = q['P'], q['T'], q['UV']
tex = np.asarray(Image.open(sys.argv[3] if len(sys.argv) > 3 else W + '/tex.png').convert('RGB')).astype('f4') / 255; th, tw = tex.shape[:2]
sq = float(sys.argv[4]) if len(sys.argv) > 4 else 1.0
uv = UV[T].mean(1); col = tex[np.clip((uv[:, 1] / sq * th).astype(int), 0, th - 1), np.clip((uv[:, 0] * tw).astype(int), 0, tw - 1)]
cr = np.cross(P[T[:, 1]] - P[T[:, 0]], P[T[:, 2]] - P[T[:, 0]]); n = cr / (np.linalg.norm(cr, axis=1)[:, None] + 1e-12)
views = {'front': (2, 1, 0, -1, 2), 'back': (2, -1, 0, -1, 2), 'side': (0, -1, 2, 1, 0), 'top': (1, 1, 0, 2, 1)}   # depth axis, sign(toward viewer), h axis, v axis
for k, (da, sg, ha, va, _) in views.items():
    if k == 'front': ha, va, flip = 0, 1, 1
    elif k == 'back': ha, va, flip = 0, 1, -1
    elif k == 'side': ha, va, flip = 2, 1, -1
    else: ha, va, flip = 0, 2, 1
    depth = sg * P[T][:, :, da].mean(1); o = np.argsort(depth)
    shade = 0.55 + 0.45 * np.abs(n[:, da])
    polys = np.stack([P[T][:, :, ha] * (flip if k != 'top' else 1), P[T][:, :, va]], -1)[o]
    if k == 'side': polys[..., 0] = -polys[..., 0]
    ext = np.r_[polys.reshape(-1, 2).min(0), polys.reshape(-1, 2).max(0)]
    fig = plt.figure(figsize=((ext[2] - ext[0] + .4) * 2.2, (ext[3] - ext[1] + .4) * 2.2), dpi=100); ax = fig.add_axes([0.05, 0.05, 0.93, 0.93])
    ax.add_collection(PolyCollection(polys, facecolors=np.clip(col[o] * shade[o][:, None], 0, 1), edgecolors='none'))
    ax.set_xlim(ext[0] - .2, ext[2] + .2); ax.set_ylim(ext[1] - .2, ext[3] + .2); ax.set_aspect('equal')
    ax.set_xticks(np.arange(np.floor(ext[0] * 10) / 10, ext[2] + .2, 0.1), minor=True); ax.set_yticks(np.arange(np.floor(ext[1] * 10) / 10, ext[3] + .2, 0.1), minor=True)
    ax.set_xticks(np.arange(np.floor(ext[0] * 2) / 2, ext[2] + .2, 0.5)); ax.set_yticks(np.arange(np.floor(ext[1] * 2) / 2, ext[3] + .2, 0.5))
    ax.grid(which='minor', lw=0.3, alpha=0.4); ax.grid(which='major', lw=0.8, color='r', alpha=0.6); ax.tick_params(labelsize=7)
    ax.set_title('%s %s  (h=%s v=%s, game m)' % (u, k, 'xyz'[ha] + ('(-)' if (k in ('back',) ) else ''), 'xyz'[va]), fontsize=8)
    fig.savefig(W + '/ortho_%s.png' % k); plt.close(fig)
print('ORTHO', u)
