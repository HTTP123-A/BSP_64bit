# patch_twinshared.py SRC_DIR (after patch_twin.py: o4fs44), 20.12: a twin whose shell is a SHARED object (a pool in the exe's .data), not `this`.
# patch_twin.py leaves moved_fields.tsv / init_fields.tsv out for every twin row, as the words of the twin's own shell are exported and compared. The rows of the shared pools
# (effects/curve_pool_twin.cpp) keep their own `this`, whose listed words nobody exports: 00BA3A60 and 00BA43B0 (init_fields.tsv) became a false diff with B10.101.
# A row says so itself: FsTwinRow.mode & 4 (own/native64/marshal.h kTwinShared).
import sys
p = sys.argv[1] + '/cmp.cpp'; t = open(p).read()
a = 'static bool moved_word_(u32 w) { if (g_twin) return false;'
assert t.count(a) == 1, 'cmp.cpp: anchor for moved_word_ (patch_twin.py first)'
open(p, 'w').write(t.replace(a, 'static bool moved_word_(u32 w) { if (g_twin && !(g_twin->mode & 4)) return false;')); print('patched twinshared', sys.argv[1])
