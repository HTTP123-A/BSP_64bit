// test_host.cpp - the only door for test drivers (class 45). boot.exe has no test control of its own: test\bsp_test.dll next to boot.exe is loaded only when
// test\test.ini there says enabled=1. The player package never has that folder (package/make_package.py copies single files; obj/playercheck.py checks it).
#include "../runtime/guest.h"
#include "attack_trace.h"
#include "../runtime/quit.h"
#include "../test/test_api.h"
#include <cstdio>
#include <cstring>
#include <string>
namespace x32 {
void boot_report(const char*); Fn find(u32 target);
static void quit_(u32 code, const char* why) { quit_all(code, why); }
static void (*g_after)();
void test_after() { if (g_after) g_after(); }                            // boot main: right after replace_install; nothing without the test module
void test_load(const std::string& here, const std::string& paths) {
    const std::string ini = here + "test\\test.ini"; bool on = false, trace = false;
    if (FILE* f = _fsopen(ini.c_str(), "r", 0x40)) { char l[200]; while (fgets(l, sizeof l, f)) {
        if (!strncmp(l, "enabled=1", 9)) on = true;
        if (std::string(l, strcspn(l, "\r\n")) == "attack_trace=1") trace = true;
    } fclose(f); }
    if (!on) return;
    const HMODULE m = LoadLibraryA((here + "test\\bsp_test.dll").c_str()); if (!m) { glog("test: %s says enabled=1 but test\\bsp_test.dll does not load (%lu)", ini.c_str(), GetLastError()); return; }
    const auto init = (void (*)(const TestApi*))GetProcAddress(m, "bsp_test_init"); if (!init) { glog("test: bsp_test.dll without bsp_test_init"); return; }
    static std::string p, d; p = paths; d = here + "test\\";
    static const TestApi a{TEST_API_VERSION, set_fn, core_fn, gcall, glog, quit_, boot_report, p.c_str(), d.c_str(), &g_vtime, wrap_fn, find, &g_after};
    glog("test: module test\\bsp_test.dll loaded (test.ini enabled=1)"); init(&a);
    if (trace) {
        attack_trace::logLine = glog;
        attack_trace::listener = &attack_trace::recorder;
    }
}
}
