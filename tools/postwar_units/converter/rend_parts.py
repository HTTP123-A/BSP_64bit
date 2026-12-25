# blender -b --factory-startup -P rend_parts.py -- model.obj outprefix [texture]   (4 views; flat material colours, or textures with 'texture')
import bpy, sys
from mathutils import Vector
a = sys.argv[sys.argv.index('--') + 1:]; src, outp = a[0], a[1]; tex = len(a) > 2 and a[2] == 'texture'
bpy.ops.wm.read_factory_settings(use_empty=True)
bpy.ops.wm.obj_import(filepath=src, forward_axis='NEGATIVE_Z', up_axis='Y')
sc = bpy.context.scene; lo = Vector((1e9,) * 3); hi = -lo
for o in sc.objects:
    if o.type == 'MESH':
        for v in o.data.vertices:
            w = o.matrix_world @ v.co; lo = Vector(map(min, lo, w)); hi = Vector(map(max, hi, w))
L = max(hi - lo); tgt = (lo + hi) / 2
sc.render.engine = 'BLENDER_WORKBENCH'; sh = sc.display.shading; sh.light = 'STUDIO'; sh.color_type = 'TEXTURE' if tex else 'MATERIAL'; sh.show_cavity = True; sh.show_backface_culling = False
sc.render.resolution_x = 900; sc.render.resolution_y = 700
sc.world = bpy.data.worlds.new('w'); sc.world.color = (0.55, 0.6, 0.65)
cam = bpy.data.objects.new('cam', bpy.data.cameras.new('cam')); sc.collection.objects.link(cam); sc.camera = cam; cam.data.lens = 50
views = {'front': (0, 1, 0.12), 'q34': (-0.75, 0.75, 0.45), 'side': (-1, 0.0, 0.1), 'top': (-0.0001, 0.0001, 1.0)}
for k, d in views.items():
    v = Vector(d).normalized(); cam.location = tgt + v * L * 1.5
    cam.rotation_euler = (tgt - cam.location).to_track_quat('-Z', 'Y').to_euler()
    sc.render.filepath = '%s_%s.png' % (outp, k); bpy.ops.render.render(write_still=True)
