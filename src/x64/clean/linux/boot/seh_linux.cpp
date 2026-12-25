// seh_linux.cpp - eh/seh.cpp for the Linux boot (plan L1): CPU faults of translated code (bad address, division by zero, guest stack full)
// become guest exceptions, as Windows does for the 32-bit exe. A signal handler (SIGSEGV, SIGBUS, SIGFPE, SIGILL) on a signal stack below
// 4 GB (host code hands addresses of its locals to guest code as u32) builds the guest's EXCEPTION_RECORD/CONTEXT and runs the guest chain
// (eh/eh.cpp dispatch). Returning from the handler runs the faulting instruction again (EXCEPTION_CONTINUE_EXECUTION); a guest __except
// leaves with a Resume C++ exception thrown from inside the handler, which needs -fnon-call-exceptions in the code that faults (boot.mk,
// core.mk) and SA_NODEFER (the signal stays usable after the throw).
// Faults outside our own program text (libraries, drivers) are not ours: the default action (core dump) as before.
#include "../../../eh/eh.h"
#include "../../late_fault.h"
#include "../../../runtime/async_log.h"
#include <windows.h>
#include <atomic>
#include <csignal>
#include <cstring>
#include <exception>
#include <ucontext.h>
extern "C" char __executable_start, etext;
namespace x32 {
__declspec(thread) int t_host_try;
enum : u32 { EXC_ACCESS = 0xC0000005u, EXC_DIV0 = 0xC0000094u, EXC_INTOVF = 0xC0000095u, EXC_ILLEGAL = 0xC000001Du, EXC_PRIV = 0xC0000096u, EXC_STACK = 0xC00000FDu };
static thread_local u64 t_last_ip, t_last_at; static thread_local u32 t_same;
static void not_ours(int sig) { alog::flush(); struct sigaction a{}; a.sa_handler = SIG_DFL; sigaction(sig, &a, nullptr); }   // the instruction runs again and the default action ends the process
static void fault(int sig, siginfo_t* si, void* ucv) {
    late_fault::take();                                                  // a jobs helper left behind (d3d9/short_many.h): its fault ends its work only
    auto* uc = static_cast<ucontext_t*>(ucv); const u64 ip = uc->uc_mcontext.gregs[REG_RIP];
    GThread* t = t_me;
    if (!t || t_host_try || ip < (u64)&__executable_start || ip >= (u64)&etext) { not_ours(sig); return; }
    u32 code = 0;
    switch (sig) {
    case SIGSEGV: case SIGBUS: code = EXC_ACCESS; break;
    case SIGFPE: code = si->si_code == FPE_INTOVF ? EXC_INTOVF : EXC_DIV0; break;
    case SIGILL: code = si->si_code == ILL_PRVOPC ? EXC_PRIV : EXC_ILLEGAL; break;
    default: not_ours(sig); return;
    }
    const u64 at = code == EXC_ACCESS ? (u64)si->si_addr : 0;
    if (ip == t_last_ip && at == t_last_at) { if (++t_same == 1000) { t_host_try = 1; gstop(t->c, "the same fault 1000 times: code %08X at %p, address %p", code, (void*)ip, (void*)at); } } else { t_last_ip = ip; t_last_at = at; t_same = 0; }
    Cpu& c = *t->c;
    if (code == EXC_ACCESS && at >> 32) { t_host_try = 1; gstop(&c, "host code touched %p at %p", (void*)at, (void*)ip); }   // the guest cannot form such an address: an error of ours
    if (code == EXC_ACCESS && at - t->stack < GUARD) { DWORD o; code = EXC_STACK; VirtualProtect(gp(t->stack + 0x1000), GUARD - 0x1000, PAGE_READWRITE, &o); m32(g_fs + 8) = t->stack + 0x1000; }
    if (c.esp - t->stack >= t->size) { t_host_try = 1; gstop(&c, "code %08X at %p, address %p; the guest stack pointer %08X is outside its stack %08X+%X", code, (void*)ip, (void*)at, c.esp, t->stack, t->size); }   // as eh/seh.cpp
    const bool write = (uc->uc_mcontext.gregs[REG_ERR] & 2) != 0;
    // the same frame as on Windows (eh/seh.cpp): record + context below the guest's esp
    const Cpu old = c; const u32 low = std::min(c.esp, m32(g_fs)), gap = code == EXC_STACK ? 0x100 : 0x2000; u32 top = (low - gap - sizeof(G_Rec) - sizeof(G_Ctx)) & ~15u;
    if (top < t->stack + 0x3000) top = t->stack + 0x9000;
    const u32 r = top, x = r + sizeof(G_Rec); auto* q = gp<G_Rec>(r); memset(q, 0, sizeof *q); q->code = code; q->addr = m32(old.esp); t_fault_ip = ip;
    if (code == EXC_ACCESS) { q->n = 2; q->info[0] = write ? 1 : 0; q->info[1] = (u32)at; }
    saves_off("guest fault");
    static std::atomic<int32_t> shown{0}; if (++shown <= 40) glog("guest fault %08X at address %08X, host %p, last guest call from %08X", code, (u32)at, (void*)ip, q->addr);
    ctx_fill(c, gp<G_Ctx>(x), q->addr, c.esp); G_Ctx was = *gp<G_Ctx>(x); c.esp = r;
    if (!dispatch(c, r, x)) unhandled(c, r, x);
    if (memcmp(&was.edi, &gp<G_Ctx>(x)->edi, offsetof(G_Ctx, ss) - offsetof(G_Ctx, edi))) gstop(&c, "a guest handler changed the registers of a CPU fault: not supported");
    c = old;                                                             // the handler repaired the cause: the host instruction runs again
}
static void lost() { Cpu* c = cur(); gstop(c, "host exception nobody catches (a Resume without its owner frame?)"); }
// one signal stack per thread, below 4 GB (gpages), 256 KB: guest handlers run on it
static void signal_stack() {
    static thread_local bool done; if (done) return; done = true;
    const u32 n = 0x40000, s = gpages(n); if (!s) gstop(nullptr, "no memory for a signal stack");
    stack_t st{}; st.ss_sp = gp(s); st.ss_size = n; sigaltstack(&st, nullptr);
}
void faults_on() {
    signal_stack();
    static const bool once = [] {
        std::set_terminate(lost);
        if (const char* p = std::getenv("BOOT_EH_PLANT"); p && !std::strcmp(p, "nosig")) return true;   // plant: no handler, a guest fault ends the process
        struct sigaction a{}; a.sa_sigaction = fault; a.sa_flags = SA_SIGINFO | SA_ONSTACK | SA_NODEFER; sigemptyset(&a.sa_mask);
        for (int s : {SIGSEGV, SIGBUS, SIGFPE, SIGILL}) sigaction(s, &a, nullptr);
        return true;
    }();
    (void)once;
}
}
