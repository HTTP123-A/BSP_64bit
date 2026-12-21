// api.cpp - inside bsp_test.dll: the runtime functions the test drivers call, forwarded to boot.exe through TestApi; bsp_test_init reads the settings and starts them.
#include "test_api.h"
#include "../runtime/quit.h"
#include <cstdarg>
#include <cstdio>
#include <cstring>
#include <string>
namespace x32 {
static const TestApi* g_api;
bool set_fn(u32 va, void (*fn)(Cpu&), const char* who) { return g_api->set_fn(va, fn, who); }
Fn core_fn(u32 va) { return g_api->core_fn(va); }
u32 gcall(Cpu& c, u32 va, std::initializer_list<u32> st, u32 ecx, u32 edx) { return g_api->gcall(c, va, st, ecx, edx); }
void glog(const char* fmt, ...) { char b[4096]; va_list v; va_start(v, fmt); vsnprintf(b, sizeof b, fmt, v); va_end(v); g_api->glog("%s", b); }
[[noreturn]] void quit_all(u32 code, const char* why) { g_api->quit_all(code, why); for (;;) Sleep(1000); }
void boot_report(const char* why) { g_api->boot_report(why); }
volatile u64& test_vtime() { return *g_api->vtime; }
Fn wrap_fn(u32 va, Fn f) { return g_api->wrap_fn(va, f); }
Fn find(u32 va) { return g_api->find(va); }
void (**after_replace_slot())() { return g_api->after_replace; }
void lifted_hit_setup(const TestApi* a);   // lifted_hit.cpp
void autostart(const std::string& mission, const std::string& play, const std::string& end, const std::string& dump, const std::string& fixed, const std::string& speed, const std::string& resume);
}
static void read_keys(const char* file, std::string* v) {
    static const char* const key[7] = {"mission=", "play=", "end=", "dump=", "fixed=", "speed=", "resume="};
    if (FILE* f = _fsopen(file, "r", 0x40)) { char l[600]; while (fgets(l, sizeof l, f)) for (int k = 0; k < 7; ++k) if (!strncmp(l, key[k], strlen(key[k]))) { v[k] = l + strlen(key[k]); while (!v[k].empty() && (unsigned char)v[k].back() <= ' ') v[k].pop_back(); } fclose(f); }
}
extern "C" __declspec(dllexport) void bsp_test_init(const x32::TestApi* a) {
    if (!a || a->version != x32::TEST_API_VERSION) return;
    x32::g_api = a; std::string v[7]; read_keys(a->paths, v); read_keys((std::string(a->dir) + "test.ini").c_str(), v);
    x32::glog("test: mission=%s play=%s end=%s", v[0].c_str(), v[1].c_str(), v[2].c_str());
    // keys the boot host reads itself (boot/test_host.cpp) are named here too, so w4060_run.sh's key check finds them in this module
    static const char* const host_key = "attack_trace=";
    if (FILE* f = _fsopen((std::string(a->dir) + "test.ini").c_str(), "r", 0x40)) { char l[200]; while (fgets(l, sizeof l, f)) if (!strncmp(l, host_key, strlen(host_key))) x32::glog("test: %s", l); fclose(f); }
    x32::lifted_hit_setup(a);
    x32::autostart(v[0], v[1], v[2], v[3], v[4], v[5], v[6]);
}
