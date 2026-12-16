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
TOP = r'''#include <unwind.h>
namespace { struct FsUw { void** b; int n, m; }; _Unwind_Reason_Code fs_uw_cb(_Unwind_Context* c, void* a) { FsUw* u = (FsUw*)a; if (u->n >= u->m) return _URC_END_OF_STACK; u->b[u->n++] = (void*)_Unwind_GetIP(c); return _URC_NO_REASON; } }
static int fs_unwind(void** b, int m) { FsUw u{b, 0, m}; _Unwind_Backtrace(fs_uw_cb, &u); return u.n; }   // no dlopen (glibc backtrace() hung in the handler of this static binary)
static bool fs_host_bt_on() { static const bool on = getenv("ORA_HOST_BT") && atoi(getenv("ORA_HOST_BT")); return on; }   // heapguard HOSTBT (16.12 agent 4)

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
    m32(HEAP) = q + 16 + room; m32(q) = n; m32(q + 4) = LIVE; m32(q + 8) = who; m32(q + 12) = room; memset(&m8(q + 16 + n), 0xFD, room - n); if (zero) memset(&m8(q + 16), 0, n); else { static const int f_ = getenv("ORA_HEAP_FILL") ? (int)strtol(getenv("ORA_HEAP_FILL"), nullptr, 0) : -1; if (f_ >= 0) memset(&m8(q + 16), f_, n); }   /* 16.12: off by default: the exe itself copies never-set heap bytes (padding) and our C++ writes 0 there: 0xCD made 6 false diffs in cap1023h3 */ { static const bool b_ = getenv("ORA_GUARD_BT") != nullptr; if (b_ && side == 2) made_bt[q + 16] = bt(); } return q + 16; }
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
// 16.12 night (agent 5, pool rows): a pool block TAKEN in the run (ring or the pool's bump area, which lies in an old heap block) is the side's own:
// the two sides take different sizes in a different order, so the same address is another block on each side. Such a give-back is checked inside the
// side (taken with n bytes, given back with m: wrong ring) and left out of the exe-vs-C++ owner / size lists, which are for blocks older than the run.
std::map<u32, u32> took[3];
void pool_put(u32 p, u32 n, const char* how) {
    if (!p) return; { auto t = took[side].find(p); if (t != took[side].end()) { const u32 m = t->second; took[side].erase(t); if (m != n && m != 0xFFFFFFFFu) note(side, 0, 0, "%s: %08X SIZE MISMATCH inside one run: taken with %u bytes, given back with %u (wrong ring class)", how, p, m, n); } else { frees[side].push_back({'p', p}); psz[side].push_back({p, n}); } } if (!inheap(p)) return;
    if (pooled[side].count(p)) { note(side, 0, 0, "%s: %08X given back to the pool TWICE (%u bytes, first %u bytes)", how, p, n, pooled[side][p]); return; } pooled[side][p] = n;
    if (inheap(p)) { const u32 b = containing(p); if (b && m32(b - 12) == DEAD) note(side, 0, 0, "%s: %08X given back to the pool lies in a FREED heap block %08X", how, p, b); } }
void pool_take(u32 p, u32 n) { if (p) { pooled[side].erase(p); took[side][p] = n; } }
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
void begin_case(u32 v, u32 k) { va = v; kcase = k; for (int s = 0; s < 3; ++s) { finds[s].clear(); ranges[s].clear(); frees[s].clear(); pooled[s].clear(); freer[s].clear(); psz[s].clear(); took[s].clear(); } side = 0; sweep_(0, true); top0 = m32(HEAP); }
void sweep(int sd) { sweep_(sd, false); }
std::string kind_of_(const std::string& s) { static const char* K[] = {"DOUBLE FREE", "NOT A LIVE GUEST BLOCK", "OVERWRITTEN", "OVERRUN", "WRITE AFTER FREE", "TWICE", "FREED heap block", "SIZE MISMATCH"}; for (const char* k : K) if (s.find(k) != std::string::npos) return k; return "OTHER"; }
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
REPCHK = r"""
} extern "C" int mprotect(void*, size_t, int) noexcept; extern "C" void* mmap(void*, size_t, int, int, int, long) noexcept; extern "C" void* sbrk(long) noexcept;
// ORA_HEAP_HIGH=1 (16.12, test): a PROT_NONE page right at the program break makes brk() fail, so glibc's malloc takes its memory with mmap (above 4 GB in this
// static binary) and the judge's own heap is out of reach of wild guest writes. Off by default until an A/B shows no row needs a host heap address below 4 GB.
// ORA_TRAP_HOST=1 (16.12): with the trap core.a (trap/make_trap_rt.sh) every exe access into the judge's own writable memory goes to fs_wild(): logged, then
// a guest fault at 0xFFFFF000. Ranges: [__data_start, LOW 0x7C000000) and [LOW + LOWN, 0xC0000000) (LOW = the C++'s stack: its locals are passed to exe code).
extern "C" { extern char __data_start[]; unsigned fs_trap_lo1 = 0, fs_trap_n1 = 0, fs_trap_lo2 = 0, fs_trap_n2 = 0;
  unsigned char* fs_wild(unsigned a) { static int n = 0; if (n++ < 4) fprintf(stderr, "wild: an exe access at %08X hit the judge's own memory; the case faults at FFFFF000\n", a); return (unsigned char*)(uintptr_t)0xFFFFF000u; } }
static const int fs_trap_arm = [] { if (!getenv("ORA_TRAP_HOST") || !atoi(getenv("ORA_TRAP_HOST"))) return 0; const unsigned d_ = (unsigned)(uintptr_t)__data_start;   // 16.12 agent 4: also when the image is linked lower (JTEXT)
    if (d_ < ori::LOW) { fs_trap_lo1 = d_; fs_trap_n1 = ori::LOW - d_; fs_trap_lo2 = ori::LOW + ori::LOWN; fs_trap_n2 = 0xA1000000u - fs_trap_lo2;   /* 16.12 agent 4: 0xA1000000.. is cmp.cpp mark_(): made-up answered results the judge gives memory (world.cpp g_given), not judge memory (2 false diffs 00B540B0/00B544F0) */ }
    else { fprintf(stderr, "ORA_TRAP_HOST: the judge's data %08X lies above LOW %08X (image too large for 0x70000000: link with JTEXT=0x60000000)\n", d_, ori::LOW); exit(3); } return 1; }();
static const int fs_heap_high = [] { if (!getenv("ORA_HEAP_HIGH") || !atoi(getenv("ORA_HEAP_HIGH"))) return 0; const uintptr_t b = ((uintptr_t)sbrk(0) + 4095) & ~(uintptr_t)4095;
    void* m = mmap((void*)b, 1u << 20, 0, 0x22 | 0x100000, -1, 0); fprintf(stderr, "ORA_HEAP_HIGH: break %p blocked (%s)\n", (void*)b, m == (void*)b ? "ok" : "failed"); return 1; }();
namespace ori {
// 16.12 evening (agent 3): the judge's statics lie below 4 GB (linked at 0x70000000, C++ addressOf() must fit in u32), so a guest pointer can reach them: in
// 009C7300 (and 6 more of 1,500 rows) the EXE side calls through a made-up object whose ecx points into a `rows` Rep array (game::xmenu588640e rows at
// 0x7999AE60) and writes there; the Rep list breaks and batch.cpp age() faults later ("died signal 11"). Every run now checks the Rep nodes (a copy taken at
// the first run, fields compared) and puts back what a run changed; the first time per process it prints "repcheck" with the run and the side.
// ORA_REPCHECK=0 off; =2 also makes their pages read-only during each run (slow; the writer then faults inside its case: debugging only).
void fs_rep_check(u32 va, u32 k, int side) {
    static const int on = getenv("ORA_REPCHECK") ? atoi(getenv("ORA_REPCHECK")) : 1; if (!on) return;
    // the copy lives in an mmap block (above 4 GB in this static binary): a wild guest write that reaches the judge's malloc heap (below 4 GB) cannot hit it
    // and its address and length are not kept in a static either (the judge's statics are what gets hit): a fixed block at 0x5F0000000000, word 0 = count
    struct Snap { x32::Rep* at; x32::Rep was; }; static bool told = false; static u32 runs = 0; static std::vector<uintptr_t> pages;
    static const uintptr_t BASE = 0x5F0000000000ull; static const size_t CAP = 1u << 26;
    if (side == 8 && !told && runs == 0) { void* m = mmap((void*)BASE, CAP, 3, 0x22 | 0x100000 /* MAP_FIXED_NOREPLACE */, -1, 0); (void)m; }   // EEXIST later: already there
    size_t* cnt = (size_t*)BASE; Snap* snap_ = (Snap*)(BASE + 64); const size_t nsnap = *cnt;
    struct View { Snap* b; size_t n; Snap* begin() const { return b; } Snap* end() const { return b + n; } bool empty() const { return !n; } } snap{snap_, nsnap};

    if (side == 9) ++runs;
    if (snap.empty()) { size_t n = 0; for (x32::Rep* r = x32::g_rep; r && 64 + (n + 1) * sizeof(Snap) < CAP; r = r->next) snap_[n++] = {r, *r}; *cnt = n; snap.n = n; if (on != 2) return; }
    if (on == 2 && !snap.empty() && (side == 8 || side == 9)) {
        if (pages.empty()) { for (auto& q : snap) pages.push_back((uintptr_t)q.at & ~(uintptr_t)4095); std::sort(pages.begin(), pages.end()); pages.erase(std::unique(pages.begin(), pages.end()), pages.end()); }
        for (uintptr_t pg : pages) ::mprotect((void*)pg, 4096, side == 8 ? 1 : 3); }
    if (side == 8) return;
    for (auto& q : snap) if (q.at->va != q.was.va || q.at->module != q.was.module || q.at->name != q.was.name || q.at->fn != q.was.fn || q.at->next != q.was.next) {   // fields only: the padding after va is not copied
        if (!told) { told = true; fprintf(stderr, "repcheck run %u (fn %08X status %u, side %d): a run wrote into the judge's Rep node at %p (va %08X %s); put back\n", runs, va, k, side, (void*)q.at, q.was.va, q.was.name ? q.was.name : "?");
            const unsigned char *n_ = (const unsigned char*)q.at, *o_ = (const unsigned char*)&q.was; fprintf(stderr, "repcheck was/now:"); for (size_t i = 0; i < sizeof(x32::Rep); ++i) if (n_[i] != o_[i]) fprintf(stderr, " +%zu %02X/%02X", i, o_[i], n_[i]); fprintf(stderr, "\n"); }
        *q.at = q.was; } }
"""
DTOR = r"""
std::vector<u32> fs_net(const std::vector<u32>& v) {
    static const bool on = !getenv("ORA_POOL_NET") || atoi(getenv("ORA_POOL_NET")) != 0; if (!on) return v;
    std::map<u32, int> taken; for (u32 w : v) if (w >> 31) ++taken[w & 0x7FFFFFFF];
    std::vector<u32> r; for (u32 w : v) if (!(w >> 31) && taken[w] > 0) --taken[w]; else if (!(w >> 31)) r.push_back(w);
    for (auto& t : taken) for (int i = 0; i < t.second; ++i) r.push_back(t.first | 0x80000000u); return r; }

bool fs_deleting_dtor(u32 va) {   // exe code of a scalar deleting destructor: test byte [esp+N],1 and a call of operator delete 0xBF65AC in the first 64 bytes
    if (!readable(va) || !readable(va + 63)) return false; bool test = false, del = false;
    for (u32 i = 0; i + 5 <= 64; ++i) { if (m8(va + i) == 0xF6 && m8(va + i + 1) == 0x44 && m8(va + i + 2) == 0x24 && m8(va + i + 4) == 0x01) test = true;
        if (m8(va + i) == 0xE8 && va + i + 5 + m32(va + i + 1) == 0xBF65ACu) del = true; }
    const bool first = m8(va) == 0xF6 && m8(va + 1) == 0x44 && m8(va + 2) == 0x24 && m8(va + 4) == 0x01;   // starts with the "free me too?" test
    return first || (test && del); }
"""
STACKFILL = r"""
__attribute__((noinline)) static void fs_stack_fill(u32 k) {   // 64 KB of host stack below this frame get 0xA5 / 0x5A / 0xFF / 0x00 by case
    static const bool on = !getenv("ORA_STACK_FILL") || atoi(getenv("ORA_STACK_FILL")) != 0; if (!on) return;
    static const unsigned char pat[4] = {0xA5, 0x5A, 0xFF, 0x00}; volatile unsigned char* p = (volatile unsigned char*)__builtin_alloca(65536); memset((void*)p, pat[k & 3], 65536); p[0] = p[0]; }
"""
def rep(d, f, old, new, count=1):
    assert d[f].count(old) == count, (f, old[:90], d[f].count(old)); d[f] = d[f].replace(old, new)
HOSTBT = r'''    if ((s == SIGSEGV || s == SIGBUS) && fs_host_bt_on() && ((a >= 0x60000000ull && a < 0xC0000000ull) || (a >> 40) == 0x5F)) { static int nbt = 0; if (nbt++ < 6) {
        void* bt_[48]; const int nb_ = fs_unwind(bt_, 48); char l_[160]; int m_ = snprintf(l_, sizeof l_, "hostbt: %s at %llx rip %llx guest block %X running %d; frames:", w ? "write" : "read", (unsigned long long)a, (unsigned long long)u->uc_mcontext.gregs[REG_RIP], x32::g_at, (int)g_running);
        (void)!write(2, l_, m_); for (int b_ = 0; b_ < nb_; ++b_) { m_ = snprintf(l_, sizeof l_, " %llx", (unsigned long long)(uintptr_t)bt_[b_]); (void)!write(2, l_, m_); } (void)!write(2, "\n", 1); } }
'''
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
    # ORA_HOST_BT=1 (16.12 agent 4): a fault whose address is judge memory (image/statics/malloc heap 0x60000000..0xC0000000) or a Rep copy page
    # (ORA_REPCHECK=2, 0x5F00_0000_0000): print the host backtrace (raw addresses; addr2line -f -C -e judge) and the guest block, then go on as before
    rep(g, r, '    if (!g_running) { signal(s, SIG_DFL);', HOSTBT + '    if (!g_running) { signal(s, SIG_DFL);')
    rep(g, r, 'if (n == "HeapAlloc") { ', 'if (n == "HeapAlloc") { fsg::who = m32(c.esp); ')
    rep(g, r, 'if (n == "HeapFree") { const u32 p = a(2); ', 'if (n == "HeapFree") { const u32 p = a(2); if (fsg::on_()) { fsg::who = m32(c.esp); fsg::release(p, "free"); } ')
    rep(g, r, 'if (n == "HeapReAlloc") { ', 'if (n == "HeapReAlloc") { fsg::who = m32(c.esp); ')
    rep(g, r, 'x32::core_fn(0xBD1120)(c); if (g_note_blocks) block_made(c.eax, n); }', 'x32::core_fn(0xBD1120)(c); if (fsg::on_()) fsg::pool_take(c.eax, n); if (g_note_blocks) block_made(c.eax, n); }')
    rep(g, r, 'static void pool_put(Cpu& c) { ', 'static void pool_put(Cpu& c) { if (fsg::on_()) fsg::pool_put(m32(c.esp + 4), m32(c.esp + 8), "exe pool BD1510"); ')
    rep(g, r, 'extern "C" void ora_block(void* p, unsigned n, int made) { ', 'extern "C" void ora_block(void* p, unsigned n, int made) { if (fsg::on_()) { if (made) fsg::pool_take((u32)(uintptr_t)p, n); else fsg::pool_put((u32)(uintptr_t)p, n, "C++ pool"); } ')
    # cmp.cpp: case begin, the two runs, the judgement
    rep(g, c, 'static std::string writer(u32 va, u32 wa) {', REPLAY + JUDGE + 'static std::string writer(u32 va, u32 wa) {')
    # 16.12 (mutation trust): a vtable whose entries lie outside the exe image (captured D3D / proxy objects, 0x1000xxxx) is a vtable too: the stdcall
    # COM call there takes the object as argument 1 and ecx means nothing (lockLevel/unlockLevel/lockBuffer/unlockBuffer of the B10.23 replay: false diffs)
    rep(g, c, '(u32)m32(m32(p)) - STUB < 0x40000; };', '((u32)m32(m32(p)) - STUB < 0x40000 || ((u32)m32(m32(p)) >= IMAGE_END && (u32)m32(m32(p)) < 0x80000000u)); };')
    # uninit oracle: before the C++ run the host stack below it is filled with a pattern that changes with the case (ORA_STACK_FILL=0 turns it off);
    # rows are compiled with -ftrivial-auto-var-init=pattern (build_judge.sh), so a local the C++ forgot to set reads 0xFE.. / the fill, never the exe's value
    rep(g, c, 'static std::string writer(u32 va, u32 wa) {', STACKFILL + DTOR + REPCHK + 'static std::string writer(u32 va, u32 wa) {')
    # 16.12 pool: the judge compared the multiset of pool operations exactly; our C++ often skips a TEMPORARY string the exe makes and frees in the same
    # call (365 rows "only the exe gives back a block of 7 bytes, exe 6, C++ 2"). Now a take of n bytes and a give-back of n bytes on the same side cancel
    # (a block that lived only inside the call); what is left (kept blocks, frees of older blocks) is still compared. ORA_POOL_NET=0: the old exact rule.
    rep(g, c, 'auto p = A.pool, q = B.pool;', 'std::vector<u32> fs_net(const std::vector<u32>&); auto p = fs_net(A.pool), q = fs_net(B.pool);')
    # 16.12 (lane B, B10.23 U3: delete_terrain 403C60, delete_broad_phase 4043D0, ...): a SCALAR DELETING DESTRUCTOR of the exe (first instruction
    # test byte [esp+4],1 = "free me too?") puts the base class vtable at this+0 and then frees `this` or hands it back to the caller as dead storage. That
    # store is dead (the object's life is over; nothing may call through it), so when our C++ leaves this+0 as it was and the exe's value is a vtable
    # (a pointer into the image whose first entry is exe code), that one word is not compared. Anything else in the object still is. Test: fsjudge_dtor_test.
    rep(g, c, '    u32 d; if (first_diff(d, std::max(pa, own_args(va)), tol)) {', '''    { bool fs_deleting_dtor(u32); static const bool dt_on = !getenv("ORA_DTOR_RULE") || atoi(getenv("ORA_DTOR_RULE")) != 0; const u32 t = g_c0.ecx;
      if (dt_on && fs_deleting_dtor(va) && t >= 0x10000 && readable(t)) {
        const u32 e = word(1, t); if (word(2, t) == word(0, t) && e != word(0, t) && e >= 0x400000 && e < IMAGE_END && readable(e) && (u32)m32(e) - T0 < T1 - T0) g_skip.insert(t); } }
    u32 d; if (first_diff(d, std::max(pa, own_args(va)), tol)) {''')
    rep(g, c, 'Cpu c; new_case(va, o.seed * 1000003 + k, c, x.setup, cw); const size_t h0 = snap_start(); g_c0 = c; g_watch = 0;',
        'Cpu c; new_case(va, o.seed * 1000003 + fs_cmp_k(va, k), c, x.setup, cw); fs_replay(va, k, c); fs_cmp_apply(va, k, c); if (ori::fsg::on_()) ori::fsg::begin_case(va, k); const size_t h0 = snap_start(); g_c0 = c; g_watch = 0;')
    rep(g, c, 'int s = run_limited(f, c, BUDGET); g_note_blocks = false; g_exe = g_now;',
        'ori::fsg::side = 1; fs_cmp_begin(c.esp); int s = run_limited(f, c, BUDGET); fs_cmp_end(va, k); ori::fsg::side = 0; if (ori::fsg::on_()) ori::fsg::sweep(1); g_note_blocks = false; g_exe = g_now;')
    rep(g, c, 'g_now.clear(); g_note_blocks = true; const int s2 = run(body, b, BUDGET * 4); g_note_blocks = false; g_cpp = g_now; g_ref = nullptr;',
        'g_now.clear(); g_note_blocks = true; ori::fsg::side = 2; fs_stack_fill(k); const int s2 = run(body, b, BUDGET * 4); ori::fsg::side = 0; g_note_blocks = false; g_cpp = g_now; if (ori::fsg::on_()) { ori::fsg::sweep(2); fs_judge(va, body, &A.log); } g_ref = nullptr;')
    # 16.12 evening (pool rule, agent 3): the CRT heap hooks wrote a take as m32(esp + 4) | bit 31 at 0xBF9F1A - a label INSIDE the allocator, where
    # esp + 4 is not the size (B10.23: 214 rows "only the exe takes a block of 9098400 bytes" = 0x8AD4A0, a code address) - and a give-back as 0x7FFFFFFF,
    # so the net rule never paired them. Both now carry the real block size: a heap block made and freed in the same call cancels like
    # a pool block; a heap block kept (or freed only on one side) is still compared. ORA_POOL_DEBUG=1 prints both lists of every compared case.
    # the size is the one asked (esp + 4) when it fits the block the call returned (guest heap header at p - 16 holds it rounded up to 16; at 0xBF9F1A
    # esp + 4 is sometimes a code address), else the header's; the give-back's size from the block it frees: a heap block
    # made and freed in the call nets out, a kept block of another size (operator_new(n - 4): mutation class heap) still shows. Not a guest heap block: 0x7FFFFFFF.
    rep(g, r, 'static void heap_take(Cpu& c) { g_pool.push_back(m32(c.esp + 4) | 0x80000000u); x32::core_fn(0xBF9F1A)(c); }',
        'static u32 fs_hsize(u32 p) { return p >= ori::HEAP + 16 && p < ori::HEAP + ori::HEAPN && !(p & 7) && m32(p - 16) < 0x1000000u ? (u32)m32(p - 16) : 0x7FFFFFFFu; }\n'
        'static std::map<u32, u32> g_hsz;   // block -> size asked, for the give-back of a block taken in the same run (cleared with g_pool by run())\n'
        'void fs_hsz_clear() { g_hsz.clear(); }\n'
        'static void heap_take(Cpu& c) { const u32 ask = m32(c.esp + 4); x32::core_fn(0xBF9F1A)(c); u32 n = fs_hsize(c.eax); if (n != 0x7FFFFFFFu && ask <= n && ask + 16 >= n) n = ask; if (g_hsz.size() > 4096) g_hsz.clear(); g_hsz[c.eax] = n; g_pool.push_back(n | 0x80000000u); }')
    rep(g, r, 'static void heap_put(Cpu& c) { if (m32(c.esp + 4)) g_pool.push_back(0x7FFFFFFFu);', 'static void heap_put(Cpu& c) { if (const u32 p_ = m32(c.esp + 4)) { const auto i_ = g_hsz.find(p_); g_pool.push_back(i_ != g_hsz.end() ? i_->second : fs_hsize(p_)); if (i_ != g_hsz.end()) g_hsz.erase(i_); }')
    rep(g, c, 'auto p = fs_net(A.pool), q = fs_net(B.pool);', 'auto p = fs_net(A.pool), q = fs_net(B.pool); if (getenv("ORA_POOL_DEBUG")) { fprintf(stderr, "pooldbg exe"); for (u32 w : A.pool) fprintf(stderr, " %c%X", w >> 31 ? \'+\' : \'-\', w & 0x7FFFFFFF); fprintf(stderr, " | C++"); for (u32 w : B.pool) fprintf(stderr, " %c%X", w >> 31 ? \'+\' : \'-\', w & 0x7FFFFFFF); fprintf(stderr, "\\n"); }')
    # 16.12 evening (mutation class conv, agent 3): a call whose C++ ecx is 0 counted as "stdcall through a vtable" whenever argument 1 was the same, so a
    # lost ecx (call(f, 0, ..) for a thiscall) was never compared (conv misses 00A49180, 005E4490). Now only: argument 1 is an object with a vtable and
    # the exe's ecx is not one (ORA_COM_LOOSE=1: the old rule).
    # 16.12 later: that was too tight for interface calls of our C++ (callInterface: stdcall, object = argument 1, ecx 0) where the exe happens to leave
    # another object in ecx (00A82C60 FMOD, 00B5F9B0 D3D: false diffs). Now: C++ ecx 0 is COM when the called address is an entry of argument 1's vtable
    # (the call went through the object in argument 1); a thiscall that lost its ecx calls through the ecx object's vtable and is still compared.
    rep(g, c, '(!y.ecx || (vt(x.a[0]) && !vt(x.ecx)));', '((!y.ecx && (getenv("ORA_COM_LOOSE") || [&] { if (!vt(x.a[0])) return false; const u32 t_ = m32(x.a[0]); for (u32 s_ = 0; s_ < 256; ++s_) { if (!readable(t_ + 4 * s_)) break; if (m32(t_ + 4 * s_) == x.t) return true; } return false; }())) || (vt(x.a[0]) && !vt(x.ecx)));')
    # 16.12 late (agent 4, mutation offby1/conv): a compare whose register operand came from an ANSWERED callee's result had no start word to edit (W empty:
    # skipped). The exe run now logs every answered result by (callee, occurrence) - the key is the same in both runs (g_times restarts per run) - and the
    # compare-guided odd case forces that one answer to the compared value, -1 or +1 (ORA_CMP_ANS=0 off).
    rep(g, c, 'static bool g_marking = false;', 'static std::vector<std::array<u32, 3>> g_ans_log, g_ans_prev; static u32 g_force_t = ~0u, g_force_o = 0, g_force_v = 0; static bool g_cmp_rec_ans = false;\nstatic bool g_marking = false;')
    rep(g, c, '      for (const auto& x : g_fixed) if (x[0] == t && (x[1] == o || x[1] == ALWAYS)) e = x[2];', '      for (const auto& x : g_fixed) if (x[0] == t && (x[1] == o || x[1] == ALWAYS)) e = x[2]; if (g_force_t == t && g_force_o == o) e = g_force_v; else if (g_cmp_rec_ans && q.res != "-" && !f && g_ans_log.size() < 512) g_ans_log.push_back({t, o, e});')
    rep(g, c, 'g_pool.clear(); g_depth = 0;', 'g_pool.clear(); { void fs_hsz_clear(); fs_hsz_clear(); } g_depth = 0;')
    rep(g, c, 'fs_cmp_end(va, k); ori::fsg::side = 0;', 'fs_cmp_end(va, k); { void fs_rep_check(u32, u32, int); fs_rep_check(va, k, 1); } ori::fsg::side = 0;')
    rep(g, c, 'fs_judge(va, body, &A.log); } g_ref = nullptr;', 'fs_judge(va, body, &A.log); } { void fs_rep_check(u32, u32, int); fs_rep_check(va, k, 2); } g_ref = nullptr;')
    rep(g, c, 'const int s = enter(f, c, g_slow ? 0 : budget); x32::g_hook = 0; return s; }', '{ void fs_rep_check(u32, u32, int); fs_rep_check((u32)(uintptr_t)f, 0, 8); } const int s = enter(f, c, g_slow ? 0 : budget); x32::g_hook = 0; { void fs_rep_check(u32, u32, int); fs_rep_check((u32)(uintptr_t)f, (u32)s, 9); } return s; }')
    # ORA_ONLY=FILE ("ADDRESS<TAB>module" lines): --all installs exactly these bodies (the ones the game uses), not every registration
    rep(g, c, 'static void install(bool on) { if (g_bodies.empty()) for (Rep* r = x32::g_rep; r; r = r->next) if (x32::core_fn(r->va)) g_bodies.push_back({r->va, r->fn});',
        'static void install(bool on) { if (g_bodies.empty() && getenv("ORA_ONLY")) { FILE* f_ = fopen(getenv("ORA_ONLY"), "r"); char l_[300]; while (f_ && fgets(l_, sizeof l_, f_)) { char m_[200] = ""; u32 v_ = 0; if (sscanf(l_, "%x %199s", &v_, m_) < 2) continue; for (Rep* r = x32::g_rep; r; r = r->next) if (r->va == v_ && !strcmp(r->module, m_) && x32::core_fn(r->va)) { g_bodies.push_back({r->va, r->fn}); break; } } if (f_) fclose(f_); fprintf(stderr, "ORA_ONLY: %u bodies\\n", (u32)g_bodies.size()); } if (g_bodies.empty()) for (Rep* r = x32::g_rep; r; r = r->next) if (x32::core_fn(r->va)) g_bodies.push_back({r->va, r->fn});')
    # begin_case needs the side declarations in cmp.cpp
    rep(g, c, JUDGE.split('\n')[1], JUDGE.split('\n')[1].replace('void sweep(int sd);', 'void sweep(int sd); void begin_case(u32 v, u32 k); bool on_();'))
