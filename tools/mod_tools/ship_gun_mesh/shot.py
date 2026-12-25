# blender -b -P shot.py -- model.obj out.png tx ty tz dx dy dz dist lens   (target and view direction in game frame: x right, y up, z nose)
import bpy, sys
from mathutils import Vector
a = sys.argv[sys.argv.index('--') + 1:]; src, outp = a[0], a[1]; t = [float(x) for x in a[2:5]]; d = [float(x) for x in a[5:8]]; dist = float(a[8]); lens = float(a[9])
bpy.ops.wm.read_factory_settings(use_empty=True)
bpy.ops.wm.obj_import(filepath=src, forward_axis='NEGATIVE_Z', up_axis='Y')
sc = bpy.context.scene
sc.render.engine = 'BLENDER_WORKBENCH'
sh = sc.display.shading; sh.light = 'STUDIO'; sh.color_type = 'TEXTURE'; sh.show_cavity = True; sh.show_backface_culling = False; sh.show_shadows = True
sc.render.resolution_x = 1100; sc.render.resolution_y = 620
sc.world = bpy.data.worlds.new('w'); sc.world.color = (0.55, 0.62, 0.7)
cam = bpy.data.objects.new('cam', bpy.data.cameras.new('cam')); sc.collection.objects.link(cam); sc.camera = cam; cam.data.lens = lens; cam.data.clip_end = 5000
# game (x, y, z) -> blender after import forward -Z up Y: (x, -z?..) use the same mapping as render4: game nose -Z in OBJ? mmod2obj writes game coords; import maps OBJ (x,y,z) -> blender (x, -z, y)
g2b = lambda v: Vector((v[0], -v[2], v[1]))
T = g2b(t); D = g2b(d).normalized()
cam.location = T + D * dist
cam.rotation_euler = (T - cam.location).to_track_quat('-Z', 'Y').to_euler()
sc.render.filepath = outp; bpy.ops.render.render(write_still=True)
