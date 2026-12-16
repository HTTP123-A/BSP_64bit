"""heapguard.py: fault sim A, the guarded guest heap, as text changes of the judge's rt.cpp and cmp.cpp (used by make_fsjudge.py).
Switched on with ORA_GUARD=1 (off: the judge behaves exactly as before). Findings go to the file ORA_FS_OUT (one line each, tab separated):
  VA  case  side(CPP|EXE|BOTH)  kind  detail  writer
Block of the guarded heap (bump allocator, never reused):  [n][LIVE|DEAD][made by: guest return address][room] data[n] red zone 0xFD up to room
 - every HeapFree / HeapReAlloc / gfree: the block must be LIVE (else "double free" or "not a live guest block", the game's own words), red zone intact;
   the block becomes DEAD and its bytes 0xDD (poison)
 - every pool put (exe pool BD1510, our C++ pool ora_block): the same address may not be given back twice without a take between
 - after the exe run and after the C++ run: all headers, red zones of LIVE blocks, poison of DEAD blocks on the pages written (sweep)
 - frees of blocks/objects that existed before the run: the multiset of the exe and of the C++ must be equal (ownership)
 - C++-only memory damage: the C++ run once more with the damaged bytes write-protected; the first instruction that writes there = the writer (host rip)
ORA_GUARD_BT=1 also keeps a host backtrace of every free (for the second, detailed look at one case)."""
TOP = r'''
#if !defined(_WIN32)
#include <execinfo.h>
#include <cctype>
#endif
namespace ori { namespace fsg {          // ==== fault sim A: guarded guest heap (ORA_GUARD=1) ====
bool on_() { static const bool o = getenv("ORA_GUARD") != nullptr; return o; }
constexpr u32 LIVE = 0x4C495645u, DEAD = 0x44454144u;
u32 first = 0, frozen = 0, top0 = 0, who = 0, va = 0, kcase = 0; int side = 0; volatile int busy = 0;          // busy: the guard itself writes (red zone fill, poison): not a writer
std::vector<std::string> finds[3]; std::vector<std::pair<u32, u32>> ranges[3]; std::vector<std::pair<char, u32>> frees[3]; std::map<u32, u32> pooled[3]; std::map<u32, std::string> freer[3]; std::vector<std::pair<u32, u32>> psz[3];          // pool puts (address, bytes): the exe and the C++ must give the same block back with the same size (claude3 alloc_replay SIZE_MISMATCH)
std::map<u32, std::string> made_bt;          // ORA_GUARD_BT: who made each block (host backtrace)
std::vector<u32> idx;            // block starts below `frozen` (the same in every case)
static std::string bt() {
#if !defined(_WIN32)
    static const bool on = getenv("ORA_GUARD_BT") != nullptr; if (!on || side != 2) return ""; void* f[20]; const int n = backtrace(f, 20); std::string s = " bt"; char b[24]; for (int i = 1; i < n; ++i) { snprintf(b, sizeof b, " %llx", (unsigned long long)(uintptr_t)f[i]); s += b; } return s;
#else
    return "";
#endif
}
static void note(int sd, u32 lo, u32 hi, const char* f, ...) { char b[700]; va_list a; va_start(a, f); vsnprintf(b, sizeof b, f, a); va_end(a); if (finds[sd].size() < 40) { finds[sd].push_back(b + bt()); ranges[sd].push_back({lo, hi}); } }
static bool inheap(u32 p) { return p >= HEAP + 0x1000 && p < HEAP + HEAPN; }
static u32 containing(u32 p) {          // start (data) of the block that holds p, 0: none
    u32 q = first; const u32 t = m32(HEAP); if (!q) return 0; while (q + 16 <= t) { const u32 mk = m32(q + 4), room = m32(q + 12); if ((mk != LIVE && mk != DEAD) || room < 16 || room > HEAPN) return 0; if (p >= q && p < q + 16 + room) return q + 16; q += 16 + room; } return 0; }
static std::string hx(const char* t, u32 v) { char b[80]; snprintf(b, sizeof b, t, v); return b; }
u32 alloc_(u32 n, bool zero);
u32 alloc(u32 n, bool zero) { ++busy; const u32 r = alloc_(n, zero); --busy; return r; }
u32 alloc_(u32 n, bool zero) {
    u32 q = m32(HEAP); const u32 room = (((n ? n : 1) + 15) & ~15u) + 16; if (n > 0xC00000 || q + room + 48 > HEAP + HEAPN) return 0; if (!first) first = q;
    m32(HEAP) = q + 16 + room; m32(q) = n; m32(q + 4) = LIVE; m32(q + 8) = who; m32(q + 12) = room; memset(&m8(q + 16 + n), 0xFD, room - n); if (zero) memset(&m8(q + 16), 0, n); { static const bool b_ = getenv("ORA_GUARD_BT") != nullptr; if (b_ && side == 2) made_bt[q + 16] = bt(); } return q + 16; }
static bool live(u32 p, const char* how) {
    if (!inheap(p) || (p & 15)) { if (p >= ARENA && p < ARENA + ARENAN) return false; const u32 b = inheap(p) ? containing(p) : 0; note(side, 0, 0, "%s of %08X: NOT A LIVE GUEST BLOCK (%s)", how, p, b ? hx("inside the block %08X", b).c_str() : "no block there"); return false; }
    const u32 q = p - 16, mk = m32(q + 4);
    if (mk == DEAD) { auto f = freer[side].find(p); note(side, 0, 0, "%s of %08X: DOUBLE FREE (block of %u bytes made at %08X; first freed%s)", how, p, m32(q), m32(q + 8), f != freer[side].end() ? f->second.c_str() : " earlier"); return false; }
    if (mk != LIVE) { const u32 b = containing(q - 1); note(side, q, q + 16, "%s of %08X: NOT A LIVE GUEST BLOCK (header overwritten: %08X %08X %08X %08X%s)", how, p, m32(q), m32(q + 4), m32(q + 8), m32(q + 12), b ? hx(", block before it %08X", b).c_str() : ""); return false; }
    const u32 n = m32(q), room = m32(q + 12); for (u32 i = n; i < room; ++i) if (m8(p + i) != 0xFD) { note(side, p + i, p + i + 4, "%s of %08X: OVERRUN of the block (%u bytes, made at %08X): byte +%u = %02X; made:%s; freed:", how, p, n, m32(q + 8), i, m8(p + i), made_bt.count(p) ? made_bt[p].c_str() : ""); break; }
    return true; }
void release(u32 p, const char* how) {          // HeapFree / gfree: check, then DEAD + poison
    if (!p) return; frees[side].push_back({'h', p}); if (!live(p, how)) return; const u32 q = p - 16; ++busy; m32(q + 4) = DEAD; memset(&m8(p), 0xDD, m32(q)); --busy; freer[side][p] = hx(" by %08X", who) + bt(); }
u32 realloc_(u32 p, u32 n, bool zero) {
    if (!p) return alloc(n, zero); if (!live(p, "realloc")) return alloc(n, zero); const u32 q = p - 16, o = m32(q), room = m32(q + 12);
    if (n <= o) { m32(q) = n; memset(&m8(p + n), 0xFD, room - n); return p; }
    const u32 r = alloc(n, zero); if (r) { memmove(&m8(r), &m8(p), o); m32(q + 4) = DEAD; memset(&m8(p), 0xDD, o); freer[side][p] = " by realloc" + bt(); } return r; }
void pool_put(u32 p, u32 n, const char* how) {
    if (!p) return; frees[side].push_back({'p', p}); psz[side].push_back({p, n}); if (!inheap(p)) return;
    if (pooled[side].count(p)) { note(side, 0, 0, "%s: %08X given back to the pool TWICE (%u bytes, first %u bytes)", how, p, n, pooled[side][p]); return; } pooled[side][p] = n;
    if (inheap(p)) { const u32 b = containing(p); if (b && m32(b - 12) == DEAD) note(side, 0, 0, "%s: %08X given back to the pool lies in a FREED heap block %08X", how, p, b); } }
void pool_take(u32 p) { if (p) pooled[side].erase(p); }
static void build_idx() { idx.clear(); u32 q = first; while (q && q + 16 <= frozen) { const u32 mk = m32(q + 4), room = m32(q + 12); if ((mk != LIVE && mk != DEAD) || room < 16 || room > HEAPN) break; idx.push_back(q); q += 16 + room; } }
static int check_block(int sd, u32 q, bool repair) {          // 0 good, 1 damage in the data area, 2 header broken (walk stops)
    const u32 n = m32(q), mk = m32(q + 4), room = m32(q + 12), p = q + 16;
    if ((mk != LIVE && mk != DEAD) || room > HEAPN || n > room) { if (!repair) note(sd, q, q + 16, "header of the block at %08X OVERWRITTEN: %08X %08X %08X %08X", p, n, mk, m32(q + 8), room); return 2; }
    if (mk == LIVE) { for (u32 i = n; i < room; ++i) if (m8(p + i) != 0xFD) { if (repair) { memset(&m8(p + n), 0xFD, room - n); return 1; } note(sd, p + i, p + i + 4, "OVERRUN: red zone of the block %08X (%u bytes, made at %08X) written at +%u = %02X", p, n, m32(q + 8), i, m8(p + i)); return 1; } }
    else for (u32 i = 0; i < n; ++i) if (m8(p + i) != 0xDD) { if (repair) { memset(&m8(p), 0xDD, n); return 1; } note(sd, p + i, p + i + 4, "WRITE AFTER FREE: freed block %08X (%u bytes, made at %08X) written at +%u = %02X", p, n, m32(q + 8), i, m8(p + i)); return 1; }
    return 0; }
static void sweep_(int sd, bool repair) {
    if (!first) return; if (frozen && idx.empty()) build_idx(); static std::vector<char> hot; hot.assign(HEAPN >> 12, 0); for (auto& h : g_hot) if (h.va >= HEAP && h.va < HEAP + HEAPN) hot[(h.va - HEAP) >> 12] = 1;
    const u32 t = m32(HEAP);
    for (size_t i = 0; i < idx.size(); ++i) { const u32 q = idx[i], e = i + 1 < idx.size() ? idx[i + 1] : frozen; bool h = false; for (u32 pg = (q - HEAP) >> 12; pg <= ((e - 1) - HEAP) >> 12 && !h; ++pg) h = hot[pg]; if (h && check_block(sd, q, repair) == 2) return; }
    u32 q = idx.empty() ? first : frozen; if (q < first) q = first; while (q + 16 <= t) { if (check_block(sd, q, repair) == 2) return; q += 16 + m32(q + 12); }
}
void begin_case(u32 v, u32 k) { va = v; kcase = k; for (int s = 0; s < 3; ++s) { finds[s].clear(); ranges[s].clear(); frees[s].clear(); pooled[s].clear(); freer[s].clear(); psz[s].clear(); } side = 0; sweep_(0, true); top0 = m32(HEAP); }
void sweep(int sd) { sweep_(sd, false); }
std::string kind_of_(const std::string& s) { static const char* K[] = {"DOUBLE FREE", "NOT A LIVE GUEST BLOCK", "OVERWRITTEN", "OVERRUN", "WRITE AFTER FREE", "TWICE", "FREED heap block"}; for (const char* k : K) if (s.find(k) != std::string::npos) return k; return "OTHER"; }
void emit(const char* sd, const std::string& kind, const std::string& d, const std::string& w) {
    static int left = 30; if (left-- <= 0) return; const char* f = getenv("ORA_FS_OUT"); FILE* o = f ? fopen(f, "a") : stderr; if (!o) return; std::string x = d; for (char& ch : x) if (ch == '\t' || ch == '\n') ch = ' ';
    fprintf(o, "%08X\t%u\t%s\t%s\t%s\t%s\n", va, kcase, sd, kind.c_str(), x.c_str(), w.c_str()); if (o != stderr) fclose(o); }
}}
'''
WATCH = r'''namespace fsg { extern volatile int busy; }
namespace fsg {          // the first writer of damaged bytes: their pages write-protected, every write there single-stepped
u32 w_lo = 0, w_hi = 0, w_step = 0, w_at = 0; u64 w_rip = 0, w_ret[8], p_rip = 0, p_ret[8]; int w_hits = 0, w_nret = 0, p_nret = 0; u32 p_at = 0; bool p_busy = false; u8 w_was[64];          // p_: the write being stepped; committed only when the watched bytes changed
static bool w_page(u32 a) { return w_hi && a >= (w_lo & ~4095u) && a < ((w_hi + 4095) & ~4095u); }
void watch_on(u32 lo, u32 hi) { if (hi - lo > 64) hi = lo + 64; memcpy(w_was, (void*)(uintptr_t)lo, hi - lo); w_lo = lo; w_hi = hi; w_rip = 0; w_at = 0; w_hits = 0; w_step = 0; for (u32 q = lo & ~4095u; q < hi; q += 4096) { heat(q); prot(q, 4096, false); } }
void watch_off() { for (u32 q = w_lo & ~4095u; q < w_hi; q += 4096) prot(q, 4096, true); w_hi = 0; }
}
'''
SIG = r'''    if (s == SIGTRAP && fsg::w_step) { if (!fsg::w_rip && memcmp(fsg::w_was, (void*)(uintptr_t)fsg::w_lo, fsg::w_hi - fsg::w_lo)) { memcpy(fsg::w_was, (void*)(uintptr_t)fsg::w_lo, fsg::w_hi - fsg::w_lo); if (!fsg::p_busy) { fsg::w_rip = fsg::p_rip; fsg::w_at = fsg::p_at; fsg::w_nret = fsg::p_nret; memcpy(fsg::w_ret, fsg::p_ret, sizeof fsg::w_ret); } } prot(fsg::w_step, 4096, false); u->uc_mcontext.gregs[REG_EFL] &= ~0x100ll; fsg::w_step = 0; return; }
    if (w && a >> 32 == 0 && fsg::w_page((u32)a)) { const u32 pg = (u32)a & ~4095u; if (!fsg::w_rip) { fsg::p_busy = fsg::busy; fsg::p_rip = u->uc_mcontext.gregs[REG_RIP]; fsg::p_at = (u32)a; fsg::p_nret = 0; const u64* sp_ = (const u64*)u->uc_mcontext.gregs[REG_RSP]; for (int z_ = 0; z_ < 400 && fsg::p_nret < 8; ++z_) if (sp_[z_] >= PROG && sp_[z_] < PROG_END) fsg::p_ret[fsg::p_nret++] = sp_[z_]; } ++fsg::w_hits; prot(pg, 4096, true); u->uc_mcontext.gregs[REG_EFL] |= 0x100; fsg::w_step = pg; return; }
'''
JUDGE = r'''// ==== fault sim A: after the C++ run of a case: what only the C++ did to the heap, and who wrote it first
namespace fsg { void sweep(int sd); void emit(const char* sd, const std::string& kind, const std::string& d, const std::string& w); extern std::vector<std::string> finds[3]; extern std::vector<std::pair<u32, u32>> ranges[3]; extern std::vector<std::pair<char, u32>> frees[3]; extern std::vector<std::pair<u32, u32>> psz[3]; extern u32 top0, w_at; extern u64 w_rip, w_ret[8]; extern int w_hits, side, w_nret; void watch_on(u32 lo, u32 hi); void watch_off(); std::string kind_of_(const std::string& s); }
static void fs_judge(u32 va, Fn body, const std::vector<Call>* ref) {
    using namespace fsg; std::multiset<std::string> ex; for (auto& s : finds[1]) ex.insert(kind_of_(s)); int watched = 0; static int watch_left = getenv("ORA_GUARD_WATCH") ? atoi(getenv("ORA_GUARD_WATCH")) : 4; const auto F2 = finds[2]; const auto R2 = ranges[2];
    for (size_t i = 0; i < F2.size(); ++i) { const std::string k = kind_of_(F2[i]); auto e = ex.find(k); if (e != ex.end()) { ex.erase(e); emit("BOTH", k, F2[i], ""); continue; }
        std::string w; const auto r = R2[i]; if (r.second && watch_left > 0 && watched < 2) { --watch_left; ++watched; const Blocks keep = g_now; const auto lg = g_log; restore_start(); watch_on(r.first, r.second); Cpu b = g_c0; g_ref = ref; side = 0; run(body, b, BUDGET * 4); g_ref = nullptr; watch_off(); g_now = keep; g_log = lg; char t[100]; snprintf(t, sizeof t, "rip %llx at %08X (%d writes on the page) stack", (unsigned long long)w_rip, w_at, w_hits); w = t; for (int z = 0; z < w_nret; ++z) { snprintf(t, sizeof t, " %llx", (unsigned long long)w_ret[z]); w += t; } }
        emit("CPP", k, F2[i], w); }
    for (auto& k : ex) emit("EXE", k, "(the exe only)", "");
    std::multiset<std::pair<char, u32>> a, b; for (auto& f : frees[1]) if (f.second < top0 && f.second >= HEAP) a.insert(f); for (auto& f : frees[2]) if (f.second < top0 && f.second >= HEAP) b.insert(f);
    for (auto& f : b) { auto i = a.find(f); if (i != a.end()) { a.erase(i); continue; } char d[160]; snprintf(d, sizeof d, "only the C++ gives back %08X (%s, %s)", f.second, f.first == 'h' ? "heap free" : "pool", f.second >= ARENA && f.second < ARENA + ARENAN ? "a world object" : "older than the run"); emit("CPP", "OWNER", d, ""); }
    for (auto& f : a) { char d[160]; snprintf(d, sizeof d, "only the exe gives back %08X (%s)", f.second, f.first == 'h' ? "heap free" : "pool"); emit("EXE", "OWNER", d, ""); }
    std::map<u32, std::multiset<u32>> pe, pc; for (auto& q : psz[1]) pe[q.first].insert(q.second); for (auto& q : psz[2]) pc[q.first].insert(q.second);
    for (auto& q : pc) { auto e = pe.find(q.first); if (e == pe.end() || e->second == q.second) continue; char d[200]; snprintf(d, sizeof d, "pool: %08X given back with %u bytes by the C++, %u bytes by the exe (wrong ring class: later handed out too small or too big)", q.first, *q.second.begin(), *e->second.begin()); emit("CPP", "SIZE MISMATCH", d, ""); }
}
'''
import os as _os
REPLAY = open(_os.path.join(_os.path.dirname(_os.path.abspath(__file__)), 'replay_part.cpp'), encoding='utf-8').read()
PICK = r'''static void fs_game_pick() {
    const char* p = getenv("ORA_SWITCHES"); if (!p) return;
    std::map<std::string, int> sw; char l[300], k[120]; int v;
    if (FILE* f = fopen(p, "r")) { while (fgets(l, sizeof l, f)) if (l[0] != ';' && sscanf(l, " %119[^= ] = %d", k, &v) == 2) sw[k] = v; fclose(f); } else { fprintf(stderr, "ORA_SWITCHES: no file %s\n", p); exit(2); }
    auto on = [&](Rep* r) { char h[16], one[200]; snprintf(h, sizeof h, "%08X", r->va); snprintf(one, sizeof one, "%s:%s", h, r->module);
        for (const char* key : {(const char*)one, (const char*)h, r->module, "all"}) { auto i = sw.find(key); if (i != sw.end()) return i->second != 0; } return false; };
    std::set<u32> taken; unsigned kept = 0, off = 0, behind = 0; Rep** q = &g_rep;
    while (*q) { Rep* r = *q; if (!taken.count(r->va) && on(r)) { taken.insert(r->va); ++kept; q = &r->next; } else { ++(taken.count(r->va) ? behind : off); *q = r->next; } }
    fprintf(stderr, "ORA_SWITCHES: %u bodies the game runs, %u rows off, %u rows behind another body\n", kept, off, behind);
}
'''
ALARM = r'''static int fs_alarm_ms() {
    static const int ms = [] { if (const char* e = getenv("ORA_ALARM_MS")) return atoi(e);
        double l[1] = {0}; const long n = sysconf(_SC_NPROCESSORS_ONLN); const double f = getloadavg(l, 1) == 1 && n > 0 ? l[0] / n : 0;
        const double s = f <= 0.5 ? 1.0 : f >= 2.0 ? 3.0 : 1.0 + (f - 0.5) * (4.0 / 3.0); return (int)(1500 * s); }();
    return ms;
}
'''
def rep(d, f, old, new, count=1):
    assert d[f].count(old) == count, (f, old[:90], d[f].count(old)); d[f] = d[f].replace(old, new)
def patch(g):
    r = 'rt.cpp'; c = 'cmp.cpp'
    rep(g, r, '#include <cstdarg>\n', '#include <cstdarg>\n#include <map>\n#include <set>\n#include <string>\n' + TOP)
    # ORA_SWITCHES=replace.ini of the build: keep for every address only the body the game runs (replace.cpp replace_install: own rows first, then the
    # newest registration; a row is on by its strongest line ADDRESS:module, ADDRESS, module, all). Rows the game leaves off are taken out (the exe runs there).
    rep(g, r, 'void own_first() {', PICK + 'void own_first() { ')
    # the CPU alarm of one run (1.5 s) scaled by the load at start: on a shared, busy host (pctest with shards + Linux host, a40) the same work takes 2-3x the
    # CPU time (SMT, caches), and an alarm there is INFRA, not a finding. ORA_ALARM_MS fixes it by hand.
    rep(g, r, 'static void alarm_in(int ms) {', ALARM + 'static void alarm_in(int ms) {')
    rep(g, r, 'g_running = true; alarm_in(1500);', 'g_running = true; alarm_in(fs_alarm_ms());')
    rep(g, r, 'o->next = g_rep; g_rep = o; } } }', 'o->next = g_rep; g_rep = o; } } fs_game_pick(); }')
    rep(g, r, 'u32 gmalloc(u32 n, bool zero) { ', 'u32 gmalloc(u32 n, bool zero) { if (ori::fsg::on_()) return ori::fsg::alloc(n, zero); ')
    rep(g, r, 'void gfree(u32) {}', 'void gfree(u32 p) { if (ori::fsg::on_()) ori::fsg::release(p, "gfree"); }')
    rep(g, r, 'u32 grealloc(u32 p, u32 n, bool zero) { ', 'u32 grealloc(u32 p, u32 n, bool zero) { if (ori::fsg::on_()) return ori::fsg::realloc_(p, n, zero); ')
    rep(g, r, 'void freeze() { ', 'void freeze() { fsg::frozen = m32(HEAP); fsg::idx.clear(); ')
    rep(g, r, 'static void on_sig(int s, siginfo_t* i, void* uc) {', WATCH + 'static void on_sig(int s, siginfo_t* i, void* uc) {')
    rep(g, r, '    if (w && a >> 32 == 0 && heat((u32)a)) return;\n', SIG + '    if (w && a >> 32 == 0 && heat((u32)a)) return;\n')
    rep(g, r, 'if (n == "HeapAlloc") { ', 'if (n == "HeapAlloc") { fsg::who = m32(c.esp); ')
    rep(g, r, 'if (n == "HeapFree") { const u32 p = a(2); ', 'if (n == "HeapFree") { const u32 p = a(2); if (fsg::on_()) { fsg::who = m32(c.esp); fsg::release(p, "free"); } ')
    rep(g, r, 'if (n == "HeapReAlloc") { ', 'if (n == "HeapReAlloc") { fsg::who = m32(c.esp); ')
    rep(g, r, 'x32::core_fn(0xBD1120)(c); if (g_note_blocks) block_made(c.eax, n); }', 'x32::core_fn(0xBD1120)(c); if (fsg::on_()) fsg::pool_take(c.eax); if (g_note_blocks) block_made(c.eax, n); }')
    rep(g, r, 'static void pool_put(Cpu& c) { ', 'static void pool_put(Cpu& c) { if (fsg::on_()) fsg::pool_put(m32(c.esp + 4), m32(c.esp + 8), "exe pool BD1510"); ')
    rep(g, r, 'extern "C" void ora_block(void* p, unsigned n, int made) { ', 'extern "C" void ora_block(void* p, unsigned n, int made) { if (fsg::on_()) { if (made) fsg::pool_take((u32)(uintptr_t)p); else fsg::pool_put((u32)(uintptr_t)p, n, "C++ pool"); } ')
    # cmp.cpp: case begin, the two runs, the judgement
    rep(g, c, 'static std::string writer(u32 va, u32 wa) {', REPLAY + JUDGE + 'static std::string writer(u32 va, u32 wa) {')
    rep(g, c, 'Cpu c; new_case(va, o.seed * 1000003 + k, c, x.setup, cw); const size_t h0 = snap_start(); g_c0 = c; g_watch = 0;',
        'Cpu c; new_case(va, o.seed * 1000003 + k, c, x.setup, cw); fs_replay(va, k, c); if (ori::fsg::on_()) ori::fsg::begin_case(va, k); const size_t h0 = snap_start(); g_c0 = c; g_watch = 0;')
    rep(g, c, 'int s = run_limited(f, c, BUDGET); g_note_blocks = false; g_exe = g_now;',
        'ori::fsg::side = 1; int s = run_limited(f, c, BUDGET); ori::fsg::side = 0; if (ori::fsg::on_()) ori::fsg::sweep(1); g_note_blocks = false; g_exe = g_now;')
    rep(g, c, 'g_now.clear(); g_note_blocks = true; const int s2 = run(body, b, BUDGET * 4); g_note_blocks = false; g_cpp = g_now; g_ref = nullptr;',
        'g_now.clear(); g_note_blocks = true; ori::fsg::side = 2; const int s2 = run(body, b, BUDGET * 4); ori::fsg::side = 0; g_note_blocks = false; g_cpp = g_now; if (ori::fsg::on_()) { ori::fsg::sweep(2); fs_judge(va, body, &A.log); } g_ref = nullptr;')
    # ORA_ONLY=FILE ("ADDRESS<TAB>module" lines): --all installs exactly these bodies (the ones the game uses), not every registration
    rep(g, c, 'static void install(bool on) { if (g_bodies.empty()) for (Rep* r = x32::g_rep; r; r = r->next) if (x32::core_fn(r->va)) g_bodies.push_back({r->va, r->fn});',
        'static void install(bool on) { if (g_bodies.empty() && getenv("ORA_ONLY")) { FILE* f_ = fopen(getenv("ORA_ONLY"), "r"); char l_[300]; while (f_ && fgets(l_, sizeof l_, f_)) { char m_[200] = ""; u32 v_ = 0; if (sscanf(l_, "%x %199s", &v_, m_) < 2) continue; for (Rep* r = x32::g_rep; r; r = r->next) if (r->va == v_ && !strcmp(r->module, m_) && x32::core_fn(r->va)) { g_bodies.push_back({r->va, r->fn}); break; } } if (f_) fclose(f_); fprintf(stderr, "ORA_ONLY: %u bodies\\n", (u32)g_bodies.size()); } if (g_bodies.empty()) for (Rep* r = x32::g_rep; r; r = r->next) if (x32::core_fn(r->va)) g_bodies.push_back({r->va, r->fn});')
    # begin_case needs the side declarations in cmp.cpp
    rep(g, c, JUDGE.split('\n')[1], JUDGE.split('\n')[1].replace('void sweep(int sd);', 'void sweep(int sd); void begin_case(u32 v, u32 k); bool on_();'))
