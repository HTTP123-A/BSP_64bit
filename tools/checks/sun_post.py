"""sun_post.py - the sun pass (glare and rays) draws, and only when the sun is in view; every pass drawn with the shared vertex shader reads what that writes.

Why (24.12): the pixel shaders of the sun pass took only "float2 uv : TEXCOORD0". The shared vertex shader (kBlit "vs", drawn by fsQuad) writes SV_Position to
register 0 and TEXCOORD0 to register 1; D3D11 links by register, so the shaders read pixel positions as uv and the pass added nothing, for weeks, on both
platforms, without an error (only the debug layer says so). This check then only compiled the two shaders.
1 signature  every pixel shader the host draws with kBlit's vertex shader (found in the source: fsQuad, ffxPass, blitVS; a new one the check cannot follow fails):
             semantic, index, register, components and type of each input are what the vertex shader writes, read from the compiled code (DXBC ISGN / OSGN).
             The host's other pairs (flags, 2D layer, birds, motion vectors, ray tracing, overlay) and its pixel shaders behind the game's vertex shaders too.
2 picture    the three draws of sunpost::draw on WARP, with the host's own texts: a small sun in a dark sky must give a glow round the sun
3 gate       no draw when the sun is off screen, under the horizon or weak
4 scale      the pass takes its size in D3D11 pixels (g_vsx, g_vsy). Until 25.12 it took the game's: under FSR 2, DLSS or scale= the light was drawn 1.5 x too
             large and stood far right of the sun, cut off at the picture's edge (in flight: sun_judge.py on a job with upscaler=fsr2)
5 cloud      behind thick cloud (skies 2, 3 of sky_patch.h) no glare and no glitter on the sea, light cloud weakens both, a clear sky changes nothing: the host gives
             sky::sunSeen() to the glare and to the sea shader, and every highlight of the sea shader is multiplied by it, after its cap (the sea has three: the GGX
             sun, the soft glint path of look High, which does not read v5Sun.w, and the sparkle in the wake). In flight: tools/visuals/cloud_judge.py
Plants, every run: the old signature (must fail 1 and 2), the game's size, six holes in the cloud rule, a shader the check does not know, three holes in the gate. Windows, no build, no game, 2 s."""
import re, struct, sys
from pathlib import Path

REPO = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(REPO / 'tools/shader_cache'))
from hlsl import O3, STRICT, compile_hlsl, linkage
HOST = REPO / 'src/x64/renderer/src/host_dx11'
SOURCES = {p.name: p.read_text(encoding='utf8') for p in sorted(HOST.iterdir()) if p.suffix in ('.cpp', '.inl')}
FLAGS = {'0': 0, 'D3DCOMPILE_OPTIMIZATION_LEVEL3': O3, 'D3DCOMPILE_ENABLE_STRICTNESS': STRICT}
OLD = ('float4 sv : SV_Position, float2 uv : TEXCOORD0', 'float2 uv : TEXCOORD0')   # the fault of 24.12


def text(source, name):
    """the HLSL text of a C++ string constant (raw, or quoted lines)"""
    m = re.search(r'\b%s(?:\[\])?\s*=\s*' % name, source); at = m.end(); raw = re.match(r'R"(\w*)\(', source[at:])
    if raw:
        return source[at + raw.end():source.index(')%s"' % raw[1], at)].encode()
    return ''.join(x[1:-1] for x in re.findall(r'"(?:\\.|[^"\\])*"', re.sub(r'(?m)//.*$', '', source[at:source.index(';\n', at)]))).encode().decode('unicode_escape').encode()


def built_in(name):
    """the bytes of a compiled shader kept in the tree as a C array (fxc /Fh)"""
    for h in [*sorted(HOST.rglob('*.h')), HOST.parent / 'shared/perf_overlay_sh.h']:
        t = h.read_text(encoding='utf8', errors='replace'); m = re.search(r'\bBYTE %s\[\]\s*=\s*\{([^}]*)\}' % name, t)
        if m:
            return bytes(int(x, 0) for x in m[1].replace('\n', ' ').split(',') if x.strip())
    return None


def passes(sources):
    """{pass: compiled pixel shader, or why there is none} of everything drawn with blitVS"""
    out = {}; code = {f: re.sub(r'(?m)//.*$', '', t) for f, t in sources.items()}
    for f, t in code.items():
        names = set(re.findall(r'(?:\bfsQuad|\bffxPass)\((\w+)\.Get\(\)', t))
        odd = [m[1] for m in re.finditer(r'\b(?:fsQuad|ffxPass)\(([^,)]*)', t) if not re.fullmatch(r'\w+\.Get\(|ID3D11PixelShader\* ps|ps', m[1])]
        for m in re.finditer(r'VSSetShader\(blitVS\.Get\(\)[^\n]*(?:\n[^\n]*)?PSSetShader\(([^,]+),', t):
            if m[1] != 'ps':
                names.add(m[1].replace('.Get()', ''))
        if len(re.findall(r'VSSetShader\(blitVS', t)) != len(re.findall(r'VSSetShader\(blitVS\.Get\(\)[^\n]*(?:\n[^\n]*)?PSSetShader\(', t)):
            odd.append('a draw with blitVS')
        out.update({f + ' ' + x: 'the check cannot follow this draw' for x in odd})
        for n in sorted(names):
            t = next((c for c in (t, *code.values()) if re.search(r'&%s\)|"\w+", %s\)' % (n, n), c)), t)   # made here, else in another file
            ready = re.search(r'CreatePixelShader\((g_\w+), sizeof \1, nullptr, &%s\)' % n, t)
            made = re.search(r'bspCompile\((\w+)\.data\(\), [^\n]*?nullptr, "(\w+)", "ps_5_0", ([^,]+), [^\n]*?&%s\)' % n, t)
            sun = re.search(r'compile\("(\w+)", %s\)' % n, t)
            if ready:
                out[n if n != 'g_ps' else ready[1]] = built_in(ready[1]) or 'no array %s in the tree' % ready[1]
            elif made:
                var = re.findall(r'std::string %s = (k\w+);' % made[1], t[:made.start()])[-1]
                out[n] = compile_hlsl(text(t, var), made[2], 'ps_5_0', sum(FLAGS[x.strip()] for x in made[3].split('|')))
            elif sun:
                out[n] = compile_hlsl(text(t.split('namespace sunpost {')[1], 'source'), sun[1], 'ps_5_0', O3)
            else:
                out[n] = 'the check does not know how it is made'
    return out


def blit_vs(sources):
    return compile_hlsl(text(sources['bsp_r4host.cpp'], 'kBlit'), 'vs', 'vs_5_0', 0)


def signatures(sources):
    vs = blit_vs(sources); p = passes(sources)
    return len(p), ['%s: %s' % (n, b) for n, x in sorted(p.items()) for b in ([x] if isinstance(x, str) else linkage(vs, x))]


def other_pairs():
    """the host's own vertex + pixel shaders, and its pixel shaders behind a vertex shader of the game (all have one output struct, DX9VO)"""
    c = compile_hlsl; read = lambda p: (HOST / p).read_bytes(); bad = []; n = 0
    flags = text((HOST / 'flag_wave.h').read_text(encoding='utf8'), 'kHlsl'); ui = text(SOURCES['ui_layer.inl'], 'kHlsl')
    birds, tmp, post = read('island/birds.hlsl'), read('temporal/temporal.hlsl'), text(SOURCES['bsp_r4host_post.inl'], 'kSrc')
    game = c((REPO / 'src/x64/renderer/shaders/island_life/bush0F3.vso.hlsl').read_bytes(), 'main', 'vs_5_0', O3 | STRICT)
    full, obj = c(tmp, 'VS_Full', 'vs_5_0', O3), c(tmp, 'VS_ObjVel', 'vs_5_0', O3)
    pairs = [('flags', c(flags, 'vs', 'vs_5_0', O3), c(flags, 'ps', 'ps_5_0', O3)), ('ui_layer', c(ui, 'vs', 'vs_5_0', 0), c(ui, 'ps', 'ps_5_0', 0)),
             ('birds', c(birds, 'VS_Birds', 'vs_5_0', O3), c(birds, 'PS_Birds', 'ps_5_0', O3)), ('PS_ObjVel', obj, c(tmp, 'PS_ObjVel', 'ps_5_0', O3)),
             ('overlay', built_in('g_perfovVS'), built_in('g_perfovPS')), ('PS_SeaMask', game, c(tmp, 'PS_SeaMask', 'ps_5_0', O3)),
             *[(e, game, c(read('hull_decal_ps.hlsl'), e, 'ps_5_0', O3)) for e in ('PS_HullDecal', 'PS_HullDecalParts')]]
    pairs += [(e, full, c(tmp, e, 'ps_5_0', O3)) for e in ('PS_CameraMV', 'PS_Reactive', 'PS_TAA')]
    pairs += [('rtc_' + e, built_in('rtc_VSFull'), built_in('rtc_' + e)) for e in ('PSMin', 'PSReplace', 'PSMinDn', 'PSReplaceDn', 'PSMinTa', 'PSReplaceTa')]
    pairs += [('r7post ' + k, game, c(post, 'main', 'ps_5_0', O3 | STRICT, [(k, '1'), ('P_NONE', '1')])) for k in re.findall(r'"(P_\w+)"', re.search(r'kKindDef\[K_COUNT\] = \{([^}]*)\}', SOURCES['bsp_r4host_post.inl'])[1])]
    for name, vs, ps in pairs:
        n += 1; bad += ['%s: %s' % (name, b) for b in linkage(vs, ps)]
    return n, bad


# ---- the picture: sunpost::draw on WARP
W, H, SUN, RADIUS = 320, 180, (0.35, 0.4), 0.035    # sun: u, v; radius in picture heights
RGBA32F, RGBA8, R8, LIST = 2, 28, 61, 4


def picture(sources):
    """RGBA8 rows of the target (black before) after the three draws of sunpost::draw, fade 1, glare and rays 100 %"""
    import ctypes as ct
    from hlsl import call
    P, U = ct.c_void_p, ct.c_uint; dev, ctx = P(), P()
    if ct.windll.d3d11.D3D11CreateDevice(None, 5, None, 0, None, 0, 7, ct.byref(dev), None, ct.byref(ctx)):   # 5 = WARP
        raise SystemExit('sun_post: no WARP device')

    def make(slot, *a):
        o = P(); hr = call(dev, slot, *[U if isinstance(x, int) else P for x in a], P)(*a, ct.byref(o))
        if hr:
            raise SystemExit('sun_post: D3D11 device call %d gives %08x' % (slot, hr & 0xFFFFFFFF))
        return o

    def do(slot, *a):
        call(ctx, slot, *[U if isinstance(x, int) else P for x in a], ret=None)(*a)

    def texture(w, h, fmt, data=None, pitch=0, staging=False):
        keep = ct.create_string_buffer(data, len(data)) if data else None
        first = ct.create_string_buffer(struct.pack('@PII', ct.addressof(keep), pitch, 0)) if data else None
        t = make(5, (U * 11)(w, h, 1, 1, fmt, 1, 0, 3 if staging else 0, 0 if staging else 40, 0x20000 if staging else 0, 0), first)
        return t if staging else (t, make(7, t, None), make(9, t, None))   # resource view, target view
    shader = lambda slot, code: make(slot, ct.create_string_buffer(code, len(code)), P(len(code)), None)
    vs = shader(12, blit_vs(sources)); ps = {k: shader(15, v) for k, v in passes(sources).items() if k in ('maskPS', 'shaftsPS', 'blitPS')}
    cb = make(3, (U * 6)(48, 0, 4, 0, 0, 0), None)
    linear = make(23, (U * 13)(0x15, 3, 3, 3, 0, 1, 1, 0, 0, 0, 0, 0, struct.unpack('I', struct.pack('f', 3.4e38))[0]))
    solid = make(22, (U * 10)(3, 1, 0, 0, 0, 0, 1, 0, 0, 0)); add = make(20, (U * 66)(0, 0, *[1, 2, 2, 1, 1, 2, 1, 7] * 8))
    sky = b''.join(struct.pack('4f', *[1.0 if ((x + .5) / H - SUN[0] * W / H) ** 2 + ((y + .5) / H - SUN[1]) ** 2 < RADIUS ** 2 else 0.1] * 3, 1) for y in range(H) for x in range(W))
    w4, h4 = (W + 3) // 4, (H + 3) // 4
    scene, mask, light, dst = texture(W, H, RGBA32F, sky, W * 16), texture(w4, h4, R8), texture(w4, h4, RGBA8), texture(W, H, RGBA8, bytes(4 * W * H), 4 * W)

    def quad(name, src, to, port, uv, color, z, blend=None):   # fsQuad
        do(33, 1, ct.byref(to[2]), None); do(44, 1, (ct.c_float * 6)(*port, 0, 1)); do(35, blend, None, 0xFFFFFFFF)
        do(48, cb, 0, None, (ct.c_float * 12)(*uv, *color, z, 0, 0, 0), 0, 0); do(17, None); do(24, LIST); do(43, solid)
        do(11, vs, None, 0); do(9, ps[name], None, 0); do(7, 0, 1, ct.byref(cb)); do(16, 0, 1, ct.byref(cb)); do(8, 0, 1, ct.byref(src[1])); do(10, 0, 1, ct.byref(linear))
        do(13, 3, 0); do(8, 0, 1, (P * 1)())
    u, v = SUN; whole = (0, 0, 1, 1)
    quad('maskPS', scene, mask, (0, 0, w4, h4), whole, (0, 0, 0, 0), 0)
    quad('shaftsPS', mask, light, (0, 0, w4, h4), whole, (u, v, W / H, 100 * 0.0016), 100 * 0.00055)
    left, right = int(max(0, u * W - H / 2)), int(min(W, u * W + H / 2))
    quad('blitPS', light, dst, (left, 0, right - left, H), (left / W, 0, (right - left) / W, 1), (0, 0, 0, 0), 0, add)
    back = texture(W, H, RGBA8, staging=True); do(47, back, dst[0]); got = (P * 3)()
    if call(ctx, 14, P, U, U, U, P)(back, 0, 1, 0, got):
        raise SystemExit('sun_post: Map failed')
    pitch = struct.unpack('I', bytes(got)[8:12])[0]; all_ = ct.string_at(got[0], pitch * H); do(15, back, 0)
    return [all_[y * pitch:y * pitch + 4 * W] for y in range(H)]


def judge(rows):
    """a warm glow round the sun: brightest there, falling with the distance, the same on both sides, nothing past half a height"""
    cx, cy = SUN[0] * W, SUN[1] * H; red = lambda dx, dy=0: rows[int(cy + dy * H)][4 * int(cx + dx * H)]; bad = []
    ring = [(red(d) + red(-d)) / 2 for d in (0, 0.08, 0.16, 0.3)]
    if ring[1] < 12:
        bad.append('no glow: %d of 255 beside the sun' % ring[1])
    if not ring[0] >= ring[1] > ring[2] > ring[3]:
        bad.append('the glow does not fall with the distance: %s' % ring)
    if any(abs(red(d) - red(-d)) > 3 for d in (0.08, 0.16)) or any(abs(red(0, d) - red(d)) > 6 for d in (0.08, 0.16)):
        bad.append('the glow is not round the sun')
    if any(red(d) for d in (0.55, 0.8, 1.0)):
        bad.append('light past half a picture height')
    px = rows[int(cy)][4 * int(cx + 0.08 * H):][:3]
    if not bad and not px[0] > px[1] > px[2]:
        bad.append('the light is not warm: %s' % list(px))
    return bad, ring


def gate(text_):
    """the early returns, the per-frame latch and both draw dispatchers"""
    post = SOURCES['bsp_r4host_post.inl'].split('namespace sunpost {')[1]
    capture = text_.split('static void capture(const float* m,')[1].split('namespace v5')[0]; pos = 0
    for token in ('fade = 0;', 'if (!m || !(light[1] > 0 && color[0] + color[1] + color[2] > 0.45f)) return;',
                  'if (!(w > 0 && fabsf(x) < w && fabsf(y) < w)) return;', 'frame = g_frame;', 'fade = std::min'):
        at = capture.find(token, pos)
        if at < 0:
            return False
        pos = at + len(token)
    latch = 'if (g_v.postSun && sunpost::frame == g_frame && sunpost::fade > 0 && (g_v.sunGlare || g_v.sunRays) && ps.name.rfind("hdrfinalpass", 0) == 0) sunpost::pending = true;'
    return (latch in ' '.join(text_.split()) and text_.count('sunpost::pending = true') == 1
            and text_.count('if (sunpost::pending) sunpost::draw();') == text_.count('sunpost::draw();') == 2
            and 'pending = false;' in post and 'ready((w+3)/4, (h+3)/4)' in post and post.count('fsQuad(') == 3 and 'i < 32' in post)


def scaled(source, space='sunpost'):
    draw = source[source.index('static void draw()', source.index('namespace ' + space)):]; draw = draw[:draw.index('\n}')]
    left = re.findall(r'g_tm\.[wh]\b(?! \* g_vs[xy])', draw)
    return ['%s without the render scale in %s::draw' % (x, space) for x in left] or ([] if re.search(r'g_tm\.w \* g_vsx.*g_tm\.h \* g_vsy', draw) else ['no g_tm.w * g_vsx in %s::draw' % space])


def cloud(host, sky, patch, sea):
    """the sun behind cloud: from the step of the sky to the glare and to every highlight of the sea"""
    code = lambda s: ' '.join(re.sub(r'//[^\n]*', '', s).split()); host, sky, patch, sea = map(code, (host, sky, patch, sea)); bad = []
    share = re.search(r'float sunShare\(int step\) \{ return step == 1 \? ([\d.]+)f : step == 2 \? ([\d.]+)f : step == 3 \? ([\d.]+)f : 1\.f; \}', patch)
    if not share or not 0 < float(share[1]) < 1 or 'float sunDisc(int step) { return step >= 2 ? 0.f : sunShare(step); }' not in patch:
        bad.append('sky_patch.h: the disc is not 1 clear, a part behind light cloud, 0 behind thick cloud')
    if 'float sunSeen() { return sunDisc(g_step); }' not in sky or 'c.cloud[0] = sky::sunSeen();' not in host:
        bad.append('the sea draw does not ask the sky')
    if 'sunpost::capture(oceanViewProj(), c.sun, c.sunCol, c.sun[3]); sunpost::fade *= c.cloud[0];' not in host:
        bad.append('the glare does not fade behind cloud')
    if not re.search(r'cloud\[4\]; \}; static_assert\(sizeof\(Cb\) == 240', host) or not re.search(r'float4 v5Cloud; \};', sea):
        bad.append('v5Cloud is not the last constant of cbV5 on both sides')
    main_ = sea[sea.index('PS_OceanV5('):]; cut = main_.find('specC *= v5Cloud.x;')
    if cut < 0 or max(m.start() for m in re.finditer(r'specC \+?= ', main_)) > cut or main_.find('+ specC;') < cut:
        bad.append('a highlight of the sea shader is not under v5Cloud.x')
    bad += ['a sparkle without v5Cloud.x: ' + s.strip()[:70] for s in main_.split(';') if re.search(r'\bcv \+= .*sunC.*pow\(', s) and 'v5Cloud.x' not in s]
    return bad


def main():
    fails = []

    def said(what, bad, note=''):
        print('%s %s%s' % ('FAIL' if bad else 'ok  ', what, note)); [print('       ' + b) for b in bad]; fails.extend(bad)

    def plant(what, bad):
        print('%s plant: %s%s' % ('ok  ' if bad else 'FAIL', what, ' -> ' + bad[0] if bad else ': NOT CAUGHT')); fails.extend([] if bad else [what])
    n, bad = signatures(SOURCES); said('signature: %d pixel shaders drawn with the shared vertex shader' % n, bad + ([] if n >= 11 else ['only %d found: this check does not read the source any more' % n]))
    n, bad = other_pairs(); said('signature: %d other pairs of the host' % n, bad)
    bad, ring = judge(picture(SOURCES)); said('picture (WARP): red at 0 / 0.08 / 0.16 / 0.3 heights from the sun: %s' % ' '.join('%.0f' % x for x in ring), bad)
    said('gate: off screen, horizon, weak light: 0 extra draws (static)', [] if gate(SOURCES['bsp_r4host.cpp']) else ['possible +3 draws, +4,147,200 radial taps (~0.25 ms estimated)'])
    post = SOURCES['bsp_r4host_post.inl']; said('scale: the size of the pass in D3D11 pixels', scaled(post))
    night = SOURCES['bsp_r4host_night.inl']; said('scale: the night lights too', scaled(night, 'nightl'))
    plant('the size the game knows', scaled(post.replace(' * g_vsx', '').replace(' * g_vsy', '')))
    plant('the size the game knows, night lights', scaled(night.replace(' * g_vsx', '').replace(' * g_vsy', ''), 'nightl'))
    four = [SOURCES['bsp_r4host.cpp'], SOURCES['bsp_r4host_sky.inl'], (HOST / 'sky_patch.h').read_text(encoding='utf8'), (HOST / 'ocean_v5/ocean_v5_game.hlsl').read_text(encoding='utf8')]
    said('cloud: no glare and no glitter behind thick cloud', cloud(*four))
    for i, a, b in ((0, 'sunpost::fade *= c.cloud[0];', ''), (0, 'c.cloud[0] = sky::sunSeen();', 'c.cloud[0] = 1.f;'), (2, 'step >= 2 ? 0.f : ', ''), (3, 'wkSpk * sunVis * v5Cloud.x', 'wkSpk * sunVis'),
                    (3, 'specC *= v5Cloud.x;', '')):
        assert a in four[i], 'the plant is out of date: ' + a
        plant('cloud: "%s" gone' % a, cloud(*[s.replace(a, b) if k == i else s for k, s in enumerate(four)]))
    late = four[3].replace('        specC *= v5Cloud.x;', '').replace('        // bot Jacobian', '        specC *= v5Cloud.x;\n        // bot Jacobian', 1); assert late.count('specC *= v5Cloud.x;') == 1
    plant('cloud: only the GGX sun fades, not the glint path of look High', cloud(*four[:3], late))
    old = dict(SOURCES); old['bsp_r4host_post.inl'] = old['bsp_r4host_post.inl'].replace(*OLD)
    assert old['bsp_r4host_post.inl'].count(OLD[0]) == 0 and old != SOURCES, 'the plant is out of date'
    plant('the signature of before 24.12, read from the code', [b for b in signatures(old)[1] if b.startswith(('maskPS', 'shaftsPS'))][:2])
    plant('the signature of before 24.12, drawn', judge(picture(old))[0])
    new = dict(SOURCES); new['bsp_r4host_night.inl'] += '\nstatic void x() { fsQuad(newPS.Get(), nullptr, nullptr, uv, uv, 0); }\n'; plant('a pass the check does not know', signatures(new)[1])
    for hole in (' && fabsf(x) < w && fabsf(y) < w', 'sunpost::fade > 0 &&', 'if (sunpost::pending) '):
        plant('gate without "%s"' % hole.strip(), [] if gate(SOURCES['bsp_r4host.cpp'].replace(hole, '')) else ['refused'])
    print('SUN POST %s' % ('FAIL (%d)' % len(fails) if fails else 'PASS'))
    return 1 if fails else 0


if __name__ == '__main__':
    sys.exit(main())
