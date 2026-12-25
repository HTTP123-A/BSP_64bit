// mem.cpp - guest memory below 4 GB. Small blocks: size classes with a lock each, from 1 MB chunks; big ones: own pages. A 16-byte header keeps size + mark.
#include "guest.h"
#define NOMINMAX
#include <windows.h>
namespace x32 {
#if defined(BSP_MEM_CHECK)   // player.py --checked (memguard): watch/mem_check.cpp checks every load and store against the pages given out here
extern "C" void mem_check_reserved(u32 from, u32 bytes); extern "C" void mem_check_given(u32 from, u32 bytes, int on); extern "C" void mem_check_hooks(void (*log)(const char*), u32 (*where)());
static void mc_log(const char* line) { glog("%s", line); }
static u32 mc_where() { Cpu* c = cur(); return c && c->esp ? m32(c->esp) : 0; }   // the last guest return address, as the fault log has it
__declspec(noinline) static void mem_check_plant() { volatile u32 zero = 0; m32(zero + 0x10) = 0x4D43; }   // G64_MEMCHECK_PLANT=1: the log must name x32::mem_check_plant, then the write faults (the run ends)
#define MC(x) x
#else
#define MC(x)
#endif
#if defined(BSP_ASAN)
#include <sanitizer/asan_interface.h>
#define GA_FRESH(p, n) ASAN_UNPOISON_MEMORY_REGION(gp(p), (n))   // pages given out again: no poison of an earlier heap block stays on them
#else
#define GA_FRESH(p, n) ((void)0)
#endif
// ---- pages. Every free piece of 16 MB and more below 3.5 GB is reserved once; we choose every address in them and Windows only commits. On 14 Dec 2026 several new threads called VirtualAlloc2 with an address
// range at the same moment and one of them never came back from the kernel (the others waited behind it for ever), so: no search by Windows, and one call at a time.
// Windows' own page at 7FFE0000 cuts the space in two: 1,791 MB below 2 GB and 1,536 MB above. The upper part is used only when the lower one has no room (the game is linked for large addresses).
// Until TRAIN3 only the lower one was there: IJN38 needed 1,756 MB of it. Test: environment G64_LOW_MB=300 gives the lower part only that much, so that most blocks lie above 2 GB.
static const u32 GR = 0x10000, LOWEST = 0x10000000u, END = 0xE0000000u, NG = (END - LOWEST) / GR, HOLE = 2;
static SRWLOCK g_pl = SRWLOCK_INIT; static u32 g_base, g_low, g_low_room, g_room, g_hint, g_len[NG], g_used, g_most, g_high, g_most_high; static u8 g_use[NG];   // g_len: granules of the block that starts here; g_use: 1 = taken, HOLE = not ours; g_low: granules below 2 GB, g_low_room: those of them that are ours
static void reserve_pages() {
#if !defined(_WIN32)
    uintptr_t hole_at; size_t hole_n; void* const hole = w32vm::holdDriverHole(hole_at, hole_n);   // Linux: GPU drivers need room below 2 GB (clean/linux/boot/inc/windows.h)
    if (hole_n) glog("guest memory: driver hole %08X + %u MB%s", (u32)hole_at, (u32)(hole_n >> 20), hole ? "" : " (mapped already)");
#endif
    memset(g_use, HOLE, NG); MEMORY_BASIC_INFORMATION m; const u32 two = (0x80000000u - LOWEST) / GR; u32 low = two, in_low = 0; if (const char* q = getenv("G64_LOW_MB")) low = (u32)atoi(q) * 16;
    for (u64 a = LOWEST; a < END && VirtualQuery((void*)a, &m, sizeof m);) {
        const u64 b = (a + GR - 1) & ~(u64)(GR - 1), e = (u64)m.BaseAddress + m.RegionSize, f = (e < END ? e : END) & ~(u64)(GR - 1);
        if (m.State == MEM_FREE && f > b && f - b >= 0x1000000) { if (VirtualAlloc((void*)b, f - b, MEM_RESERVE, PAGE_NOACCESS)) {
            glog("guest memory: reserved %08X + %llu MB", (u32)b, (f - b) >> 20); const u32 k = u32((b - LOWEST) / GR), n = u32((f - b) / GR); memset(g_use + k, 0, n); g_room += n;
            for (u32 x = k; x < k + n; ++x) if (x < two) { if (in_low < low) ++in_low; else { g_use[x] = HOLE; --g_room; } }
            MC(for (u32 x = k; x < k + n; ++x) if (g_use[x] != HOLE) mem_check_reserved(LOWEST + x * GR, GR);) } else glog("guest memory: %08X + %llu MB refused, error %lu", (u32)b, (f - b) >> 20, GetLastError()); }
        a = e; }
#if !defined(_WIN32)
    w32vm::releaseDriverHole(hole, hole_n);
#endif
    MC(mem_check_hooks(mc_log, mc_where);)
    MC(if (getenv("G64_MEMCHECK_PLANT")) mem_check_plant();)
    if (g_room < 0x6000) gstop(nullptr, "only %u MB below 3.5 GB", g_room / 16); g_low = two; g_low_room = in_low; g_base = LOWEST;
}
u32 gpages(u32 bytes, u32 at, bool commit, u32 protect) {
    if (at) { const u32 r = (u32)(uintptr_t)VirtualAlloc(gp(at), bytes, MEM_RESERVE | (commit ? MEM_COMMIT : 0), protect); MC(if (r) mem_check_given(r, bytes, 1);) if (r) GA_FRESH(r, bytes); return r; }
    if (!bytes || bytes > END - LOWEST) return 0; const u32 n = u32(((u64)bytes + GR - 1) / GR); u32 r = 0;
    AcquireSRWLockExclusive(&g_pl); if (!g_base) reserve_pages();
    for (int pass = 0; pass < 3 && !r; ++pass) {                     // below 2 GB from the last place on, then from its start, then above 2 GB
        const u32 end = pass == 2 ? NG : g_low; for (u32 k = pass == 2 ? g_low : pass ? 0 : g_hint; k + n <= end;) { if (g_use[k]) { k += g_len[k] ? g_len[k] : 1; continue; } u32 f = 1; while (f < n && !g_use[k + f]) ++f; if (f < n) { k += f; continue; }
            r = g_base + k * GR; if (commit && !VirtualAlloc(gp(r), bytes, MEM_COMMIT, protect)) { glog("guest memory: Windows gives no %u KB at %08X, error %lu", bytes >> 10, r, GetLastError()); r = 0; pass = 3; break; }
            memset(g_use + k, 1, n); g_len[k] = n; MC(mem_check_given(r, n * GR, 1);) GA_FRESH(r, n * GR); if (pass == 2) { g_high += n; if (g_high > g_most_high) g_most_high = g_high; } else g_hint = k + n < g_low * 3 / 4 ? k + n : 0; g_used += n; if (g_used > g_most) g_most = g_used; break; } }
    static int said; if (!r && said < 20) { ++said; glog("guest memory: NO ROOM for %u KB, %u of %u MB in use", bytes >> 10, g_used / 16, g_room / 16); }
    ReleaseSRWLockExclusive(&g_pl); return r;
}
bool gpages_free(u32 p) {                                            // false: not the start of a block of gpages
    AcquireSRWLockExclusive(&g_pl); const u32 k = (p - g_base) / GR; const bool ok = g_base && p >= g_base && !((p - g_base) % GR) && k < NG && g_len[k];
    if (ok) { const u32 n = g_len[k]; VirtualFree(gp(p), (SIZE_T)n * GR, MEM_DECOMMIT); MC(mem_check_given(p, n * GR, 0);) memset(g_use + k, 0, n); g_len[k] = 0; g_used -= n; if (k >= g_low) g_high -= n; }
    ReleaseSRWLockExclusive(&g_pl); return ok;
}
int gpages_at(u32 a, u32& base, u32& bytes) {                        // 0 = not our range, 1 = free (bytes = up to the next block), 2 = in a block
    if (!g_base || a < g_base || (a - g_base) / GR >= NG) return 0; AcquireSRWLockShared(&g_pl); u32 k = (a - g_base) / GR, e = k; int r = 1;
    if (g_use[k] == HOLE) r = 0; else if (g_use[k]) { while (!g_len[k]) --k; bytes = g_len[k] * GR; r = 2; } else { while (e < NG && !g_use[e]) ++e; bytes = (e - k) * GR; } if (r) base = g_base + k * GR; ReleaseSRWLockShared(&g_pl); return r;
}
void gpages_report() { glog("guest memory: %u MB in use, most %u MB, of %u MB; above 2 GB most %u MB", g_used / 16, g_most / 16, g_room / 16, g_most_high / 16); }
bool gpages_short() {                                                // asks for the part below 2 GB: the part above it is only the reserve
    AcquireSRWLockShared(&g_pl); const bool r = g_base && g_used - g_high + 256 * 16 > g_low_room; ReleaseSRWLockShared(&g_pl); return r;
}
u32 ga(const void* p) { const u64 a = (u64)p; if (a >> 32) gstop(cur(), "host pointer %p cannot be a guest address", p); return (u32)a; }
struct Head { u32 size, cls, mark, next; };   // before every block
#if defined(BSP_ASAN)   // memguard (Linux ASan flavour, asan_build.sh): the guest heap tells the address sanitizer which bytes are a live block.
// Poisoned: every head, the slack of a block behind its size (rounded up to 4: the exe's own strlen / memcpy read whole aligned words), the unused rest
// of a 1 MB chunk, every freed block. Freed small blocks wait in a quarantine (G64_ASAN_QUARANTINE_MB, default 64) before they are given again, so a
// use after free hits a poisoned block. The allocator itself is not instrumented (it writes the poisoned heads). Big blocks go back to gpages_free (decommitted: a fault).
#include <sanitizer/asan_interface.h>
#define GA_NOSAN __attribute__((no_sanitize_address))
static inline void ga_poison(u32 p, u32 n) { if (n) ASAN_POISON_MEMORY_REGION(gp(p), n); }
static inline void ga_live(u32 p, u32 n, u32 room) { const u32 k = (n + 3) & ~3u; ASAN_UNPOISON_MEMORY_REGION(gp(p), k < room ? k : room); if (k < room) ga_poison(p + k, room - k); }
#else
#define GA_NOSAN
static inline void ga_poison(u32, u32) {}
static inline void ga_live(u32, u32, u32) {}
#endif
static const u32 LIVE = 0x4C495645, DEAD = 0x44454144, NC = 40, BIG = 0xFFFF;
static struct alignas(64) { SRWLOCK l; u32 free, cut, end; } g_c[NC];
static u32 cls(u32 n, u32& room) {            // 16-byte steps to 256, then 4 steps per doubling, to 32 KB
    if (n <= 256) { const u32 k = n ? (n + 15) / 16 : 1; room = k * 16; return k - 1; }
    u32 k = 16, r = 256; for (;;) for (u32 s = 1; s <= 4; ++s, ++k) { if (n <= r + r * s / 4) { room = r + r * s / 4; return k; } if (s == 4) { r *= 2; if (r >= 16384) return BIG; } }
}
GA_NOSAN u32 gmalloc(u32 n, bool zero) {
    u32 room = 0; const u32 k = cls(n, room);
    if (k == BIG) { const u32 b = gpages(n + 0x1000); if (!b) return 0; auto* h = gp<Head>(b + 0xFF0); *h = {n, BIG, LIVE, b}; ga_poison(b, 0x1000); ga_live(b + 0x1000, n, ((n + 0x1000 + 0xFFFF) & ~0xFFFFu) - 0x1000); return b + 0x1000; }
    auto& c = g_c[k]; AcquireSRWLockExclusive(&c.l); u32 p = c.free;
    if (p) c.free = gp<Head>(p - 16)->next;
    else { if (c.cut + room + 16 > c.end || !c.cut) { c.cut = gpages(0x100000); c.end = c.cut + 0x100000; ga_poison(c.cut, 0x100000); } if (c.cut) { p = c.cut + 16; c.cut += room + 16; } }
    if (p) { *gp<Head>(p - 16) = {n, k, LIVE, 0}; ga_live(p, n, room); } ReleaseSRWLockExclusive(&c.l);
    if (p && zero) memset(gp(p), 0, n); return p;
}
static GA_NOSAN Head* head(u32 p, const char* what) { auto* h = gp<Head>(p - 16); if ((p & 15) || h->mark != LIVE) gstop(cur(), "%s of %08X: not a live guest block", what, p); return h; }
GA_NOSAN u32 gsize(u32 p) { return head(p, "size")->size; }
static GA_NOSAN void to_free_list(u32 p) { Head* h = gp<Head>(p - 16); auto& c = g_c[h->cls]; AcquireSRWLockExclusive(&c.l); h->next = c.free; c.free = p; ReleaseSRWLockExclusive(&c.l); }
#if defined(BSP_ASAN)
static SRWLOCK g_ql = SRWLOCK_INIT; static u32 g_q[1u << 20], g_qhead, g_qn; static u64 g_qbytes, g_qmost = ~0ull;   // the quarantine: oldest first out
static GA_NOSAN void quarantine(u32 p, u32 room) {
    AcquireSRWLockExclusive(&g_ql);
    if (g_qmost == ~0ull) { const char* q = getenv("G64_ASAN_QUARANTINE_MB"); g_qmost = (u64)(q ? atoi(q) : 64) << 20; }
    g_q[(g_qhead + g_qn++) % (1u << 20)] = p; g_qbytes += room;
    while (g_qn && (g_qbytes > g_qmost || g_qn == (1u << 20))) { const u32 o = g_q[g_qhead]; g_qhead = (g_qhead + 1) % (1u << 20); --g_qn; u32 r = 0; cls(gp<Head>(o - 16)->size, r); g_qbytes -= r; to_free_list(o); }
    ReleaseSRWLockExclusive(&g_ql);
}
#endif
// G64_FREE_FILL=1 (test flights, tools/linuxfly/player M_*): a freed block is filled with D5, so whoever reads it later (a list of the last mission) stops at once and
// not only when the block has been used again
static const bool g_fill = getenv("G64_FREE_FILL") != nullptr;
GA_NOSAN void gfree(u32 p) {
    if (!p) return; Head* h = head(p, "free"); h->mark = DEAD;
    if (h->cls == BIG) { gpages_free(h->next); return; }
#if defined(BSP_ASAN)
    u32 room = 0; cls(h->size, room); ga_poison(p, room); quarantine(p, room);
#else
    if (g_fill) { u32 room = 0; cls(h->size, room); memset(gp(p), 0xD5, room); }
    to_free_list(p);
#endif
}
GA_NOSAN u32 grealloc(u32 p, u32 n, bool zero) {
    if (!p) return gmalloc(n, zero); Head* h = head(p, "realloc"); const u32 old = h->size; u32 room = 0;
    if (h->cls != BIG && cls(n, room) == h->cls) { h->size = n; ga_live(p, n, room); if (zero && n > old) memset(gp(p + old), 0, n - old); return p; }
    const u32 q = gmalloc(n, false); if (!q) return 0; memcpy(gp(q), gp(p), old < n ? old : n); if (zero && n > old) memset(gp(q + old), 0, n - old); gfree(p); return q;
}
#if defined(BSP_ASAN)
// G64_ASAN_PLANT=free|over|ub (asan_a40.sh plant): the sanitizer must name asan_plant: a guest block written after gfree, a byte past its end, a signed overflow
__attribute__((noinline)) static void asan_plant(const char* what) {
    const u32 p = gmalloc(40); volatile int big = 0x7FFFFFFF, one = 1;
    if (!strcmp(what, "free")) { gfree(p); m32(p + 8) = 1; }
    else if (!strcmp(what, "over")) m8(p + 44) = 1;
    else if (!strcmp(what, "ub")) { volatile int r = big + one; (void)r; }
}
static const bool g_asan_planted = [] { if (const char* w = getenv("G64_ASAN_PLANT")) asan_plant(w); return true; }();
#endif
u32 gstr(const char* s) { const u32 n = (u32)strlen(s) + 1, p = gmalloc(n); memcpy(gp(p), s, n); return p; }
u32 gwstr(const wchar_t* s) { const u32 n = 2 * (u32)wcslen(s) + 2, p = gmalloc(n); memcpy(gp(p), s, n); return p; }
}
