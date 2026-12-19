// main.cpp - boot.exe: the game program, translated, in a 64-bit process. boot.exe [paths file] ; log: guest64.log in the current folder
#include "../guest.h"
#include "../quit.h"
#include "../../platform/windows/live.h"
#include "../../platform/render/d3d9/ring.h"
namespace x32 { void host_stacks_report(); }
#define NOMINMAX
#include <windows.h>
#include "../../game/replace/lowstack.h"
#include <cstdio>
#include <share.h>
namespace x32 { void load_image(const char* path); void bind_imports(); int patches_gate(bool); void patches_args(const char*); void boot_hooks(); void boot_stop(u32); void replace_install(); void boot_report(const char* why); void engine_log(); int start_high(const char*& why); void autostart(const std::string&, const std::string&, const std::string&, const std::string&, const std::string&, const std::string&); extern std::string g_args; extern void (*g_exit)(u32); extern __declspec(thread) u32 g_fs; }
namespace x32::gfx { void report(); }
using namespace x32;
static void on_exit_(u32 code) { glog("the game ends with code %u", code); x32::gfx::report(); }
static unsigned long long guest_main(void*) {
    Cpu* c = attach("main", 0x400000); const u32 entry = 0x400000 + m32(0x400000 + m32(0x40003C) + 40); glog("entry %08X", entry);
    u32 r = 0; try { if (core_fn(entry)) r = gcall(*c, entry); else { gcall(*c, 0xC1815E); r = gcall(*c, 0xBFD0DD); } } catch (const Resume& e) { gstop(c, "landing %08X: its function is not on the stack", e.va); }
    glog("entry returned %u", r); return r;
}
int main(int argc, char** argv) {
    SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX | SEM_NOOPENFILEERRORBOX);
    char exe[MAX_PATH]; GetModuleFileNameA(nullptr, exe, MAX_PATH); if (char* q = strrchr(exe, '\\')) q[1] = 0;
    const std::string here = exe, file = argc > 1 ? argv[1] : here + "boot\\paths.txt"; std::string v[13]; const char* const key[13] = {"exe=", "base=", "overlay=", "args=", "stop=", "strict=", "limit=", "mission=", "play=", "end=", "dump=", "fixed=", "speed="};   // stop=VA: end the run when the guest enters this function
    const char* why; if (const int r = start_high(why); r != -1) return r;   // high.cpp: once more, with the memory of the host above 4 GB
    glog("boot"); if (why) glog("boot: the host stays below 4 GB, %s failed", why);
    if (FILE* f = _fsopen(file.c_str(), "r", 0x40)) { char l[600]; while (fgets(l, sizeof l, f)) for (int k = 0; k < 13; ++k) if (!strncmp(l, key[k], strlen(key[k]))) { v[k] = l + strlen(key[k]); while (!v[k].empty() && (u8)v[k].back() <= ' ') v[k].pop_back(); } fclose(f); }
    for (int k = 0; k < 3; ++k) { auto& s = v[k]; if (s.empty()) gstop(nullptr, "%s: exe=, base=, overlay= needed", file.c_str()); if (s[1] != ':') s = here + s; }
    quit_watch((u32)atoi(v[6].c_str()), boot_report);                             // limit=SECONDS: a test run always ends by itself
    quit_add("memory report", gpages_report); quit_add("stack report", host_stacks_report); quit_add("sound and films", [] { sound_stop(1500); }); quit_add("renderer", [] { ring::close(6000); }, 7000);
    load_image(v[0].c_str()); bind_imports(); patches_gate(v[5] == "1"); patches_args(v[3].c_str()); if (!v[4].empty()) boot_stop(strtoul(v[4].c_str(), nullptr, 16)); boot_hooks(); engine_log(); autostart(v[7], v[8], v[9], v[10], v[11], v[12]); replace_install();
    paths_init(std::wstring(v[1].begin(), v[1].end()).c_str(), std::wstring(v[2].begin(), v[2].end()).c_str());
    g_args = v[3]; g_exit = on_exit_;
    // the guest runs on a host stack below 4 GB, so clean code may hand addresses of its locals to translated code
    const u32 size = 0x1000000, st = gpages(size); low_stack(gp(st), size); const u32 r = (u32)run_low(gp(st), size, guest_main, nullptr); quit_all(r, "the game's entry point returned");
}
