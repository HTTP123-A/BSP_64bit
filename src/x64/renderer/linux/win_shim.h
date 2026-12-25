// win_shim.h (linux_native R3, 21.12.2026) - the Win32 calls of the DX11 host (host_dx11) on Linux, under DXVK-native's windows.h.
// Forced include of the Linux build (-include win_shim.h); the host's Windows headers (wincodec.h, pdh.h, ...) are empty files in this
// folder that include this one. Three kinds of entry:
//   real    : what the host needs works (time, events, locks, atomics, the _s string calls, files, environment, ini files)
//   window  : HWND is DXVK-native's SDL_Window*; the host's own Win32 window calls are not used on Linux (the caller gives the window,
//             or the renderer runs off screen); they fail and say so once on stderr ("win_shim: <call> is not on Linux")
//   absent  : GDI text, PDH counters, WIC, XPRESS compression, other processes: they fail, the feature that needs them is off, and the
//             first call says so once on stderr. Nothing in here pretends to have worked.
#pragma once
#include <windows.h>
#include <atomic>
#include <cerrno>
#include <chrono>
#include <condition_variable>
#include <cstdarg>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cwchar>
#include <fstream>
#include <mutex>
#include <shared_mutex>
#include <string>
#include <thread>
#include <ctime>
#include <strings.h>
#include <sys/stat.h>
#include <unistd.h>
#include <x86intrin.h>
#include <type_traits>
#include "../../clean/linux/native_player/com_ptr.h"
#include "png_write.h"
namespace Microsoft { namespace WRL { using bspcom::ComPtr; } }
// IID_PPV_ARGS that takes &comptr as WRL's does (DXVK-native's version wants a T**)
template <class T> inline void** bsp_ppv(T** p) { return reinterpret_cast<void**>(p); }
template <class C> inline void** bsp_ppv(bspcom::ComPtrRef<C> r) { return reinterpret_cast<void**>(r.ReleaseAndGetAddressOf()); }
#undef IID_PPV_ARGS
#define IID_PPV_ARGS(pp) __uuidof(std::remove_reference_t<decltype(**(pp))>), bsp_ppv(pp)

#define BSP_WIN_SHIM 1
#define __cdecl
#define CALLBACK
#define DIB_RGB_COLORS 0
#define _TRUNCATE ((size_t)-1)
#define _SH_DENYNO 0x40
#define ERROR_SUCCESS 0L
#define ERROR_ALREADY_EXISTS 183L
#define GENERIC_WRITE 0x40000000L
#define SYNCHRONIZE 0x00100000L
#define FILE_MAP_ALL_ACCESS 0xF001F
#define PROCESS_VM_READ 0x0010
#define PROCESS_QUERY_LIMITED_INFORMATION 0x1000
#define THREAD_QUERY_LIMITED_INFORMATION 0x0800
#define THREAD_PRIORITY_BELOW_NORMAL (-1)
#define THREAD_PRIORITY_ABOVE_NORMAL 1
#define CP_ACP 0
#define CP_UTF8 65001
#define COINIT_MULTITHREADED 0
#define CLSCTX_INPROC_SERVER 1
#define VK_SCROLL 0x91
#define PM_REMOVE 1
#define WM_SIZE 0x0005
#define WM_CLOSE 0x0010
#define WM_ERASEBKGND 0x0014
#define WM_MOUSEACTIVATE 0x0021
#define WM_NCHITTEST 0x0084
#define WM_KEYDOWN 0x0100
#define HTTRANSPARENT (-1)
#define MA_NOACTIVATE 3
#define HWND_TOP ((HWND)0)
#define SWP_NOSIZE 1
#define SWP_NOMOVE 2
#define SWP_NOZORDER 4
#define SWP_NOACTIVATE 0x10
#define SWP_SHOWWINDOW 0x40
#define SW_SHOWNOACTIVATE 4
#define WS_OVERLAPPEDWINDOW 0x00CF0000L
#define WS_CHILD 0x40000000L
#define WS_DISABLED 0x08000000L
#define WS_CLIPSIBLINGS 0x04000000L
#define WS_EX_NOACTIVATE 0x08000000L
#define WS_EX_NOPARENTNOTIFY 0x4L
#define FW_SEMIBOLD 600
#define DEFAULT_CHARSET 1
#define OUT_TT_PRECIS 4
#define CLIP_DEFAULT_PRECIS 0
#define ANTIALIASED_QUALITY 4
#define FIXED_PITCH 1
#define FF_MODERN 0x30
#define OPAQUE 2
#define PDH_MORE_DATA ((LONG)0x800007D2L)
#define PDH_CSTATUS_VALID_DATA 0
#define PDH_CSTATUS_NEW_DATA 1
#define PDH_FMT_DOUBLE 0x200
#define PDH_FMT_NOCAP100 0x8000
#define COMPRESS_ALGORITHM_XPRESS_HUFF 4
#define YieldProcessor() _mm_pause()
#define MemoryBarrier() std::atomic_thread_fence(std::memory_order_seq_cst)
#define GetFileExInfoStandard 0

typedef int64_t LONG64; typedef uint64_t ULONG64; typedef uint64_t DWORD64; typedef void* HGDIOBJ; typedef void* HFONT; typedef void* HBITMAP;
typedef intptr_t LRESULT; typedef uintptr_t WPARAM; typedef intptr_t LPARAM; typedef void* PDH_HQUERY; typedef void* PDH_HCOUNTER; typedef LONG PDH_STATUS;
typedef void* COMPRESSOR_HANDLE; typedef void* DECOMPRESSOR_HANDLE; typedef int GET_FILEEX_INFO_LEVELS; typedef GUID WICPixelFormatGUID;
typedef LRESULT (*WNDPROC)(HWND, UINT, WPARAM, LPARAM);

namespace winshim {
inline void absent(const char* what) {
    static std::mutex m; static std::string said; std::lock_guard<std::mutex> l(m);
    const std::string k = std::string("|") + what + "|"; if (said.find(k) != std::string::npos) return;
    said += k; fprintf(stderr, "win_shim: %s is not on Linux (the feature that needs it is off)\n", what);
}
inline uint64_t nowNs() { timespec t; clock_gettime(CLOCK_MONOTONIC, &t); return uint64_t(t.tv_sec) * 1000000000ull + t.tv_nsec; }
}

// ---- time
inline BOOL QueryPerformanceCounter(LARGE_INTEGER* c) { c->QuadPart = (LONGLONG)winshim::nowNs(); return TRUE; }
inline BOOL QueryPerformanceFrequency(LARGE_INTEGER* f) { f->QuadPart = 1000000000ll; return TRUE; }
inline DWORD GetTickCount() { return (DWORD)(winshim::nowNs() / 1000000ull); }
inline ULONGLONG GetTickCount64() { return winshim::nowNs() / 1000000ull; }
inline void Sleep(DWORD ms) { std::this_thread::sleep_for(std::chrono::milliseconds(ms)); }
struct SYSTEMTIME { WORD wYear, wMonth, wDayOfWeek, wDay, wHour, wMinute, wSecond, wMilliseconds; };
struct FILETIME { DWORD dwLowDateTime, dwHighDateTime; };
inline void GetLocalTime(SYSTEMTIME* s) {
    timespec t; clock_gettime(CLOCK_REALTIME, &t); tm l; localtime_r(&t.tv_sec, &l);
    *s = {WORD(l.tm_year + 1900), WORD(l.tm_mon + 1), WORD(l.tm_wday), WORD(l.tm_mday), WORD(l.tm_hour), WORD(l.tm_min), WORD(l.tm_sec), WORD(t.tv_nsec / 1000000)};
}
inline BOOL FileTimeToLocalFileTime(const FILETIME* a, FILETIME* b) { *b = *a; return TRUE; }   // the host only prints it
inline BOOL FileTimeToSystemTime(const FILETIME* f, SYSTEMTIME* s) {
    const uint64_t t = (uint64_t(f->dwHighDateTime) << 32 | f->dwLowDateTime) / 10000000ull - 11644473600ull; time_t tt = (time_t)t; tm l; localtime_r(&tt, &l);
    *s = {WORD(l.tm_year + 1900), WORD(l.tm_mon + 1), WORD(l.tm_wday), WORD(l.tm_mday), WORD(l.tm_hour), WORD(l.tm_min), WORD(l.tm_sec), 0}; return TRUE;
}
BOOL GetSystemTimes(FILETIME* idle, FILETIME* kernel, FILETIME* user);   // win_shim_impl.cpp: /proc/stat; the performance panel (kernel contains idle, as on Windows)
inline BOOL QueryThreadCycleTime(HANDLE, ULONG64*) { winshim::absent("QueryThreadCycleTime"); return FALSE; }
// win_shim_impl.cpp: how busy the graphics card is, 0..100, -1 = its driver does not say (Intel). For the panel, in place of the PDH counters. name = the
// adapter's name as DXGI gives it, device = its PCI device number; drm = where the kernel lists the cards (tests)
namespace winshim { double gpuBusy(const WCHAR* name, unsigned device, const char* drm = "/sys/class/drm"); }
BOOL QueryProcessCycleTime(HANDLE own, ULONG64* cycles);                 // win_shim_impl.cpp: this process only, in ticks of __rdtsc

// ---- processes, threads, modules
inline DWORD GetCurrentProcessId() { return (DWORD)getpid(); }
inline HANDLE GetCurrentProcess() { return (HANDLE)(intptr_t)-1; }
inline HANDLE GetCurrentThread() { return (HANDLE)(intptr_t)-2; }
inline BOOL SetThreadPriority(HANDLE, int) { return TRUE; }   // nice is set for the whole process from outside
inline DWORD GetLastError() { return (DWORD)errno; }
inline HMODULE GetModuleHandleW(LPCWSTR) { return nullptr; }
inline DWORD GetModuleFileNameW(HMODULE, WCHAR* b, DWORD n) {
    char p[4096]; const ssize_t k = readlink("/proc/self/exe", p, sizeof p - 1); if (k <= 0 || !n) return 0; p[k] = 0;
    DWORD i = 0; for (; i + 1 < n && p[i]; i++) b[i] = (WCHAR)(unsigned char)p[i]; b[i] = 0; return i;
}
inline HANDLE OpenProcess(DWORD, BOOL, DWORD) { winshim::absent("OpenProcess"); return nullptr; }
inline HANDLE OpenThread(DWORD, BOOL, DWORD) { winshim::absent("OpenThread"); return nullptr; }
typedef DWORD (*LPTHREAD_START_ROUTINE)(LPVOID);
inline HANDLE CreateThread(void*, SIZE_T, LPTHREAD_START_ROUTINE f, LPVOID a, DWORD, DWORD*) { std::thread([f, a] { f(a); }).detach(); return (HANDLE)(intptr_t)1; }
struct SYSTEM_INFO { DWORD dwNumberOfProcessors; DWORD dwPageSize; };
inline void GetSystemInfo(SYSTEM_INFO* s) { s->dwNumberOfProcessors = (DWORD)sysconf(_SC_NPROCESSORS_ONLN); s->dwPageSize = 4096; }
struct PROCESS_MEMORY_COUNTERS { DWORD cb; DWORD PageFaultCount; SIZE_T PeakWorkingSetSize, WorkingSetSize, QuotaPeakPagedPoolUsage, QuotaPagedPoolUsage, QuotaPeakNonPagedPoolUsage, QuotaNonPagedPoolUsage, PagefileUsage, PeakPagefileUsage; };
struct PROCESS_MEMORY_COUNTERS_EX : PROCESS_MEMORY_COUNTERS { SIZE_T PrivateUsage; };
BOOL GetProcessMemoryInfo(HANDLE own, PROCESS_MEMORY_COUNTERS* c, DWORD size);   // win_shim_impl.cpp: this process only, /proc/self/statm
struct MEMORY_BASIC_INFORMATION { PVOID BaseAddress, AllocationBase; DWORD AllocationProtect; SIZE_T RegionSize; DWORD State, Protect, Type; };
inline SIZE_T VirtualQuery(LPCVOID, MEMORY_BASIC_INFORMATION*, SIZE_T) { winshim::absent("VirtualQuery"); return 0; }
inline void* LocalFree(void* p) { free(p); return nullptr; }
inline LPCWSTR GetCommandLineW() { return L""; }
inline WCHAR** CommandLineToArgvW(LPCWSTR, int* n) { *n = 0; return nullptr; }
inline UINT GetSystemDirectoryW(WCHAR* b, UINT n) { if (n) b[0] = 0; return 0; }

// ---- events and locks
namespace winshim {
struct Event { uint32_t magic = 0x45764E74; std::mutex m; std::condition_variable cv; bool set = false, manual = false; };   // magic: CloseHandle deletes only events
Event* namedEvent(const LPCWSTR name, BOOL manual, BOOL initial);   // win_shim_impl.cpp: one per name in the process, as Windows' Local\ names; never deleted (magic 0)
}
// linuxopts 23.12: a named event is the one object of that name in the process (Options > Game > Performance Overlay and overlay_lib.inl share
// Local\BSP_PERF_SHOW_<pid>: the game's own C++ reaches it through bsp_named_event, win_shim_impl.cpp); unnamed ones as before
inline HANDLE CreateEventW(void*, BOOL manual, BOOL initial, LPCWSTR name) {
    if (name && *name) return (HANDLE)winshim::namedEvent(name, manual, initial);
    auto* e = new winshim::Event; e->manual = manual; e->set = initial; return (HANDLE)e;
}
inline HANDLE OpenEventA(DWORD, BOOL, const char*) { winshim::absent("OpenEventA (events of another process)"); return nullptr; }
inline BOOL SetEvent(HANDLE h) { if (!h) return FALSE; auto* e = (winshim::Event*)h; { std::lock_guard<std::mutex> l(e->m); e->set = true; } e->cv.notify_all(); return TRUE; }
inline BOOL ResetEvent(HANDLE h) { if (!h) return FALSE; auto* e = (winshim::Event*)h; std::lock_guard<std::mutex> l(e->m); e->set = false; return TRUE; }
inline DWORD WaitForSingleObject(HANDLE h, DWORD ms) {
    if (!h || (intptr_t)h < 16) return WAIT_FAILED;
    auto* e = (winshim::Event*)h; std::unique_lock<std::mutex> l(e->m);
    const bool ok = ms == INFINITE ? (e->cv.wait(l, [e] { return e->set; }), true) : e->cv.wait_for(l, std::chrono::milliseconds(ms), [e] { return e->set; });
    if (!ok) return WAIT_TIMEOUT;
    if (!e->manual) e->set = false; return WAIT_OBJECT_0;
}
inline BOOL CloseHandle(HANDLE h) { if (h && (intptr_t)h >= 16 && ((winshim::Event*)h)->magic == 0x45764E74) { ((winshim::Event*)h)->magic = 0; delete (winshim::Event*)h; } return TRUE; }   // events are deleted; mappings stay (see below)
struct SRWLOCK { std::shared_mutex* m; };
#define SRWLOCK_INIT {nullptr}
namespace winshim { inline std::shared_mutex& srw(SRWLOCK* l) {
    static std::mutex g; std::lock_guard<std::mutex> k(g); if (!l->m) l->m = new std::shared_mutex; return *l->m; } }
inline void AcquireSRWLockExclusive(SRWLOCK* l) { winshim::srw(l).lock(); }
inline void ReleaseSRWLockExclusive(SRWLOCK* l) { winshim::srw(l).unlock(); }
inline void AcquireSRWLockShared(SRWLOCK* l) { winshim::srw(l).lock_shared(); }
inline void ReleaseSRWLockShared(SRWLOCK* l) { winshim::srw(l).unlock_shared(); }
template <class T> inline T _InterlockedOr(volatile T* p, T v) { static_assert(!std::is_same_v<std::remove_cv_t<T>, long>, "long is 8 bytes on Linux: LONG / int32_t"); return __atomic_fetch_or(p, v, __ATOMIC_SEQ_CST); }   // lp64-ok: refuses long
template <class T> inline T _InterlockedAnd(volatile T* p, T v) { static_assert(!std::is_same_v<std::remove_cv_t<T>, long>, "long is 8 bytes on Linux: LONG / int32_t"); return __atomic_fetch_and(p, v, __ATOMIC_SEQ_CST); }   // lp64-ok: refuses long
inline LONG InterlockedOr(volatile LONG* p, LONG v) { return __atomic_fetch_or(p, v, __ATOMIC_SEQ_CST); }
inline LONG InterlockedAdd(volatile LONG* p, LONG v) { return __atomic_add_fetch(p, v, __ATOMIC_SEQ_CST); }
inline LONG InterlockedIncrement(volatile LONG* p) { return __atomic_add_fetch(p, 1, __ATOMIC_SEQ_CST); }
inline LONG InterlockedDecrement(volatile LONG* p) { return __atomic_sub_fetch(p, 1, __ATOMIC_SEQ_CST); }
inline LONG InterlockedExchange(volatile LONG* p, LONG v) { return __atomic_exchange_n(p, v, __ATOMIC_SEQ_CST); }
inline LONG InterlockedCompareExchange(volatile LONG* p, LONG x, LONG c) { __atomic_compare_exchange_n(p, &c, x, false, __ATOMIC_SEQ_CST, __ATOMIC_SEQ_CST); return c; }
inline unsigned bsp_tzcnt32(unsigned v) { return v ? (unsigned)__builtin_ctz(v) : 32u; }   // MSVC emits tzcnt without /arch; here no -mbmi
#define _tzcnt_u32(x) bsp_tzcnt32(x)
inline unsigned __popcnt(unsigned v) { return (unsigned)__builtin_popcount(v); }

// ---- named shared memory inside ONE process (L4): the frame packet block "Local\bsp_fp_<pid>" that the facade makes and the linked renderer opens.
// CreateFileMappingA(INVALID_HANDLE_VALUE, .., name) makes zeroed pages under that name, OpenFileMappingA finds them, MapViewOfFile gives the one view
// (every view of a name is the same address). Another process's mapping (bsp_r4host.exe's ring) does not exist on Linux: Open fails, says so once.
HANDLE CreateFileMappingA(HANDLE file, void*, DWORD protect, DWORD sizeHigh, DWORD sizeLow, const char* name);
HANDLE OpenFileMappingA(DWORD access, BOOL inherit, const char* name);
LPVOID MapViewOfFile(HANDLE map, DWORD access, DWORD offHigh, DWORD offLow, SIZE_T bytes);
inline BOOL UnmapViewOfFile(LPCVOID) { return TRUE; }   // the pages live as long as the process

// ---- strings (MSVC _s calls: same results for the host's uses: truncate, always 0-terminated)
template <size_t N> inline int sprintf_s(char (&b)[N], const char* f, ...) { va_list a; va_start(a, f); const int n = vsnprintf(b, N, f, a); va_end(a); return n; }
inline int sprintf_s(char* b, size_t N, const char* f, ...) { va_list a; va_start(a, f); const int n = vsnprintf(b, N, f, a); va_end(a); return n; }
template <size_t N> inline int swprintf_s(wchar_t (&b)[N], const wchar_t* f, ...) { va_list a; va_start(a, f); const int n = vswprintf(b, N, f, a); va_end(a); return n; }
inline int swprintf_s(wchar_t* b, size_t N, const wchar_t* f, ...) { va_list a; va_start(a, f); const int n = vswprintf(b, N, f, a); va_end(a); return n; }
inline int _snprintf_s(char* b, size_t N, size_t, const char* f, ...) { va_list a; va_start(a, f); const int n = vsnprintf(b, N, f, a); va_end(a); return n; }
#define sscanf_s sscanf
template <size_t N> inline int strcpy_s(char (&d)[N], const char* s) { snprintf(d, N, "%s", s); return 0; }
inline int strcpy_s(char* d, size_t N, const char* s) { snprintf(d, N, "%s", s); return 0; }
template <size_t N> inline int strncpy_s(char (&d)[N], const char* s, size_t n) { const size_t k = std::min(N - 1, std::min(n, strlen(s))); memcpy(d, s, k); d[k] = 0; return 0; }
inline int strncpy_s(char* d, size_t N, const char* s, size_t n) { const size_t k = std::min(N - 1, std::min(n, strlen(s))); memcpy(d, s, k); d[k] = 0; return 0; }
template <size_t N> inline int wcsncpy_s(wchar_t (&d)[N], const wchar_t* s, size_t n) { const size_t k = std::min(N - 1, std::min(n, wcslen(s))); wmemcpy(d, s, k); d[k] = 0; return 0; }
inline int _stricmp(const char* a, const char* b) { return strcasecmp(a, b); }
inline int _wcsicmp(const wchar_t* a, const wchar_t* b) { return wcscasecmp(a, b); }
inline int _wcsicmp(const char* a, const wchar_t* b) { std::wstring w; for (; *a; a++) w += (wchar_t)(unsigned char)*a; return wcscasecmp(w.c_str(), b); }
inline unsigned long long _strtoui64(const char* s, char** e, int b) { return strtoull(s, e, b); }
inline int MultiByteToWideChar(UINT, DWORD, const char* s, int n, wchar_t* d, int dn) {
    if (n < 0) n = (int)strlen(s) + 1; if (!dn) return n; int i = 0; for (; i < n && i < dn; i++) d[i] = (unsigned char)s[i]; return i;   // the host converts ASCII paths
}
inline int WideCharToMultiByte(UINT, DWORD, const wchar_t* s, int n, char* d, int dn, const char*, BOOL*) {
    if (n < 0) n = (int)wcslen(s) + 1; if (!dn) return n; int i = 0; for (; i < n && i < dn; i++) d[i] = s[i] < 128 ? (char)s[i] : '?'; return i;
}

// ---- files and environment
namespace winshim { inline std::string narrow(const wchar_t* w) { std::string s; for (; w && *w; w++) s += *w < 128 ? (char)*w : '?'; return s; } }
inline int fopen_s(FILE** f, const char* p, const char* m) { *f = fopen(p, m); return *f ? 0 : errno; }
inline FILE* _fsopen(const char* p, const char* m, int) { return fopen(p, m); }
inline FILE* _wfopen(const wchar_t* p, const wchar_t* m) { return fopen(winshim::narrow(p).c_str(), winshim::narrow(m).c_str()); }
inline FILE* _wfopen(const char* p, const wchar_t* m) { return fopen(p, winshim::narrow(m).c_str()); }   // fs::path::c_str() is char here
inline FILE* _wfsopen(const wchar_t* p, const wchar_t* m, int) { return _wfopen(p, m); }
inline BOOL DeleteFileW(LPCWSTR p) { return unlink(winshim::narrow(p).c_str()) == 0; }
struct WIN32_FILE_ATTRIBUTE_DATA { DWORD dwFileAttributes; FILETIME ftCreationTime, ftLastAccessTime, ftLastWriteTime; DWORD nFileSizeHigh, nFileSizeLow; };
inline BOOL GetFileAttributesExW(LPCWSTR p, int, void* out) {
    struct stat s; if (stat(winshim::narrow(p).c_str(), &s)) return FALSE;
    auto* d = (WIN32_FILE_ATTRIBUTE_DATA*)out; memset(d, 0, sizeof *d);
    const uint64_t t = (uint64_t(s.st_mtime) + 11644473600ull) * 10000000ull; d->ftLastWriteTime = {DWORD(t), DWORD(t >> 32)};
    d->nFileSizeHigh = DWORD(uint64_t(s.st_size) >> 32); d->nFileSizeLow = DWORD(s.st_size); return TRUE;
}
inline wchar_t* _wgetenv(const wchar_t* k) {
    static thread_local std::wstring v; const char* e = getenv(winshim::narrow(k).c_str()); if (!e) return nullptr;
    v.clear(); for (; *e; e++) v += (wchar_t)(unsigned char)*e; return v.data();
}
inline DWORD GetEnvironmentVariableA(const char* k, char* b, DWORD n) { const char* e = getenv(k); if (!e) return 0; const DWORD l = (DWORD)strlen(e); if (l >= n) return l + 1; memcpy(b, e, l + 1); return l; }
inline DWORD GetEnvironmentVariableW(LPCWSTR k, WCHAR* b, DWORD n) { const wchar_t* e = _wgetenv(k); if (!e) return 0; const DWORD l = (DWORD)wcslen(e); if (l >= n) return l + 1; wmemcpy(b, e, l + 1); return l; }
// ini files (bsp_ultra.ini, d3d9.ini): [section] key=value, keys and sections case-blind, ';' comments
namespace winshim { inline bool iniGet(const std::string& file, const std::string& sec, const std::string& key, std::string& out) {
    std::ifstream f(file); std::string line, cur; bool in = false;
    auto trim = [](std::string s) { const auto a = s.find_first_not_of(" \t\r"); if (a == std::string::npos) return std::string(); const auto b = s.find_last_not_of(" \t\r"); return s.substr(a, b - a + 1); };
    while (std::getline(f, line)) {
        line = trim(line); if (line.empty() || line[0] == ';' || line[0] == '#') continue;
        if (line[0] == '[') { cur = trim(line.substr(1, line.find(']') - 1)); in = !strcasecmp(cur.c_str(), sec.c_str()); continue; }
        const auto eq = line.find('='); if (!in || eq == std::string::npos) continue;
        if (!strcasecmp(trim(line.substr(0, eq)).c_str(), key.c_str())) {
            out = trim(line.substr(eq + 1));
            // Win32 profile reads remove one matching pair of enclosing quotes.
            if (out.size() >= 2 && (out.front() == '"' || out.front() == '\'') && out.back() == out.front())
                out = out.substr(1, out.size() - 2);
            return true;
        }
    }
    return false;
} }
inline UINT GetPrivateProfileIntA(const char* s, const char* k, int d, const char* f) { std::string v; return winshim::iniGet(f, s, k, v) ? (UINT)strtol(v.c_str(), nullptr, 0) : (UINT)d; }
inline UINT GetPrivateProfileIntW(LPCWSTR s, LPCWSTR k, int d, LPCWSTR f) { std::string v; return winshim::iniGet(winshim::narrow(f), winshim::narrow(s), winshim::narrow(k), v) ? (UINT)strtol(v.c_str(), nullptr, 0) : (UINT)d; }
inline DWORD GetPrivateProfileStringA(const char* s, const char* k, const char* d, char* b, DWORD n, const char* f) {
    std::string v; if (!winshim::iniGet(f, s, k, v)) v = d ? d : ""; if (!n) return 0; snprintf(b, n, "%s", v.c_str()); return (DWORD)strlen(b);
}
inline DWORD GetPrivateProfileStringW(LPCWSTR s, LPCWSTR k, LPCWSTR d, WCHAR* b, DWORD n, LPCWSTR f) {
    std::string v; if (!winshim::iniGet(winshim::narrow(f), winshim::narrow(s), winshim::narrow(k), v)) v = winshim::narrow(d); if (!n) return 0;
    DWORD i = 0; for (; i + 1 < n && i < v.size(); i++) b[i] = (WCHAR)(unsigned char)v[i]; b[i] = 0; return i;
}

// ---- windows: on Linux the caller owns the window (DXVK-native HWND = SDL_Window*) or the renderer runs off screen
struct MSG { HWND hwnd; UINT message; WPARAM wParam; LPARAM lParam; DWORD time; POINT pt; };
struct WNDCLASSW { UINT style; WNDPROC lpfnWndProc; int cbClsExtra, cbWndExtra; HINSTANCE hInstance; void* hIcon; void* hCursor; void* hbrBackground; LPCWSTR lpszMenuName, lpszClassName; };
inline WORD RegisterClassW(const WNDCLASSW*) { winshim::absent("RegisterClassW (own window)"); return 0; }
inline BOOL UnregisterClassW(LPCWSTR, HINSTANCE) { return TRUE; }
inline HWND CreateWindowExW(DWORD, LPCWSTR, LPCWSTR, DWORD, int, int, int, int, HWND, void*, HINSTANCE, LPVOID) { winshim::absent("CreateWindowExW (own window)"); return nullptr; }
inline BOOL DestroyWindow(HWND) { return TRUE; }
inline BOOL IsWindow(HWND w) { return w != nullptr; }
inline BOOL ShowWindow(HWND, int) { return TRUE; }
inline BOOL SetWindowPos(HWND, HWND, int, int, int, int, UINT) { winshim::absent("SetWindowPos"); return FALSE; }
inline BOOL AdjustWindowRect(RECT*, DWORD, BOOL) { return TRUE; }
BOOL GetClientRect(HWND w, RECT* r);   // win_shim_impl.cpp (SDL2 of this process) or the off-screen size
// the performance panel's Scroll Lock (win_shim_impl.cpp, from the SDL2 of this process): the window of this program with the keyboard, or null; no other key
HWND GetForegroundWindow();
inline DWORD GetWindowThreadProcessId(HWND w, DWORD* p) { if (p) *p = w ? (DWORD)getpid() : 0; return w ? 1 : 0; }
SHORT GetAsyncKeyState(int vk);
inline BOOL PeekMessageW(MSG*, HWND, UINT, UINT, UINT) { return FALSE; }
inline BOOL TranslateMessage(const MSG*) { return FALSE; }
inline LRESULT DispatchMessageW(const MSG*) { return 0; }
inline LRESULT DefWindowProcW(HWND, UINT, WPARAM, LPARAM) { return 0; }

// ---- absent: GDI text (overlay), PDH counters, COM/WIC, XPRESS compression
struct TEXTMETRICW { LONG tmHeight, tmAscent, tmDescent, tmInternalLeading, tmExternalLeading, tmAveCharWidth, tmMaxCharWidth; };
struct BITMAPINFOHEADER { DWORD biSize; LONG biWidth, biHeight; WORD biPlanes, biBitCount; DWORD biCompression, biSizeImage; LONG biXPelsPerMeter, biYPelsPerMeter; DWORD biClrUsed, biClrImportant; };
struct BITMAPINFO { BITMAPINFOHEADER bmiHeader; DWORD bmiColors[1]; };
inline HDC CreateCompatibleDC(HDC) { winshim::absent("GDI (overlay text)"); return nullptr; }
inline BOOL DeleteDC(HDC) { return TRUE; }
inline HFONT CreateFontW(int, int, int, int, int, DWORD, DWORD, DWORD, DWORD, DWORD, DWORD, DWORD, DWORD, LPCWSTR) { winshim::absent("GDI (overlay text)"); return nullptr; }
inline HGDIOBJ SelectObject(HDC, HGDIOBJ) { return nullptr; }
inline BOOL DeleteObject(HGDIOBJ) { return TRUE; }
inline HBITMAP CreateDIBSection(HDC, const BITMAPINFO*, UINT, void** b, HANDLE, DWORD) { if (b) *b = nullptr; winshim::absent("GDI (overlay text)"); return nullptr; }
inline BOOL GetTextMetricsW(HDC, TEXTMETRICW*) { return FALSE; }
inline BOOL GetTextExtentPoint32W(HDC, LPCWSTR, int, SIZE*) { return FALSE; }
inline BOOL TextOutW(HDC, int, int, LPCWSTR, int) { return FALSE; }
inline COLORREF SetTextColor(HDC, COLORREF) { return 0; }
inline COLORREF SetBkColor(HDC, COLORREF) { return 0; }
inline int SetBkMode(HDC, int) { return 0; }
inline BOOL GdiFlush() { return TRUE; }
struct PDH_FMT_COUNTERVALUE { DWORD CStatus; union { LONG longValue; double doubleValue; LONGLONG largeValue; }; };
struct PDH_FMT_COUNTERVALUE_ITEM_W { WCHAR* szName; PDH_FMT_COUNTERVALUE FmtValue; };
inline PDH_STATUS PdhOpenQueryW(LPCWSTR, uintptr_t, PDH_HQUERY* q) { *q = nullptr; winshim::absent("PDH (CPU / GPU counters)"); return (PDH_STATUS)0xC0000BB8L; }
inline PDH_STATUS PdhAddEnglishCounterW(PDH_HQUERY, LPCWSTR, uintptr_t, PDH_HCOUNTER* c) { *c = nullptr; return (PDH_STATUS)0xC0000BB8L; }
inline PDH_STATUS PdhCollectQueryData(PDH_HQUERY) { return (PDH_STATUS)0xC0000BB8L; }
inline PDH_STATUS PdhCloseQuery(PDH_HQUERY) { return 0; }
inline PDH_STATUS PdhGetFormattedCounterArrayW(PDH_HCOUNTER, DWORD, DWORD* n, DWORD* c, PDH_FMT_COUNTERVALUE_ITEM_W*) { *n = 0; *c = 0; return (PDH_STATUS)0xC0000BB8L; }
inline HRESULT CoInitializeEx(void*, DWORD) { return S_FALSE; }
inline HRESULT CoCreateInstance(REFCLSID, void*, DWORD, REFIID, void** p) { *p = nullptr; winshim::absent("COM / WIC (the Linux build writes PNG itself)"); return E_NOTIMPL; }
// lxmsaa 23.12: no XPRESS here: 0 packed bytes = the trace writer stores the block as it is (.bsptrace allows it), so record= works on Linux too
inline BOOL CreateCompressor(DWORD, void*, COMPRESSOR_HANDLE* h) { *h = (COMPRESSOR_HANDLE)1; return TRUE; }
inline BOOL Compress(COMPRESSOR_HANDLE, const void*, SIZE_T, void*, SIZE_T, SIZE_T* n) { *n = 0; return TRUE; }
inline BOOL CloseCompressor(COMPRESSOR_HANDLE) { return TRUE; }
inline BOOL SetProcessDPIAware() { return TRUE; }
