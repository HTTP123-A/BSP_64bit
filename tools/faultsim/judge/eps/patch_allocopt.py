# patch_allocopt.py SRC_DIR (ora_fs29 -> ora_fs30), faultsim2 18.12: the allocation-time poison of o4fs28 (CRT malloc / HeapAlloc blocks filled with 0x5A in the poison runs) becomes a SWITCH:
#   ORA_ALLOC_POISON=0 turns it off; DEFAULT ON (coordinator 18.12: the dropped-init class must be caught by default; the false flags are waived in gate/known.tsv with evidence) (599-row A/B: 1 new flag AutoTest_Step 427190; capture replays: B2BB90, 77F2D0, 7ED020 'C++ ends with 5A5A5A5A
#   where the exe ends with 0' in a 16-byte block both sides allocate, the C++ run leaves it unwritten only when the fill is 0x5A). Mutation M2 (dropped isNil = 0) is found with it ON.
import sys
d = sys.argv[1]
def patch(fn, pairs):
    p = d + '/' + fn; t = open(p).read()
    for old, new in pairs:
        assert t.count(old) == 1, (fn, old[:70], t.count(old)); t = t.replace(old, new)
    open(p, 'w').write(t)
patch('cmp.cpp', [
 ('static void fresh_fill_(u8 heapv, int lowv) { fs_alloc_fill = heapv;',
  'static void fresh_fill_(u8 heapv, int lowv) { fs_alloc_fill = fs_alloc_on_ ? (int)heapv : -1;'),
 ('static bool fill_rerun() {', 'static const bool fs_alloc_on_ = getenv("ORA_ALLOC_POISON") ? atoi(getenv("ORA_ALLOC_POISON")) != 0 : true;   /* fs30: allocation-time poison, default on, ORA_ALLOC_POISON=0 off */\nstatic bool fill_rerun() {'),
 ('const int fa_ = fs_alloc_fill; fs_alloc_fill = 0x5A;', 'const int fa_ = fs_alloc_fill; fs_alloc_fill = fs_alloc_on_ ? 0x5A : -1;'),
])
print('patched alloc poison switch', d)
