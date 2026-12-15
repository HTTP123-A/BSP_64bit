// mem.cpp - guest memory below 4 GB. Small blocks: size classes with a lock each, from 1 MB chunks; big ones: own pages. A 16-byte header keeps size + mark.
#include "../../runtime/guest.h"
#define NOMINMAX
#include <windows.h>
namespace x32 {
// ---- pages. One reservation below 3.5 GB, made once; we choose every address in it and Windows only commits. On 14 Dec 2026 several new threads called VirtualAlloc2 with an address range at the
// same moment and one of them never came back from the kernel (the others waited behind it for ever), so: no search by Windows, and one call at a time.
static const u32 GR = 0x10000, LOWEST = 0x10000000u, END = 0xE0000000u, NG = (END - LOWEST) / GR;
static SRWLOCK g_pl = SRWLOCK_INIT; static u32 g_base, g_n, g_hint, g_len[NG], g_used_mb, g_most_mb; static u8 g_use[NG];   // g_len: granules of the block that starts here; g_use: 1 = taken
static void reserve_pages() {
    u64 best = 0, at = 0; MEMORY_BASIC_INFORMATION m; for (u64 a = LOWEST; a < END && VirtualQuery((void*)a, &m, sizeof m);) {
        const u64 b = (a + GR - 1) & ~(u64)(GR - 1), e = (u64)m.BaseAddress + m.RegionSize, f = e < END ? e : END; if (m.State == MEM_FREE && f > b && f - b > best) { best = f - b; at = b; } a = e; }
    best &= ~(u64)(GR - 1); at = 0x20000000; best = 0x20000000;                                      // the tests need little: 512 MB, also under Wine
    if (!VirtualAlloc((void*)at, best, MEM_RESERVE, PAGE_NOACCESS)) gstop(nullptr, "only %llu MB in one piece below 3.5 GB, error %lu", best >> 20, GetLastError());
    g_base = (u32)at; g_n = u32(best / GR); glog("guest memory: one reservation %08X + %llu MB", g_base, best >> 20);
}
u32 gpages(u32 bytes, u32 at, bool commit, u32 protect) {
    if (at) return (u32)(uintptr_t)VirtualAlloc(gp(at), bytes, MEM_RESERVE | (commit ? MEM_COMMIT : 0), protect);
    if (!bytes || bytes > END - LOWEST) return 0; const u32 n = u32(((u64)bytes + GR - 1) / GR); u32 r = 0;
    AcquireSRWLockExclusive(&g_pl); if (!g_base) reserve_pages();
    for (int pass = 0; pass < 2 && !r; ++pass) {                     // from the last place on, then from the start: below 3 GB as long as there is room (signed compares of pointers stay rare)
        for (u32 k = pass ? 0 : g_hint; k + n <= g_n;) { if (g_use[k]) { k += g_len[k] ? g_len[k] : 1; continue; } u32 f = 1; while (f < n && !g_use[k + f]) ++f; if (f < n) { k += f; continue; }
            r = g_base + k * GR; if (commit && !VirtualAlloc(gp(r), bytes, MEM_COMMIT, protect)) { r = 0; pass = 2; break; }
            memset(g_use + k, 1, n); g_len[k] = n; g_hint = k + n < g_n * 3 / 4 ? k + n : 0; g_used_mb += n; if (g_used_mb > g_most_mb) g_most_mb = g_used_mb; break; } }
    ReleaseSRWLockExclusive(&g_pl); return r;
}
bool gpages_free(u32 p) {                                            // false: not the start of a block of gpages
    AcquireSRWLockExclusive(&g_pl); const u32 k = (p - g_base) / GR; const bool ok = g_base && p >= g_base && !((p - g_base) % GR) && k < g_n && g_len[k];
    if (ok) { const u32 n = g_len[k]; VirtualFree(gp(p), (SIZE_T)n * GR, MEM_DECOMMIT); memset(g_use + k, 0, n); g_len[k] = 0; g_used_mb -= n; }
    ReleaseSRWLockExclusive(&g_pl); return ok;
}
int gpages_at(u32 a, u32& base, u32& bytes) {                        // 0 = not our range, 1 = free (bytes = up to the next block), 2 = in a block
    if (!g_base || a < g_base || (a - g_base) / GR >= g_n) return 0; AcquireSRWLockShared(&g_pl); u32 k = (a - g_base) / GR, e = k; int r = 1;
    if (g_use[k]) { while (!g_len[k]) --k; bytes = g_len[k] * GR; r = 2; } else { while (e < g_n && !g_use[e]) ++e; bytes = (e - k) * GR; } base = g_base + k * GR; ReleaseSRWLockShared(&g_pl); return r;
}
void gpages_report() { glog("guest memory: %u MB in use, most %u MB, of %u MB", g_used_mb / 16, g_most_mb / 16, g_n / 16); }
u32 ga(const void* p) { const u64 a = (u64)p; if (a >> 32) gstop(cur(), "host pointer %p cannot be a guest address", p); return (u32)a; }
struct Head { u32 size, cls, mark, next; };   // before every block
static const u32 LIVE = 0x4C495645, DEAD = 0x44454144, NC = 40, BIG = 0xFFFF;
static struct alignas(64) { SRWLOCK l; u32 free, cut, end; } g_c[NC];
static u32 cls(u32 n, u32& room) {            // 16-byte steps to 256, then 4 steps per doubling, to 32 KB
    if (n <= 256) { const u32 k = n ? (n + 15) / 16 : 1; room = k * 16; return k - 1; }
    u32 k = 16, r = 256; for (;;) for (u32 s = 1; s <= 4; ++s, ++k) { if (n <= r + r * s / 4) { room = r + r * s / 4; return k; } if (s == 4) { r *= 2; if (r >= 16384) return BIG; } }
}
u32 gmalloc(u32 n, bool zero) {
    u32 room = 0; const u32 k = cls(n, room);
    if (k == BIG) { const u32 b = gpages(n + 0x1000); if (!b) return 0; auto* h = gp<Head>(b + 0xFF0); *h = {n, BIG, LIVE, b}; return b + 0x1000; }
    auto& c = g_c[k]; AcquireSRWLockExclusive(&c.l); u32 p = c.free;
    if (p) c.free = gp<Head>(p - 16)->next;
    else { if (c.cut + room + 16 > c.end || !c.cut) { c.cut = gpages(0x100000); c.end = c.cut + 0x100000; } if (c.cut) { p = c.cut + 16; c.cut += room + 16; } }
    if (p) *gp<Head>(p - 16) = {n, k, LIVE, 0}; ReleaseSRWLockExclusive(&c.l);
    if (p && zero) memset(gp(p), 0, n); return p;
}
static Head* head(u32 p, const char* what) { auto* h = gp<Head>(p - 16); if ((p & 15) || h->mark != LIVE) gstop(cur(), "%s of %08X: not a live guest block", what, p); return h; }
u32 gsize(u32 p) { return head(p, "size")->size; }
void gfree(u32 p) {
    if (!p) return; Head* h = head(p, "free"); h->mark = DEAD;
    if (h->cls == BIG) { gpages_free(h->next); return; }
    auto& c = g_c[h->cls]; AcquireSRWLockExclusive(&c.l); h->next = c.free; c.free = p; ReleaseSRWLockExclusive(&c.l);
}
u32 grealloc(u32 p, u32 n, bool zero) {
    if (!p) return gmalloc(n, zero); Head* h = head(p, "realloc"); const u32 old = h->size; u32 room = 0;
    if (h->cls != BIG && cls(n, room) == h->cls) { h->size = n; if (zero && n > old) memset(gp(p + old), 0, n - old); return p; }
    const u32 q = gmalloc(n, false); if (!q) return 0; memcpy(gp(q), gp(p), old < n ? old : n); if (zero && n > old) memset(gp(q + old), 0, n - old); gfree(p); return q;
}
u32 gstr(const char* s) { const u32 n = (u32)strlen(s) + 1, p = gmalloc(n); memcpy(gp(p), s, n); return p; }
u32 gwstr(const wchar_t* s) { const u32 n = 2 * (u32)wcslen(s) + 2, p = gmalloc(n); memcpy(gp(p), s, n); return p; }
}
