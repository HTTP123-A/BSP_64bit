"""ground.py - the land of the BSM03 scene in world coordinates, read from the game's own height map (nothing is stored).
Ground(game dir).at(x, z) -> metres, None = sea. Reader as src/x64/clean/tests/msl_terrain/make_fixture.py (TRNV2; a point every 9.375 m, kept every 4th).
OFFSET = the localframe of entity "Landscape 01" in bsm_03_running_the_palawan_passage.scn (world = map + OFFSET)."""
import glob, os, struct
import numpy as np
OFFSET = (-13200.0, -14400.0)
CELL = 37.5


def find(game, rel):
    """a file of the game data in any spelling (Linux)"""
    p = game
    for part in rel.split('/'):
        hit = [n for n in os.listdir(p) if n.lower() == part.lower()]
        if not hit: raise FileNotFoundError(rel)
        p = os.path.join(p, hit[0])
    return p


class Ground:
    def __init__(self, game):
        d = find(game, 'terrain/bsm_03_running_the_palawan_passage')
        f = [n for n in glob.glob(d + '/*') if n.lower().endswith('_heightmap.tdt')][0]
        b = open(f, 'rb').read(); k = struct.unpack_from('<I', b, 0)[0]
        assert b[4:7] == b'TRN' and k in (3, 5), f
        w, h = struct.unpack_from('<II', b, 4 + k + 4); n = 8
        m = np.full((h * n + 1, w * n + 1), np.nan, np.float32); i = b.find(b'NODE')
        while i >= 0:
            size, x, z, _ = struct.unpack_from('<IIII', b, i + 4); A, B = struct.unpack_from('<ff', b, i + 27)
            v = np.frombuffer(b, '<u2', 33 * 33, i + 35).reshape(33, 33)
            if x < w and z < h: m[z * n:z * n + 9, x * n:x * n + 9] = np.where(v == 65535, np.nan, A + v.astype(np.float32) / B)[::4, ::4]
            i = b.find(b'NODE', i + size)
        self.m = m

    def at(self, x, z):
        i, j = int(round((z - OFFSET[1]) / CELL)), int(round((x - OFFSET[0]) / CELL))
        if not (0 <= i < self.m.shape[0] and 0 <= j < self.m.shape[1]): return None
        v = float(self.m[i, j]); return None if v != v else v

    def top(self, a, b, n=200):
        """highest ground on the straight line a -> b (x, z), and the highest climb angle needed from a (tan)"""
        best = 0.0
        for s in range(n + 1):
            t = s / n; h = self.at(a[0] + (b[0] - a[0]) * t, a[1] + (b[1] - a[1]) * t)
            if h is not None and h > best: best = h
        return best
