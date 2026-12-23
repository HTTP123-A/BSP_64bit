# blender -b --factory-startup -P render4.py -- model.obj outprefix L(m)
import bpy, sys, math
from mathutils import Vector
a = sys.argv[sys.argv.index('--') + 1:]; src, outp, L = a[0], a[1], float(a[2])
bpy.ops.wm.read_factory_settings(use_empty=True)
bpy.ops.wm.obj_import(filepath=src, forward_axis='NEGATIVE_Z', up_axis='Y')
sc = bpy.context.scene
for o in sc.objects:
    if o.type == 'MESH':
        for m in o.data.materials:
            if m and m.use_nodes:
                for n in m.node_tree.nodes:
                    if n.type == 'TEX_IMAGE' and n.image: n.interpolation = 'Cubic'
sc.render.engine = 'BLENDER_WORKBENCH'
sh = sc.display.shading; sh.light = 'STUDIO'; sh.color_type = 'TEXTURE'; sh.show_cavity = True; sh.cavity_type = 'BOTH'; sh.show_backface_culling = False
sh.show_shadows = True
sc.render.resolution_x = 800; sc.render.resolution_y = 560; sc.render.film_transparent = False
sc.world = bpy.data.worlds.new('w'); sc.world.color = (0.55, 0.6, 0.65)
cam = bpy.data.objects.new('cam', bpy.data.cameras.new('cam')); sc.collection.objects.link(cam); sc.camera = cam; cam.data.lens = 50
# game nose = -Z in OBJ -> after import (forward -Z, up Y) nose is +Y in Blender, up +Z
views = {'side': (-1, 0.0, 0.25), 'q34': (-0.75, 0.75, 0.45), 'rear': (0.7, -0.75, 0.5), 'top': (-0.25, 0.35, 1.0)}
tgt = Vector((0, 0, L * 0.22))
for k, d in views.items():
    v = Vector(d).normalized(); cam.location = tgt + v * L * 2.1
    cam.rotation_euler = (tgt - cam.location).to_track_quat('-Z', 'Y').to_euler()
    sc.render.filepath = '%s_%s.png' % (outp, k); bpy.ops.render.render(write_still=True)
