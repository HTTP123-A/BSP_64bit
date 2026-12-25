# blender -b --factory-startup -P c_lod.py -- unit
# refined.npz -> Blender mesh (smooth + sharp edges > 35 deg) -> LOD0/1/2 by symmetric collapse -> body_lod{0,1,2}.npz (game coords)
import sys as _s4, os as _o4; _s4.path.insert(0, _o4.path.dirname(_o4.path.abspath(__file__))) if '__file__' in dir() else None
from paths5 import R, WORK, OVL, TAG, T4, merged
import smooth4   # v4 item 3 (SU_SMOOTH=1): per-LOD sharp-by-angle + weighted normals on the decimated mesh
import bpy, bmesh, sys, json, math, os
import numpy as np
u = sys.argv[sys.argv.index('--') + 1]; R = 'D:/BSP_work/vehtex/'; W = WORK + u
cfg = json.load(open(R + u + '/cfg.json')); v2 = merged(cfg); TRIS = list(v2.get('body_tris', [8000, 1300, 300]))[:1] + list(v2.get('lod_tris5', [4500, 2000]))   # v5: LOD1 is what the player sees from ~10 m
bpy.ops.wm.read_factory_settings(use_empty=True); sc = bpy.context.scene
q = np.load(W + '/refined.npz'); V, F, UV = q['V'], q['F'], q['UV']
me = bpy.data.meshes.new(u); me.from_pydata(V.tolist(), [], F.tolist()); me.update()
uvl = me.uv_layers.new(name='UVMap'); uvl.data.foreach_set('uv', UV.reshape(-1).astype(np.float32))
ob = bpy.data.objects.new(u, me); sc.collection.objects.link(ob); bpy.context.view_layer.objects.active = ob; ob.select_set(True)
me.shade_smooth(); me.set_sharp_from_angle(angle=math.radians(35))
L = float(V[:, 1].max() - V[:, 1].min()); rep = {}
def dump(obj, name):
    dg = bpy.context.evaluated_depsgraph_get(); e = obj.evaluated_get(dg); m = e.to_mesh(); m.calc_loop_triangles()
    nt = len(m.loop_triangles); li = np.empty(nt * 3, np.int32); m.loop_triangles.foreach_get('loops', li)
    vi = np.empty(len(m.loops), np.int32); m.loops.foreach_get('vertex_index', vi)
    co = np.empty(len(m.vertices) * 3, np.float32); m.vertices.foreach_get('co', co); co = co.reshape(-1, 3)
    ln = np.empty(len(m.loops) * 3, np.float32); m.corner_normals.foreach_get('vector', ln); ln = ln.reshape(-1, 3)
    uv = np.empty(len(m.loops) * 2, np.float32); m.uv_layers.active.data.foreach_get('uv', uv); uv = uv.reshape(-1, 2)
    key = np.c_[vi, np.round(ln * 64), np.round(uv * 8192)]
    uu, inv = np.unique(key, axis=0, return_inverse=True); inv = inv.ravel()
    first = np.zeros(len(uu), np.int64); first[inv[::-1]] = np.arange(len(inv))[::-1]
    P = co[vi[first]]; N = ln[first]; U = uv[first]; Tr = inv[li].reshape(-1, 3)
    G = np.c_[P[:, 0], P[:, 2], P[:, 1]]; GN = np.c_[N[:, 0], N[:, 2], N[:, 1]]; Tr = Tr[:, [0, 2, 1]]; GUV = np.c_[U[:, 0], 1 - U[:, 1]]
    np.savez(W + '/body_%s.npz' % name, P=G, N=GN, UV=GUV, T=Tr); e.to_mesh_clear(); return [len(Tr), len(G)]
def collapse(o2, tris):
    bpy.context.view_layer.objects.active = o2
    for step in range(10):
        n0 = sum(len(p.vertices) - 2 for p in o2.data.polygons)
        if n0 <= tris * 1.1: break
        md = o2.modifiers.new('d', 'DECIMATE'); md.ratio = tris / n0; md.use_collapse_triangulate = True
        md.use_symmetry = True; md.symmetry_axis = 'X'
        dg = bpy.context.evaluated_depsgraph_get(); nm = bpy.data.meshes.new_from_object(o2.evaluated_get(dg))
        o2.modifiers.remove(md); o2.data = nm
        if sum(len(p.vertices) - 2 for p in nm.polygons) >= n0 * 0.97: break
for name, tris in zip(('lod0', 'lod1', 'lod2'), TRIS):
    o2 = ob.copy(); o2.data = ob.data.copy(); sc.collection.objects.link(o2)
    if name != 'lod0':   # v5: the UV layer STAYS on the mesh through weld + collapse, as on LOD0 (v1-v4 removed it and copied UVs back with POLYINTERP_NEAREST:
        # triangles across several atlas islands got one corner in each = the torn shards on every LOD1/LOD2; check_lod5.py)
        bm = bmesh.new(); bm.from_mesh(o2.data); bmesh.ops.remove_doubles(bm, verts=bm.verts, dist=0.003)
        bm.verts.ensure_lookup_table(); seen = set(); kill = []; lim = (0.02 if name == 'lod1' else 0.06) * L
        for v0 in bm.verts:
            if v0.index in seen: continue
            comp = []; stack = [v0]; seen.add(v0.index)
            while stack:
                v = stack.pop(); comp.append(v)
                for e in v.link_edges:
                    w = e.other_vert(v)
                    if w.index not in seen: seen.add(w.index); stack.append(w)
            cs = np.array([tuple(v.co) for v in comp])
            if np.linalg.norm(cs.max(0) - cs.min(0)) < lim: kill += comp
        bmesh.ops.delete(bm, geom=kill, context='VERTS'); bm.to_mesh(o2.data); bm.free(); o2.data.update()
    collapse(o2, tris)
    if name != 'lod0' and not smooth4.ON: o2.data.shade_smooth(); o2.data.set_sharp_from_angle(angle=math.radians(40))
    if smooth4.ON: print('SMOOTH', u, name, smooth4.apply(o2, u, ('lod0', 'lod1', 'lod2').index(name)))
    rep[name] = dump(o2, name); bpy.data.objects.remove(o2)
json.dump(rep, open(W + '/lod.json', 'w')); print('CLOD', u, rep)
