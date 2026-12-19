# patch_blockpair.py SRC_DIR (after patch_x87depth.py: ora_fs29 -> ora_fs29), faultsim2 18.12 (item: o4fs28 as the default; its false flag):
# 'fresh memory ... at allocated memory +14A3140/+14A3148' on B2BB90, 77F2D0, 7ED020: the capture-replay exe takes its block from the CRT heap at an address where the
# C++ run takes none (or the block sits somewhere else), so the C++ side of that address is only the run's own poison and 'the exe writes 0 there' compares two different
# blocks. The poison compare now looks at a heap address only when BOTH sides allocated a new block there during the normal run (g_exe / g_cpp, same pairing the
# normal compare uses); the dropped isNil = 0 mutation (M2: same allocator, same address) is still found. Stack and low memory words are unchanged.
import sys
d = sys.argv[1]
p = d + '/cmp.cpp'; t = open(p).read()
old = '            u32 e1 = word(1, pg + o), e2 = e1;'
assert t.count(old) == 1
new = ('            if (pg + o >= HEAP + 16 && pg + o < HEAP + HEAPN) { const Block *bx_ = in(g_exe, pg + o, nullptr), *by_ = in(g_cpp, pg + o, nullptr); if (!bx_ || !by_ || bx_->old || by_->old) continue; }   /* fs29: only where both sides took a new block */\n' + old)
open(p, 'w').write(t.replace(old, new)); print('patched block pair', d)
