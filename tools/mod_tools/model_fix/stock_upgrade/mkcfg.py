"""python mkcfg.py unit [flip] [yaw] -> ../<unit>/cfg.json (stock body box = all LOD0 subsets that use the unit's own texture)"""
import sys, json, os, numpy as np, mmodio
u = sys.argv[1]; R = 'D:/BSP_work/models_1222/stock_upgrade/'
m = mmodio.Model('C:/BSP/BSP_Source/out/game/models/vehicles/%s.mmod' % u)
it = next(i for i in m.items if any(m.resources[r].name == 'Mesh' for r in i['res']))
c = next(m.resources[r] for r in it['res'] if m.resources[r].name == 'Mesh'); st, idx, subs, lods, wm = mmodio.mesh_parts(c)
_, a, _, _ = mmodio.decode_stream(*st[0]); P = a['p'][:, :3]; L = lods[0] if lods else (0, 1, 0, len(subs) - 1)
us = [i for i in range(L[2], L[3] + 1) if 'gyalogos' not in subs[i]['tex'][0][1] and 'tengeresz' not in subs[i]['tex'][0][1]]
q = P[np.unique(np.concatenate([idx[subs[i]['i0']:subs[i]['i0'] + 3 * subs[i]['tc']] for i in us]))]
cfg = dict(tag=u, glb=R + u + '/tripo/%s_tripo.glb' % u, out=R + '_work/' + u, stock=dict(lo=q.min(0).tolist(), hi=q.max(0).tolist()),
           lod_tris=[10000, 1500, 300], flip='flip' in sys.argv)
for x in sys.argv[2:]:
    if x.startswith('yaw='): cfg['yaw'] = float(x[4:])
    if x.startswith('L='): cfg['L'] = float(x[2:])
json.dump(cfg, open(R + u + '/cfg.json', 'w'), indent=1); print(cfg['stock'])
