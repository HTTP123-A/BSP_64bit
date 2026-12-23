// threads.cpp - guest thread = Cpu + guest stack + guest TEB (4 pages: TEB, static TLS array, TLS slots 64.., FLS slots). Our own threads run on a host stack below 4 GB, because clean C++ hands addresses of its locals to translated code as u32; library threads cannot.
#include "eh.h"
#define NOMINMAX
#include <windows.h>
#include <algorithm>
#include "../clean/lowstack.h"
#include "../runtime/quit.h"
namespace x32 {
__declspec(thread) GThread* t_me;
static SRWLOCK g_l = SRWLOCK_INIT; static GThread* g_first; static u32 g_made; static DWORD g_exit = FLS_OUT_OF_INDEXES;   // host FLS slot: ends library threads
extern "C" __declspec(dllexport) GThread** const g64_threads = &g_first;      // for tests/prof: the guest threads, read from outside without stopping anything
Cpu* cur() { return t_me ? t_me->c : nullptr; }
void each_thread(void (*f)(GThread*, void*), void* p) { AcquireSRWLockShared(&g_l); for (GThread* t = g_first; t; t = t->next) f(t, p); ReleaseSRWLockShared(&g_l); }

// A thread that does not reach enter() within 5 s is named in the log once (and again when it comes after all): it hangs in Windows, not in the game.
struct Wait_ { volatile LONG id; DWORD t0; u32 fn; bool said; }; static Wait_ g_wait[64]; static SRWLOCK g_wl = SRWLOCK_INIT;
static DWORD WINAPI late(void*) {
    for (;;) { Sleep(1000); AcquireSRWLockExclusive(&g_wl); for (Wait_& w : g_wait) if (w.id && w.t0 && !w.said && (LONG)(GetTickCount() - w.t0) > 5000) { w.said = true; glog("THREAD %d (%08X) has not started after %u ms", (int)w.id, w.fn, (unsigned)(GetTickCount() - w.t0)); } ReleaseSRWLockExclusive(&g_wl); }
}
static void expect(DWORD id, u32 fn, bool runs) { AcquireSRWLockExclusive(&g_wl); for (Wait_& w : g_wait) if (!w.id) { w = {(LONG)id, runs ? GetTickCount() | 1 : 0, fn, false}; break; } ReleaseSRWLockExclusive(&g_wl); }
static void resumed(DWORD id) { AcquireSRWLockExclusive(&g_wl); for (Wait_& w : g_wait) if (w.id == (LONG)id && !w.t0) w.t0 = GetTickCount() | 1; ReleaseSRWLockExclusive(&g_wl); }      // made suspended: the time runs from here
static void arrived() {
    const LONG id = (LONG)GetCurrentThreadId(); AcquireSRWLockExclusive(&g_wl); for (Wait_& w : g_wait) if (w.id == id) { if (w.said) glog("THREAD %d came after %u ms", (int)id, (unsigned)(GetTickCount() - w.t0)); w.id = 0; } ReleaseSRWLockExclusive(&g_wl);
}
// Host stacks (below 4 GB, see run()): all made at the first attach(), one committed block; larger ones when a thread asks for a larger guest stack. The creator of a thread takes one and sets its guard
// page, under one lock; a new thread makes no memory call before enter(): 15 pool threads doing that at once hung in the kernel (14.12., IJN11, two runs). Back in the list when the thread has ended, never freed.
struct HStack { u32 base, size; HStack* next; };
static const u32 HS = 0x400000, HN = 48; static SRWLOCK g_hl = SRWLOCK_INIT; static HStack g_pool[HN], *g_hfree; static u32 g_hmade, g_hused, g_hmost;
static void host_stacks() {
    AcquireSRWLockExclusive(&g_hl); if (!g_hmade) if (const u32 b = gpages(HS * HN)) for (; g_hmade < HN; ++g_hmade) { g_pool[g_hmade] = {b + HS * g_hmade, HS, g_hfree}; g_hfree = &g_pool[g_hmade]; }
    ReleaseSRWLockExclusive(&g_hl);
}
static HStack* host_take(u32 n) {
    AcquireSRWLockExclusive(&g_hl); HStack** q = &g_hfree; while (*q && (*q)->size < n) q = &(*q)->next; HStack* h = *q;      // newest first: the block is small again after use
    if (h) *q = h->next; else if (const u32 b = gpages(n)) { h = new HStack{b, n, nullptr}; ++g_hmade; }
    if (h && !low_stack(gp(h->base), h->size)) { h->next = g_hfree; g_hfree = h; h = nullptr; }
    if (h && ++g_hused > g_hmost) g_hmost = g_hused; ReleaseSRWLockExclusive(&g_hl); return h;
}
static void host_give(HStack* h) { AcquireSRWLockExclusive(&g_hl); h->next = g_hfree; g_hfree = h; --g_hused; ReleaseSRWLockExclusive(&g_hl); }
// how deep the pool stacks were used (never written = 0): for a report, not during play (reads up to 192 MB)
void host_stacks_report() {
    u32 most = 0; AcquireSRWLockExclusive(&g_hl); for (u32 k = 0; k < HN && g_pool[k].base; ++k) { const u64* p = gp<u64>(g_pool[k].base + 0x11000); u32 i = 0; const u32 n = (HS - 0x11000) / 8; while (i < n && !p[i]) ++i; most = std::max(most, HS - 0x11000 - 8 * i); }
    const u32 m = g_hmade, u = g_hused, x = g_hmost; ReleaseSRWLockExclusive(&g_hl); glog("host stacks: %u made, %u in use, %u at most, deepest use of a pool stack %u KB of %u", m, u, x, most >> 10, HS >> 10);
}
static GThread* make(const char* name, u32 size) {                                // everything that can fail, done by the creator
    size = ((size + 0xFFFF) & ~0xFFFFu) + GUARD; const u32 s = gpages(size), teb = s ? gpages(0x4000) : 0; if (!teb) { if (s) gpages_free(s); return nullptr; }
    DWORD o; VirtualProtect(gp(s), GUARD, PAGE_NOACCESS, &o);
    m32(teb) = 0xFFFFFFFFu; m32(teb + 4) = s + size; m32(teb + 8) = s + GUARD; m32(teb + 0x18) = teb; m32(teb + 0x20) = GetCurrentProcessId(); m32(teb + 0xE0C) = s;
    auto* c = new Cpu(); memset((void*)c, 0, sizeof *c); c->df = 1; c->cw = 0x27F; c->esp = s + size - 0x100;
    auto* t = new GThread{c, s, size, teb, 0, name, 1, false, nullptr, nullptr}; tls_thread_init(teb); return t;
}
static void unmake(GThread* t) { if (const u32 b = m32(t->teb + 0x1000)) gfree(b); gpages_free(t->stack); gpages_free(t->teb); delete t->c; delete t; }
static void enter(GThread* t) {                                                   // on the new thread
    t_me = t; t->tid = GetCurrentThreadId(); g_fs = t->teb; m32(t->teb + 0x24) = t->tid; if (!t->own) { ULONG g = 0x10000; SetThreadStackGuarantee(&g); } faults_on();    // low stacks keep their own reserve (lowstack.h)
    AcquireSRWLockExclusive(&g_l); t->next = g_first; if (g_first) g_first->prev = t; g_first = t; const bool first = !g_made++; ReleaseSRWLockExclusive(&g_l);
    tls_thread_start(*t->c, first);
}
static void leave() {                                                             // FLS callbacks of the guest, TLS callbacks, then the memory
    GThread* t = t_me; tls_thread_end(*t->c);
    AcquireSRWLockExclusive(&g_l); (t->prev ? t->prev->next : g_first) = t->next; if (t->next) t->next->prev = t->prev; ReleaseSRWLockExclusive(&g_l);
    t_me = nullptr; g_fs = 0; unmake(t);
}
static void WINAPI host_end(void* v) {                                            // Windows ends a thread we only borrowed (main thread, FMOD, ...)
    static const auto down = (BOOLEAN(WINAPI*)())GetProcAddress(GetModuleHandleA("ntdll.dll"), "RtlDllShutdownInProgress");
    if (v && t_me == v && !(down && down())) { t_me->nest = 0; leave(); }
}
// A library thread keeps its guest side from the first callback until it ends, so guest TLS values survive between callbacks as they do in the 32-bit game.
Cpu* attach(const char* name, u32 size) {
    if (t_me) { ++t_me->nest; return t_me->c; }
    host_stacks(); static const HANDLE w = CreateThread(nullptr, 0, late, nullptr, 0, nullptr); (void)w; GThread* t = make(name, size); if (!t) gstop(nullptr, "no memory for thread %s", name);
    static const DWORD k = g_exit = FlsAlloc(host_end); enter(t); FlsSetValue(k, t);
    glog("guest thread %s: stack %08X+%X, TEB %08X", name, t->stack, t->size, t->teb); return t->c;
}
void detach() { if (t_me && t_me->nest > 0) --t_me->nest; }

struct Start { GThread* t; u32 fn, arg; HStack* h; };
static u64 body(void* p) {                                                        // on the low stack: nothing may be thrown out of here
    const Start s = *(Start*)p; delete (Start*)p; s.t->own = true; enter(s.t); arrived(); Cpu& c = *s.t->c; u32 code = 0; const u32 top = c.esp;
    try { code = gcall(c, s.fn, {s.arg}); } catch (const ThreadExit& e) { code = e.code; }
    catch (const Resume& r) { gstop(&c, "jump to %08X: its function %08X is not on the stack of this thread", r.va, r.owner); }
    c.esp = top; m32(g_fs) = 0xFFFFFFFFu; leave(); return code;
}
static u32 host_size(const GThread* t) { return t->size <= 0x410000 ? HS : std::min(t->size * 4, 0x1000000u); }      // the game's threads have the default guest stack, 4 MB
static DWORD WINAPI run(void* p) { HStack* const h = ((Start*)p)->h; const DWORD code = (DWORD)run_low(gp(h->base), h->size, body, p); host_give(h); return code; }      // run_low = run_on_stack, counted (runtime/quit.cpp); it puts the stack fields of the TEB back
IMP(kernel32, CreateThread, 6) {
    const u32 h = 0x400000 + m32(0x40003C), def = m32(h + 24 + 72); u32 size = A(1);        // SizeOfStackReserve. Without flag 10000h the size is only the committed part
    if (!size) size = def; else if (!(A(4) & STACK_SIZE_PARAM_IS_A_RESERVATION)) size = size >= def ? (size + 0xFFFFF) & ~0xFFFFFu : def;
    GThread* t = size > 0x20000000u ? nullptr : make("CreateThread", size); if (!t) { set_err(ERROR_NOT_ENOUGH_MEMORY); RET32(0); }
    SECURITY_ATTRIBUTES sa{sizeof sa, nullptr, A(0) ? (BOOL)m32(A(0) + 8) : FALSE}; DWORD id = 0; HStack* const hs = host_take(host_size(t)); if (!hs) { unmake(t); set_err(ERROR_NOT_ENOUGH_MEMORY); RET32(0); } auto* s = new Start{t, A(2), A(3), hs};
    const HANDLE r = ::CreateThread(&sa, 0x10000, run, s, CREATE_SUSPENDED | STACK_SIZE_PARAM_IS_A_RESERVATION, &id);
    if (!r) { const DWORD e = GetLastError(); delete s; host_give(hs); unmake(t); set_err(e); RET32(0); }
    if (A(5)) m32(A(5)) = id; glog("guest CreateThread(%08X, %08X) -> %04X id %u, stack %08X+%X, called from %08X", A(2), A(3), h32(r), id, t->stack, t->size, m32(c.esp));
    const bool runs = !(A(4) & CREATE_SUSPENDED); expect(id, A(2), runs); if (runs) ::ResumeThread(r); RET32(h32(r));                        // id is written before the thread runs
}
IMP(kernel32, ExitThread, 1) {
    const u32 code = A(0); GThread* t = t_me; if (t->own) throw ThreadExit{code};            // removes the host frames of the translated code with their destructors
    c.esp = t->stack + t->size - 0x100; m32(g_fs) = 0xFFFFFFFFu; FlsSetValue(g_exit, nullptr); leave(); ::ExitThread(code);
}
IMP(kernel32, ResumeThread, 1) { resumed(GetThreadId(h64(A(0)))); const DWORD r = ::ResumeThread(h64(A(0))); if (r == 0xFFFFFFFFu) set_err(GetLastError()); RET32(r); }
IMP(kernel32, SuspendThread, 1) { const DWORD r = ::SuspendThread(h64(A(0))); if (r == 0xFFFFFFFFu) set_err(GetLastError()); RET32(r); }
IMP(kernel32, SetThreadPriority, 2) { const BOOL r = ::SetThreadPriority(h64(A(0)), (int)A(1) == THREAD_PRIORITY_IDLE ? THREAD_PRIORITY_LOWEST : (int)A(1));   /* idle = below everything else on the PC: such a thread got no time on a busy one */ if (!r) set_err(GetLastError()); RET32(r); }
IMP(kernel32, GetThreadPriority, 1) { const int r = ::GetThreadPriority(h64(A(0))); if (r == THREAD_PRIORITY_ERROR_RETURN) set_err(GetLastError()); RET32(r); }
IMP(kernel32, SetThreadAffinityMask, 2) {                                          // a 32-bit process sees 32 processors: higher ones fold onto them
    const u64 r = ::SetThreadAffinityMask(h64(A(0)), A(1)); if (!r) set_err(GetLastError()); RET32((u32)r | (u32)(r >> 32));
}
}
