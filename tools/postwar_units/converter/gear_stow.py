r"""Search for the stowed pose of a procedural gear (gear_proc.py cfg "stow") that lies inside the skin.
python -B gear_stow.py <unit> [main|nose|tail ...] [--clear 0.01] [--price 1] [--write]
Skin = vertical column hull (gear_check.envelope) of the GLB LOD0 without the cut gear, shrunk by --clear m. Cost = the largest distance of any gear vertex
outside it (both sides for the main gear), then the mean distance, then a small price (x --price) for pivot shift and odd angles, so the plain pose wins when it fits.
Prints the present cfg pose and the found one; --write puts the numbers into the cfg file. No game data is changed."""
import sys, json, copy
import numpy as np
from scipy.optimize import differential_evolution
import paths, conv, gear_proc, gear_check

BOUNDS = dict(main=[(80, 100), (-35, 35), (-12, 12), (-0.30, 0.02), (-0.12, 0.15), (-0.10, 0.45)],   # roll, yaw, twist, shift x y z
              nose=[(75, 105), (0, 0), (0, 0), (0, 0), (-0.05, 0.35), (-0.15, 0.15)])


def skin(cfg):
    L = conv.load_unit(cfg['unit'], drop=cfg.get('drop_nodes', []))[:1]; g = cfg['gear_proc']
    if cfg.get('pitch_deg'):
        R = gear_proc.rot(0, cfg['pitch_deg'])
        for d in L[0].values(): d['P'] = d['P'] @ R
    gear_proc.merge_nodes(L, g.get('merge', [])); n = gear_proc.cut_baked(L, g.get('cut', []), np.zeros(3))
    T = np.concatenate([d['P'][d['T']] for k, d in L[0].items() if not k.startswith(('prop', 'tailhook', 'gear'))]); print('%s: cut %d gear triangles from LOD0' % (cfg['unit'], n[0]))
    return gear_check.envelope(T)


def with_stow(g, kind, v):
    g = dict(g); p = copy.deepcopy(g[kind]); s = -1 if p.get('stow', {}).get('roll', 90) < 0 else 1
    p['stow'] = dict(roll=float(s * v[0]), yaw=float(v[1]), twist=float(v[2]), shift=[float(x) for x in v[3:]]); g[kind] = p; return g


def dist(env, g, kind, clear):
    out = []
    for side in ((-1, 1) if kind == 'main' else (0,)):
        lay = gear_proc.layout(kind, side, g); m = MESH.setdefault((kind, side), gear_proc.build(lay, 0, gear_proc.ATLAS['f_86_tex2_c.dds']))
        P = gear_proc.posed(m, lay, True)[0]; ij = np.floor((P[:, [0, 2]] - env['lo']) / env['cell']).astype(int); ij = np.clip(ij, 0, np.array(env['ymin'].shape) - 1)
        lo, hi = env['ymin'][ij[:, 0], ij[:, 1]], env['ymax'][ij[:, 0], ij[:, 1]]
        out.append(np.where(np.isfinite(lo), np.maximum(0, np.maximum(lo + clear - P[:, 1], P[:, 1] - hi + clear)), 1.0))
    return np.concatenate(out)


MESH = {}
if __name__ == '__main__':
    a = sys.argv[1:]; clear = 0.01; price = 1.0
    if '--clear' in a: k = a.index('--clear'); clear = float(a[k + 1]); del a[k:k + 2]
    if '--price' in a: k = a.index('--price'); price = float(a[k + 1]); del a[k:k + 2]
    write = '--write' in a; a = [x for x in a if x != '--write']; fn = paths.cfg(a[0]); cfg = json.load(open(fn)); env = skin(cfg); g = cfg['gear_proc']
    for kind in a[1:] or [k for k in ('main', 'nose', 'tail') if k in g]:
        d = dist(env, g, kind, 0.0); print('%s cfg pose: outside max %.3f m, %.0f%% of the vertices' % (kind, d.max(), 100 * (d > 0).mean()))
        w = np.array([0.002, 0.002, 0.004, 0.2, 0.2, 0.2]); x0 = np.array([90, 0, 0, 0, 0, 0])

        def cost(v): d = dist(env, with_stow(g, kind, v), kind, clear); return d.max() + 2 * d.mean() + 0.1 * price * float((w * np.abs(v - x0)).sum())
        r = differential_evolution(cost, BOUNDS['main' if kind == 'main' else 'nose'], seed=1, popsize=14, maxiter=90, tol=1e-6, polish=False)
        v = np.array([round(x, 1) if i < 3 else round(x, 3) for i, x in enumerate(r.x)]); g2 = with_stow(g, kind, v); d = dist(env, g2, kind, 0.0)
        print('%s found: %s: outside max %.3f m, %.0f%% of the vertices' % (kind, json.dumps(g2[kind]['stow']), d.max(), 100 * (d > 0).mean())); g = g2
    if write: cfg['gear_proc'] = g; open(fn, 'w', newline='').write(json.dumps(cfg, indent=1) + '\n'); print('written', fn)
