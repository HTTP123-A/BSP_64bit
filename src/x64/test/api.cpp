// api.cpp - inside bsp_test.dll: the runtime functions the test drivers call, forwarded to boot.exe through TestApi; bsp_test_init reads the settings and starts them.
#include "test_api.h"
#include "../runtime/quit.h"
#include <cstdarg>
#include <cstdio>
#include <cstring>
#include <string>
using u64 = unsigned long long;
namespace x32 {
static const TestApi* g_api;
bool set_fn(u32 va, void (*fn)(Cpu&), const char* who) { return g_api->set_fn(va, fn, who); }
Fn core_fn(u32 va) { return g_api->core_fn(va); }
u32 gcall(Cpu& c, u32 va, std::initializer_list<u32> st, u32 ecx, u32 edx) { return g_api->gcall(c, va, st, ecx, edx); }
void glog(const char* fmt, ...) { char b[4096]; va_list v; va_start(v, fmt); vsnprintf(b, sizeof b, fmt, v); va_end(v); g_api->glog("%s", b); }
[[noreturn]] void quit_all(u32 code, const char* why) { g_api->quit_all(code, why); for (;;) Sleep(1000); }
void boot_report(const char* why) { g_api->boot_report(why); }
volatile u64& test_vtime() { return *g_api->vtime; }
[[noreturn]] void gstop(Cpu*, const char* fmt, ...) { char b[4096]; va_list v; va_start(v, fmt); vsnprintf(b, sizeof b, fmt, v); va_end(v); g_api->glog("STOP: %s", b); quit_all(3, "test module"); }   // a fault of the test module itself: the flight ends, it judges nothing
Fn wrap_fn(u32 va, Fn f) { return g_api->wrap_fn(va, f); }
Fn find(u32 va) { return g_api->find(va); }
void (**after_replace_slot())() { return g_api->after_replace; }
void lifted_hit_setup(const TestApi* a);   // lifted_hit.cpp
void load_delay_setup(const std::string& seconds);  // autostart.cpp (load_delay=, PLANT: a slow mission load for the runner test)
void autostart(const std::string& mission, const std::string& play, const std::string& end, const std::string& dump, const std::string& fixed, const std::string& speed, const std::string& resume);
void formation_setup(const std::string& seconds);   // formation_test.cpp (formation=)
void gui_probe_setup(const std::string& on, const char* testDir);   // gui_probe.cpp (gui=1: pointer and widgets for the runner's mouse steps)
}
static void read_keys(const char* file, std::string* v) {
    static const char* const key[10] = {"mission=", "play=", "end=", "dump=", "fixed=", "speed=", "resume=", "formation=", "load_delay=", "gui="};
    if (FILE* f = _fsopen(file, "r", 0x40)) { char l[600]; while (fgets(l, sizeof l, f)) for (int k = 0; k < 10; ++k) if (!strncmp(l, key[k], strlen(key[k]))) { v[k] = l + strlen(key[k]); while (!v[k].empty() && (unsigned char)v[k].back() <= ' ') v[k].pop_back(); } fclose(f); }
}
// The first faults of the program code, before the runtime's own handler (eh/seh.cpp) touches them: a handler that faults itself hides the cause (25.12: guest esp outside its stack, 1 start of 29).
static LONG CALLBACK first_faults(EXCEPTION_POINTERS* p) {
    const EXCEPTION_RECORD& e = *p->ExceptionRecord; if (e.ExceptionCode != EXCEPTION_ACCESS_VIOLATION && e.ExceptionCode != EXCEPTION_ILLEGAL_INSTRUCTION && e.ExceptionCode != EXCEPTION_PRIV_INSTRUCTION) return EXCEPTION_CONTINUE_SEARCH;
    static volatile LONG shown; static __declspec(thread) bool inside; if (inside || InterlockedIncrement(&shown) > 4) return EXCEPTION_CONTINUE_SEARCH; inside = true;
    const CONTEXT& c = *p->ContextRecord; const HMODULE exe = GetModuleHandleA(nullptr); const auto b0 = reinterpret_cast<u64>(exe); const u64 size = reinterpret_cast<IMAGE_NT_HEADERS*>(b0 + reinterpret_cast<IMAGE_DOS_HEADER*>(exe)->e_lfanew)->OptionalHeader.SizeOfImage;
    x32::glog("first fault: thread %u code %08lX at %llX, %s address %llX", GetCurrentThreadId(), e.ExceptionCode, c.Rip, e.NumberParameters && e.ExceptionInformation[0] ? "write" : "read", e.NumberParameters > 1 ? e.ExceptionInformation[1] : 0);
    x32::glog("first fault: rax %llX rbx %llX rcx %llX rdx %llX rsi %llX rdi %llX rbp %llX rsp %llX r8 %llX r9 %llX r10 %llX r11 %llX r12 %llX r13 %llX r14 %llX r15 %llX", c.Rax, c.Rbx, c.Rcx, c.Rdx, c.Rsi, c.Rdi, c.Rbp, c.Rsp, c.R8, c.R9, c.R10, c.R11, c.R12, c.R13, c.R14, c.R15);
    std::string line; char t[40]; MEMORY_BASIC_INFORMATION m; VirtualQuery(reinterpret_cast<void*>(c.Rsp), &m, sizeof m); const u64 end = reinterpret_cast<u64>(m.BaseAddress) + m.RegionSize; int n = 0;
    for (u64 at = c.Rsp & ~7ull; at + 8 <= end && at < c.Rsp + 0x3000 && n < 40; at += 8) { const u64 v = *reinterpret_cast<u64*>(at); if (v - b0 < size) { snprintf(t, sizeof t, " +%llX:%llX", at - c.Rsp, v); line += t; ++n; } }
    x32::glog("first fault: code addresses on the stack%s", line.c_str());
    line.clear(); for (u64 at = c.Rsp & ~7ull; at + 8 <= end && at < c.Rsp + 0x140; at += 8) { snprintf(t, sizeof t, " %llX", *reinterpret_cast<u64*>(at)); line += t; }
    x32::glog("first fault: stack%s", line.c_str()); inside = false; return EXCEPTION_CONTINUE_SEARCH;
}
extern "C" __declspec(dllexport) void bsp_test_init(const x32::TestApi* a) {
    if (!a || a->version != x32::TEST_API_VERSION) return;
    x32::g_api = a; std::string v[10]; read_keys(a->paths, v); read_keys((std::string(a->dir) + "test.ini").c_str(), v);
    AddVectoredExceptionHandler(1, first_faults);
    x32::glog("test: mission=%s play=%s end=%s", v[0].c_str(), v[1].c_str(), v[2].c_str());
    // keys the boot host reads itself (boot/test_host.cpp) are named here too, so w4060_run.sh's key check finds them in this module
    static const char* const host_key = "attack_trace=";
    if (FILE* f = _fsopen((std::string(a->dir) + "test.ini").c_str(), "r", 0x40)) { char l[200]; while (fgets(l, sizeof l, f)) if (!strncmp(l, host_key, strlen(host_key))) x32::glog("test: %s", l); fclose(f); }
    x32::lifted_hit_setup(a);
    x32::formation_setup(v[7]);
    x32::load_delay_setup(v[8]);
    x32::gui_probe_setup(v[9], a->dir);
    x32::autostart(v[0], v[1], v[2], v[3], v[4], v[5], v[6]);
}
