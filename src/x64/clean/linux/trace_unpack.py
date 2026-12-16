# trace_unpack.py IN.bsptrace OUT.rec [MAX_FRAMES]: a .bsptrace (64-byte "BSPT" header, then [u32 raw][u32 packed][XPRESS_HUFF or plain]) to plain
# r4 records one after another (.rec), for the Linux null renderer (linux/r4null.cpp), which has no XPRESS_HUFF decoder. Windows only (cabinet.dll).
import ctypes, struct, sys
from ctypes import wintypes
cab = ctypes.WinDLL('cabinet')
cab.CreateDecompressor.argtypes = [wintypes.DWORD, ctypes.c_void_p, ctypes.POINTER(ctypes.c_void_p)]
cab.Decompress.argtypes = [ctypes.c_void_p, ctypes.c_void_p, ctypes.c_size_t, ctypes.c_void_p, ctypes.c_size_t, ctypes.POINTER(ctypes.c_size_t)]
XPRESS_HUFF = 4
src, dst = sys.argv[1], sys.argv[2]
most = int(sys.argv[3]) if len(sys.argv) > 3 else 1 << 30
d = ctypes.c_void_p()
assert cab.CreateDecompressor(XPRESS_HUFF, None, ctypes.byref(d))
frames = 0
with open(src, 'rb') as f, open(dst, 'wb') as o:
    head = f.read(64)
    assert head[:4] == b'BSPT', 'not a .bsptrace'
    magic, version, ring, hb, start, nframes, w, h = struct.unpack_from('<8I', head)
    print('trace v%u ring v%u start frame %u, %u frames, %ux%u' % (version, ring, start, nframes, w, h))
    f.seek(hb)
    while frames < most:
        p = f.read(8)
        if len(p) < 8: break
        raw, packed = struct.unpack('<2I', p)
        data = f.read(packed if packed else raw)
        if packed:
            out = ctypes.create_string_buffer(raw); n = ctypes.c_size_t()
            assert cab.Decompress(d, data, packed, out, raw, ctypes.byref(n)) and n.value == raw
            data = out.raw
        at = 0                                                     # cut at a frame end once enough frames are in
        while at < len(data):
            op, flags, size = struct.unpack_from('<HHI', data, at)
            at += size
            if op == 2:
                frames += 1
                if frames >= most: break
        o.write(data[:at])
print('%u frames written to %s' % (frames, dst))
