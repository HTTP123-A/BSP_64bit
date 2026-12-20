// selftest.cpp: g++ -O1 selftest.cpp fs_rdtsc.cpp -Wl,--wrap,sigaction -o st && ./st   (exit 0 = rdtsc is deterministic after fs_tsc_reset, other SEGVs still reach the judge's handler)
// ORA_RDTSC=0 ./st must FAIL (exit 1): that is the planted old behaviour (real, moving rdtsc).
#include <csignal>
#include <cstdio>
#include <cstdint>
#include <ucontext.h>
#include <unistd.h>
#include <x86intrin.h>
extern "C" void fs_tsc_reset();
static volatile int g_judge_saw = 0;
static void judge_handler(int, siginfo_t*, void* uc) { g_judge_saw = 1; ((ucontext_t*)uc)->uc_mcontext.gregs[REG_RIP] += 0; _exit(g_judge_saw ? 0 : 3); }
static bool run3(uint64_t* o) { fs_tsc_reset(); for (int k = 0; k < 3; ++k) o[k] = __rdtsc(); return true; }
int main() {
    struct sigaction a{}; a.sa_sigaction = nullptr; a.sa_flags = SA_SIGINFO; a.sa_sigaction = judge_handler; sigaction(SIGSEGV, &a, nullptr);   // the "judge" handler, installed AFTER the constructor like rt.cpp does
    uint64_t x[3], y[3]; run3(x); for (volatile int i = 0; i < 100000000; i = i + 1) {} run3(y);
    bool same = x[0] == y[0] && x[1] == y[1] && x[2] == y[2], rising = x[1] > x[0] && x[2] > x[1];
    printf("run1 %llx %llx %llx | run2 %llx %llx %llx : same=%d rising=%d\n", (unsigned long long)x[0], (unsigned long long)x[1], (unsigned long long)x[2], (unsigned long long)y[0], (unsigned long long)y[1], (unsigned long long)y[2], same, rising);
    if (!(same && rising)) { puts("FAIL: rdtsc differs between two runs"); return 1; }
    fflush(stdout); *(volatile int*)0 = 1;   // a real fault must reach the judge handler (exit 0 from judge_handler)
    puts("FAIL: no fault"); return 2;
}
