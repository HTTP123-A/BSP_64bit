# blender -b --factory-startup -P rend_below.py -- model.obj outprefix   (rend.py with views from below: q34 low, side level, 'top' = from below)
import bpy, sys
from mathutils import Vector
a = sys.argv[sys.argv.index('--') + 1:]; src, outp = a[0], a[1]
bpy.ops.wm.read_factory_settings(use_empty=True)
bpy.ops.wm.obj_import(filepath=src, forward_axis='NEGATIVE_Z', up_axis='Y')
sc = bpy.context.scene
lo = Vector((1e9,) * 3); hi = -lo
for o in sc.objects:
    if o.type == 'MESH':
        for v in o.data.vertices:
            w = o.matrix_world @ v.co; lo = Vector(map(min, lo, w)); hi = Vector(map(max, hi, w))
        for m in o.data.materials:
            if m and m.use_nodes:
                for n in m.node_tree.nodes:
                    if n.type == 'TEX_IMAGE' and n.image: n.interpolation = 'Cubic'
L = max(hi - lo); tgt = (lo + hi) / 2
sc.render.engine = 'BLENDER_WORKBENCH'; sh = sc.display.shading; sh.light = 'STUDIO'; sh.color_type = 'TEXTURE'; sh.show_cavity = True; sh.show_backface_culling = False
sc.render.resolution_x = 900; sc.render.resolution_y = 700
sc.world = bpy.data.worlds.new('w'); sc.world.color = (0.55, 0.6, 0.65)
cam = bpy.data.objects.new('cam', bpy.data.cameras.new('cam')); sc.collection.objects.link(cam); sc.camera = cam; cam.data.lens = 50
views = {'front': (0, 1, 0.12), 'q34': (-0.75, 0.75, -0.35), 'side': (-1, 0.0, 0.02), 'top': (0.0001, 0.0001, -1.0)}   # rend_below: q34 from below, top = view from BELOW
for k, d in views.items():
    v = Vector(d).normalized(); cam.location = tgt + v * L * 1.6
    cam.rotation_euler = (tgt - cam.location).to_track_quat('-Z', 'Y').to_euler()
    sc.render.filepath = '%s_%s.png' % (outp, k); bpy.ops.render.render(write_still=True)
