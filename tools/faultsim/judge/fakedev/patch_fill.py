"""patch_fill.py ORA_DIR: o4fs18 = o4fs17 + (a) never-set bytes are not compared: on a difference, the exe runs once more from the same start with the
never-set stack bytes 0xEE -> 0x5A; bytes the exe wrote differently are fill-dependent (copied from memory nobody set) and are not a difference;
(b) pool hooks count only the pool's own sizes (< 0x96); bigger sizes are plain heap blocks on both sides (BD1120/BD1510 pass them to BF9F1A/BF9DC8). Idempotent."""
import sys
d = sys.argv[1]
c = open(d + '/cmp.cpp', encoding='latin1').read(); c0 = c
FWD = 'static std::string compare(u32 va, const End& A, const End& B, const char* over, double tol, bool strict, std::string& kind) {\n'
if 'fill_dep' not in c:
    assert FWD in c
    c = c.replace(FWD, 'static Fn g_fill_fn = nullptr; static bool fill_dep(u32 w, u32 exe, u32 cpp, bool reg);   // 17.12 agent 8 (o4fs18): never-set bytes\n' + FWD, 1)
    # memory words: before the final break of the skip loop
    A = '        if (!skip) break; g_skip.insert(w);\n    }\n    g_skip.clear(); return d;\n}'
    assert A in c
    c = c.replace(A, '        if (!skip && x != y && fill_dep(w, x, y, false)) skip = true;   /* the exe copied bytes nobody set (its value moves with the fill) */\n' + A, 1)
    # result registers: compare again with the exe's fill-dependent result bytes taken from C++
    B = '        g_watch = 0; d = compare_(va, A, B, over, tol, strict, kind);'
    assert B in c
    c = c.replace(B, '        g_watch = 0; d = compare_(va, A, B, over, tol, strict, kind);\n'
        '        if (turn == 0 && d.rfind("result ", 0) == 0 && A.c.eax != B.c.eax && fill_dep(0, A.c.eax, B.c.eax, true)) { End A2 = A; A2.c.eax = B.c.eax; d = compare_(va, A2, B, over, tol, strict, kind); }', 1)
    # the exe function of the case
    E = 'int s = run_limited(f, c, BUDGET); fs_cmp_end(va, k);'
    assert E in c
    c = c.replace(E, 'g_fill_fn = f; ' + E, 1)
    # the helper, after BUDGET
    H = 'static const int BUDGET = 60000;\n'
    assert H in c
    c = c.replace(H, H + r'''
namespace fsg { extern std::vector<std::string> finds[3]; extern std::vector<std::pair<u32, u32>> ranges[3]; extern int side; extern u32 frozen; }
static std::vector<std::pair<u32, std::vector<u8>>> g_fill_alt; static u32 g_fill_eax = 0; static int g_fill_ok = -1; static u32 g_fill_key = 0;   // the exe's end state with the other fill (once per compare)
static bool fill_rerun() {
    if (!g_fill_fn || getenv("ORA_FILLDEP") && !atoi(getenv("ORA_FILLDEP"))) return false;
    std::vector<std::pair<u32, std::vector<u8>>> now; for (auto& h : g_hot) now.push_back({h.va, std::vector<u8>(&m8(h.va), &m8(h.va) + 4096)});   // the C++ end state
    const auto log = g_log; const auto pool = g_pool; const auto nw = g_now; const auto* ref = g_ref; const bool nb = g_note_blocks; const int sd = fsg::side; const u32 watch = g_watch;
    restore_start(); for (u32 a = g_entry - 0x2000; a < g_entry + 0x600; ++a) if (readable(a) && m8(a) == 0xEE) m8(a) = 0x5A;
    { const u32 top = HEAP + HEAPN; if (true) for (u32 a = HEAP + 16; a < top; a += 4096) { const u32 e = std::min(top, (a & ~4095u) + 4096); bool any = false; for (u32 z = a; z < e; ++z) if (m8(z) == 0xEE) { any = true; break; } if (any) for (u32 z = a; z < e; ++z) if (m8(z) == 0xEE) m8(z) = 0x5A; a &= ~4095u; } }   /* the judge's heap range, also above the top (replayed objects lie at their captured addresses): never-captured bytes */
    Cpu c = g_c0; { int ee = 0; for (int i = 0; i < 32; i += 8) ee += (g_c0.eax >> i & 255) == 0xEE; if (ee >= 2) c.eax = g_c0.eax ^ 0xB4B4B4B4u; }   /* eax the judge never set (EE): an exe that returns it untouched answers rubbish */
    g_ref = nullptr; g_note_blocks = false; fsg::side = 0; const int s = run(g_fill_fn, c, BUDGET);
    g_fill_alt.clear(); for (auto& h : g_hot) g_fill_alt.push_back({h.va, std::vector<u8>(&m8(h.va), &m8(h.va) + 4096)}); g_fill_eax = c.eax;
    for (size_t i = 0; i < g_hot.size(); ++i) memcpy(&m8(g_hot[i].va), i < now.size() ? now[i].second.data() : g_hot[i].base, 4096);   // back to the C++ end
    g_log = log; g_pool = pool; g_now = nw; g_ref = ref; g_note_blocks = nb; fsg::side = sd; fsg::finds[0].clear(); fsg::ranges[0].clear(); g_watch = watch; return s == OK;
}
static bool fill_dep(u32 w, u32 exe, u32 cpp, bool reg) {   // every byte where exe and C++ differ is a byte the exe wrote differently with the other fill
    const u32 key = g_c0.esp ^ g_c0.ecx * 31 ^ (u32)g_hot.size() * 7; if (g_fill_ok < 0 || key != g_fill_key) { g_fill_key = key; g_fill_ok = fill_rerun(); } if (!g_fill_ok) return false;
    u32 alt = 0; if (reg) alt = g_fill_eax; else { bool hit = false; for (auto& p : g_fill_alt) if (p.first == (w & ~4095u)) { memcpy(&alt, p.second.data() + (w & 4092), 4); hit = true; break; } if (!hit) alt = word(0, w); }
    for (int i = 0; i < 32; i += 8) if (((exe ^ cpp) >> i & 255) && !((exe ^ alt) >> i & 255)) return false; return true;
}
''', 1)
    # forget the other run when a new case starts (key above is a cheap guard; this is the real one)
    c = c.replace('g_fill_fn = f; ', 'g_fill_fn = f; g_fill_ok = -1; ', 1)
    P = 'if (cv->va) f = cv->fn; g_va = va;'
    assert P in c
    c = c.replace(P, P + ' { extern bool fs_pool_self; fs_pool_self = va == 0xBD1120 || va == 0xBD1510; }   /* the pool row itself: the exe side has no hook around it, so neither side counts */', 1)
if c != c0: open(d + '/cmp.cpp', 'w', encoding='latin1').write(c); print('cmp.cpp patched')
r = open(d + '/rt.cpp', encoding='latin1').read(); r0 = r
if 'pool sizes only' not in r:
    a = 'extern "C" void ora_block(void* p, unsigned n, int made) { '
    assert a in r; r = r.replace(a, 'bool fs_pool_self = false; ' + a + 'if (fs_pool_self) return; if (n >= 0x96) { if (g_note_blocks) { if (made) block_made((u32)(uintptr_t)p, n); else block_back((u32)(uintptr_t)p, n); } return; }   /* pool sizes only (17.12 agent 8): >= 0x96 the pool passes the block to the heap (counted there); the block is still noted */ ', 1)
    b = 'static void pool_take(Cpu& c) { const u32 n = m32(c.esp + 4); '
    assert b in r; r = r.replace(b, b + 'if (n >= 0x96) { x32::core_fn(0xBD1120)(c); if (g_note_blocks) block_made(c.eax, n); return; } ', 1)
    e = 'static void pool_put(Cpu& c) { '
    assert e in r; r = r.replace(e, e + 'if (m32(c.esp + 8) >= 0x96) { if (g_note_blocks) block_back(m32(c.esp + 4), m32(c.esp + 8)); x32::core_fn(0xBD1510)(c); return; } ', 1)
if r != r0: open(d + '/rt.cpp', 'w', encoding='latin1').write(r); print('rt.cpp patched')
