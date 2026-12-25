// d3d9_posix.h (linux_p L4, 22.12.2026) - forced include (-include) of the d3d9 facade's Linux build. The facade's own sources stay one set for both
// systems: what Windows gives them comes from DXVK-native's windows.h (numbers, structs, d3d9.h interfaces) + renderer/linux/win_shim.h (time, events,
// ini files, strings) + this file (MSVC words, the few user32/kernel32 calls of the facade). Nothing in here pretends: a call that has no Linux answer
// fails and says so once (winshim::absent).
#pragma once
#include <dlfcn.h>
#include "../../renderer/linux/win_shim.h"
#include <sched.h>
#include <sys/mman.h>
#include <sys/syscall.h>
#include <pthread.h>
#include <climits>
#include <type_traits>
#include <cwctype>
#include <algorithm>
#include <map>
#include <unordered_map>
#include <vector>
#include <utility>
#include <initializer_list>

// ---- MSVC words
#ifndef __forceinline
#define __forceinline inline __attribute__((always_inline))
#endif
#undef __declspec
#define __declspec(x) D3D9P_DS_##x
#define D3D9P_DS_thread thread_local
#define D3D9P_DS_noinline __attribute__((noinline))
#define D3D9P_DS_noreturn __attribute__((noreturn))
#define D3D9P_DS_dllexport __attribute__((visibility("default")))
#define D3D9P_DS_selectany __attribute__((weak))
#define D3D9P_DS_align(n) __attribute__((aligned(n)))
#define D3D9P_DS_safebuffers
#define __fastcall
#define __thiscall
#define __vectorcall
#define __assume(x) ((void)0)
#define __debugbreak() __builtin_trap()
#define _countof(a) (sizeof(a) / sizeof((a)[0]))
#define _ReturnAddress() __builtin_return_address(0)
// no structured exceptions on Linux (__try is libstdc++'s own word there): the few __try blocks of the facade have #ifdef _WIN32
#define _ReadWriteBarrier() asm volatile("" ::: "memory")
#include <cpuid.h>                                              // __cpuidex (gcc 11+)
// LP64 (23.12): T = long would touch 8 bytes where Windows touches 4 (a guest COM count and its neighbour): such a call does not compile
template <class T> inline constexpr bool kWinWidth = !std::is_same_v<std::remove_cv_t<T>, long> && !std::is_same_v<std::remove_cv_t<T>, unsigned long>;   // lp64-ok: names long to refuse it
template <class T> inline T _InterlockedIncrement(volatile T* p) { static_assert(kWinWidth<T>, "long is 8 bytes on Linux: LONG / int32_t"); return __atomic_add_fetch(p, 1, __ATOMIC_SEQ_CST); }
template <class T> inline T _InterlockedDecrement(volatile T* p) { static_assert(kWinWidth<T>, "long is 8 bytes on Linux: LONG / int32_t"); return __atomic_sub_fetch(p, 1, __ATOMIC_SEQ_CST); }
template <class T, class V> inline T _InterlockedExchange(volatile T* p, V v) { static_assert(kWinWidth<T>, "long is 8 bytes on Linux: LONG / int32_t"); return __atomic_exchange_n(p, (T)v, __ATOMIC_SEQ_CST); }
template <class T, class V> inline T _InterlockedExchangeAdd(volatile T* p, V v) { static_assert(kWinWidth<T>, "long is 8 bytes on Linux: LONG / int32_t"); return __atomic_fetch_add(p, (T)v, __ATOMIC_SEQ_CST); }
template <class T, class V, class C> inline T _InterlockedCompareExchange(volatile T* p, V x, C c) { static_assert(kWinWidth<T>, "long is 8 bytes on Linux: LONG / int32_t"); T e = (T)c; __atomic_compare_exchange_n(p, &e, (T)x, false, __ATOMIC_SEQ_CST, __ATOMIC_SEQ_CST); return e; }
inline LONG64 InterlockedAdd64(volatile LONG64* p, LONG64 v) { return __atomic_add_fetch(p, v, __ATOMIC_SEQ_CST); }
inline unsigned char _BitScanForward(DWORD* i, DWORD m) { if (!m) return 0; *i = (DWORD)__builtin_ctz(m); return 1; }   // DWORD: 32 bits as on Windows
inline unsigned char _BitScanReverse(DWORD* i, DWORD m) { if (!m) return 0; *i = 31u - (DWORD)__builtin_clz(m); return 1; }
inline void __stosd(uint32_t* d, uint32_t v, size_t n) { for (size_t i = 0; i < n; ++i) d[i] = v; }
template <size_t N> inline int wcscpy_s(wchar_t (&d)[N], const wchar_t* s) { wcsncpy(d, s, N - 1); d[N - 1] = 0; return 0; }
#ifndef MAX_PATH
#define MAX_PATH 260
#endif

// ---- threads
// mthread (23.12): gettid was a system call on every call; gfx::Lock (each D3D9 facade call), packet tid() and cs_enter ask it all the time
// (Linux profile, big: 25-38 % of the game thread). The answer is fixed for the life of a thread: kept per thread, read once. A fork child
// keeps the parent's thread_local but is a new thread: pthread_atfork clears the cache of the forking thread (the only one in the child).
inline DWORD& tidCache() { thread_local DWORD t = 0; return t; }
inline DWORD GetCurrentThreadId() {
    static const bool forkReset = (pthread_atfork(nullptr, nullptr, [] { tidCache() = 0; }), true); (void)forkReset;
    DWORD& t = tidCache(); if (!t) t = static_cast<DWORD>(syscall(SYS_gettid)); return t;
}
inline BOOL SwitchToThread() { sched_yield(); return TRUE; }
inline HANDLE CreateEventA(void*, BOOL manual, BOOL initial, const char*) { return CreateEventW(nullptr, manual, initial, nullptr); }
#define QS_SENDMESSAGE 0x0040
#define QS_ALLINPUT 0x04FF
#define MWMO_INPUTAVAILABLE 0x0004
#define PM_NOREMOVE 0
// the renderer's thread and the game's wait the same way; there are no window messages to let through on Linux (SDL events are the window's thread's own)
inline DWORD MsgWaitForMultipleObjectsEx(DWORD n, const HANDLE* h, DWORD ms, DWORD, DWORD) { return n == 1 ? WaitForSingleObject(h[0], ms) : (Sleep(ms), WAIT_TIMEOUT); }

// ---- memory: VirtualQuery answers "mapped or not" (msync fails with ENOMEM on a page nobody mapped); the protection is not known, it says read-write
#define MEM_COMMIT 0x1000
#define MEM_FREE 0x10000
#define PAGE_NOACCESS 0x01
#define PAGE_READWRITE 0x04
#define PAGE_GUARD 0x100
inline bool d3d9p_mapped(const void* p) { const uintptr_t a = (uintptr_t)p & ~(uintptr_t)4095; return msync((void*)a, 4096, MS_ASYNC) == 0; }

// ---- user32: display modes from SDL (the window side, L5) and the usual sizes
#define ENUM_CURRENT_SETTINGS ((DWORD)-1)
#define DM_INTERLACED 0x00000002
#define MONITOR_DEFAULTTOPRIMARY 0x00000001
struct DEVMODEW { WORD dmSize; DWORD dmBitsPerPel, dmPelsWidth, dmPelsHeight, dmDisplayFlags, dmDisplayFrequency; };
// M8 (22.12): the modes of the display SDL sees (a 4K monitor: its own list; Xvfb: the screen size) + the usual window sizes up to 3840x2160,
// so a Resolution of options.txt such as 2560 1440 is a mode the game accepts (before: a fixed list up to 1920x1080, anything else -> 640x480).
// fix2010 (23.12, review_b2010 item 9): SDL is dlopen'ed (user_sdl.cpp, RTLD_GLOBAL; the native player RTLD_LOCAL), so weak names stayed null for
// good: every screen looked like 3840x2160@60 (B20.8b 1920x1080). Now the names are looked up at the call (dlopen NOLOAD of the loaded SDL, then
// the global scope); a program without SDL (d3d9_replay) still gets the usual sizes only. A list without SDL's modes is not kept (SDL may come later).
// A window on a monitor gets only sizes the monitor can show (d3d9p_fitMonitor, set by facade.cpp modes() unless off screen): 3840x2160 was offered on
// every screen. An options.txt that names such a size gets the monitor's own (clean/own/mission/stored_size.h). Without SDL's modes nothing is cut.
// Scaling 25.12: the sizes of the monitor in use = live.ini monitor= (x32::screen_index, imports/linux/imp_user32_sdl.inc); a number that is not there = the first one, as in user_sdl.cpp.
namespace x32 { int screen_index() __attribute__((weak)); }   // a program without the window side (d3d9_replay) has none
inline int& d3d9p_wanted() { static int n = 0; return n; }
inline bool& d3d9p_fitMonitor() { static bool fit = false; return fit; }
struct D3d9pSdlMode { unsigned format; int w, h, refresh_rate; void* driverdata; };
template <class F> inline F d3d9p_sdl(const char* name) {
    void* lib = dlopen("libSDL2-2.0.so.0", RTLD_LAZY | RTLD_NOLOAD);
    void* f = lib ? dlsym(lib, name) : nullptr;
    if (!f) f = dlsym(RTLD_DEFAULT, name);
    return reinterpret_cast<F>(f);
}
inline int d3d9p_screen() { const auto n = d3d9p_sdl<int (*)()>("SDL_GetNumVideoDisplays"); return n && d3d9p_wanted() > 0 && d3d9p_wanted() < n() ? d3d9p_wanted() : 0; }
inline std::vector<D3d9pSdlMode> d3d9p_read_modes(bool& fromSdl) {
    std::vector<D3d9pSdlMode> r;
    const auto count = d3d9p_sdl<int (*)(int)>("SDL_GetNumDisplayModes");
    const auto get = d3d9p_sdl<int (*)(int, int, D3d9pSdlMode*)>("SDL_GetDisplayMode");
    const int at = d3d9p_screen(), n = count && get ? count(at) : -1; int mostW = 0, mostH = 0;
    for (int i = 0; i < n; ++i) { D3d9pSdlMode m{}; if (get(at, i, &m) == 0 && m.w > 0 && m.h > 0) { r.push_back(m); mostW = std::max(mostW, m.w); mostH = std::max(mostH, m.h); } }
    fromSdl = !r.empty();
    for (auto s : std::initializer_list<std::pair<int, int>>{{800, 600}, {1024, 768}, {1280, 720}, {1280, 1024}, {1366, 768}, {1600, 900}, {1920, 1080}, {1920, 1200}, {2560, 1080}, {2560, 1440}, {3440, 1440}, {3840, 2160}})
        if ((!d3d9p_fitMonitor() || !fromSdl || (s.first <= mostW && s.second <= mostH)) && std::none_of(r.begin(), r.end(), [&](const D3d9pSdlMode& m) { return m.w == s.first && m.h == s.second; })) r.push_back({0, s.first, s.second, 60, nullptr});
    return r;
}
inline bool& d3d9p_keptFromSdl() { static bool kept = false; return kept; }
inline const std::vector<D3d9pSdlMode>& d3d9p_modes() {
    static std::vector<D3d9pSdlMode> kept;
    bool& keptFromSdl = d3d9p_keptFromSdl();
    if (!keptFromSdl) { bool fromSdl = false; std::vector<D3d9pSdlMode> v = d3d9p_read_modes(fromSdl); if (fromSdl || kept.empty()) { kept = std::move(v); keptFromSdl = fromSdl; } }
    return kept;
}
inline bool d3d9p_monitorRead() { return d3d9p_fitMonitor() && d3d9p_keptFromSdl(); }   // the sizes are those of the monitor the game stands on
inline BOOL EnumDisplaySettingsW(const wchar_t*, DWORD i, DEVMODEW* m) {
    const auto& v = d3d9p_modes(); D3d9pSdlMode d{};
    const auto current = d3d9p_sdl<int (*)(int, D3d9pSdlMode*)>("SDL_GetCurrentDisplayMode");
    if (i == ENUM_CURRENT_SETTINGS) { if (!(current && current(d3d9p_screen(), &d) == 0 && d.w > 0)) d = *std::max_element(v.begin(), v.end(), [](auto& a, auto& b) { return a.w * a.h < b.w * b.h; }); }
    else if (i < v.size()) d = v[i]; else return FALSE;
    m->dmBitsPerPel = 32; m->dmPelsWidth = (DWORD)d.w; m->dmPelsHeight = (DWORD)d.h; m->dmDisplayFlags = 0; m->dmDisplayFrequency = d.refresh_rate > 0 ? (DWORD)d.refresh_rate : 60; return TRUE;
}
inline HMONITOR MonitorFromPoint(POINT, DWORD) { return (HMONITOR)(intptr_t)1; }
inline DWORD GetFullPathNameW(const wchar_t* p, DWORD n, wchar_t* b, wchar_t**) { DWORD i = 0; for (; p[i] && i + 1 < n; ++i) b[i] = p[i]; if (n) b[i] = 0; return i; }
