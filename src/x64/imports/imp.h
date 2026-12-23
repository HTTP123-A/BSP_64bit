// imp.h - shared by the import shims (helper A). Outside imports/ only the three settings matter (boot program).
#pragma once
#include "../runtime/guest.h"
#ifdef __linux__
#include "linux/k32_posix.h"
#else
#define NOMINMAX
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <wincrypt.h>
#endif
#include <cstdio>
#include <string>
namespace x32 {
const std::string& home();          // runtime/home.cpp: folder of boot\*.ini, renderer\, imports\ (the exe's folder or G64_HOME)
// ---- settings: the boot program may set them before the guest starts
extern std::string g_exe_path;       // what GetModuleFileNameA(NULL) and argv[0] say. Empty: <current directory>\battlestationspacific.exe
extern std::string g_args;           // command line after argv[0], e.g. "skipLogos"
extern void (*g_exit)(u32 code);     // called by ExitProcess / TerminateProcess before the process ends (may be null)

// Runs a Win32 call with the guest's last error as the host's, so a call that does not touch it leaves it alone, like on real Windows.
template <class F> static inline auto w32(F f) { ::SetLastError(get_err()); const auto r = f(); set_err(::GetLastError()); return r; }
#define RETW(...) do { const auto rw_ = x32::w32([&] { return (__VA_ARGS__); }); c.eax = (x32::u32)(x32::u64)(rw_); return; } while (0)   // value / BOOL / h32(handle)
#define FAIL(err, val) do { x32::set_err(err); RET32(val); } while (0)
static inline void cpy(char* d, size_t n, const std::string& s) { if (!n) return; const size_t k = s.size() < n - 1 ? s.size() : n - 1; memcpy(d, s.data(), k); d[k] = 0; }
#define ONCE_LOG(...) do { static bool once_; if (!once_) { once_ = true; x32::glog(__VA_ARGS__); } } while (0)

struct G_SECATTR { u32 len, sd, inherit; };
static inline SECURITY_ATTRIBUTES* sec(u32 g, SECURITY_ATTRIBUTES& s) {   // the 32-bit security descriptor is left out (host default): only the game's own pipe uses one
    if (!g) return nullptr;
    s = {sizeof s, nullptr, (BOOL)gp<G_SECATTR>(g)->inherit}; return &s;
}
u32 module_token(const char* name, bool load);   // imp_kernel32.cpp
const char* module_name(u32 token);              // "kernel32"; null = unknown token
std::string exe_path(); std::string ansi_folder(const std::wstring& folder, int csidl);   // ansi_folder: a path the guest can use for a folder of the user (imp_system.cpp)
// ---- files: guest path -> real path (runtime/paths.cpp). Devices and pipes stay as they are. dir_ok: the folder the guest names exists (game folder or overlay)
std::wstring wide(const char* s); bool is_device(const std::wstring& p); bool dir_ok(const std::wstring& guest);
static inline std::wstring file_in(u32 a) { const std::wstring p = a ? wide(gp<char>(a)) : std::wstring(); return is_device(p) ? p : path_full(p); }   // always a full path: relative names start at the guest's current folder
static inline std::wstring mapped(const std::wstring& p, bool write) { return p.empty() || is_device(p) ? p : path_map(p, write); }
}
