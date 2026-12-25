"""render.py - pictures of a folder of scene.py.   blender -b -P render.py -- DIR OUTPREFIX [--views sides|close|all] [--look game|back|clay] [--size 1600x700] [--spp 24] [--gpu] [--box NAME:x,y,z,r,az,el ...]
look game: textures, back faces are not drawn (as the game); back: back faces red, the rest grey; clay: grey.  Axes: Blender x = game x (starboard), y = game z (bow), z = up."""
import json, math, os, sys
import bpy, numpy as np
A = sys.argv[sys.argv.index('--') + 1:]; D, OUT = A[0], A[1]
opt = lambda k, d: A[A.index(k) + 1] if k in A else d
VIEWS, LOOK = opt('--views', 'sides'), opt('--look', 'game'); SIZE = tuple(int(v) for v in opt('--size', '1600x700').split('x')); SPP = int(opt('--spp', '24'))
bpy.ops.wm.read_factory_settings(use_empty=True); S = bpy.context.scene
S.render.engine = 'CYCLES'; S.cycles.samples = SPP; S.cycles.use_denoising = True; S.cycles.max_bounces = 3; S.cycles.transparent_max_bounces = 24; S.render.threads_mode = 'FIXED'; S.render.threads = int(opt('--threads', '8'))
if '--gpu' in A:
    p = bpy.context.preferences.addons['cycles'].preferences; p.compute_device_type = 'OPTIX'; p.get_devices()
    for d in p.devices: d.use = d.type == 'OPTIX'
    S.cycles.device = 'GPU'
S.render.resolution_x, S.render.resolution_y = SIZE; S.view_settings.view_transform = 'Standard'; S.render.image_settings.file_format = 'JPEG'; S.render.image_settings.quality = 90
imgs = {}


def img(n, srgb):
    k = (n, srgb)
    if k not in imgs:
        i = bpy.data.images.load(os.path.join(D, n), check_existing=False); i.colorspace_settings.name = 'sRGB' if srgb else 'Non-Color'; i.alpha_mode = 'CHANNEL_PACKED'; imgs[k] = i
    return imgs[k]


mats = {}


def material(part):
    key = (part['shader'], tuple(part['names']))
    if key in mats: return mats[key]
    m = bpy.data.materials.new('m%d' % len(mats)); m.use_nodes = True; t = m.node_tree; N, K = t.nodes, t.links; N.clear(); out = N.new('ShaderNodeOutputMaterial'); b = N.new('ShaderNodeBsdfPrincipled')
    b.inputs['Roughness'].default_value = 0.55; b.inputs['Specular IOR Level'].default_value = 0.25; surf = b.outputs[0]; geo = N.new('ShaderNodeNewGeometry')
    tex = (part['tex'] + [None] * 5)[:5]; alpha = None; ship = part['shader'].lower().startswith(('ship', 'gun')) and 'alpha' not in part['shader'].lower()

    def sample(n, uv, srgb):
        x = N.new('ShaderNodeTexImage'); x.image = img(n, srgb); u = N.new('ShaderNodeUVMap'); u.uv_map = uv; K.new(u.outputs[0], x.inputs[0]); return x
    if LOOK == 'game':
        col = None
        if tex[0]:
            a = sample(tex[0], 'U0', True); col = a.outputs[0]
            if any(k in part['shader'].lower() for k in ('alpha', 'rope')): alpha = a.outputs[1]
        if ship and tex[1] and col is not None and 'blank' not in tex[1]:
            c = sample(tex[1], 'U1', False); mx = N.new('ShaderNodeMix'); mx.data_type = 'RGBA'; mx.blend_type = 'SOFT_LIGHT'; mx.inputs[0].default_value = 1.0
            K.new(col, mx.inputs[6]); K.new(c.outputs[0], mx.inputs[7]); col = mx.outputs[2]
        if ship and tex[2] and col is not None and 'blank' not in tex[2]:
            c = sample(tex[2], 'U1', False); pw = N.new('ShaderNodeMath'); pw.operation = 'POWER'; dv = N.new('ShaderNodeMath'); dv.operation = 'DIVIDE'; dv.inputs[1].default_value = 129 / 255; pw.inputs[1].default_value = 2.2; K.new(c.outputs[0], dv.inputs[0]); K.new(dv.outputs[0], pw.inputs[0])   # 129 (Blank.dds) = the stock level
            mx = N.new('ShaderNodeVectorMath'); mx.operation = 'SCALE'; K.new(col, mx.inputs[0]); K.new(pw.outputs[0], mx.inputs['Scale']); col = mx.outputs[0]
        if col is not None: K.new(col, b.inputs['Base Color'])
        if ship and tex[4]:
            c = sample(tex[4], 'U0', False); sep = N.new('ShaderNodeSeparateColor'); com = N.new('ShaderNodeCombineColor'); inv = N.new('ShaderNodeMath'); inv.operation = 'SUBTRACT'; inv.inputs[0].default_value = 1.0
            K.new(c.outputs[0], sep.inputs[0]); K.new(sep.outputs[0], com.inputs[0]); K.new(sep.outputs[1], inv.inputs[1]); K.new(inv.outputs[0], com.inputs[1]); K.new(sep.outputs[2], com.inputs[2])
            nm = N.new('ShaderNodeNormalMap'); nm.uv_map = 'U0'; K.new(com.outputs[0], nm.inputs['Color']); K.new(nm.outputs[0], b.inputs['Normal'])
        tr = N.new('ShaderNodeBsdfTransparent'); mix = N.new('ShaderNodeMixShader'); K.new(geo.outputs['Backfacing'], mix.inputs[0]); K.new(surf, mix.inputs[1]); K.new(tr.outputs[0], mix.inputs[2]); surf = mix.outputs[0]
        if alpha is not None:
            m2 = N.new('ShaderNodeMixShader'); t2 = N.new('ShaderNodeBsdfTransparent'); K.new(alpha, m2.inputs[0]); K.new(t2.outputs[0], m2.inputs[1]); K.new(surf, m2.inputs[2]); surf = m2.outputs[0]
    else:
        b.inputs['Base Color'].default_value = (0.42, 0.42, 0.42, 1) if part['group'] == 'hull' else (0.25, 0.32, 0.45, 1)
        if LOOK == 'back':
            r = N.new('ShaderNodeEmission'); r.inputs[0].default_value = (1, 0.02, 0.02, 1); mix = N.new('ShaderNodeMixShader'); K.new(geo.outputs['Backfacing'], mix.inputs[0]); K.new(surf, mix.inputs[1]); K.new(r.outputs[0], mix.inputs[2]); surf = mix.outputs[0]
    K.new(surf, out.inputs[0]); mats[key] = m; return m


Z = np.load(os.path.join(D, 'mesh.npz')); J = json.load(open(os.path.join(D, 'parts.json'))); lo = np.full(3, 1e9); hi = -lo; hull = []
for i, part in enumerate(J['parts']):
    P = Z['P%d' % i][:, [0, 2, 1]].astype('f8'); T = Z['T%d' % i][:, [0, 2, 1]]; Nn = Z['N%d' % i][:, [0, 2, 1]]
    me = bpy.data.meshes.new('p%d' % i); me.from_pydata(P.tolist(), [], T.tolist()); f = T.ravel()
    for nm, k in (('U0', 'A'), ('U1', 'B')):
        uv = Z['%s%d' % (k, i)][f].copy(); uv[:, 1] = 1 - uv[:, 1]; me.uv_layers.new(name=nm).data.foreach_set('uv', uv.astype('f4').ravel())
    me.polygons.foreach_set('use_smooth', np.ones(len(T), bool)); nr = Nn[f]
    if len(me.loops) == len(nr): me.normals_split_custom_set(nr.tolist())
    me.materials.append(material(part)); o = bpy.data.objects.new('p%d' % i, me); S.collection.objects.link(o)
    if part['group'] == 'hull': lo = np.minimum(lo, P.min(0)); hi = np.maximum(hi, P.max(0))
print('box', lo.round(2), hi.round(2))
w = bpy.data.worlds.new('w'); S.world = w; w.use_nodes = True; bg = w.node_tree.nodes['Background']; bg.inputs[0].default_value = (0.50, 0.60, 0.72, 1); bg.inputs[1].default_value = 0.75
s = bpy.data.lights.new('s', 'SUN'); s.energy = 3.2; s.angle = 0.01; so = bpy.data.objects.new('s', s); so.rotation_euler = (math.radians(50), 0, math.radians(float(opt('--sun', '125')))); S.collection.objects.link(so)
if '--sea' in A:
    me = bpy.data.meshes.new('sea'); me.from_pydata([(-900, -900, 0), (900, -900, 0), (900, 900, 0), (-900, 900, 0)], [], [(0, 1, 2, 3)]); o = bpy.data.objects.new('sea', me); S.collection.objects.link(o)
    m = bpy.data.materials.new('sea'); m.use_nodes = True; q = m.node_tree.nodes['Principled BSDF']; q.inputs['Base Color'].default_value = (0.02, 0.05, 0.08, 1); q.inputs['Roughness'].default_value = 0.25; me.materials.append(m)
cam = bpy.data.cameras.new('c'); co = bpy.data.objects.new('c', cam); S.collection.objects.link(co); S.camera = co; cam.clip_end = 5000
from mathutils import Vector


def shot(name, target, dist, az, el, lens=85):
    """az 0 = seen from the bow, 90 = from starboard, 180 = from the stern"""
    a, e = math.radians(az), math.radians(el); d = Vector((math.sin(a) * math.cos(e), math.cos(a) * math.cos(e), math.sin(e))); co.location = Vector(target) + d * dist
    co.rotation_euler = (-d).to_track_quat('-Z', 'Y').to_euler(); cam.lens = lens; S.render.filepath = '%s_%s.jpg' % (OUT, name); bpy.ops.render.render(write_still=True)


L = hi[1] - lo[1]; mid = [0, (lo[1] + hi[1]) / 2, max(2.0, 0.28 * hi[2])]
if VIEWS in ('sides', 'all'):
    for k, az in enumerate((0, 45, 90, 135, 180, 225, 270, 315)):
        sp = abs(math.sin(math.radians(az))); shot('s%d_%03d' % (k, az), mid, (0.62 + 1.78 * sp) * L * (1 if sp > 0.1 else 1.4), az, 14 if az % 90 else 6, 70)
for i, a in enumerate(A):
    if a == '--box': n, v = A[i + 1].split(':'); x, y, z, d, az, el = (float(q) for q in v.split(',')); shot(n, (x, z, y), d, az, el, 50)
