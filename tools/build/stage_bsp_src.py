# stage_bsp_src.py DEST : build the vendor-layout source tree (what port.py / the player compile as BSP_SRC) from src/game.
#   src/game/vendor_map.tsv = "<path in the old vendor layout>\t<path in the repository>" per file; src/game is the ONE source tree (one-tree cleanup 18/12,
#   vendor/bsp_src retired). DEST is mirrored: changed files copied (mtime kept), files not in the map removed.
import os, shutil, sys
R = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..')).replace('\\', '/')
def rows():
    for l in open(R + '/src/game/vendor_map.tsv', encoding='utf-8'):
        l = l.rstrip('\n')
        if l and not l.startswith('#'): yield l.split('\t')
def stage(dest):
    dest = dest.replace('\\', '/').rstrip('/'); want = set(); n = 0
    for v, g in rows():
        want.add(v); d = dest + '/' + v; s = R + '/' + g
        if not os.path.exists(s): sys.exit('stage_bsp_src: %s (map row %s) is missing' % (g, v))
        if os.path.exists(d) and os.path.getsize(d) == os.path.getsize(s) and open(d, 'rb').read() == open(s, 'rb').read(): continue
        os.makedirs(os.path.dirname(d), exist_ok=True); shutil.copy2(s, d); n += 1
    for dp, _, fs in os.walk(dest):
        for f in fs:
            p = (dp + '/' + f).replace('\\', '/')
            if p[len(dest) + 1:] not in want: os.remove(p); n += 1
    return n
if __name__ == '__main__': print('stage_bsp_src: %d files written/removed' % stage(sys.argv[1]))
