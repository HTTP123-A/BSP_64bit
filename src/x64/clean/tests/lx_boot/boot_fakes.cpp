// boot_fakes.cpp - the game around clean/linux/boot/main_linux.cpp, made up: main() and quit_linux.cpp are the real ones, everything they call says its
// name. What the guest "does" comes from FAKE=owner|exit (run.py).
#include "guest.h"
#include "quit.h"
#include "../../lowstack.h"
#include "../../own/shared/handles.h"
#include <cstdarg>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
static void say(const char* s) { std::printf("%s\n", s); std::fflush(stdout); }
namespace x32 {
std::string g_args, g_exe_path; void (*g_exit)(u32); int (*g_import_words)(const char*, bool&);
void glog(const char* f, ...) { va_list a; va_start(a, f); std::vprintf(f, a); va_end(a); say(""); }
[[noreturn]] void gstop(Cpu*, const char* f, ...) { char b[500]; va_list a; va_start(a, f); std::vsnprintf(b, sizeof b, f, a); va_end(a); glog("STOP: %s", b); quit_all(3, "STOP"); }
#if !defined(NO_MEDIA)
bool sound_stop(u32 ms) { glog("sound_stop %u", ms); return true; }
namespace gfx { void report() { say("gfx::report"); } }
#endif
void load_image(const char*) { say("load_image"); } void bind_imports() {} int patches_gate(bool) { return 0; } void patches_args(const char*) {}
void boot_marks() {} void boot_stop(u32) {} void boot_report(const char*) {} void host_stacks_report() {}
void paths_init(const wchar_t*, const wchar_t*) {} void replace_install() { say("replace_install"); } void engine_log() { say("engine_log"); }
static char low[16];
Cpu* attach(const char*, u32) {
    if (const char* f = std::getenv("FAKE"); f && !std::strcmp(f, "owner")) game::ownerStop("heap block is below 4 GB", low);
    if (g_exit) g_exit(0); quit_all(0, "the fake game ended");
}
Cpu* cur() { return nullptr; }
Fn core_fn(u32) { return nullptr; }
u32 gcall(Cpu&, u32, std::initializer_list<u32>, u32, u32) { return 0; }
}
extern "C" unsigned long long run_on_stack(void*, unsigned long long, unsigned long long (*fn)(void*), void* a) { return fn(a); }
