# patch_keepedge.py SRC_DIR (after patch_caseshowpool.py: o4fs57), 21.12: patch_keep.py (o4fs52) kept the words a start keep()s away from the compare-guided edit
# (fs_cmp_apply) only. An odd case with no compare edit falls to fs_edge_madeup (no capture for the row, k & 3 == 3), which picks a word from the 256 bytes around
# ecx / edx / pointer arguments and writes another value there (another word, +-1, 0, FFFFFFFF, 1), also into a kept word: 9EB660 seed 1 case 3 got the kept
# neighbour of way 5 (nav+908) = FFFFFFFF, a state the game never has; the owner refused it and the row was a crash of the judge, not of the code.
# Now kept words are dropped from the candidates before the pick (counted in g_keep_skips, printed under ORA_KEEP_DBG like patch_keep); nothing else changes.
import sys
d = sys.argv[1]
p = d + '/cmp.cpp'; t = open(p).read()
a = '    if (W.empty()) return; u32 h = va * 2654435761u ^ (k >> 2) * 40503u;'
assert t.count(a) == 1, 'cmp.cpp: anchor of fs_edge_madeup (patch_keep.py first)'
assert 'static bool kept_(u32 a, u32 n)' in t and 'static int g_keep_skips = 0;' in t, 'cmp.cpp: kept_ / g_keep_skips of patch_keep.py missing'
t = t.replace(a, '    { const size_t n_ = W.size(); W.erase(std::remove_if(W.begin(), W.end(), [&](u32 w) { return kept_(w, 4); }), W.end()); if (W.size() != n_) { g_keep_skips += (int)(n_ - W.size());   /* patch_keepedge */\n'
              '        if (getenv("ORA_KEEP_DBG")) fprintf(stderr, "keep %08X case %u: %u words kept by the start, not edited (made-up edge)\\n", va, k, (unsigned)(n_ - W.size())); } }\n' + a)
open(p, 'w').write(t); print('patched keepedge', d)
