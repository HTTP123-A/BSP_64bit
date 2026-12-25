# shotkey_cmp.py - proof helper (branch shotkey, 23.12): do two PNG files hold the same picture?
#   python -B tools/checks/shotkey_cmp.py A.png B.png [--tol N]     "SAME w x h" (every pixel within N per channel, default 0) or "DIFFERENT ..."; exit 1 when different
#   python -B tools/checks/shotkey_cmp.py --pairs FOLDER            every BSP_*.png of FOLDER against its ref_<frame>.png (the renderer writes it beside the file when BSP_SHOT_REF=1:
#                                                                   the SYNCHRONOUS capture of the same frame by the code of the runner's pictures, SavePNG)
# Reads 8-bit RGB / RGBA PNGs of any filter (Windows WIC and the Linux stored-block writer), no Pillow needed.
import os, re, struct, sys, zlib
def read(path):
    b = open(path, 'rb').read()
    if b[:8] != b'\x89PNG\r\n\x1a\n': raise ValueError('%s: not a PNG' % path)
    i, idat, ihdr = 8, b'', None
    while i < len(b):
        n, t = struct.unpack('>I4s', b[i:i + 8]); d = b[i + 8:i + 8 + n]; i += 12 + n
        if t == b'IHDR': ihdr = struct.unpack('>IIBBBBB', d)
        elif t == b'IDAT': idat += d
    w, h, depth, ct, _, _, il = ihdr
    if depth != 8 or ct not in (2, 6) or il: raise ValueError('%s: only 8-bit RGB / RGBA, not interlaced (depth %d type %d)' % (path, depth, ct))
    bpp = 3 if ct == 2 else 4; raw = zlib.decompress(idat); stride = w * bpp; rows = []; prev = bytearray(stride); p = 0
    for _ in range(h):
        f = raw[p]; line = bytearray(raw[p + 1:p + 1 + stride]); p += 1 + stride
        for x in range(stride):
            a = line[x - bpp] if x >= bpp else 0; c = prev[x - bpp] if x >= bpp else 0; up = prev[x]
            if f == 1: line[x] = (line[x] + a) & 255
            elif f == 2: line[x] = (line[x] + up) & 255
            elif f == 3: line[x] = (line[x] + ((a + up) >> 1)) & 255
            elif f == 4:
                pa, pb, pc = abs(up - c), abs(a - c), abs(a + up - 2 * c)
                line[x] = (line[x] + (a if pa <= pb and pa <= pc else up if pb <= pc else c)) & 255
        rows.append(bytes(line)); prev = line
    return w, h, bpp, rows
def compare(a, b, tol=0):
    wa, ha, ba, ra = read(a); wb, hb, bb, rb = read(b)
    if (wa, ha) != (wb, hb): return False, 'size %dx%d vs %dx%d' % (wa, ha, wb, hb)
    worst = 0; bad = 0
    for y in range(ha):
        la, lb = ra[y], rb[y]
        if la == lb and ba == bb: continue
        for x in range(wa):                                                # RGB only (the alpha of a back buffer is not a picture)
            pa, pb = la[x * ba:x * ba + 3], lb[x * bb:x * bb + 3]
            d = max(abs(pa[0] - pb[0]), abs(pa[1] - pb[1]), abs(pa[2] - pb[2]))
            if d: worst = max(worst, d); bad += d > tol
    return bad == 0, '%dx%d, %d pixels differ by more than %d (worst %d)' % (wa, ha, bad, tol, worst)
def main():
    a = sys.argv[1:]; tol = int(a[a.index('--tol') + 1]) if '--tol' in a else 0
    if a and a[0] == '--pairs':
        folder = a[1]; bad = 0; n = 0
        for f in sorted(os.listdir(folder)):
            if not re.match(r'BSP_.*\.png$', f): continue
            log = os.environ.get('SHOT_LOG')                                # the frame comes from the host log line "screenshot: <path> (WxH, frame N, ...)"
            m = re.search(r'screenshot: [^\n]*%s \(\d+x\d+, frame (\d+)' % re.escape(f), open(log, errors='replace').read()) if log else None
            ref = os.path.join(folder, 'ref_%s.png' % m.group(1)) if m else None
            if not ref or not os.path.exists(ref): print('NO REF', f, '(SHOT_LOG=%s)' % log); bad += 1; continue
            ok, why = compare(os.path.join(folder, f), ref, tol); n += 1; bad += not ok
            print('%s %s vs %s: %s' % ('SAME' if ok else 'DIFFERENT', f, os.path.basename(ref), why))
        print('pairs %d, %s' % (n, 'ALL SAME' if n and not bad else 'FAIL')); sys.exit(0 if n and not bad else 1)
    ok, why = compare(a[0], a[1], tol); print('SAME' if ok else 'DIFFERENT', why); sys.exit(0 if ok else 1)
if __name__ == '__main__': main()
