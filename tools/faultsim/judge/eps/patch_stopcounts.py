# patch_stopcounts.py SRC_DIR (after patch_keepedge.py: o4fs58), 25.12: a difference is looked at a second time with the other x87 precision, and one that is gone there does not count
# (rounding, not a fault). That also threw away the cases where the exe RETURNS in the game's own precision (24 bits, cw 007F) and our C++ stops: 007AFE80 ran past the last point of a path and
# ended the game (B20.13, C000000D at 00BF671F); with the other precision the exe itself does so, the case was dropped and the row was 'equal'. A stop of ours at 24 bits counts at once.
import sys
d = sys.argv[1]
p = d + '/cmp.cpp'; t = open(p).read()
a = 'if (!d.empty() && s == OK && !g_flip) { flip_k = (long)k;'
assert t.count(a) == 1, 'cmp.cpp: anchor of the second look'
t = t.replace(a, 'if (!d.empty() && s == OK && !g_flip && (s2 == OK || (g_c0.cw & 0x300))) { /* patch_stopcounts */ flip_k = (long)k;')
open(p, 'w').write(t); print('patched stopcounts', d)
