# stage_bsp_src.py DEST : build the vendor-layout source tree (what port.py / the player compile as BSP_SRC) from src/game.
#   src/game/vendor_map.tsv = "<path in the old vendor layout>\t<path in the repository>" per file; src/game is the ONE source tree (one-tree cleanup 18/12,
#   vendor/bsp_src retired). DEST is mirrored: changed files copied (mtime kept), files not in the map removed.
import os, shutil, sys
R = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..')).replace('\\', '/')
def rows():
    for l in open(R + '/src/game/vendor_map.tsv', encoding='utf-8'):
        l = l.rstrip('\n')
        if l and not l.startswith('#'): yield l.split('\t')
def unmapped(pairs, root):
    """source files that lie beside a mapped file without a row of their own: Linux compiles them from the repository, the Windows build would not find them (mr_spawn_ending.h, 25/12)"""
    have = {g for _, g in pairs}
    return ['%s/%s' % (d, f) for d in sorted({os.path.dirname(g) for g in have}) if os.path.isdir(root + '/' + d)
            for f in sorted(os.listdir(root + '/' + d)) if f.endswith(('.h', '.inc', '.cpp', '.c')) and '%s/%s' % (d, f) not in have]
def stage(dest):
    dest = dest.replace('\\', '/').rstrip('/'); want = set(); n = 0
    lost = unmapped(list(rows()), R)
    if lost: sys.exit('stage_bsp_src: no row in src/game/vendor_map.tsv for ' + ', '.join(lost))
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
def selftest():
    all_, plant = list(rows()), 'src/game/mission/mission_rules/src/mr_spawn_ending.h'
    ok = not unmapped(all_, R) and unmapped([r for r in all_ if r[1] != plant], R) == [plant]
    print('stage_bsp_src selftest: ' + ('PASS (every source has a row; a row taken away is noticed)' if ok else 'FAIL %s' % unmapped(all_, R))); return int(not ok)
if __name__ == '__main__' and sys.argv[1:] == ['--selftest']: sys.exit(selftest())
if __name__ == '__main__': print('stage_bsp_src: %d files written/removed' % stage(sys.argv[1]))
