# blender -b --factory-startup -P prep.py -- cfg.json
# Tripo GLB -> one mesh, nose +Y, up +Z, ground z=0, length = stock length, centred on the stock box -> LOD0/1/2 decimated
# -> out/<tag>_lod{0,1,2}.npz (game coords P,N,UV,T) + out/<tag>_diffuse.png + preview obj
import bpy, bmesh, sys, json, math, os
import numpy as np
from mathutils import Matrix, Vector
cfg = json.load(open(sys.argv[sys.argv.index('--') + 1]))
OUT = cfg['out']; os.makedirs(OUT, exist_ok=True); TAG = cfg['tag']; rep = {}
bpy.ops.wm.read_factory_settings(use_empty=True)
bpy.ops.import_scene.gltf(filepath=cfg['glb'])
sc = bpy.context.scene
ms = [o for o in sc.objects if o.type == 'MESH']
for o in sc.objects: o.select_set(o.type == 'MESH')
bpy.context.view_layer.objects.active = ms[0]
bpy.ops.object.parent_clear(type='CLEAR_KEEP_TRANSFORM')
if len(ms) > 1: bpy.ops.object.join()
ob = bpy.context.view_layer.objects.active
bpy.ops.object.transform_apply(location=True, rotation=True, scale=True)
for o in list(sc.objects):
    if o != ob: bpy.data.objects.remove(o)
me = ob.data
# texture
img = None
for m in me.materials:
    for n in m.node_tree.nodes:
        if n.type == 'TEX_IMAGE' and n.image and img is None and 'base' in (n.label + n.name + n.image.name).lower(): img = n.image
if img is None:
    for m in me.materials:
        for n in m.node_tree.nodes:
            if n.type == 'TEX_IMAGE' and n.image and img is None: img = n.image
img.filepath_raw = OUT + '/%s_diffuse.png' % TAG; img.file_format = 'PNG'; img.save()
def V():
    a = np.empty(len(me.vertices) * 3, np.float32); me.vertices.foreach_get('co', a); return a.reshape(-1, 3)
# orientation: long axis -> Y (yaw by cfg 'yaw' degrees, default auto from PCA in XY), nose +Y unless cfg flip
v = V(); xy = v[:, :2] - v[:, :2].mean(0); w, e = np.linalg.eigh(np.cov(xy.T)); ax = e[:, np.argmax(w)]
yaw = cfg.get('yaw', math.degrees(math.atan2(ax[0], ax[1])))
yaw = round(yaw / 90) * 90 if cfg.get('snap', True) else yaw
yaw = ((yaw + 90) % 180) - 90 if 'yaw' not in cfg else yaw   # eigenvector sign is arbitrary: keep the Tripo front, then cfg flip
rep['yaw'] = yaw
R = Matrix.Rotation(math.radians(yaw + (180 if cfg.get('flip') else 0)), 4, 'Z'); me.transform(R)
v = V(); lo, hi = v.min(0), v.max(0); d = hi - lo
S = cfg['stock']                    # stock box in game coords: lo [x,y,z], hi
L = S['hi'][2] - S['lo'][2]; s = cfg.get('L', L) / d[1]
c = np.array([(S['lo'][0] + S['hi'][0]) / 2, (S['lo'][2] + S['hi'][2]) / 2, S['lo'][1]])   # blender x, y(=game z), z(=game y)
T = Matrix.Translation(Vector(c)) @ Matrix.Scale(s, 4) @ Matrix.Translation(Vector((-(lo[0] + hi[0]) / 2, -(lo[1] + hi[1]) / 2, -lo[2])))
me.transform(T); me.update()
v = V(); d = v.max(0) - v.min(0)
rep['uniform_dims_xyz_game'] = [float(d[0]), float(d[2]), float(d[1])]
fx = (S['hi'][0] - S['lo'][0]) / d[0] if cfg.get('fit_x', True) else 1; fz = (S['hi'][1] - S['lo'][1]) / d[2] if cfg.get('fit_h', True) else 1
rep['fit_factors_x_h'] = [float(fx), float(fz)]
me.transform(Matrix.Translation(Vector((c[0], 0, c[2]))) @ Matrix.Diagonal(Vector((fx, 1, fz, 1))) @ Matrix.Translation(Vector((-c[0], 0, -c[2])))); me.update()
v = V(); d = v.max(0) - v.min(0)
rep['dims_new_xyz_game'] = [float(d[0]), float(d[2]), float(d[1])]
rep['dims_stock_xyz_game'] = [S['hi'][i] - S['lo'][i] for i in range(3)]
rep['scale_err_pct'] = [round(100 * (a / b - 1), 1) for a, b in zip(rep['dims_new_xyz_game'], rep['dims_stock_xyz_game'])]
# clean
bm = bmesh.new(); bm.from_mesh(me); bmesh.ops.remove_doubles(bm, verts=bm.verts, dist=0.002)
bmesh.ops.dissolve_degenerate(bm, edges=bm.edges, dist=1e-5); bm.to_mesh(me); bm.free(); me.update()
rep['tripo_tris'] = sum(len(p.vertices) - 2 for p in me.polygons)
def dump(obj, name):
    dg = bpy.context.evaluated_depsgraph_get(); e = obj.evaluated_get(dg); m = e.to_mesh(); m.calc_loop_triangles()
    nt = len(m.loop_triangles); li = np.empty(nt * 3, np.int32); m.loop_triangles.foreach_get('loops', li)
    vi = np.empty(len(m.loops), np.int32); m.loops.foreach_get('vertex_index', vi)
    co = np.empty(len(m.vertices) * 3, np.float32); m.vertices.foreach_get('co', co); co = co.reshape(-1, 3)
    ln = np.empty(len(m.loops) * 3, np.float32); m.corner_normals.foreach_get('vector', ln); ln = ln.reshape(-1, 3)
    uv = np.empty(len(m.loops) * 2, np.float32); m.uv_layers.active.data.foreach_get('uv', uv); uv = uv.reshape(-1, 2)
    # unique (vertex, normal, uv) per loop
    key = np.c_[vi, np.round(ln * 64), np.round(uv * 8192)]
    u, inv = np.unique(key, axis=0, return_inverse=True); inv = inv.ravel()
    first = np.zeros(len(u), np.int64); first[inv[::-1]] = np.arange(len(inv))[::-1]
    P = co[vi[first]]; N = ln[first]; UV = uv[first]; Tr = inv[li].reshape(-1, 3)
    G = np.c_[P[:, 0], P[:, 2], P[:, 1]]; GN = np.c_[N[:, 0], N[:, 2], N[:, 1]]      # game = (x, z, y): mirror -> swap winding
    Tr = Tr[:, [0, 2, 1]]; GUV = np.c_[UV[:, 0], 1 - UV[:, 1]]
    np.savez(OUT + '/%s_%s.npz' % (TAG, name), P=G, N=GN, UV=GUV, T=Tr); e.to_mesh_clear(); return len(Tr), len(G)
rep['lods'] = {}
def collapse(o2, tris):
    bpy.context.view_layer.objects.active = o2
    for step in range(10):
        n0 = sum(len(p.vertices) - 2 for p in o2.data.polygons)
        if n0 <= tris * 1.15: break
        md = o2.modifiers.new('d', 'DECIMATE'); md.ratio = tris / n0; md.use_collapse_triangulate = True
        dg = bpy.context.evaluated_depsgraph_get(); nm = bpy.data.meshes.new_from_object(o2.evaluated_get(dg))
        o2.modifiers.remove(md); o2.data = nm
        if sum(len(p.vertices) - 2 for p in nm.polygons) >= n0 * 0.97: break      # stalled
for name, tris in zip(('lod0', 'lod1', 'lod2'), cfg['lod_tris']):
    src = ob
    o2 = src.copy(); o2.data = src.data.copy(); sc.collection.objects.link(o2)
    if name != 'lod0':
        # far LODs: UV seams stop the collapse, so decimate a seam-free copy (no UVs, welded) and give it UVs back
        # from the full mesh (nearest face, interpolated); smearing at island borders is not visible at that range
        while o2.data.uv_layers: o2.data.uv_layers.remove(o2.data.uv_layers[0])
    if name != 'lod0':   # small loose parts cannot collapse below a few triangles each and are not seen at LOD range: drop them
        bm = bmesh.new(); bm.from_mesh(o2.data); bm.verts.ensure_lookup_table(); seen = set(); kill = []; lim = (0.02 if name == 'lod1' else 0.06) * L
        for v0 in bm.verts:
            if v0.index in seen: continue
            comp = []; stack = [v0]; seen.add(v0.index)
            while stack:
                v = stack.pop(); comp.append(v)
                for e in v.link_edges:
                    w = e.other_vert(v)
                    if w.index not in seen: seen.add(w.index); stack.append(w)
            cs = np.array([tuple(v.co) for v in comp]); 
            if np.linalg.norm(cs.max(0) - cs.min(0)) < lim: kill += comp
        rep.setdefault('dropped_verts', {})[name] = len(kill)
        bmesh.ops.delete(bm, geom=kill, context='VERTS'); bm.to_mesh(o2.data); bm.free(); o2.data.update()
    collapse(o2, tris)
    if name != 'lod0':
        o2.data.uv_layers.new(name='UVMap')
        dt = o2.modifiers.new('uv', 'DATA_TRANSFER'); dt.object = ob; dt.use_loop_data = True; dt.data_types_loops = {'UV'}
        dt.loop_mapping = 'POLYINTERP_NEAREST'
        dg = bpy.context.evaluated_depsgraph_get(); nm = bpy.data.meshes.new_from_object(o2.evaluated_get(dg)); o2.modifiers.remove(dt); o2.data = nm
    rep['lods'][name] = dump(o2, name); bpy.data.objects.remove(o2)
json.dump(rep, open(OUT + '/%s_prep.json' % TAG, 'w'), indent=1); print('PREP', json.dumps(rep))
