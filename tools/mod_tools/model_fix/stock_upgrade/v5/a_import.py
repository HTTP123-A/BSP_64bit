# blender -b --factory-startup -P a_import.py -- cfg.json outdir
# Tripo GLB -> one triangle mesh, nose +Y, up +Z, ground z=0, uniform scale to the stock length, centred on the stock box (NO x/h stretch)
# -> outdir/raw.npz (V blender coords, F tris, UV per corner) + outdir/tex.png
import bpy, sys, json, math, os
import numpy as np
from mathutils import Matrix, Vector
a = sys.argv[sys.argv.index('--') + 1:]; cfg = json.load(open(a[0])); OUT = a[1]; os.makedirs(OUT, exist_ok=True)
bpy.ops.wm.read_factory_settings(use_empty=True)
bpy.ops.import_scene.gltf(filepath=cfg['glb'])
sc = bpy.context.scene; ms = [o for o in sc.objects if o.type == 'MESH']
for o in sc.objects: o.select_set(o.type == 'MESH')
bpy.context.view_layer.objects.active = ms[0]
bpy.ops.object.parent_clear(type='CLEAR_KEEP_TRANSFORM')
if len(ms) > 1: bpy.ops.object.join()
ob = bpy.context.view_layer.objects.active
bpy.ops.object.transform_apply(location=True, rotation=True, scale=True)
me = ob.data; img = None
for m in me.materials:
    for n in m.node_tree.nodes:
        if n.type == 'TEX_IMAGE' and n.image and img is None and 'base' in (n.label + n.name + n.image.name).lower(): img = n.image
if img is None:
    for m in me.materials:
        for n in m.node_tree.nodes:
            if n.type == 'TEX_IMAGE' and n.image and img is None: img = n.image
img.filepath_raw = OUT + '/tex.png'; img.file_format = 'PNG'; img.save()
def V():
    q = np.empty(len(me.vertices) * 3, np.float32); me.vertices.foreach_get('co', q); return q.reshape(-1, 3)
v = V(); xy = v[:, :2] - v[:, :2].mean(0); w, e = np.linalg.eigh(np.cov(xy.T)); ax = e[:, np.argmax(w)]
yaw = cfg.get('yaw', math.degrees(math.atan2(ax[0], ax[1]))); yaw = round(yaw / 90) * 90
yaw = ((yaw + 90) % 180) - 90 if 'yaw' not in cfg else yaw
me.transform(Matrix.Rotation(math.radians(yaw + (180 if cfg.get('flip') else 0)), 4, 'Z'))
v = V(); lo, hi = v.min(0), v.max(0); d = hi - lo; S = cfg['stock']; L = S['hi'][2] - S['lo'][2]; s = cfg.get('L', L) / d[1]
c = np.array([(S['lo'][0] + S['hi'][0]) / 2, (S['lo'][2] + S['hi'][2]) / 2, S['lo'][1]])
me.transform(Matrix.Translation(Vector(c)) @ Matrix.Scale(s, 4) @ Matrix.Translation(Vector((-(lo[0] + hi[0]) / 2, -(lo[1] + hi[1]) / 2, -lo[2]))))
me.calc_loop_triangles(); nt = len(me.loop_triangles)
li = np.empty(nt * 3, np.int32); me.loop_triangles.foreach_get('loops', li)
vi = np.empty(len(me.loops), np.int32); me.loops.foreach_get('vertex_index', vi)
uv = np.empty(len(me.loops) * 2, np.float32); me.uv_layers.active.data.foreach_get('uv', uv); uv = uv.reshape(-1, 2)
np.savez(OUT + '/raw.npz', V=V(), F=vi[li].reshape(-1, 3), UV=uv[li].reshape(-1, 3, 2), yaw=yaw)
print('AIMPORT', len(me.vertices), nt, yaw, s)
