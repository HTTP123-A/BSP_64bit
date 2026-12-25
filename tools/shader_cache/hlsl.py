"""hlsl.py - Microsoft's HLSL compiler from Python (Windows, d3dcompiler_47: the DLL and the call the renderer uses), the renderer's shader key, and the
signatures of a compiled shader. Used by tools/checks/sun_post.py and tools/shader_cache/package_blobs.py. No C++ build, no SDK."""
import ctypes as ct, struct

O3, STRICT = 1 << 15, 1 << 11   # D3DCOMPILE_OPTIMIZATION_LEVEL3, D3DCOMPILE_ENABLE_STRICTNESS
GENERATED = {'sv_isfrontface', 'sv_primitiveid', 'sv_sampleindex', 'sv_coverage', 'sv_viewportarrayindex', 'sv_rendertargetarrayindex'}   # a pixel shader gets these without the vertex shader


class Refused(Exception):
    """the compiler refuses this text"""


def call(obj, slot, *types, ret=ct.c_int):
    """method number slot of a COM object"""
    table = ct.cast(obj, ct.POINTER(ct.POINTER(ct.c_void_p))).contents
    return lambda *a: ct.WINFUNCTYPE(ret, ct.c_void_p, *types)(table[slot])(obj, *a)


def take(blob):
    """the bytes of an ID3DBlob, which is released"""
    b = ct.string_at(call(blob, 3, ret=ct.c_void_p)(), call(blob, 4, ret=ct.c_size_t)()); call(blob, 2, ret=ct.c_uint)(); return b


def compile_hlsl(src, entry, target, flags, defines=(), name='check'):
    """DXBC bytes; defines = [(name, value)]"""
    ct.windll.kernel32.SetErrorMode(3)
    macros = (ct.c_char_p * (2 * len(defines) + 2))(*[x.encode() for d in defines for x in d], None, None)
    code, err = ct.c_void_p(), ct.c_void_p()
    hr = ct.windll.d3dcompiler_47.D3DCompile(src, ct.c_size_t(len(src)), name.encode(), macros if defines else None, None, entry.encode(), target.encode(), flags, 0,
                                             ct.byref(code), ct.byref(err))
    said = take(err).rstrip(b'\0').decode('latin-1') if err else ''
    if hr < 0:
        raise Refused(said or hex(hr & 0xFFFFFFFF))
    return take(code)


def fnv(b, h=1469598103934665603):
    """FNV-1a 64 as fnv() of the renderer (its own start value)"""
    for x in b:
        h = (h ^ x) * 0x100000001b3 & 0xFFFFFFFFFFFFFFFF
    return h


def key(src, entry, target, flags, defines=()):
    """sc::key of shader_cache.inl: everything that decides the compiled code"""
    return '%016x' % fnv(b'bspsc1\0%s\0%s\0%d\0' % (target.encode(), entry.encode(), flags) + b''.join(b'%s=%s\n' % (n.encode(), v.encode()) for n, v in defines) + b'\0' + src)


def keys(shaders):
    """key() of many [(src, target)] with entry main and the renderer's flags for game shaders: numpy hashes them side by side (1600 texts: 0.3 s, not 60)"""
    texts = [b'bspsc1\0%s\0main\0%d\0\0' % (t.encode(), O3 | STRICT) + s for s, t in shaders]
    try:
        import numpy as np
    except ImportError:
        return ['%016x' % fnv(t) for t in texts]
    order = sorted(range(len(texts)), key=lambda i: -len(texts[i])); size = [len(texts[i]) for i in order]; most = size[0] if size else 0
    b = np.zeros((most, len(texts)), np.uint64); left = len(texts); h = np.full(len(texts), 1469598103934665603, np.uint64); prime = np.uint64(0x100000001b3)
    for c, i in enumerate(order):
        b[:size[c], c] = np.frombuffer(texts[i], np.uint8)
    for row in range(most):
        while size[left - 1] <= row:
            left -= 1
        h[:left] = (h[:left] ^ b[row, :left]) * prime
    out = [''] * len(texts)
    for c, i in enumerate(order):
        out[i] = '%016x' % int(h[c])
    return out


def whole(dxbc):
    """blobWhole of the renderer: a DXBC file with all its bytes"""
    return len(dxbc) >= 32 and dxbc[:4] == b'DXBC' and struct.unpack_from('<I', dxbc, 24)[0] == len(dxbc)


def chunk(dxbc, *names):
    if dxbc[:4] != b'DXBC':
        raise ValueError('not a DXBC file')
    for off in struct.unpack_from('<%dI' % struct.unpack_from('<I', dxbc, 28)[0], dxbc, 32):
        if dxbc[off:off + 4].decode() in names:
            return dxbc[off + 8:off + 8 + struct.unpack_from('<I', dxbc, off + 4)[0]]
    return None


def signature(dxbc, which):
    """[(semantic, index, register, mask, component type)] of which = 'IS' (inputs) or 'OS' (outputs)"""
    c = chunk(dxbc, which + 'GN', which + 'G1', which + 'G5'); one = chunk(dxbc, which + 'G1'); five = chunk(dxbc, which + 'G5')
    if c is None:
        raise ValueError('no %sGN chunk' % which)
    size, skip = (32, 4) if one else (28, 4) if five else (24, 0); n, first = struct.unpack_from('<II', c); out = []
    for i in range(n):
        name, index, _sys, kind, reg, mask = struct.unpack_from('<5IB', c, first + i * size + skip)
        out.append((c[name:c.index(b'\0', name)].decode(), index, reg, mask, kind))
    return out


def linkage(vs, ps):
    """what of the pixel shader's inputs the vertex shader does not give at the same register (D3D11 links by register: only the debug layer complains)"""
    given = {(s.lower(), i): (r, m, k) for s, i, r, m, k in signature(vs, 'OS')}; bad = []
    for s, i, r, m, k in signature(ps, 'IS'):
        if s.lower() in GENERATED:
            continue
        g = given.get((s.lower(), i))
        if not g:
            bad.append('reads %s%d, which the vertex shader does not write' % (s, i))
        elif g[0] != r:
            there = [n + str(x) for (n, x), v in given.items() if v[0] == r]
            bad.append('reads %s%d from register %d, the vertex shader writes it to %d (register %d holds %s)' % (s, i, r, g[0], r, there[0] if there else 'nothing'))
        elif m & ~g[1] or g[2] != k:
            bad.append('%s%d: components %x / type %d, the vertex shader writes %x / %d' % (s, i, m, k, g[1], g[2]))
    return bad
