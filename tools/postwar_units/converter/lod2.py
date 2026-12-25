# blender -b --factory-startup -P lod2.py -- in_LOD1.glb out.glb ratio
# Far LOD made from LOD1 with a plain collapse decimate (UV seams kept); replaces the source LOD2 when that one has holes.
import bpy, sys
a = sys.argv[sys.argv.index('--') + 1:]; src, dst, r = a[0], a[1], float(a[2])
bpy.ops.wm.read_factory_settings(use_empty=True); bpy.ops.import_scene.gltf(filepath=src)
for o in list(bpy.context.scene.objects):
    if o.type != 'MESH': continue
    n = len(o.data.polygons)
    if n < 200: continue
    m = o.modifiers.new('d', 'DECIMATE'); m.decimate_type = 'COLLAPSE'; m.ratio = r; m.use_collapse_triangulate = True
    bpy.context.view_layer.objects.active = o; bpy.ops.object.modifier_apply(modifier='d')
    print('LOD2B', o.name, n, len(o.data.polygons))
bpy.ops.export_scene.gltf(filepath=dst, export_format='GLB', export_yup=True, export_apply=True)
