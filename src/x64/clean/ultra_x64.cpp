// ultra_x64.cpp - what bsp_ultra.dll's own hook.cpp / log.cpp gave the features, for the x64 program. settings.cpp runs unchanged (port.py `extra`).
// A hook is a line in a table: address -> our function. As in the 32-bit game the first HookJmp for an address wins (the second finds other bytes), only
// HookRetarget takes it over; replace_install gets the final table. Install() functions run in the order of their line in dll\main.cpp.
// A write into the exe's machine code (0x401000..0xCE3000) does nothing for the translated functions: it is logged with the place that did it.
#include "entry.h"
#include "guestfn.h"   // ProtWord + port_protect (linuxlogic 73b96d07e; the runtime units have no pre_x64.h forced include)
#include "gen_src/modules/lift_lab/bsp_lift_lab.h"
#define NOMINMAX
#include <windows.h>
#include <cstdarg>
#include <algorithm>
#include <cstdio>
#include <map>
#include <mutex>
#include <string>
#include <vector>
namespace x32 {
struct Hook { const void* target; Fn fn; std::string name; };
static std::mutex& lock() { static std::mutex m; return m; }
static std::map<u32, Hook>& hooks() { static std::map<u32, Hook> m; return m; }
static std::multimap<int, void (*)()>& installers() { static std::multimap<int, void (*)()> v; return v; }
void at_install(void (*fn)(), int order) { installers().insert({order, fn}); }   // order = line of dll\main.cpp: the order of the 32-bit DLL;             // x64\*.inc: runs an Install() of dll\features before the table is handed over
bool rep_has(u32 va);                                                     // replace.cpp: one of our functions is registered there
void hooks_to_table() {                                                   // first thing in replace_install: the guest image is loaded, nothing runs yet
    for (auto& [order, f] : installers()) f();
    for (auto& [va, h] : hooks()) {
        const std::string m = h.name.substr(0, h.name.find(' '));
        if (h.fn) reg_fn(_strdup(m.c_str()), va, h.fn, _strdup(h.name.c_str())); else reg_site(_strdup(m.c_str()), va, h.target, -1, _strdup(h.name.c_str()));
    }
}
static bool code(uintptr_t a) { return a >= 0x401000 && a < 0xCE3000; }
int port_protect(const char* file, int line, void* at, size_t n, ProtWord prot, ProtWord* old) {
    static std::map<std::pair<const char*, int>, int> seen;
    if (code((uintptr_t)at) && (prot & 0xCC)) { std::lock_guard<std::mutex> l(lock()); if (seen[{file, line}]++ < 8) glog("OPEN PATCH: %08X, %u bytes, %s:%d (no effect on the translation)", (u32)(uintptr_t)at, (u32)n, file, line); }
    return VirtualProtect(at, n, prot, old);
}
}
namespace ultra {
unsigned g_self_md5 = 0;
using CallReader = bool (*)(unsigned long long&);
void Log(const char* fmt, ...) { char b[2048]; va_list ap; va_start(ap, fmt); vsnprintf(b, sizeof b, fmt, ap); va_end(ap); x32::glog("%s", b); }
void LogExitMode() {}
void LogSync() {}
const char* PortIniPath() {                                               // the owner's settings: in our overlay folder, else in the game folder, else the package's (bin\\bsp_ultra.ini), else the ones of the sources
    static const std::string p = [] {
        char b[MAX_PATH * 2] = {};
        if (GetEnvironmentVariableA("G64_INI", b, sizeof b)) return std::string(b);
        const std::wstring w = x32::path_map(L"bsp_ultra.ini", false);
        if (GetFileAttributesW(w.c_str()) != INVALID_FILE_ATTRIBUTES) { WideCharToMultiByte(CP_ACP, 0, w.c_str(), -1, b, sizeof b, nullptr, nullptr); return std::string(b); }
        char e[MAX_PATH * 2] = {};                                         // 16/12: the package's own settings (pack_player.py: bin\\bsp_ultra.ini = config/game of its tree)
        if (DWORD n = GetModuleFileNameA(nullptr, e, MAX_PATH); n && n < MAX_PATH) {
            std::string d(e); d.resize(d.find_last_of("\\/") + 1);
            for (const char* rel : {"bin\\bsp_ultra.ini", "bsp_ultra.ini"}) if (GetFileAttributesA((d + rel).c_str()) != INVALID_FILE_ATTRIBUTES) return d + rel;
        }
        return std::string("C:\\BSP\\BSP_Source\\config\\game\\bsp_ultra.ini");
    }();
    static const bool said = (x32::glog("settings: %s", p.c_str()), true); (void)said;
    return p.c_str();
}
// 22.12: the player's own values of the Options menu (own/menu/options/video_page.cpp writes them, settings.cpp UserValue reads them first):
// G64_USER_INI, else <home>\boot\bsp_user.ini (bin\boot\ of a package, beside the d3d9.ini the launcher writes; no package ships the file)
const char* PortUserIniPath() {
    static const std::string p = [] {
        char b[MAX_PATH * 2] = {};
        if (GetEnvironmentVariableA("G64_USER_INI", b, sizeof b)) return std::string(b);
        std::string home;                                                // as runtime/home.cpp x32::home(): G64_HOME, else the exe's folder
        if (const DWORD n = GetEnvironmentVariableA("G64_HOME", b, MAX_PATH); n && n < MAX_PATH) home = b;
        else if (const DWORD m = GetModuleFileNameA(nullptr, b, MAX_PATH); m && m < MAX_PATH) { home = b; home.erase(home.find_last_of("\\/") + 1); }
        if (!home.empty() && home.back() != '\\' && home.back() != '/') home += '\\';
        return home + "boot\\bsp_user.ini";
    }();
    return p.c_str();
}
// callers read a result the C++ does not give, or the C++ does not pass on a register: refused in the 32-bit game and here
const uintptr_t kRetBad[] = {
#include "gen_src/dll/features/ret_bad.inc"
#include "gen_src/dll/features/livein_bad.inc"
};
static bool Put(const char* name, uintptr_t at, const uint8_t* orig, size_t len, const void* target, x32::Fn fn, bool takeOver, bool eaxHandled = false) {
    const x32::u32 va = (x32::u32)at; const bool b8 = ::liftlab::B8(va) != nullptr;
    if (!takeOver) {
        for (uintptr_t bad : kRetBad) if (bad == at && !b8 && !eaxHandled && !::liftlab::Force(va)) { x32::glog("%s: %08X refused - ret_bad.inc / livein_bad.inc", name, va); return false; }
        if (orig && len && memcmp((const void*)at, orig, len)) { x32::glog("%s: %08X other bytes in the exe, not set", name, va); return false; }
    }
    std::lock_guard<std::mutex> l(x32::lock()); const bool there = x32::hooks().count(va) != 0;
    if (takeOver ? !there && !x32::rep_has(va) : there) { if (!takeOver) x32::glog("%s: %08X belongs to %s already", name, va, x32::hooks()[va].name.c_str()); return false; }
    x32::hooks()[va] = {target, fn, name ? name : ""};
    return true;
}
bool HookFn(const char* name, uintptr_t at, const uint8_t* orig, size_t len, x32::Fn fn) { return Put(name, at, orig, len, nullptr, fn, false); }   // f(Cpu&) made by hand
bool HookJmp(const char* name, uintptr_t at, const uint8_t* orig, size_t len, const void* target) { return Put(name, at, orig, len, target, nullptr, false); }
bool HookJmpCounted(const char* name, uintptr_t at, const uint8_t* orig, size_t len, const void* target, volatile long*) { return Put(name, at, orig, len, target, nullptr, false); }   // lp64-ok: the declaration of src/game/features/ultra.h (32-bit DLL, host counters only)
bool HookB8(const char* name, uintptr_t at, const uint8_t* orig, size_t len, const void* target, volatile long*) { return Put(name, at, orig, len, target, nullptr, false); }   // lp64-ok: the declaration of src/game/features/ultra.h (32-bit DLL, host counters only)
bool HookLast46(const char* name, uintptr_t at, const uint8_t* orig, size_t len, const void* target, bool eaxHandled, bool) { return Put(name, at, orig, len, target, nullptr, false, eaxHandled); }
bool HookExactLeaf(uintptr_t va, const uint8_t* orig, const void* target) { return Put("leaves", va, orig, 5, target, nullptr, false); }
bool HookRetarget(const char* name, uintptr_t at, const void* target, volatile long*) { return Put(name, at, nullptr, 0, target, nullptr, true); }   // lp64-ok: the declaration of src/game/features/ultra.h (32-bit DLL, host counters only)
const void* HookKeepThunk(uintptr_t, unsigned, unsigned, unsigned, const void* target) { return target; }   // the adapters always keep ecx / edx
bool HookIsOurs(uintptr_t at, uintptr_t* target) {
    std::lock_guard<std::mutex> l(x32::lock()); auto i = x32::hooks().find((x32::u32)at);
    if (target) *target = i == x32::hooks().end() ? 0 : (uintptr_t)i->second.target;
    return i != x32::hooks().end() || x32::rep_has((x32::u32)at);
}
const char* HookOwner(uintptr_t at, uintptr_t* target) {
    if (!HookIsOurs(at, target)) return nullptr;
    std::lock_guard<std::mutex> l(x32::lock()); auto i = x32::hooks().find((x32::u32)at); return i == x32::hooks().end() ? "module table" : i->second.name.c_str();
}
namespace netlift { int OwnXlive(const char** why) { if (why) *why = "imports\\imp_xlive.cpp"; return 1; } }   // Games for Windows Live is always our offline version here
namespace d3dcensus { void Flush() {} }                                      // 32-bit D3D9 diagnosis, called at exit by settings.cpp
namespace leaves { bool Owns(uintptr_t) { return false; } }
bool PatchIat(const char* dll, void* real, void* hook, HMODULE) { x32::glog("OPEN PATCH: import of %s (%p -> %p): imports are ours here, the change belongs into imports\\", dll, real, hook); return false; }
void RegisterCalls(const char*, uintptr_t, const char*, volatile long*, CallReader) {}   // lp64-ok: the declaration of src/game/features/ultra.h (32-bit DLL, host counters only)
volatile long* CheckedLiftCounter(volatile long* counter) { return counter; }   // lp64-ok: the declaration of src/game/features/ultra.h (32-bit DLL, host counters only)
void WriteCallList() {}
}
