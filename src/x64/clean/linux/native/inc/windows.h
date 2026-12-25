// windows.h for the Linux test host (Linux-only glue): the part of the Win32 API the DLL's feature modules and dll/settings.cpp use, so
// that they compile here unchanged (the same path as the x64 player, where settings.cpp is a port.py `extra`). Not a Windows emulation:
// - bsp_ultra.ini is read for real (GetPrivateProfile*A with the rules of Windows: case-blind names, trimmed values, inline "; x" kept,
//   numbers as RtlCharToInteger base 0) from the folder of the program (GetModuleFileNameA gives it with backslashes, as Windows does);
// - clocks, atomics, locks, threads and VirtualAlloc are the POSIX ones;
// - process / power reports (tlhelp32.h, powerbase.h) find nothing.
#pragma once
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cstdarg>
#include <cctype>
#include <ctime>
#include <string>
#include <strings.h>
#include <pthread.h>
#include <sched.h>
#include <unistd.h>
#include <sys/mman.h>
#include <sys/syscall.h>

#define WINAPI
#define CALLBACK
#define APIENTRY
#define WINBASEAPI
#ifndef MAX_PATH
#define MAX_PATH 260
#endif
#define TRUE 1
#define FALSE 0
#define INFINITE 0xFFFFFFFFu
#ifndef _TRUNCATE
#define _TRUNCATE (static_cast<size_t>(-1))
#endif
typedef uint32_t DWORD; typedef int BOOL; typedef uint8_t BYTE; typedef uint16_t WORD; typedef int32_t LONG; typedef uint32_t ULONG; typedef uint32_t UINT;
typedef long long LONGLONG; typedef unsigned long long ULONGLONG; typedef long long LONG64; typedef unsigned long long DWORD64; typedef uintptr_t ULONG_PTR; typedef uintptr_t DWORD_PTR; typedef size_t SIZE_T;
typedef void* HANDLE; typedef void* HMODULE; typedef void* HINSTANCE; typedef void* HWND; typedef void* LPVOID; typedef const void* LPCVOID; typedef DWORD* LPDWORD;
typedef char* LPSTR; typedef const char* LPCSTR; typedef int32_t NTSTATUS;   // LONG of Windows
#define INVALID_HANDLE_VALUE (reinterpret_cast<HANDLE>(static_cast<intptr_t>(-1)))
union LARGE_INTEGER { struct { DWORD LowPart; LONG HighPart; }; LONGLONG QuadPart; };
struct FILETIME { DWORD dwLowDateTime, dwHighDateTime; };
struct SYSTEM_INFO { WORD wProcessorArchitecture, wReserved; DWORD dwPageSize; LPVOID lpMinimumApplicationAddress, lpMaximumApplicationAddress; DWORD_PTR dwActiveProcessorMask;
                     DWORD dwNumberOfProcessors, dwProcessorType, dwAllocationGranularity; WORD wProcessorLevel, wProcessorRevision; };
struct MEMORY_BASIC_INFORMATION { LPVOID BaseAddress, AllocationBase; DWORD AllocationProtect; SIZE_T RegionSize; DWORD State, Protect, Type; };

// ---- strings of the MSVC CRT
#ifndef _stricmp                                                          // compat_gcc.h has it as a macro
inline int _stricmp(const char* a, const char* b) { return strcasecmp(a, b); }
#endif
inline int _strnicmp(const char* a, const char* b, size_t n) { return strncasecmp(a, b, n); }
inline int strcpy_s(char* d, size_t n, const char* s) { if (!n) return 22; std::snprintf(d, n, "%s", s); return 0; }
template <size_t N> inline int strcpy_s(char (&d)[N], const char* s) { return strcpy_s(d, N, s); }
inline int strcat_s(char* d, size_t n, const char* s) { const size_t l = strnlen(d, n); if (l >= n) return 22; std::snprintf(d + l, n - l, "%s", s); return 0; }
template <size_t N> inline int strcat_s(char (&d)[N], const char* s) { return strcat_s(d, N, s); }
inline int strncpy_s(char* d, size_t n, const char* s, size_t c) { if (!n) return 22; const size_t l = c == _TRUNCATE ? strlen(s) : strnlen(s, c); const size_t k = l < n ? l : n - 1; std::memcpy(d, s, k); d[k] = 0; return 0; }
inline int _vsnprintf_s(char* d, size_t n, size_t, const char* f, va_list a) { const int r = std::vsnprintf(d, n, f, a); return r < 0 || static_cast<size_t>(r) >= n ? -1 : r; }
inline int _snprintf_s(char* d, size_t n, size_t c, const char* f, ...) { va_list a; va_start(a, f); const int r = _vsnprintf_s(d, n, c, f, a); va_end(a); return r; }
template <size_t N> inline int _snprintf_s(char (&d)[N], size_t c, const char* f, ...) { va_list a; va_start(a, f); const int r = _vsnprintf_s(d, N, c, f, a); va_end(a); return r; }
#ifndef BSP_COMPAT_SPRINTF_S   // compat_gcc.h has them
inline int sprintf_s(char* d, size_t n, const char* f, ...) { va_list a; va_start(a, f); const int r = std::vsnprintf(d, n, f, a); va_end(a); return r; }
template <size_t N> inline int sprintf_s(char (&d)[N], const char* f, ...) { va_list a; va_start(a, f); const int r = std::vsnprintf(d, N, f, a); va_end(a); return r; }
#endif
inline int vsprintf_s(char* d, size_t n, const char* f, va_list a) { return std::vsnprintf(d, n, f, a); }
inline char* _strdup(const char* s) { return strdup(s); }
inline int fopen_s(FILE** f, const char* p, const char* m) { *f = std::fopen(p, m); return *f ? 0 : 2; }

// ---- x87 control word: x64 has no precision control (MSVC x64 ignores _MCW_PC too); the oracle's x87 kernels set their own
#define _MCW_PC 0x00030000u
#define _PC_24 0x00020000u
#define _PC_53 0x00010000u
#define _PC_64 0x00000000u
#define _MCW_RC 0x00000300u
#define _RC_NEAR 0x00000000u
inline unsigned int _control87(unsigned int, unsigned int) { return _PC_53; }
inline unsigned int _controlfp(unsigned int, unsigned int) { return _PC_53; }
inline int _controlfp_s(unsigned int* now, unsigned int, unsigned int) { if (now) *now = _PC_53; return 0; }

// ---- atomics (the names without the leading _; compat_gcc.h has the _Interlocked ones)
inline LONG InterlockedIncrement(volatile LONG* p) { return __atomic_add_fetch(p, 1, __ATOMIC_SEQ_CST); }
inline LONG InterlockedDecrement(volatile LONG* p) { return __atomic_sub_fetch(p, 1, __ATOMIC_SEQ_CST); }
inline LONG InterlockedExchange(volatile LONG* p, LONG v) { return __atomic_exchange_n(p, v, __ATOMIC_SEQ_CST); }
inline LONG InterlockedExchangeAdd(volatile LONG* p, LONG v) { return __atomic_fetch_add(p, v, __ATOMIC_SEQ_CST); }
inline LONG InterlockedCompareExchange(volatile LONG* p, LONG v, LONG c) { __atomic_compare_exchange_n(p, &c, v, false, __ATOMIC_SEQ_CST, __ATOMIC_SEQ_CST); return c; }
inline long InterlockedIncrement(volatile long* p) { return __atomic_add_fetch(p, 1, __ATOMIC_SEQ_CST); }   // lp64-ok: host counters of the 32-bit DLL sources (8-byte variables here, never a game word: those go through compat_gcc.h, int32_t only)
inline long InterlockedDecrement(volatile long* p) { return __atomic_sub_fetch(p, 1, __ATOMIC_SEQ_CST); }   // lp64-ok: host counters of the 32-bit DLL sources (8-byte variables here, never a game word: those go through compat_gcc.h, int32_t only)
inline long InterlockedExchange(volatile long* p, long v) { return __atomic_exchange_n(p, v, __ATOMIC_SEQ_CST); }   // lp64-ok: host counters of the 32-bit DLL sources (8-byte variables here, never a game word: those go through compat_gcc.h, int32_t only)
inline long InterlockedExchangeAdd(volatile long* p, long v) { return __atomic_fetch_add(p, v, __ATOMIC_SEQ_CST); }   // lp64-ok: host counters of the 32-bit DLL sources (8-byte variables here, never a game word: those go through compat_gcc.h, int32_t only)
inline long InterlockedCompareExchange(volatile long* p, long v, long c) { __atomic_compare_exchange_n(p, &c, v, false, __ATOMIC_SEQ_CST, __ATOMIC_SEQ_CST); return c; }   // lp64-ok: host counters of the 32-bit DLL sources (8-byte variables here, never a game word: those go through compat_gcc.h, int32_t only)
inline LONGLONG InterlockedIncrement64(volatile LONGLONG* p) { return __atomic_add_fetch(p, 1, __ATOMIC_SEQ_CST); }
inline LONGLONG InterlockedDecrement64(volatile LONGLONG* p) { return __atomic_sub_fetch(p, 1, __ATOMIC_SEQ_CST); }
inline LONGLONG InterlockedExchange64(volatile LONGLONG* p, LONGLONG v) { return __atomic_exchange_n(p, v, __ATOMIC_SEQ_CST); }
inline LONGLONG InterlockedExchangeAdd64(volatile LONGLONG* p, LONGLONG v) { return __atomic_fetch_add(p, v, __ATOMIC_SEQ_CST); }
inline LONGLONG InterlockedCompareExchange64(volatile LONGLONG* p, LONGLONG v, LONGLONG c) { __atomic_compare_exchange_n(p, &c, v, false, __ATOMIC_SEQ_CST, __ATOMIC_SEQ_CST); return c; }
template <class T> inline T* InterlockedCompareExchangePointer(T* volatile* p, T* v, T* c) { __atomic_compare_exchange_n(p, &c, v, false, __ATOMIC_SEQ_CST, __ATOMIC_SEQ_CST); return c; }
inline void* InterlockedCompareExchangePointer(void* volatile* p, void* v, void* c) { __atomic_compare_exchange_n(p, &c, v, false, __ATOMIC_SEQ_CST, __ATOMIC_SEQ_CST); return c; }
template <class T> inline T* InterlockedExchangePointer(T* volatile* p, T* v) { return __atomic_exchange_n(p, v, __ATOMIC_SEQ_CST); }
#define MemoryBarrier() __atomic_thread_fence(__ATOMIC_SEQ_CST)
#define YieldProcessor() __builtin_ia32_pause()

// ---- locks and threads
struct SRWLOCK { pthread_rwlock_t l; };
#define SRWLOCK_INIT { PTHREAD_RWLOCK_INITIALIZER }
inline void InitializeSRWLock(SRWLOCK* s) { pthread_rwlock_init(&s->l, nullptr); }
inline void AcquireSRWLockExclusive(SRWLOCK* s) { pthread_rwlock_wrlock(&s->l); }
inline void ReleaseSRWLockExclusive(SRWLOCK* s) { pthread_rwlock_unlock(&s->l); }
inline void AcquireSRWLockShared(SRWLOCK* s) { pthread_rwlock_rdlock(&s->l); }
inline void ReleaseSRWLockShared(SRWLOCK* s) { pthread_rwlock_unlock(&s->l); }
inline BOOL TryAcquireSRWLockExclusive(SRWLOCK* s) { return pthread_rwlock_trywrlock(&s->l) == 0; }
struct CRITICAL_SECTION { pthread_mutex_t m; };
inline void InitializeCriticalSection(CRITICAL_SECTION* c) { pthread_mutexattr_t a; pthread_mutexattr_init(&a); pthread_mutexattr_settype(&a, PTHREAD_MUTEX_RECURSIVE); pthread_mutex_init(&c->m, &a); }
inline BOOL InitializeCriticalSectionAndSpinCount(CRITICAL_SECTION* c, DWORD) { InitializeCriticalSection(c); return TRUE; }
inline void EnterCriticalSection(CRITICAL_SECTION* c) { pthread_mutex_lock(&c->m); }
inline BOOL TryEnterCriticalSection(CRITICAL_SECTION* c) { return pthread_mutex_trylock(&c->m) == 0; }
inline void LeaveCriticalSection(CRITICAL_SECTION* c) { pthread_mutex_unlock(&c->m); }
inline void DeleteCriticalSection(CRITICAL_SECTION* c) { pthread_mutex_destroy(&c->m); }
inline void Sleep(DWORD ms) { usleep(static_cast<useconds_t>(ms) * 1000u); }
// mthread (23.12): gettid was a system call on every call; gfx::Lock (each D3D9 facade call), packet tid() and cs_enter ask it all the time
// (Linux profile, big: 25-38 % of the game thread). The answer is fixed for the life of a thread: kept per thread, read once. A fork child
// keeps the parent's thread_local but is a new thread: pthread_atfork clears the cache of the forking thread (the only one in the child).
inline DWORD& tidCache() { thread_local DWORD t = 0; return t; }
inline DWORD GetCurrentThreadId() {
    static const bool forkReset = (pthread_atfork(nullptr, nullptr, [] { tidCache() = 0; }), true); (void)forkReset;
    DWORD& t = tidCache(); if (!t) t = static_cast<DWORD>(syscall(SYS_gettid)); return t;
}
inline DWORD GetCurrentProcessId() { return static_cast<DWORD>(getpid()); }
inline HANDLE GetCurrentProcess() { return reinterpret_cast<HANDLE>(static_cast<intptr_t>(-1)); }
inline HANDLE GetCurrentThread() { return reinterpret_cast<HANDLE>(static_cast<intptr_t>(-2)); }
typedef DWORD (*LPTHREAD_START_ROUTINE)(void*);
inline HANDLE CreateThread(void*, size_t, LPTHREAD_START_ROUTINE f, void* a, DWORD, DWORD* id) {
    struct Start { LPTHREAD_START_ROUTINE f; void* a; };
    pthread_t t; Start* s = new Start{f, a};
    if (pthread_create(&t, nullptr, [](void* p) -> void* { Start s = *static_cast<Start*>(p); delete static_cast<Start*>(p); s.f(s.a); return nullptr; }, s)) { delete s; return nullptr; }
    pthread_detach(t); if (id) *id = 0; return reinterpret_cast<HANDLE>(1);
}
inline BOOL CloseHandle(HANDLE) { return TRUE; }
inline DWORD GetLastError() { return 0; }
inline HANDLE OpenProcess(DWORD, BOOL, DWORD) { return nullptr; }
#define PROCESS_QUERY_LIMITED_INFORMATION 0x1000

// ---- clocks
inline DWORD GetTickCount() { timespec t; clock_gettime(CLOCK_MONOTONIC, &t); return static_cast<DWORD>(t.tv_sec * 1000ull + t.tv_nsec / 1000000); }
inline ULONGLONG GetTickCount64() { timespec t; clock_gettime(CLOCK_MONOTONIC, &t); return t.tv_sec * 1000ull + t.tv_nsec / 1000000; }
inline BOOL QueryPerformanceCounter(LARGE_INTEGER* c) { timespec t; clock_gettime(CLOCK_MONOTONIC, &t); c->QuadPart = t.tv_sec * 1000000000ll + t.tv_nsec; return TRUE; }
inline BOOL QueryPerformanceFrequency(LARGE_INTEGER* f) { f->QuadPart = 1000000000ll; return TRUE; }
inline void GetSystemTimeAsFileTime(FILETIME* f) { timespec t; clock_gettime(CLOCK_REALTIME, &t); const ULONGLONG v = (t.tv_sec + 11644473600ull) * 10000000ull + t.tv_nsec / 100; f->dwLowDateTime = static_cast<DWORD>(v); f->dwHighDateTime = static_cast<DWORD>(v >> 32); }
inline BOOL GetSystemTimes(FILETIME* i, FILETIME* k, FILETIME* u) { for (FILETIME* f : {i, k, u}) if (f) *f = {}; return FALSE; }
inline BOOL GetProcessTimes(HANDLE, FILETIME* a, FILETIME* b, FILETIME* k, FILETIME* u) { for (FILETIME* f : {a, b, k, u}) if (f) *f = {}; return FALSE; }
inline void GetSystemInfo(SYSTEM_INFO* s) { *s = {}; s->dwPageSize = 4096; s->dwAllocationGranularity = 65536; s->dwNumberOfProcessors = static_cast<DWORD>(sysconf(_SC_NPROCESSORS_ONLN)); }

// ---- memory
#define MEM_COMMIT 0x1000
#define MEM_RESERVE 0x2000
#define MEM_RELEASE 0x8000
#define MEM_FREE 0x10000
#define PAGE_NOACCESS 0x01
#define PAGE_READONLY 0x02
#define PAGE_READWRITE 0x04
#define PAGE_EXECUTE 0x10
#define PAGE_EXECUTE_READ 0x20
#define PAGE_EXECUTE_READWRITE 0x40
inline int WinProt(DWORD p) { return p & (PAGE_EXECUTE_READWRITE) ? PROT_READ | PROT_WRITE | PROT_EXEC : p & PAGE_EXECUTE_READ ? PROT_READ | PROT_EXEC : p & PAGE_EXECUTE ? PROT_EXEC
                                    : p & PAGE_READWRITE ? PROT_READ | PROT_WRITE : p & PAGE_READONLY ? PROT_READ : PROT_NONE; }
inline LPVOID VirtualAlloc(LPVOID at, SIZE_T n, DWORD, DWORD prot) { void* p = mmap(at, n, WinProt(prot), MAP_PRIVATE | MAP_ANONYMOUS | (at ? MAP_FIXED_NOREPLACE : 0), -1, 0); return p == MAP_FAILED ? nullptr : p; }
inline BOOL VirtualFree(LPVOID p, SIZE_T n, DWORD) { return p && munmap(p, n ? n : 4096) == 0; }
// in the game the pages may lie in the guest's memory, whose protection boot/inc/windows.h keeps in a table: it makes the change there. Null in the test host
extern "C" __attribute__((weak)) int bsp_vm_protect(uintptr_t from, uintptr_t end, int prot);
inline BOOL VirtualProtect(LPVOID p, SIZE_T n, DWORD prot, DWORD* old) {
    if (old) *old = PAGE_EXECUTE_READWRITE;
    const uintptr_t a = reinterpret_cast<uintptr_t>(p) & ~uintptr_t(4095), e = (reinterpret_cast<uintptr_t>(p) + n + 4095) & ~uintptr_t(4095);
    return bsp_vm_protect ? bsp_vm_protect(a, e, WinProt(prot)) : mprotect(reinterpret_cast<void*>(a), e - a, WinProt(prot)) == 0;
}
inline SIZE_T VirtualQuery(LPCVOID, MEMORY_BASIC_INFORMATION* m, SIZE_T) { *m = {}; return 0; }
inline BOOL FlushInstructionCache(HANDLE, LPCVOID, SIZE_T) { return TRUE; }

// ---- the program and bsp_ultra.ini
inline DWORD GetModuleFileNameA(HMODULE, char* out, DWORD n) {
    if (!n) return 0;
    const ssize_t l = readlink("/proc/self/exe", out, n - 1); if (l <= 0) { out[0] = 0; return 0; }
    out[l] = 0; for (char* p = out; *p; ++p) if (*p == '/') *p = '\\';
    return static_cast<DWORD>(l);
}
inline HMODULE GetModuleHandleA(const char*) { return nullptr; }
inline DWORD GetEnvironmentVariableA(const char* name, char* out, DWORD n) { const char* v = std::getenv(name); if (!v) return 0; const size_t l = strlen(v); if (l >= n) return static_cast<DWORD>(l + 1); std::memcpy(out, v, l + 1); return static_cast<DWORD>(l); }
#define INVALID_FILE_ATTRIBUTES 0xFFFFFFFFu
#define FILE_ATTRIBUTE_NORMAL 0x80u
inline DWORD GetFileAttributesA(const char* path) { std::string p = path; for (char& c : p) if (c == '\\') c = '/'; return access(p.c_str(), F_OK) == 0 ? FILE_ATTRIBUTE_NORMAL : INVALID_FILE_ATTRIBUTES; }
// wide text of the host is a path here (runtime/paths.cpp: UTF-8 as wide); its bytes on Linux are UTF-8 whatever the code page asked for
inline void win_utf8(std::string& s, uint32_t c) {
    if (c < 0x80) { s += static_cast<char>(c); return; }
    const int more = c < 0x800 ? 1 : c < 0x10000 ? 2 : 3;
    s += static_cast<char>((more == 1 ? 0xC0 : more == 2 ? 0xE0 : 0xF0) | c >> 6 * more);
    for (int k = more; k-- > 0;) s += static_cast<char>(0x80 | (c >> 6 * k & 0x3F));
}
inline DWORD GetFileAttributesW(const wchar_t* path) { std::string p; for (; *path; ++path) win_utf8(p, static_cast<uint32_t>(*path)); return GetFileAttributesA(p.c_str()); }
#define CP_ACP 0u
#define CP_UTF8 65001u
inline int WideCharToMultiByte(UINT, DWORD, const wchar_t* w, int n, char* out, int size, const char*, BOOL*) {
    std::string s; for (int i = 0; n < 0 ? w[i] != 0 : i < n; ++i) win_utf8(s, static_cast<uint32_t>(w[i])); if (n < 0) s += '\0';
    if (!size) return static_cast<int>(s.size()); const int k = static_cast<int>(s.size()) < size ? static_cast<int>(s.size()) : size; std::memcpy(out, s.data(), k); return k;
}
namespace win_ini {
inline std::string trim(const std::string& s) { size_t a = 0, b = s.size(); while (a < b && std::isspace(static_cast<unsigned char>(s[a]))) ++a; while (b > a && std::isspace(static_cast<unsigned char>(s[b - 1]))) --b; return s.substr(a, b - a); }
// every line of the file: calls f(section, key, value) (key empty for a [section] line); the path as Windows has it
template <class F> inline bool walk(const char* path, F f) {
    std::string p = path ? path : ""; for (char& c : p) if (c == '\\') c = '/';
    FILE* file = std::fopen(p.c_str(), "rb"); if (!file) return false;
    std::string section, line; char buf[4096];
    while (std::fgets(buf, sizeof buf, file)) {
        line = trim(buf); if (line.empty() || line[0] == ';') continue;
        if (line[0] == '[') { const size_t e = line.find(']'); section = trim(line.substr(1, e == std::string::npos ? std::string::npos : e - 1)); if (f(section, std::string(), std::string())) break; continue; }
        const size_t eq = line.find('='); if (eq == std::string::npos) continue;
        std::string v = trim(line.substr(eq + 1)); if (v.size() >= 2 && (v[0] == '"' || v[0] == '\'') && v.back() == v[0]) v = v.substr(1, v.size() - 2);
        if (f(section, trim(line.substr(0, eq)), v)) break;
    }
    std::fclose(file); return true;
}
inline DWORD put(const std::string& v, char* out, DWORD n) { if (!n) return 0; const size_t k = v.size() < n ? v.size() : n - 1; std::memcpy(out, v.data(), k); out[k] = 0; return static_cast<DWORD>(k); }
}  // namespace win_ini
inline DWORD GetPrivateProfileStringA(const char* s, const char* k, const char* def, char* out, DWORD n, const char* path) {
    bool found = false; std::string value;
    if (s && k) win_ini::walk(path, [&](const std::string& sec, const std::string& key, const std::string& v) {
        if (!key.empty() && strcasecmp(sec.c_str(), s) == 0 && strcasecmp(key.c_str(), k) == 0) { value = v; found = true; return true; }
        return false; });
    return win_ini::put(found ? value : win_ini::trim(def ? def : ""), out, n);
}
inline UINT GetPrivateProfileIntA(const char* s, const char* k, int def, const char* path) {
    char b[64];
    if (!GetPrivateProfileStringA(s, k, "", b, sizeof b, path) || !b[0]) return static_cast<UINT>(def);
    const char* p = b; bool minus = false; if (*p == '-' || *p == '+') minus = *p++ == '-';   // RtlCharToInteger, base 0: 0x 0o 0b, else decimal
    unsigned base = 10; if (p[0] == '0' && (p[1] == 'x' || p[1] == 'X')) { base = 16; p += 2; } else if (p[0] == '0' && (p[1] == 'o' || p[1] == 'O')) { base = 8; p += 2; } else if (p[0] == '0' && (p[1] == 'b' || p[1] == 'B')) { base = 2; p += 2; }
    UINT v = 0;
    for (;; ++p) { const int c = std::tolower(static_cast<unsigned char>(*p)); const unsigned d = c >= '0' && c <= '9' ? c - '0' : c >= 'a' && c <= 'f' ? c - 'a' + 10 : 99; if (d >= base) break; v = v * base + d; }
    return minus ? 0u - v : v;
}
inline DWORD GetPrivateProfileSectionNamesA(char* out, DWORD n, const char* path) {   // "a\0b\0\0"
    std::string all;
    win_ini::walk(path, [&](const std::string& sec, const std::string& key, const std::string&) { if (key.empty()) { all += sec; all += '\0'; } return false; });
    if (n < 2) return 0; const size_t k = all.size() < n - 1 ? all.size() : n - 2; std::memcpy(out, all.data(), k); out[k] = 0; out[k + 1] = 0; return static_cast<DWORD>(k);
}
// "key=value\0key=value\0\0" of one section (case-insensitive name), as Windows (B20.8 settings.cpp UserValue reads user ini sections)
inline DWORD GetPrivateProfileSectionA(const char* s, char* out, DWORD n, const char* path) {
    std::string all;
    if (s) win_ini::walk(path, [&](const std::string& sec, const std::string& key, const std::string& v) {
        if (!key.empty() && strcasecmp(sec.c_str(), s) == 0) { all += key; all += '='; all += v; all += '\0'; } return false; });
    if (n < 2) return 0; const size_t k = all.size() < n - 1 ? all.size() : n - 2; std::memcpy(out, all.data(), k); out[k] = 0; out[k + 1] = 0; return static_cast<DWORD>(k);
}

// ---- files (the logger's own handle in the DLL; nothing is written here)
inline BOOL WriteFile(HANDLE, const void*, DWORD n, DWORD* done, void*) { if (done) *done = n; return TRUE; }
inline void OutputDebugStringA(const char*) {}
inline int wsprintfA(char* d, const char* f, ...) { va_list a; va_start(a, f); const int r = std::vsnprintf(d, 1024, f, a); va_end(a); return r; }   // Windows: at most 1024 bytes

// __try / __except, _ReadWriteBarrier: compat_gcc.h (also for sources without windows.h)
