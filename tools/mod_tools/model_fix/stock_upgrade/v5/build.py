"""Swap the body mesh of a stock vehicle for the prepared Tripo LODs. Hierarchy and every non-Mesh resource keep their bytes;
crew (driver) subsets keep their stock triangles. python build.py unit
LOD layout: main item: (0,.9) LOD0 [+crew], (.9,.96) LOD1 [+crew], (.96,.995) LOD2  (as the HD vehicles us_truck/jap_tank/jap_jeep);
far items named ':lod ...' (us_jeep:lod 4 etc.) are emptied (v5, see below)."""
import sys as _s4, os as _o4; _s4.path.insert(0, _o4.path.dirname(_o4.path.abspath(__file__))) if '__file__' in dir() else None
from paths5 import R, WORK, OVL, TAG, T4, merged
import sys, os, json, struct, numpy as np
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import mmodio, asm
R = 'D:/BSP_work/vehtex/'; GAME = 'D:/BSP_work/vehtex/before/models/vehicles/'
CREW = ('gyalogos', 'tengeresz')
def texname(n): return n if '.' in n else n + '.dds'     # v5: 'jap_AAtruckHD' (no extension) was drawn white in game: the AA truck's kept gun + ammo box
def main(u):
    cfg = json.load(open(R + u + '/cfg.json')); W = WORK + u; tex = cfg.get('texname', 'SU_' + u + '.dds')
    v2 = merged(cfg); KEEPALL = v2.get('keep_all_lods', False)
    m = mmodio.Model(GAME + u + '.mmod'); res = m.root.one('Resource').kids
    L = []
    for i in range(3):   # triangles whose winding disagrees with their (transferred/smoothed) normals are flipped: decimation folds
        q = dict(np.load(W + '/%s_lod%d.npz' % (u, i))); P, N, T = q['P'], q['N'], q['T'].copy()
        d = (np.cross(P[T[:, 1]] - P[T[:, 0]], P[T[:, 2]] - P[T[:, 0]]) * N[T].sum(1)).sum(1); bad = d < 0
        T[bad] = T[bad][:, [0, 2, 1]]; q['T'] = T; L.append(q); print('lod%d flipped %d of %d' % (i, bad.sum(), len(T)))
    info = {}
    for it in m.items:
        for r in it['res']:
            c = res[r]
            if c.name != 'Mesh': continue
            st, idx, subs, lods, wm = mmodio.mesh_parts(c); far = any(k in it['name'].lower() for k in (':lod 4', ':layer'))
            body = [i for i, s in enumerate(subs) if not any(k in s['tex'][0][1].lower() for k in CREW)]
            crew = [i for i, s in enumerate(subs) if i not in body and (not lods or lods[0][2] <= i <= lods[0][3])]
            tmpl = subs[body[0]]
            use = [L[2]] if far else L
            if far:
                # v5: the far item (us_jeep:lod 4, *_ambulance:Layer4 / lod 4, us_apc:lod 4) is a child of the :ep item with phase 0-1, and :ep covers 0-1 itself: the game
                # draws BOTH at every distance. v1-v4 put the full-size LOD2 in it, which stood through LOD0 as torn shards and covered half of the crosses.
                # It keeps its node, mesh and stock bounds, but holds one 1 mm triangle inside the front axle housing.
                w0 = max(json.load(open(W + '/post.json')).get('wheels') or [dict(x=0, y=0.5, z=1.5)], key=lambda w: w['z']); c0 = np.array([0, w0['y'], w0['z']])
                use = [dict(P=c0 + np.array([[0, 0, 0], [1e-3, 0, 0], [0, 1e-3, 0]]), N=np.tile([0., 0, 1], (3, 1)), UV=np.tile([[0.8, 0.9]], (3, 1)), T=np.array([[0, 1, 2]]))]
            # one stream: new LODs; second: stock crew vertices
            Ps, Ns, Us, Ts, o = [], [], [], [], 0
            for q in use: Ps.append(q['P']); Ns.append(q['N']); Us.append(q['UV']); Ts.append(q['T'] + o); o += len(q['P'])
            P = np.vstack(Ps); assert len(P) < 65536
            streams = [asm.stream(P, np.vstack(Ns), np.vstack(Us), None, fmt='pssn4nubn4ussn2.mvfm')]
            S = []; rng = []
            keep = cfg.get('keep_comps') if not far else None
            if keep and v2.get('drop_comps'): keep = [k for k in keep if k not in v2['drop_comps']]   # v3: faceted stock barrels replaced by procedural ones
            if keep:      # stock parts kept on the new body (e.g. the jeep's .50 cal): same stock stream and texture, extra subset
                crew = crew + [body[0]]
            if crew:
                s0 = st[subs[crew[0]]['stream']]; _, ca, _, _ = mmodio.decode_stream(*s0)
                CT = [idx[subs[i]['i0']:subs[i]['i0'] + 3 * subs[i]['tc']].astype(int) for i in crew]
                if keep:
                    T = CT[-1].reshape(-1, 3); Pk = ca['p'][:, :3]; w = np.unique(np.round(Pk * 1000).astype(int), axis=0, return_inverse=True)[1].ravel()
                    from scipy.sparse.csgraph import connected_components; from scipy.sparse import coo_matrix
                    TT = w[T]; n = w.max() + 1; e = np.r_[TT[:, [0, 1]], TT[:, [1, 2]]]
                    lt = connected_components(coo_matrix((np.ones(len(e)), (e[:, 0], e[:, 1])), (n, n)), directed=False)[1][TT[:, 0]]
                    CT[-1] = T[np.isin(lt, keep)].ravel()
                vs, rm = asm.substream(s0[0], np.concatenate(CT)); streams.append((vs, s0[1]))
            k = 0
            phases = [(0.0, 1.0)] if far and lods and len(lods) == 1 else ([(lods[0][0], lods[0][1])] if far else [(0.0, 0.9), (0.9, 0.96), (0.96, lods[-1][1] if lods else 0.995)])
            if far: phases = [(f, t) for f, t, _, _ in lods] or [(0.0, 1.0)]
            for li, (f, t) in enumerate(phases):
                q = Ts[min(li, len(Ts) - 1)]; first = k
                S.append((tmpl['chunk'], tmpl['shader'], [tex], 0, q, P[np.unique(q)])); k += 1
                if crew and (li < 2 or KEEPALL) and not far:
                    for i, T in zip(crew, CT):
                        if li >= 2 and not (keep and i == crew[-1]): continue   # LOD2: kept stock hull only, no crew
                        S.append((subs[i]['chunk'], subs[i]['shader'], [texname(subs[i]['tex'][0][1])], 1, rm[T].reshape(-1, 3), ca['p'][np.unique(T), :3])); k += 1
                rng.append((f, t, first, k - 1))
            new = asm.rebuild(c, streams, S, rng)
            # mesh bounding sphere / box from the new geometry (incl. crew)
            allp = np.vstack([P] + ([ca['p'][np.unique(np.concatenate(CT)), :3]] if crew else []))
            for kid in ([] if far else new.kids):   # far item: stock bounds stay
                if kid.name == 'BoundingSphere': kid.data = asm.sphere(allp)
                if kid.name == 'BoundingBox': kid.data = np.r_[allp.min(0), allp.max(0)].astype('<f4').tobytes()
            res[r] = new; info[it['name']] = dict(phases=rng, tris=[len(x) for x in Ts], crew=len(crew))
    out = OVL + 'models/vehicles/' + u + '.mmod'; mmodio.save(out, m.root)
    json.dump(info, open(R + u + '/build_%s.json' % TAG, 'w'), indent=1); print(u, info, os.path.getsize(out))
if __name__ == '__main__': main(sys.argv[1])
