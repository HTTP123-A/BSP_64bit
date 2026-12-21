import ctypes as c
c.windll.kernel32.SetErrorMode(3)
import os, re, csv, struct
from pathlib import Path
root = Path(os.environ['BSP_GAME_EXE']).parent.parent
host = Path('src/x64/renderer/src/host_dx11/bsp_r4host.cpp').read_text(encoding='utf8')
names = set(re.findall(r'file == "(airfield[^"]+)"', host))
assert names == {f'airfield{mode}{kind}3.pso.hlsl' for mode in '07' for kind in 'FT'}
insert = re.search(r'source.insert\(at, "([^"]+)"', host)[1]
def patched(path):
    src = path.read_text()
    if path.name in names:
        assert src.count('OUT.oC0 = oC0;') == 1
        src = src.replace('OUT.oC0 = oC0;', insert + 'OUT.oC0 = oC0;')
    return src

c.windll.kernel32.SetPriorityClass(c.windll.kernel32.GetCurrentProcess(), 64)
P = c.c_void_p
U = c.c_uint
B = c.byref


def fn(p, i, *args, ret=None):
    t = c.cast(p, c.POINTER(c.POINTER(P))).contents
    return c.WINFUNCTYPE(ret, P, *args)(t[i])


def make(p, i, *args):
    out = P()
    hr = fn(p, i, *[U if isinstance(x, int) else P for x in args], P, ret=c.c_int)(p, *args, B(out))
    assert hr == 0, (i, hr)
    return out
d = P()
h = P()
assert c.windll.d3d11.D3D11CreateDevice(None, 5, None, 0, None, 0, 7, B(d), None, B(h)) == 0


def call(i, *args):
    fn(h, i, *[U if isinstance(x, int) else P for x in args])(h, *args)


def shader(v, src):
    blob = P()
    err = P()
    hr = c.windll.d3dcompiler_47.D3DCompile(src, len(src), None, None, None, b'main', b'vs_5_0' if v else b'ps_5_0', 0, 0, B(blob), B(err))
    assert not hr, hr
    return make(d, 12 if v else 15, P(fn(blob, 3, ret=P)(blob)), fn(blob, 4, ret=U)(blob), None)
vs = shader(True, b'float4 main(uint i:SV_VertexID):SV_Position{return float4(i==2?3:-1,i==1?3:-1,0,1);}')
call(11, vs, None, 0)
call(24, 4)
blend = make(d, 20, (U * 66)(0, 0, *[1, 5, 6, 1, 5, 6, 1, 15] * 8))
call(35, blend, None, 4294967295)
call(44, 1, (c.c_float * 6)(0, 0, 1, 1, 0, 1))
def tex(st):
    return make(d, 5, (U * 11)(1, 1, 1, 1, fmt, 1, 0, 3 if st else 0, 0 if st else 32, 131072 if st else 0, 0), None)

for fmt in [10, 28]:
    rt = tex(False)
    stage = tex(True)
    view = make(d, 9, rt, None)
    call(33, 1, B(view), None)
    path = root / 'shaders/shaders_sm5/airfield0F3.pso.hlsl'
    for alpha in ['fixed', 'fault', '12/15']:
        src = (path.read_text() if alpha == 'fault' else patched(path)).replace('PSOUT main', 'PSOUT shade').replace('C[77].xxxx', 'float4(1,1,1,1)')
        samples = ['float4(85,91,38,255)/255.0', 'float4(87,87,87,255)/255.0', 'float4(222,223,214,255)/255.0', 'float4(1,1,1,1)']
        if '/' in alpha:
            samples[0] = samples[0].replace('38,255', '38,' + str(int(alpha[:2]) * 17))
        for k, s in enumerate(samples):
            src = re.sub('T%d\\.Sample[^;]+' % k, s, src)
        src += 'float4 main():SV_Target{DX9V i=(DX9V)0;i.t1.zw=.7;i.t2=float4(.7,.3,.3,.3);i.t4.z=1;float4 r=shade(i).oC0;'
        ps = shader(False, (src + 'return r;}').encode())
        call(9, ps, None, 0)
        call(50, view, (c.c_float * 4)(0.2, 0.2, 0.2, 1))
        call(13, 3, 0)
        call(47, stage, rt)
        data = (P * 3)()
        assert fn(h, 14, P, U, U, U, P, ret=c.c_int)(h, stage, 0, 1, 0, data) == 0
        pixel = struct.unpack('4e' if fmt == 10 else '4B', c.string_at(data[0], 8 if fmt == 10 else 4))
        call(15, stage, 0)
        print(fmt, alpha, pixel)
        if fmt == 10:
            expected = (0.007407, 0.008692, 0.0011625) if alpha != '12/15' else (0.01511, 0.01634, 0.00911)
            correct = all((abs(a - b) < 4e-05 for a, b in zip(pixel, expected)))
            assert correct == (alpha != 'fault')
            if alpha == 'fault':
                assert max(pixel[:3]) < 0
        elif alpha != '12/15':
            assert pixel == (2, 2, 0, 255)

# Probe full texture coverage, unit constants and unit interpolants.
def probe(src):
    src = src.replace('PSOUT main', 'PSOUT shade')
    src = re.sub(r'T\d+\.Sample[^;]+', 'float4(1,1,1,1)', src)
    src = re.sub(r'\bC\[\d+\]', 'float4(1,1,1,1)', src.replace('float4 C[256];',''))
    src += 'float4 main():SV_Target { DX9V i=(DX9V)1; return shade(i).oC0; }'
    ps = shader(False, src.encode())
    call(9, ps, None, 0)
    call(50, view, (c.c_float*4)(0,0,0,0))
    call(13, 3, 0)
    call(47, stage, rt)
    data = (P*3)()
    assert fn(h,14,P,U,U,U,P,ret=c.c_int)(h,stage,0,1,0,data)==0
    pixel = struct.unpack('4e', c.string_at(data[0],8))
    call(15,stage,0)
    fn(ps,2,ret=U)(ps)
    return pixel

def states(path):
    if not path: return {}
    src = re.sub(r'--[^\n]*', '', path.read_text(errors='replace'))
    return dict(re.findall(r'\["(ALPHABLEND|SRCBLEND|DESTBLEND)"\]\s*=\s*(\w+)', src))

fmt = 10
rt, stage = tex(False), tex(True)
view = make(d,9,rt,None)
call(33,1,B(view),None)
call(35,None,None,0xffffffff)
files = {p.name.lower():p for p in (root/'shaderfx').rglob('*.shfx')}
db = root/'shaders'
rows = {r['name']:r for r in csv.DictReader((db/'shfx_report.csv').open())}
for binary in sorted((db/'shaders_bin/bin').glob('*.pso')):
    # Verify that the enumerated file really is a compiled pixel shader.
    code = binary.read_bytes()
    assert code[2:4] == b'\xff\xff' and code[-4:] == b'\xff\xff\0\0', binary
    path = db/'shaders_sm5'/(binary.name+'.hlsl')
    row = rows[binary.name]
    state = states(files.get(row['base'].lower()))
    state.update(states(files.get(row['effect'].lower())))
    factors = [state.get(k,'?') for k in ('ALPHABLEND','SRCBLEND','DESTBLEND')]
    assert binary.name in path.read_text().splitlines()[0]
    old = probe(path.read_text())
    new = probe(patched(path))
    assert binary.name.startswith('airfield') or struct.pack('4e',*old)==struct.pack('4e',*new)
    if path.name in names:
        assert old[3] > 1 and new[3] == 1 and old[:3] == new[:3]
    risk = old[3]>1 and factors[0]!='0' and any('SRCALPHA' in f for f in factors[1:])
    print(binary.name, *factors, old, new, 'OVER' if risk else '')


# One flat IJN17 footprint. No bloom, flat sunlit ground, centred film.
def draw_pixel(ps, target_format):
    global fmt
    fmt = target_format
    target, readback = tex(False), tex(True)
    output = make(d, 9, target, None)
    call(33, 1, B(output), None)
    call(9, ps, None, 0)
    call(13, 3, 0)
    call(47, readback, target)
    data = (P * 3)()
    assert fn(h, 14, P, U, U, U, P, ret=c.c_int)(h, readback, 0, 1, 0, data) == 0
    result = struct.unpack('4e' if fmt == 10 else '4B', c.string_at(data[0], 8 if fmt == 10 else 4))
    call(15, readback, 0)
    call(33, 0, None, None)
    for obj in (output, target, readback):
        fn(obj, 2, ret=U)(obj)
    return result


def bind_texture(slot, pixels, volume=False):
    buf = c.create_string_buffer(pixels)
    initial = c.create_string_buffer(struct.pack('@PII', c.addressof(buf), 64 if volume else 8, 1024 if volume else 8))
    if volume:
        assert len(pixels) == 16**3 * 4
        texture = make(d, 6, (U * 9)(16, 16, 16, 1, 87, 0, 8, 0, 0), initial)
    else:
        texture = make(d, 5, (U * 11)(1, 1, 1, 1, 10, 1, 0, 0, 8, 0, 0), initial)
    srv = make(d, 7, texture, None)
    call(8, slot, 1, B(srv))
    for obj in (srv, texture):
        fn(obj, 2, ret=U)(obj)


def material(base, detail, fault=False):
    src = patched(db/'shaders_sm5/bterrain2b0T3.pso.hlsl')
    if fault:
        src = src.replace('oC0.xyz = (r1.xyzw).xyz;', 'oC0.xyz = saturate(r1.xyz);')
    samples = {1: base, 8: detail}

    def sample(match):
        rgb = samples.get(int(match[1]), (255, 255, 255))
        return '(float4(%d,%d,%d,255)/255.0)' % rgb

    src = re.sub(r'T(\d+)\.Sample[^;]+', sample, src.replace('PSOUT main', 'PSOUT shade'))
    src += """float4 main():SV_Target {
        DX9V i=(DX9V)0;
        i.t3.z=1; i.t4.w=.6392; i.t5.xy=float2(.6824,.7137); i.t7.xy=1;
        return shade(i).oC0;
    }"""
    return draw_pixel(shader(False, src.encode()), 10)


def grade(rgb, film):
    effect = 'passtrough_oldfilm' if film else 'passtrough'
    table = 'postprocess/volume_technicolor_002' if film else 'volume_ijn_01'
    bind_texture(2, (root/'textures/effects'/(table+'.dds')).read_bytes()[128:], True)
    bind_texture(0, struct.pack('4e', *rgb, 1))
    src = (db/'shaders_sm5'/(effect+'0T3.pso.hlsl')).read_text().replace('PSOUT main', 'PSOUT shade')
    src += 'float4 main():SV_Target { DX9V i=(DX9V)0; i.t0.xy=.5; return shade(i).oC0; }'
    return draw_pixel(shader(False, src.encode()), 28)[:3]


sampler = make(d, 23, (U * 13)(21, 3, 3, 3, 0, 1, 1, 0, 0, 0, 0, 0, 0))
for slot in range(4):
    call(10, slot, 1, B(sampler))
constants = (c.c_float * 1024)()
constants[75*4] = constants[86*4] = constants[87*4] = 1
constants[80*4:80*4+2] = (2, 10)
constants[77*4] = .5
constants[44*4:44*4+3] = (5, 4.804, 4.3725)
constants[52*4+1] = .57357644
cb = make(d, 3, (U * 6)(4096, 0, 4, 0, 0, 0), (P * 2)(c.addressof(constants), 0))
call(16, 0, 1, B(cb))
hdr = (db/'shader_overlays/v3_agx/hdrfinalpass0T3.pso.cso').read_bytes()
agx = make(d, 15, c.create_string_buffer(hdr), len(hdr), None)
call(11, shader(True, b"""float4 main(uint i:SV_VertexID,out float4 uv:TEXCOORD0):SV_Position {
    uv=.5; return float4(i==2?3:-1,i==1?3:-1,0,1);
}"""), None, 0)
bind_texture(1, bytes(8))
bind_texture(3, bytes(8))
original = shader(False, (db/'shaders_sm5/hdrfinalpass0T3.pso.hlsl').read_bytes())
# Airfield1, grass on the same subset, and an HDR highlight.
for base, detail in [((142, 125, 101), (214, 210, 202)), ((46, 54, 22), (213, 212, 205)),
                     ((0, 4, 0), (202, 201, 194)),
                     ((255, 255, 255), (255, 255, 255))]:
    rgba = material(base, detail)
    light = [a + .57357644*b for a, b in zip((.6392, .6824, .7137), (5, 4.804, 4.3725))]
    expected = [l*1.2*(x*y/255**2)**2.2 for x, y, l in zip(base, detail, light)]
    assert rgba[3] == 0 and all(abs(x-y) <= .001*y for x, y in zip(rgba, expected)), (rgba, expected)
    if base[0] == 255:
        clipped = material(base, detail, True)
        assert min(rgba[:3]) > 1 and clipped == (1, 1, 1, 0)
        print('planted HDR clip', clipped)
    for label, ps in [('game', original), ('agx', agx)]:
        bind_texture(0, struct.pack('4e', *rgba))
        bind_texture(2, struct.pack('4e', .1, 0, 0, 0))
        # RenderScene requests an sRGB write for HDR final.
        encoded = draw_pixel(ps, 29)
        display = [v/255 for v in encoded[:3]]
        pair = grade(display, False), grade(display, True)
        print('sRGB', label, base, encoded, pair)
        if base[0] == 46:
            assert pair == (((82, 80, 39), (98, 111, 84)) if label == 'agx' else
                            ((71, 68, 34), (85, 95, 72)))
        if base[0] == 0:
            assert pair == ((0, 0, 0), (15, 14, 13))
        bind_texture(0, struct.pack('4e', *rgba))
        bind_texture(2, struct.pack('4e', .1, 0, 0, 0))
        ldr = draw_pixel(ps, 28)
        rgb = [v/255 for v in ldr[:3]]
        normal, film = grade(rgb, False), grade(rgb, True)
        print('ground', label, base, rgba, ldr, normal, film)
        if base[0] == 0:
            assert max(normal) <= 2 and film == (15, 14, 13)
        if base[0] == 142 and label == 'agx':
            assert ldr == (138, 116, 82, 0) and normal == (141, 122, 94) and film == (163, 139, 117)
        if base[0] == 46:
            assert (normal, film) == (((18, 19, 6), (31, 38, 30)) if label == 'agx' else
                                      ((12, 12, 4), (26, 29, 24)))
for rgb, normal, film in [
    ((0, 0, 0), (0, 0, 0), (15, 14, 13)),
    ((-.2, -.2, -.2), (0, 0, 0), (15, 14, 13)),
    ((0, 8.5/16, 0), (51, 103, 37), (70, 142, 131)),
    ((0, 8.5/16, 4.5/16), (51, 103, 62), (67, 140, 132)),
    ((8.5/16, 0, 7.5/16), (117, 48, 85), (137, 59, 84)),
]:
    assert grade(rgb, False) == normal and grade(rgb, True) == film
    print('lookup', rgb, normal, film)
