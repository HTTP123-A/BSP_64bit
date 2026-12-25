"""bake.py - open-sky light of every place of the light map (UV1) and the ship coordinates of its texels.   blender -b -P bake.py -- SCENE0 OUT.npz [--spp 256] [--gpu]
SCENE0 = folder of build.py (own parts: first texture pw_*_c.png; the stock fittings only cast shade).  Large elements: Cycles AO bake; small ones (one field each): rays from their faces (BVH)."""
import json, math, os, sys
import bpy, numpy as np
from mathutils import Vector
from mathutils.bvhtree import BVHTree
A = sys.argv[sys.argv.index('--') + 1:]; D, OUT = A[0], A[1]; opt = lambda k, d: A[A.index(k) + 1] if k in A else d; SIZE = 2048; DIST = 7.0
bpy.ops.wm.read_factory_settings(use_empty=True); S = bpy.context.scene; S.render.engine = 'CYCLES'; S.cycles.samples = int(opt('--spp', '256')); S.render.threads_mode = 'FIXED'; S.render.threads = 8
if '--gpu' in A:
    p = bpy.context.preferences.addons['cycles'].preferences; p.compute_device_type = 'OPTIX'; p.get_devices()
    for d in p.devices: d.use = d.type == 'OPTIX'
    S.cycles.device = 'GPU'
w = bpy.data.worlds.new('w'); S.world = w; w.light_settings.distance = DIST; Z = np.load(os.path.join(D, 'mesh.npz')); J = json.load(open(os.path.join(D, 'parts.json'))); F = np.array(J['flat']); sw = [0, 2, 1]; VP, VT, UV, NR, el, o = [], [], [], [], [], 0
for i, q in enumerate(J['parts']):
    P, T = Z['P%d' % i], Z['T%d' % i]; own = os.path.basename(q['names'][0]).startswith('pw_') and 'E%d' % i in Z.files; VP.append(P); VT.append(T + o); UV.append(Z['B%d' % i]); NR.append(Z['N%d' % i]); el.append(Z['E%d' % i] if own else np.full(len(T), -1)); o += len(P)
P, T, U, N, el = np.vstack(VP).astype('f8'), np.vstack(VT), np.vstack(UV), np.vstack(NR), np.concatenate(el); big = (el >= 0) & ~F[np.maximum(el, 0)].astype(bool)


def obj(name, T, uv=None):
    u, inv = np.unique(T, return_inverse=True); me = bpy.data.meshes.new(name); me.from_pydata(P[u][:, sw].tolist(), [], inv.reshape(-1, 3)[:, sw].tolist())
    if uv is not None:
        c = T[:, sw].ravel(); x = U[c].copy(); x[:, 1] = 1 - x[:, 1]; me.uv_layers.new(name='U').data.foreach_set('uv', x.astype('f4').ravel()); me.polygons.foreach_set('use_smooth', np.ones(len(T), bool))
        if len(me.loops) == len(c): me.normals_split_custom_set(N[c][:, sw].tolist())
    ob = bpy.data.objects.new(name, me); S.collection.objects.link(ob); return ob


a = obj('big', T[big], True); obj('rest', T[~big]); m = bpy.data.materials.new('m'); m.use_nodes = True; t = m.node_tree; a.data.materials.append(m); g = t.nodes.new('ShaderNodeTexImage'); t.nodes.active = g; bpy.context.view_layer.objects.active = a; a.select_set(True); R = {}
for k, ty in (('ao', 'AO'), ('pos', 'POSITION'), ('nor', 'NORMAL')):
    im = bpy.data.images.new(k, SIZE, SIZE, float_buffer=True, alpha=True); im.colorspace_settings.name = 'Non-Color'; im.generated_color = (0, 0, 0, 0); g.image = im; S.render.bake.margin = 3
    if ty != 'AO': S.cycles.samples = 1
    if ty == 'NORMAL': S.render.bake.normal_space = 'OBJECT'
    bpy.ops.object.bake(type=ty, margin=3, use_clear=True); x = np.empty(SIZE * SIZE * 4, 'f4'); im.pixels.foreach_get(x); R[k] = x.reshape(SIZE, SIZE, 4)[::-1]
print('baked', len(np.flatnonzero(big)), 'triangles; ao mean', float(R['ao'][..., 0][R['ao'][..., 3] > 0].mean()))
# small elements: mean open sky of up to 14 faces, 40 rays each (cosine), no baking
V = P[T]; bvh = BVHTree.FromPolygons(P.tolist(), T.tolist()); rs = np.random.RandomState(1); fn = np.cross(V[:, 1] - V[:, 0], V[:, 2] - V[:, 0]); ar = np.linalg.norm(fn, axis=1); fn /= np.maximum(ar, 1e-12)[:, None]; flat = np.zeros(len(F), 'f4'); order = np.argsort(el, kind='stable'); se = el[order]
for e in np.flatnonzero(F):
    k = order[np.searchsorted(se, e):np.searchsorted(se, e, 'right')]
    if not len(k): continue
    k = k[rs.choice(len(k), min(14, len(k)), False, ar[k] / ar[k].sum())] if len(k) > 14 else k; s = 0; n = 0
    for f in k:
        nn = fn[f]; o = V[f].mean(0) + nn * .02; d = rs.normal(size=(40, 3)); d /= np.linalg.norm(d, axis=1, keepdims=True); d = d + nn; d /= np.maximum(np.linalg.norm(d, axis=1, keepdims=True), 1e-6); wgt = ar[f]; hit = sum(1 for q in d if bvh.ray_cast(Vector(o), Vector(q), DIST)[0] is None); s += wgt * hit / 40; n += wgt
    flat[e] = s / max(n, 1e-9)
np.savez_compressed(OUT, ao=R['ao'][..., 0].astype('f4'), a=R['ao'][..., 3] > 0, pos=R['pos'][..., [0, 2, 1]].astype('f4'), nor=R['nor'][..., [0, 2, 1]].astype('f4'), flat=flat); print('small elements', int(F.sum()), 'mean', float(flat[F.astype(bool)].mean()))
