# 2026-12-05 NAV60: enlarge an AI navigation grid (.nav "TerrainGrid") without changing the exe.
# File layout (found 2026-12-05): int len + "TerrainGrid", int nLayers (3), then per layer:
#   int len + "TerrainGridLayer", float halfSize (12000), int cells (240), float cellSize (100), float a, float b, cells*cells bytes.
# The grid parameters are read from the file, so a bigger grid = more cells at the same 100 m cell size;
# the old grid is copied into the centre, the new border is open sea (0).
# Usage: python nav_extend.py <in.nav> <out.nav> <newHalfSize m>      e.g. 30000 -> 600 x 600 cells
import struct, sys
src, dst, half = sys.argv[1], sys.argv[2], float(sys.argv[3])
b = open(src, 'rb').read(); p = 0
def rd(fmt):
    global p; v = struct.unpack_from(fmt, b, p); p += struct.calcsize(fmt); return v
def rs():
    n, = rd('<i'); global p; s = b[p:p + n]; p += n; return s
out = bytearray()
def ws(s): out.extend(struct.pack('<i', len(s)) + s)
ws(rs()); nl, = rd('<i'); out.extend(struct.pack('<i', nl))
for _ in range(nl):
    ws(rs()); h0, n0, c0, fa, fb = rd('<fifff')
    g = b[p:p + n0 * n0]; p += n0 * n0
    if abs(h0 * 2 - n0 * c0) > 1: raise SystemExit('unexpected layer: half %g cells %d cell %g' % (h0, n0, c0))
    n1 = int(round(half * 2 / c0)); off = (n1 - n0) // 2
    if n1 < n0: raise SystemExit('new grid smaller than the old one')
    out.extend(struct.pack('<fifff', n1 * c0 / 2, n1, c0, fa, fb))
    ng = bytearray(n1 * n1)
    for r in range(n0): ng[(r + off) * n1 + off:(r + off) * n1 + off + n0] = g[r * n0:(r + 1) * n0]
    out.extend(ng)
if p != len(b): raise SystemExit('trailing bytes: %d' % (len(b) - p))
open(dst, 'wb').write(out)
print('%s: %d layers, %d -> %d cells, %d -> %d bytes' % (dst, nl, n0, n1, len(b), len(out)))
