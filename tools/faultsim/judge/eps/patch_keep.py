# patch_keep.py SRC_DIR (after patch_timecut.py), 21.12: a start may mark words as the game has them: keep(address, bytes) in starts/setup.h.
# The compare-guided edit of the odd cases (fs_cmp_apply) changed any word the exe compared in the case before, also one a start set on purpose: a count of
# neighbours became FFFFFFFF (9DE5B0, 9EB660), a flag of the hull pose 1 (6D1FC0), a pointer one that has ended (9D91D0). Such a state the game never has; the owner
# refused it and the row was red for the judge, not for the code. Now: an edit never lands on a kept word (the record is skipped, the next one is tried), and an
# answer that a start fixed (answer()) is never forced to another value. Everything a start does not keep is edited as before.
# Plant (gate/test_rules.py, keep_plant): a start that keeps a byte the exe compares; with this patch the byte is never edited, without it it is.
import sys
d = sys.argv[1]
def rep(path, pairs):
    t = open(path).read()
    for a, b in pairs: assert t.count(a) == 1, '%s: %d x %r' % (path, t.count(a), a[:70]); t = t.replace(a, b)
    open(path, 'w').write(t)
rep(d + '/int.h', [
    ('extern std::vector<std::array<u32, 3>> g_fixed;', 'extern std::vector<std::array<u32, 3>> g_fixed; extern std::vector<std::array<u32, 2>> g_kept;'),
])
rep(d + '/cmp.cpp', [
    ('std::vector<std::array<u32, 3>> g_fixed;', 'std::vector<std::array<u32, 3>> g_fixed; std::vector<std::array<u32, 2>> g_kept;   /* patch_keep: words a start keeps as the game has them */\n'
     'static bool kept_(u32 a, u32 n) { for (const auto& k : g_kept) if (a < k[0] + k[1] && k[0] < a + n) return true; return false; }\n'
     'static bool fixed_(u32 t) { for (const auto& x : g_fixed) if (x[0] == t) return true; return false; }\n'
     'static int g_keep_skips = 0;'),
    ('static void new_case(u32 va, u64 seed, Cpu& c, Setup s, u16 cw) { g_fixed.clear(); g_filled.clear();', 'static void new_case(u32 va, u64 seed, Cpu& c, Setup s, u16 cw) { g_fixed.clear(); g_filled.clear(); g_kept.clear();'),
    ('if ((z[2] & mask) == (e.value & mask) && (z[2] & mask) > 1) {', 'if ((z[2] & mask) == (e.value & mask) && (z[2] & mask) > 1 && !fixed_(z[0])) {'),
    ('if (W.empty()) continue; a = W[(h >> 8) % W.size()];', 'W.erase(std::remove_if(W.begin(), W.end(), [&](u32 w) { return kept_(w, (u32)e.bytes); }), W.end()); if (W.empty()) continue; a = W[(h >> 8) % W.size()];'),
    ('if (!readable(a)) continue; fs_cmp_put(a, e.bytes, v);', 'if (!readable(a)) continue; if (kept_(a, (u32)e.bytes)) { ++g_keep_skips; if (getenv("ORA_KEEP_DBG")) fprintf(stderr, "keep %08X case %u: %08X is kept by the start, not edited\\n", va, k, a); continue; } fs_cmp_put(a, e.bytes, v);'),
])
print('patch_keep: ok')
