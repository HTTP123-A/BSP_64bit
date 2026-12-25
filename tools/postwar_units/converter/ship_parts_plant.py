r"""ship_parts_plant.py <good mmod> <out dir>  -> two planted faults for ship_parts_check.py:
  plant_drop_piece.mmod    : the wreck item (bridge-roncs_fizika_00) loses its Mesh                      -> R1 must FAIL
  plant_bridge_in_hull.mmod: the intact bridge geometry is also left in the Mid hull section (all LODs) -> R4 (and R3) must FAIL"""
import sys, os, numpy as np
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import mmodio, conv


def lod_meshes(E, i):
    r = E.res_of(i, conv.MESHES)[0]; st, idx, subs, lods, wm = mmodio.mesh_parts(E.res[r]); out = []
    for a0, a1, f, t in lods:
        s = subs[f]; _, a, _, _ = mmodio.decode_stream(*st[s['stream']]); T = idx[s['i0']:s['i0'] + 3 * s['tc']].astype(int).reshape(-1, 3)
        out.append(dict(P=a['p'][:, :3], N=a['n'][:, :3], UV=a['u0'][:, :2], T=T, ph=(a0, a1)))
    return r, subs, out, mmodio._str(st[0][0].data, 4)[0]


def main(src, od):
    os.makedirs(od, exist_ok=True)
    E = conv.Edit(src); i = E.item('bridge-roncs_fizika_00'); ms = E.res_of(i, conv.MESHES)
    E.set_res(i, [r for r in E.m.items[i]['res'] if r not in ms]); E.gc(); p1 = os.path.join(od, 'plant_drop_piece.mmod'); E.save(p1)
    E = conv.Edit(src); im, ie = E.item('Mid'), E.item('bridge-ep_fizika_00')
    r, subs, M, fmt = lod_meshes(E, im); _, _, B, _ = lod_meshes(E, ie)
    streams, subl, ph = [], [], []
    for k, (a, b) in enumerate(zip(M, B)):
        q = conv.cat([a, b]); streams.append((fmt, q['P'], q['N'], q['UV'], None))
        subl.append((subs[k]['chunk'], subs[k]['shader'], [t for _, t in subs[k]['tex']], k, q['T'])); ph.append((a['ph'][0], a['ph'][1], k, k))
    E.res[r] = conv.mk_mesh(E.res[r], streams, subl, ph); p2 = os.path.join(od, 'plant_bridge_in_hull.mmod'); E.save(p2)
    print(p1); print(p2)


if __name__ == '__main__':
    main(sys.argv[1], sys.argv[2])
