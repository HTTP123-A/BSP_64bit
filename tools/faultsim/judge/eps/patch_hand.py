# patch_hand.py SRC_DIR (ora_fs19): a hand-built start state is the whole start state (faultsim 17.12).
# Before: new_case ran shape::make (argument shapes from the recipe) AFTER the setup and overwrote the arguments and fields
# the setup had built (tree rows linkNew/eraseOne: 0 sides; with it off 28/30 and 54/62). ORA_NOSHAPE still turns shaping off for all.
import sys
p = sys.argv[1] + '/cmp.cpp'; t = open(p).read()
old = 'if (!off) shape::make(va, seed, c);'
assert t.count(old) == 1
new = 'if (!off && !is_hand_(s)) shape::make(va, seed, c);'
t = t.replace(old, new)
i = t.index('static void new_case(u32 va, u64 seed, Cpu& c, Setup s, u16 cw)')
t = t[:i] + 'static bool is_hand_(Setup s) { if (!s) return false; for (const HandSetup* h = g_hand; h; h = h->next) if (h->fn == s) return true; return false; }   // fs19\n' + t[i:]
open(p, 'w').write(t); print('patched', p)
