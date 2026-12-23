# make_fixture.py - writes palawan.grid, the terrain of the Palawan passage scene (bsm_03, the Philippines: modern ships are playable there and
# its island rises to 841 m) around the shots of msl_terrain_test.cpp. Only needed again if the shots change; the test reads the file.
#   python -B src/x64/clean/tests/msl_terrain/make_fixture.py [game dir, default C:/BSP/BSP_Source/out/game]
# The heightmap (terrain/<scene>/<name>_heightmap.tdt, TRNV2): u32 n, "TRNV2", u32 size, u32 nodesX, u32 nodesZ, then NODE blocks
# (u32 size, u32 x, u32 z, ?, "U16", f32 A, f32 B, 33 x 33 u16; height = A + v / B, 65535 = no land). A node is 300 m, a point every 9.375 m
# (docs/mod/proposals/scale_ranges/world/wlib.py, checked on 75 terrains). The grid here keeps every 4th point (37.5 m), the sea as -1 m.
# Output: "GRID" blocks: char[4], i32 shot count of the block, f32 cell, f32 x0, f32 z0, i32 cols, i32 rows, i16 heights (dm, row = z) ...
# and palawan_shots.tsv: name, block, launch x z, target x z (metres in the grid's frame), kind (skim / cruise), what the test asks (clear / hit).
import math, os, struct, sys
import numpy as np
HERE = os.path.dirname(os.path.abspath(__file__))
G = (sys.argv[1] if len(sys.argv) > 1 else 'C:/BSP/BSP_Source/out/game').rstrip('/\\')
SUB, STEP, CROP_STEP = 4, 9.375, 4
def heights(path):
    b = open(path, 'rb').read()
    k = struct.unpack_from('<I', b, 0)[0]
    assert b[4:7] == b'TRN' and k in (3, 5), path
    w, h = struct.unpack_from('<II', b, 4 + k + 4)
    n = 32 // SUB
    m = np.full((h * n + 1, w * n + 1), np.nan, np.float32)
    i = b.find(b'NODE')
    while i >= 0:
        size, x, z, _ = struct.unpack_from('<IIII', b, i + 4)
        A, B = struct.unpack_from('<ff', b, i + 27)
        v = np.frombuffer(b, '<u2', 33 * 33, i + 35).reshape(33, 33)
        if x < w and z < h:
            m[z * n:z * n + 9, x * n:x * n + 9] = np.where(v == 65535, np.nan, A + v.astype(np.float32) / B)[::SUB, ::SUB]
        i = b.find(b'NODE', i + size)
    return m, STEP * SUB
def main():
    m, cell = heights(G + '/terrain/bsm_03_running_the_palawan_passage/palawan_heightmap.tdt')
    sea = np.nan_to_num(m, nan=-1.0)
    H, W = sea.shape
    def at(x, z):
        i, j = int(round(z / cell)), int(round(x / cell))
        return sea[i, j] if 0 <= i < H and 0 <= j < W else -1.0
    def open_sea(x, z, r):
        return all(at(x + dx, z + dz) < 0 for dx in (-r, 0, r) for dz in (-r, 0, r))
    # shots across a peak: the target at sea `behind` m past the peak, the launcher at sea before it; the highest peak for each band
    shots = []
    peaks = np.argwhere(sea > 350)
    rng = np.random.default_rng(7)
    for name, lo, hi, kind, ask in (('peak_skim', 1200, 2200, 'skim', 'clear'), ('peak_cruise', 1200, 2200, 'cruise', 'clear'),
                                    ('ridge_skim', 3200, 4500, 'skim', 'hit'), ('ridge_cruise', 3200, 4500, 'cruise', 'hit')):
        best = None
        for k in rng.choice(len(peaks), 600, replace=False):
            pz, px = peaks[k] * cell
            for a in np.linspace(0, 2 * math.pi, 36, endpoint=False):
                ux, uz = math.cos(a), math.sin(a)
                tgt = next((s for s in np.arange(lo, hi, 50) if open_sea(px + ux * s, pz + uz * s, 200)), None)
                if tgt is None: continue
                lau = next((s for s in np.arange(1500, 7000, 50) if open_sea(px - ux * s, pz - uz * s, 250)), None)
                if lau is None or tgt + lau < 5000: continue
                top = sea[peaks[k][0], peaks[k][1]]
                if best is None or top > best[0]: best = (top, px, pz, ux, uz, tgt, lau)
        top, px, pz, ux, uz, tgt, lau = best
        shots.append((name, kind, ask, top, (px - ux * lau, pz - uz * lau), (px + ux * tgt, pz + uz * tgt)))
    # one shot over open sea (the law must not change there): the sea next to the first launcher
    def sea_line():
        for s in shots:
            lx, lz = s[4]
            for a in np.linspace(0, 2 * math.pi, 72, endpoint=False):
                ex, ez = lx + 5000 * math.cos(a), lz + 5000 * math.sin(a)
                if all(open_sea(lx + (ex - lx) * f, lz + (ez - lz) * f, 150) for f in np.linspace(0, 1, 60)): return (lx, lz), (ex, ez)
        raise SystemExit('no open sea line')
    l, t = sea_line()
    shots.append(('open_sea', 'skim', 'same', 0.0, l, t))
    blocks, rows = [], []
    for i, (name, kind, ask, top, l, t) in enumerate(shots):
        x0, x1 = min(l[0], t[0]) - 1500, max(l[0], t[0]) + 1500
        z0, z1 = min(l[1], t[1]) - 1500, max(l[1], t[1]) + 1500
        c0, c1 = max(0, int(x0 / cell)), min(W - 1, int(x1 / cell) + 1)
        r0, r1 = max(0, int(z0 / cell)), min(H - 1, int(z1 / cell) + 1)
        sub = sea[r0:r1 + 1:CROP_STEP // 2, c0:c1 + 1:CROP_STEP // 2]
        g = cell * CROP_STEP // 2
        dm = np.clip(np.rint(sub * 10), -10, 32000).astype('<i2')
        blocks.append(b'GRID' + struct.pack('<ifffii', i, g, c0 * cell, r0 * cell, dm.shape[1], dm.shape[0]) + dm.tobytes())
        rows.append('%s\t%d\t%.1f\t%.1f\t%.1f\t%.1f\t%s\t%s\t%.0f' % (name, i, l[0], l[1], t[0], t[1], kind, ask, top))
    open(HERE + '/palawan.grid', 'wb').write(b''.join(blocks))
    open(HERE + '/palawan_shots.tsv', 'w', newline='\n').write('name\tblock\tlaunch_x\tlaunch_z\ttarget_x\ttarget_z\tkind\task\tpeak_m\n' + '\n'.join(rows) + '\n')
    print('palawan: %d shots, %d bytes of grid' % (len(rows), sum(len(b) for b in blocks)))
    for r in rows: print(r)
if __name__ == '__main__':
    main()
