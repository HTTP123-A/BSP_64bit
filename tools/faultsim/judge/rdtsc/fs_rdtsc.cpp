// fs_rdtsc.cpp - faultsim rdtsc1219: ONE deterministic rdtsc for both judge sides (exe and C++), so rows that store a time stamp (00C57020 Dyn_ProfileScope_Enter) stop
// showing rdtsc noise (the high dword moved by 1 when the TSC low dword wrapped between two runs). Linked into the judge by build_judge.sh with -Wl,--wrap,sigaction.
// How: prctl(PR_SET_TSC, PR_TSC_SIGSEGV) makes every rdtsc/rdtscp of the process raise SIGSEGV (the lifted exe in core.a and the C++ bodies both use the real instruction);
// the handler answers it with base + n * 256 (n counts from 0 after every fs_tsc_reset(), called by the judge's restore_start before each run, so the exe run, the fill-0 C++
// run and the fill-0x5A C++ run see the same sequence) and steps over the instruction; every other SEGV goes to the judge's own handler (rt.cpp on_sig), which the
// wrapped sigaction keeps. ORA_RDTSC=0 = the old real rdtsc (to plant the old behaviour).
#include <csignal>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <sys/prctl.h>
#include <ucontext.h>
extern "C" int __real_sigaction(int, const struct sigaction*, struct sigaction*);
#ifndef PR_SET_TSC
#define PR_SET_TSC 26
#define PR_TSC_SIGSEGV 2
#endif
namespace {
struct sigaction g_judge{};      // the judge's SIGSEGV action
bool g_have = false;
uint64_t g_n = 0;
constexpr uint64_t kBase = 0x00001B2700000000ull, kStep = 256;
void on_segv(int s, siginfo_t* i, void* uc) {
    auto* u = (ucontext_t*)uc; const uint8_t* ip = (const uint8_t*)u->uc_mcontext.gregs[REG_RIP];
    const bool tsc = ip[0] == 0x0F && ip[1] == 0x31, tscp = ip[0] == 0x0F && ip[1] == 0x01 && ip[2] == 0xF9;
    if (tsc || tscp) {
        const uint64_t t = kBase + (++g_n) * kStep;
        u->uc_mcontext.gregs[REG_RAX] = (uint32_t)t; u->uc_mcontext.gregs[REG_RDX] = (uint32_t)(t >> 32);
        if (tscp) u->uc_mcontext.gregs[REG_RCX] = 0;
        u->uc_mcontext.gregs[REG_RIP] += tsc ? 2 : 3; return;
    }
    if (g_have && (g_judge.sa_flags & SA_SIGINFO) && g_judge.sa_sigaction) g_judge.sa_sigaction(s, i, uc);
    else if (g_have && g_judge.sa_handler && g_judge.sa_handler != SIG_DFL && g_judge.sa_handler != SIG_IGN) g_judge.sa_handler(s);
    else { signal(s, SIG_DFL); }
}
bool on() { static const bool v = !getenv("ORA_RDTSC") || atoi(getenv("ORA_RDTSC")) != 0; return v; }
struct Init { Init() { if (on()) prctl(PR_SET_TSC, PR_TSC_SIGSEGV, 0, 0, 0); } } g_init;
}
extern "C" void fs_tsc_reset() { g_n = 0; }
extern "C" int __wrap_sigaction(int s, const struct sigaction* a, struct sigaction* o) {
    if (s != SIGSEGV || !on()) return __real_sigaction(s, a, o);
    if (o) { if (g_have) *o = g_judge; else memset(o, 0, sizeof *o); }
    if (!a) return 0;
    g_judge = *a; g_have = true;
    struct sigaction mine = *a; mine.sa_sigaction = on_segv; mine.sa_flags = a->sa_flags | SA_SIGINFO;
    return __real_sigaction(s, &mine, nullptr);
}
