// late_fault_test - Linux: a jobs helper that is left behind and reads memory the game has given back ends its work, not the game (late_fault.h,
// d3d9/short_many.h help_one). The real signal handler (clean/linux/boot/seh_linux.cpp) with stand-ins for the runtime it calls.
//   late_fault_test          a late fault ends the work and the thread goes on, 200 times, on 4 threads at once; work without a fault runs to its end
//   late_fault_test early    a fault while the work is NOT late: must end the process by SIGSEGV as before (the runner expects it)
#include "eh/eh.h"
#include <windows.h>
#include <atomic>
#include <cstdarg>
#include <cstdio>
#include <cstring>
#include <sys/mman.h>
#include <thread>
#include <vector>
#include "clean/late_fault.h"
namespace x32 {   // what seh_linux.cpp takes from the runtime: only gpages (the signal stack) is reached here
__declspec(thread) GThread* t_me; __declspec(thread) u32 g_fs; volatile xlong32 g_saves_off;
Cpu* cur() { return nullptr; } void glog(const char*, ...) {} void saves_off(const char*) {}
[[noreturn]] void gstop(Cpu*, const char* f, ...) { std::printf("FAIL gstop: %s\n", f); std::fflush(stdout); _exit(2); }
bool dispatch(Cpu&, u32, u32) { return false; } void unhandled(Cpu&, u32, u32) {} void ctx_fill(Cpu&, G_Ctx*, u32, u32) {}
u32 gpages(u32 n, u32, bool, u32) { void* p = mmap(nullptr, n, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_32BIT, -1, 0); return p == MAP_FAILED ? 0 : (u32)(uintptr_t)p; }
}
static std::atomic<bool> g_leave;
int main(int argc, char** argv) {
    x32::faults_on();
    static volatile char* const gone = static_cast<char*>(mmap(nullptr, 0x1000, PROT_NONE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0));
    const auto late = [] { return g_leave.load(); };
    if (argc > 1 && !std::strcmp(argv[1], "early")) { late_fault::run(late, [] { (void)gone[0]; }); std::printf("FAIL: a fault of work that is not late was swallowed\n"); return 1; }
    int ran = 0; bool ok = late_fault::run(late, [&] { ++ran; }) && ran == 1 && !late_fault::t_guard;
    g_leave = true; std::atomic<int> ended{0}; std::vector<std::thread> t;
    for (int k = 0; k < 4; ++k) t.emplace_back([&] { for (int i = 0; i < 200; ++i) if (!late_fault::run(late, [] { (void)gone[8]; }) && !late_fault::t_guard) ++ended; });
    for (auto& x : t) x.join();
    ok = ok && ended == 800; std::printf("late faults that ended their work only: %d of 800\n%s\n", ended.load(), ok ? "LATE FAULT PASS" : "LATE FAULT FAIL"); return !ok;
}
