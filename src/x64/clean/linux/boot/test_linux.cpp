// test_linux.cpp - plan M5/M6 (linux_m5): boot/test_host.cpp's test driver door on Linux. There is no dll: test/autostart.cpp is linked into
// bsp_boot_rows and started only when the environment says so (G64_TEST), so a run without it is the owner's own game, as on Windows without test\test.ini.
//   G64_TEST=<file>            a test.ini (lines mission= play= end= dump= fixed= speed= resume= formation= attack_trace=), the same keys hidden_run.ps1 writes on Windows
//   G64_TEST='mission=IJN11;play=300;end=1'   the same keys inline (';' separated)
// main_linux.cpp calls test_load_linux() before replace_install and test_after() right after it (boot/main.cpp's order: test_load, replace_install, test_after).
#include "../../../runtime/guest.h"
#include "../../../runtime/quit.h"
#include "../../../test/test_api.h"
#include "../../../boot/attack_trace.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
namespace x32 {
void autostart(const std::string& mission, const std::string& play, const std::string& end, const std::string& dump, const std::string& fixed, const std::string& speed, const std::string& resume);
void formation_setup(const std::string& seconds);   // test/formation_test.cpp (formation=, B20.11 deployzoom)
static void (*g_after)();
volatile u64& test_vtime() { return g_vtime; }
void (**after_replace_slot())() { return &g_after; }
// Lua print -> the boot log ("lua: ..."), as boot/engine_log.cpp does on Windows (the Linux build has only its engine-log row): Lua's print writes
// each piece through fputs 0xBFE2B6; the separators "\t" and "\n" are left out. Only in test runs (G64_TEST): the M6 checkpoint tail prints its facts.
static Fn g_puts;
static void lua_puts(Cpu& c) { const u32 p = m32(c.esp + 4); if (p >= 0x10000 && p < 0xE0000000 && *gp<char>(p) != '\n' && *gp<char>(p) != '\t') { std::string s(gp<char>(p), strnlen(gp<char>(p), 2000)); while (!s.empty() && (unsigned char)s.back() < ' ') s.pop_back(); glog("lua: %s", s.c_str()); } g_puts(c); }
// G64_TEST_ENTER=76,79 : Enter (input action 4Ah, "confirm released this frame", 0x535EE0) once when the mission clock (state 0Dh) passes each
// second, as hidden_run.ps1's 'key:13' steps do on Windows (the CHECKPOINT flight presses it after JM05's 74 s intro film: the mission script
// itself, luaStageInit, only starts after the film). Wraps whatever runs at 0x535EE0 (autostart's own Enter for a held clock stays).
static Fn g_key; static float g_enter_at[16]; static int g_enter_n, g_enter_i; static bool g_enter_due;
static void key_at(Cpu& c) {
    if (g_enter_i < g_enter_n) { const u32 g = m32(0xE188A8), p = m32(0x1090AB0); if (g >= 0x10000 && p >= 0x10000 && m32(g + 0x5D4) == 0x0D && *gp<float>(p + 4) >= g_enter_at[g_enter_i]) { g_enter_due = true; glog("MISSION Enter (test key) at clock %.1f", *gp<float>(p + 4)); ++g_enter_i; } }
    if (g_enter_due && m32(c.esp + 4) == 0x4A) { g_enter_due = false; c.eax = 1; c.esp += 8; return; }
    g_key(c);
}
static bool g_on;
void input_script_install();   // input_script_linux.cpp (M3): G64_INPUT, the game driven by input only
void test_after() {
    if (g_after) g_after(); input_script_install(); if (!g_on) return;
    g_puts = wrap_fn(0xBFE2B6, lua_puts); glog("test: Lua print -> log (fputs 00BFE2B6): %s", g_puts ? "ok" : "FAILED, no function there");
    if (const char* e = std::getenv("G64_TEST_ENTER")) { for (const char* q = e; *q && g_enter_n < 16; ) { g_enter_at[g_enter_n++] = (float)atof(q); q = strchr(q, ','); if (!q) break; ++q; }
        g_key = wrap_fn(0x535EE0, key_at); glog("test: %d Enter presses at mission clock %s: %s", g_enter_n, e, g_key ? "ok" : "FAILED, no function at 00535EE0"); }
}
static const char* const kKey[9] = {"mission=", "play=", "end=", "dump=", "fixed=", "speed=", "resume=", "formation=", "attack_trace="};
static void take(const std::string& line, std::string* v) {
    for (int k = 0; k < 9; ++k) if (!line.compare(0, strlen(kKey[k]), kKey[k])) { v[k] = line.substr(strlen(kKey[k])); while (!v[k].empty() && (unsigned char)v[k].back() <= ' ') v[k].pop_back(); }
}
void test_load_linux() {
    const char* t = std::getenv("G64_TEST"); if (!t || !*t) return;
    std::string v[9];
    if (strchr(t, '=')) { std::string s = t; size_t a = 0; while (a <= s.size()) { size_t e = s.find(';', a); if (e == s.npos) e = s.size(); take(s.substr(a, e - a), v); a = e + 1; } }
    else if (FILE* f = fopen(t, "r")) { char l[600]; while (fgets(l, sizeof l, f)) take(l, v); fclose(f); }
    else { glog("test: G64_TEST=%s does not open", t); return; }
    g_on = true;
    glog("test: linked driver (G64_TEST): mission=%s play=%s end=%s resume=%s", v[0].c_str(), v[1].c_str(), v[2].c_str(), v[6].c_str());
    formation_setup(v[7]);
    if (v[8] == "1") { attack_trace::logLine = glog; attack_trace::listener = &attack_trace::recorder; glog("test: attack_trace on"); }   // as boot/test_host.cpp
    autostart(v[0], v[1], v[2], v[3], v[4], v[5], v[6]);
}
}
