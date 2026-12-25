// seh.cpp - CPU faults of translated code (bad address, division by zero, guest stack full) become guest exceptions, as Windows does for the 32-bit exe.
// The handler runs on top of the faulting host frame. A guest __except leaves it with a Resume exception that removes everything up to the owner function.
#include "eh.h"
#include <windows.h>
#include <exception>
extern "C" IMAGE_DOS_HEADER __ImageBase;
namespace x32 {
__declspec(thread) int t_host_try;
static LONG CALLBACK fault(EXCEPTION_POINTERS* p) {
    const EXCEPTION_RECORD& e = *p->ExceptionRecord; GThread* t = t_me; if (!t || t_host_try) return EXCEPTION_CONTINUE_SEARCH;
    switch (e.ExceptionCode) { case EXCEPTION_ACCESS_VIOLATION: case EXCEPTION_IN_PAGE_ERROR: case EXCEPTION_INT_DIVIDE_BY_ZERO: case EXCEPTION_INT_OVERFLOW: case EXCEPTION_ILLEGAL_INSTRUCTION: case EXCEPTION_PRIV_INSTRUCTION: case EXCEPTION_STACK_OVERFLOW: case EXCEPTION_GUARD_PAGE: break; default: return EXCEPTION_CONTINUE_SEARCH; }
    static const u64 b0 = (u64)&__ImageBase, b1 = b0 + ((IMAGE_NT_HEADERS*)(b0 + __ImageBase.e_lfanew))->OptionalHeader.SizeOfImage;
    const u64 ip = p->ContextRecord->Rip; if (ip - b0 >= b1 - b0) return EXCEPTION_CONTINUE_SEARCH;                  // Windows' own code handles its faults itself
    static __declspec(thread) u64 last_ip, last_at; static __declspec(thread) u32 same; const u64 at0 = e.NumberParameters > 1 ? e.ExceptionInformation[1] : 0;   // a handler that says "continue" without curing the cause
    if (ip == last_ip && at0 == last_at) { if (++same == 1000) { t_host_try = 1; gstop(t->c, "the same fault 1000 times: code %08lX at %p, address %p", e.ExceptionCode, (void*)ip, (void*)at0); } } else { last_ip = ip; last_at = at0; same = 0; }
    Cpu& c = *t->c; u32 code = e.ExceptionCode; const u64 at = e.NumberParameters > 1 ? e.ExceptionInformation[1] : 0;
    if (c.esp - t->stack >= t->size) { t_host_try = 1; gstop(&c, "code %08X at %p, address %p; the guest stack pointer %08X is outside its stack %08X+%X", code, (void*)ip, (void*)at, c.esp, t->stack, t->size); }   // nothing below can work: this handler's own reads would fault (25.12: 1000 times, and the first fault was never named)
    if (code == EXCEPTION_STACK_OVERFLOW) { t_host_try = 1; gstop(&c, "host stack full (guest esp %08X)", c.esp); }
    if (code == EXCEPTION_ACCESS_VIOLATION && at >> 32) { t_host_try = 1; gstop(&c, "host code touched %p at %p", (void*)at, (void*)ip); }   // the guest cannot form such an address: an error of ours
    if (code == EXCEPTION_ACCESS_VIOLATION && at - t->stack < GUARD) { DWORD o; code = EXCEPTION_STACK_OVERFLOW; VirtualProtect(gp(t->stack + 0x1000), GUARD - 0x1000, PAGE_READWRITE, &o); m32(g_fs + 8) = t->stack + 0x1000; }
    // the registers of the faulting function live in host registers; c holds them as of its last call. Its pushes and locals reach at most one page (+ pushes) below that: larger frames go through _chkstk = a call
    const Cpu old = c; const u32 low = min(c.esp, m32(g_fs)), gap = code == EXCEPTION_STACK_OVERFLOW ? 0x100 : 0x2000; u32 top = (low - gap - sizeof(G_Rec) - sizeof(G_Ctx)) & ~15u;
    if (top < t->stack + 0x3000) top = t->stack + 0x9000;
    const u32 r = top, x = r + sizeof(G_Rec); auto* q = gp<G_Rec>(r); memset(q, 0, sizeof *q); q->code = code; q->addr = m32(old.esp); t_fault_ip = ip;       // nearest known guest address: where the last call came from
    if (code == EXCEPTION_ACCESS_VIOLATION || code == EXCEPTION_IN_PAGE_ERROR) { q->n = 2; q->info[0] = (u32)e.ExceptionInformation[0]; q->info[1] = (u32)at; }
    saves_off("guest fault");                                                                                      // a handled fault may still have broken the heap: the profile stays as it is
    static LONG shown; if (InterlockedIncrement(&shown) <= 40) glog("guest fault %08X at address %08X, host %p, last guest call from %08X", code, (u32)at, (void*)ip, q->addr);
    ctx_fill(c, gp<G_Ctx>(x), q->addr, c.esp); G_Ctx was = *gp<G_Ctx>(x); c.esp = r;
    if (!dispatch(c, r, x)) unhandled(c, r, x);
    if (memcmp(&was.edi, &gp<G_Ctx>(x)->edi, offsetof(G_Ctx, ss) - offsetof(G_Ctx, edi))) gstop(&c, "a guest handler changed the registers of a CPU fault: not supported");
    c = old; return EXCEPTION_CONTINUE_EXECUTION;                                                                   // the handler repaired the cause: the host instruction runs again
}
static void lost() { Cpu* c = cur(); gstop(c, "host exception nobody catches (a Resume without its owner frame?)"); }
#if defined(BSP_WORD_WATCH)
extern "C" void word_watch_first();                                                                                  // src/x64/watch: the map of the compiler's checks gets its memory on a fault
void faults_on() { std::set_terminate(lost); static const PVOID h = AddVectoredExceptionHandler(1, fault); (void)h; word_watch_first(); }
#elif defined(BSP_MEM_CHECK)
extern "C" void mem_check_first();                                                                                    // src/x64/watch/mem_check.cpp (player.py --checked): the map of the compiler's checks gets its memory on a fault
void faults_on() { std::set_terminate(lost); static const PVOID h = AddVectoredExceptionHandler(1, fault); (void)h; mem_check_first(); }
#else
void faults_on() { std::set_terminate(lost); static const PVOID h = AddVectoredExceptionHandler(1, fault); (void)h; }
#endif
}
