"""skyband 23.12: the Linux shader-cache entries of the fog skirt PS (bsp_r4host.cpp fogSkirtPatch), made offline on Windows.

Linux has no HLSL compiler: the host looks every runtime compile up in <analysis>/shader_cache by key (shader_cache.inl: FNV-1a 64 of
"bspsc1", target, entry, flags, defines, source). The release lane gets new entries from a Windows run with BSP_SHADER_CACHE=dump; for a
test package this makes the same entries with the same D3DCompile call (d3dcompiler_47, flags OPTIMIZATION_LEVEL3 | ENABLE_STRICTNESS).
Usage: skirt_cache.py SHADERS_SM5_DIR OUT_DIR [CHECK_CACHE_DIR]   (CHECK: the unpatched 0F3 must give an entry of that cache byte for byte)
"""
import ctypes, os, sys
from ctypes import wintypes

FLAGS = (1 << 15) | (1 << 11)   # D3DCOMPILE_OPTIMIZATION_LEVEL3 | D3DCOMPILE_ENABLE_STRICTNESS = 34816
ANCHOR = 'r0.z = (def0.zzzz + v1.wwww).z;'
PATCHED = 'r0.z = 1.0;   // skyband fog_skirt: above water never the underwater colour'
ATEST_FROM = 'if (!p_) discard;'
ATEST_TO = 'if (g_fix.z > 0.5) oC0.w = saturate((a_ - r_) / max(fwidth(a_), 1e-4) + 0.5); else if (!p_) discard;'

def fnv(b):
    h = 1469598103934665603
    for c in b: h = ((h ^ c) * 1099511628211) & 0xFFFFFFFFFFFFFFFF
    return h

def key(src, entry='main', target='ps_5_0', flags=FLAGS):
    k = b'bspsc1\0' + target.encode() + b'\0' + entry.encode() + b'\0' + str(flags).encode() + b'\0' + b'\0' + src
    return '%016x' % fnv(k)

class Blob(ctypes.Structure): pass
def compile_(src, name, target='ps_5_0'):
    d = ctypes.WinDLL('d3dcompiler_47.dll')
    out = ctypes.c_void_p(); err = ctypes.c_void_p()
    hr = d.D3DCompile(ctypes.c_char_p(src), ctypes.c_size_t(len(src)), ctypes.c_char_p(name.encode()), None, None, b'main', target.encode(), FLAGS, 0, ctypes.byref(out), ctypes.byref(err))
    def data(p):
        vt = ctypes.cast(ctypes.cast(p, ctypes.POINTER(ctypes.c_void_p))[0], ctypes.POINTER(ctypes.c_void_p))
        ptr = ctypes.WINFUNCTYPE(ctypes.c_void_p, ctypes.c_void_p)(vt[3])(p); n = ctypes.WINFUNCTYPE(ctypes.c_size_t, ctypes.c_void_p)(vt[4])(p)
        return ctypes.string_at(ptr, n)
    if hr != 0: raise SystemExit('compile failed %s: %s' % (name, data(err).decode(errors='replace') if err.value else hex(hr & 0xFFFFFFFF)))
    return data(out)

def text(path, skirt):
    s = open(path, 'rb').read().decode('utf-8')
    if 'oC0.w' in s and ATEST_FROM in s: s = s.replace(ATEST_FROM, ATEST_TO, 1)   # patchAlphaTest
    if skirt:
        assert ANCHOR in s, 'anchor missing in ' + path
        s = s.replace(ANCHOR, PATCHED, 1)
    return s.encode('utf-8')

def main():
    sm5, out = sys.argv[1], sys.argv[2]; chk = sys.argv[3] if len(sys.argv) > 3 else ''
    os.makedirs(out, exist_ok=True)
    if chk:
        f = 'fogsurface0F3.pso.hlsl'; src = text(os.path.join(sm5, f), False); k = key(src); b = compile_(src, f)
        ref = os.path.join(chk, k + '.dxbc')
        same = os.path.exists(ref) and open(ref, 'rb').read() == b
        print('check: unpatched %s key %s, %d bytes, %s' % (f, k, len(b), 'SAME as the cache entry' if same else 'NOT the cache entry (%s)' % ('missing' if not os.path.exists(ref) else 'differs')))
        if not same: return 1
    rows = []
    for f in ('fogsurface0F3.pso.hlsl', 'fogsurface0T3.pso.hlsl'):
        src = text(os.path.join(sm5, f), True); k = key(src); b = compile_(src, f)
        open(os.path.join(out, k + '.dxbc'), 'wb').write(b); rows.append('%s\t%s\tmain\tps_5_0\t%d\t%d' % (k, f, FLAGS, len(b)))
        print('entry %s %s %d bytes' % (k, f, len(b)))
    open(os.path.join(out, 'index.tsv'), 'w', newline='\n').write('\n'.join(rows) + '\n')
    return 0

if __name__ == '__main__': sys.exit(main())
