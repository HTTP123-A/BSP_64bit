# blender -b -P close.py -- model.obj out.png tx ty tz dx dy dz dist   (game coords target + view dir) workbench close-up
import bpy, sys, math
from mathutils import Vector
a = sys.argv[sys.argv.index('--') + 1:]; src, out = a[0], a[1]; t = [float(x) for x in a[2:5]]; d = [float(x) for x in a[5:8]]; dist = float(a[8])
bpy.ops.wm.read_factory_settings(use_empty=True); bpy.ops.wm.obj_import(filepath=src, forward_axis='NEGATIVE_Z', up_axis='Y')
sc = bpy.context.scene; sc.render.engine = 'BLENDER_WORKBENCH'; sh = sc.display.shading; sh.light = 'STUDIO'; sh.color_type = 'TEXTURE'; sh.show_cavity = True
sc.render.resolution_x = 900; sc.render.resolution_y = 600; sc.world = bpy.data.worlds.new('w'); sc.world.color = (0.55, 0.6, 0.65)
for o in sc.objects:
    if o.type == 'MESH':
        for m in o.data.materials:
            if m and m.use_nodes:
                for n in m.node_tree.nodes:
                    if n.type == 'TEX_IMAGE' and n.image: n.interpolation = 'Cubic'
g2b = lambda v: Vector((v[0], v[2], v[1]))     # game (x, y up, z nose) -> blender (x, y nose, z up)
cam = bpy.data.objects.new('cam', bpy.data.cameras.new('cam')); sc.collection.objects.link(cam); sc.camera = cam; cam.data.lens = 50
tg = g2b(t); cam.location = tg + g2b(d).normalized() * dist; cam.rotation_euler = (tg - cam.location).to_track_quat('-Z', 'Y').to_euler()
sc.render.filepath = out; bpy.ops.render.render(write_still=True)
