// tls.cpp - Tls* / Fls* of the guest and the static TLS block of the image. Slots lie where the 32-bit Windows has them: TEB+E10h (0..63), [TEB+F94h] (64..1087).
// FLS values lie in the 4th TEB page. Index 0 is never handed out (Windows does the same), so a forgotten index shows up.
#include "eh.h"
#include <windows.h>
namespace x32 {
static const u32 NTLS = 1088, NFLS = 128; static SRWLOCK g_l = SRWLOCK_INIT; static bool g_used[NTLS] = {true}; static struct { bool used; u32 cb; } g_fls[NFLS] = {{true, 0}};
static u32& slot(u32 teb, u32 i) { return i < 64 ? m32(teb + 0xE10 + 4 * i) : m32(m32(teb + 0xF94) + 4 * (i - 64)); }
static u32& fslot(u32 teb, u32 i) { return m32(teb + 0x3000 + 4 * i); }
static void zero(GThread* t, void* p) { slot(t->teb, *(u32*)p) = 0; }
static void fzero(GThread* t, void* p) { fslot(t->teb, *(u32*)p) = 0; }
static bool ok(u32 i) { if (i < NTLS && g_used[i]) return true; set_err(ERROR_INVALID_PARAMETER); return false; }
static bool fok(u32 i) { if (i && i < NFLS && g_fls[i].used) return true; set_err(ERROR_INVALID_PARAMETER); return false; }
IMP(kernel32, TlsAlloc, 0) {
    AcquireSRWLockExclusive(&g_l); u32 i = 0; while (i < NTLS && g_used[i]) ++i; if (i < NTLS) g_used[i] = true; ReleaseSRWLockExclusive(&g_l);
    if (i == NTLS) { set_err(ERROR_NO_MORE_ITEMS); RET32(TLS_OUT_OF_INDEXES); } slot(g_fs, i) = 0; RET32(i);
}
IMP(kernel32, TlsFree, 1) { u32 i = A(0); if (!i || !ok(i)) { set_err(ERROR_INVALID_PARAMETER); RET32(0); } each_thread(zero, &i); AcquireSRWLockExclusive(&g_l); g_used[i] = false; ReleaseSRWLockExclusive(&g_l); RET32(1); }
IMP(kernel32, TlsGetValue, 1) { const u32 i = A(0); if (i >= NTLS) { set_err(ERROR_INVALID_PARAMETER); RET32(0); } set_err(0); RET32(slot(g_fs, i)); }              // like Windows: only the range is checked
IMP(kernel32, TlsSetValue, 2) { const u32 i = A(0); if (i >= NTLS) { set_err(ERROR_INVALID_PARAMETER); RET32(0); } slot(g_fs, i) = A(1); RET32(1); }
IMP(kernel32, FlsAlloc, 1) {
    AcquireSRWLockExclusive(&g_l); u32 i = 1; while (i < NFLS && g_fls[i].used) ++i; if (i < NFLS) g_fls[i] = {true, A(0)}; ReleaseSRWLockExclusive(&g_l);
    if (i == NFLS) { set_err(ERROR_NO_MORE_ITEMS); RET32(FLS_OUT_OF_INDEXES); } fslot(g_fs, i) = 0; RET32(i);
}
IMP(kernel32, FlsGetValue, 1) { const u32 i = A(0); if (!fok(i)) RET32(0); set_err(0); RET32(fslot(g_fs, i)); }
IMP(kernel32, FlsSetValue, 2) { const u32 i = A(0); if (!fok(i)) RET32(0); fslot(g_fs, i) = A(1); RET32(1); }
struct Vals { u32 i, n, v[256]; };
static void take(GThread* t, void* p) { auto* q = (Vals*)p; u32& v = fslot(t->teb, q->i); if (v && q->n < 256) { q->v[q->n++] = v; v = 0; } }
IMP(kernel32, FlsFree, 1) {                                                       // the callback runs here for the value of every thread
    const u32 i = A(0); if (!fok(i)) RET32(0); const u32 cb = g_fls[i].cb; static thread_local Vals q; q.i = i; q.n = 0;
    if (cb) { each_thread(take, &q); for (u32 k = 0; k < q.n; ++k) gcall(c, cb, {q.v[k]}); } else { u32 j = i; each_thread(fzero, &j); }
    AcquireSRWLockExclusive(&g_l); g_fls[i] = {false, 0}; ReleaseSRWLockExclusive(&g_l); RET32(1);
}
// ---- static TLS (__declspec(thread)): IMAGE_TLS_DIRECTORY32 {start, end, index*, callbacks*, zero fill}
static u32 dir() { MEMORY_BASIC_INFORMATION m; if (!VirtualQuery(gp(0x400000), &m, sizeof m) || m.State != MEM_COMMIT || m16(0x400000) != 0x5A4D) return 0; const u32 h = 0x400000 + m32(0x40003C), d = m32(h + 24 + 96 + 72); return d ? 0x400000 + d : 0; }
static void callbacks(Cpu& c, u32 why) { const u32 d = dir(); if (d && m32(d + 12)) for (u32 p = m32(d + 12); m32(p); p += 4) gcall(c, m32(p), {0x400000u, why, 0u}); }
void tls_thread_init(u32 teb) {
    m32(teb + 0xF94) = teb + 0x2000; m32(teb + 0x2C) = teb + 0x1000; const u32 d = dir(); if (!d) return;
    m32(m32(d + 8)) = 0; const u32 n = m32(d + 4) - m32(d), b = gmalloc(n + m32(d + 16) + 16, true); memcpy(gp(b), gp(m32(d)), n); m32(teb + 0x1000) = b;
}
void tls_thread_start(Cpu& c, bool first) { callbacks(c, first ? 1 : 2); }
void tls_thread_end(Cpu& c) {
    for (u32 i = 1; i < NFLS; ++i) if (const u32 v = fslot(g_fs, i); v && g_fls[i].used) { const u32 cb = g_fls[i].cb; if (cb) gcall(c, cb, {v}); fslot(g_fs, i) = 0; }
    callbacks(c, 3); if (const u32 b = m32(g_fs + 0x1000)) gfree(b); m32(g_fs + 0x1000) = 0;
}
}
