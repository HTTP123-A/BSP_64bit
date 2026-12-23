// windows.h of the Linux boot (plan L1, docs/proposals/linux_native_plan.md): the Win32 subset that runtime/ and eh/ (the guest runtime of
// boot.exe) use, made of POSIX calls, so those files build on Linux unchanged. Only on the include path of clean/linux/boot/boot.mk;
// the Windows build and the Linux test host (clean/linux/native/inc/windows.h) never see it.
// Memory keeps the Windows rules that runtime/mem.cpp relies on:
//   MEM_RESERVE = mmap PROT_NONE with MAP_FIXED_NOREPLACE (an address already taken, e.g. by a GPU driver, is refused, never overwritten);
//   MEM_COMMIT on reserved pages = mprotect; MEM_DECOMMIT = fresh PROT_NONE pages (the content is gone, a later commit reads zeros);
//   VirtualQuery = /proc/self/maps (MEM_FREE / MEM_RESERVE / MEM_COMMIT and the region size).
// Driver hole (Linux only, runtime/mem.cpp reserve_pages): GPU drivers map memory with MAP_32BIT, which the kernel only places in
// 0x40000000..0x80000000. The guest's reservation would take all of that, so a range is left out of it: G64_DRIVER_HOLE=<start hex>:<MB>
// (default below, measured with vk_probe map on the A40; "0" = none). BOOT_RT_PLANT=nohole: none, whatever the setting.
// BOOT_RT_PLANT=blind (a fault put in on purpose, for rt_test): VirtualQuery sees no mapping and a reservation overwrites what is there.
#pragma once
#include <cerrno>
#include <cstdarg>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <algorithm>
#include <map>
#include <mutex>
#include <pthread.h>
#include <sched.h>
#include <sys/mman.h>
#include <sys/syscall.h>
#include <unistd.h>

#define WINAPI
#define CALLBACK
#define TRUE 1
#define FALSE 0
#define INFINITE 0xFFFFFFFFu
#ifndef MAX_PATH
#define MAX_PATH 260
#endif
typedef uint32_t DWORD; typedef int BOOL; typedef uint8_t BYTE; typedef uint16_t WORD; typedef int32_t LONG; typedef uint32_t ULONG; typedef uint32_t UINT;
typedef long long LONGLONG; typedef unsigned long long ULONGLONG; typedef unsigned long long DWORD64; typedef uintptr_t ULONG_PTR; typedef size_t SIZE_T;
typedef void* HANDLE; typedef void* LPVOID; typedef const void* LPCVOID; typedef DWORD* PDWORD;
union LARGE_INTEGER { struct { DWORD LowPart; LONG HighPart; }; LONGLONG QuadPart; };

// ---- last error: per thread, as on Windows
#define ERROR_SUCCESS 0
#define ERROR_NOT_ENOUGH_MEMORY 8
#define ERROR_INVALID_PARAMETER 87
#define ERROR_INVALID_ADDRESS 487
#define ERROR_ACCESS_DENIED 5
#define ERROR_INVALID_HANDLE 6
#define ERROR_NO_MORE_ITEMS 259
#define TLS_OUT_OF_INDEXES 0xFFFFFFFFu
#define FLS_OUT_OF_INDEXES 0xFFFFFFFFu
#define STACK_SIZE_PARAM_IS_A_RESERVATION 0x10000u
#define CREATE_SUSPENDED 4u
inline thread_local DWORD w32_last_error = 0;
inline DWORD GetLastError() { return w32_last_error; }
inline void SetLastError(DWORD e) { w32_last_error = e; }

// ---- locks
struct SRWLOCK { pthread_rwlock_t l; };
#define SRWLOCK_INIT { PTHREAD_RWLOCK_INITIALIZER }
inline void InitializeSRWLock(SRWLOCK* s) { pthread_rwlock_init(&s->l, nullptr); }
inline void AcquireSRWLockExclusive(SRWLOCK* s) { pthread_rwlock_wrlock(&s->l); }
inline void ReleaseSRWLockExclusive(SRWLOCK* s) { pthread_rwlock_unlock(&s->l); }
inline void AcquireSRWLockShared(SRWLOCK* s) { pthread_rwlock_rdlock(&s->l); }
inline void ReleaseSRWLockShared(SRWLOCK* s) { pthread_rwlock_unlock(&s->l); }
inline BOOL TryAcquireSRWLockExclusive(SRWLOCK* s) { return pthread_rwlock_trywrlock(&s->l) == 0; }

// ---- threads and time
inline DWORD GetCurrentThreadId() { return static_cast<DWORD>(syscall(SYS_gettid)); }
inline DWORD GetCurrentProcessId() { return static_cast<DWORD>(getpid()); }
inline void Sleep(DWORD ms) { if (!ms) { sched_yield(); return; } timespec t{static_cast<time_t>(ms / 1000), static_cast<decltype(timespec::tv_nsec)>(ms % 1000) * 1000000}; while (nanosleep(&t, &t) == -1 && errno == EINTR) {} }
inline DWORD GetTickCount() { timespec t; clock_gettime(CLOCK_MONOTONIC, &t); return static_cast<DWORD>(t.tv_sec * 1000ull + t.tv_nsec / 1000000); }
inline BOOL QueryPerformanceFrequency(LARGE_INTEGER* f) { f->QuadPart = 1000000000LL; return TRUE; }
inline BOOL QueryPerformanceCounter(LARGE_INTEGER* c) { timespec t; clock_gettime(CLOCK_MONOTONIC, &t); c->QuadPart = t.tv_sec * 1000000000LL + t.tv_nsec; return TRUE; }
#define YieldProcessor() __builtin_ia32_pause()

// ---- atomics (MSVC names)
#define BSP_WIN_INTERLOCKED 1   // k32_posix.h: these are here
// LONG = int32_t: the 4 bytes of Windows (a long was 8 here: g_quit, g_stops ... are LONG now, lp64_check.py)
inline LONG InterlockedIncrement(volatile LONG* p) { return __atomic_add_fetch(p, 1, __ATOMIC_SEQ_CST); }
inline LONG InterlockedDecrement(volatile LONG* p) { return __atomic_sub_fetch(p, 1, __ATOMIC_SEQ_CST); }
inline LONG InterlockedExchange(volatile LONG* p, LONG v) { return __atomic_exchange_n(p, v, __ATOMIC_SEQ_CST); }
inline LONG InterlockedExchangeAdd(volatile LONG* p, LONG v) { return __atomic_fetch_add(p, v, __ATOMIC_SEQ_CST); }
inline LONG InterlockedCompareExchange(volatile LONG* p, LONG v, LONG c) { __atomic_compare_exchange_n(p, &c, v, false, __ATOMIC_SEQ_CST, __ATOMIC_SEQ_CST); return c; }

// ---- CRT and process words of the runtime
inline char* _strdup(const char* s) { return strdup(s); }
inline int strncpy_s(char* to, size_t room, const char* from, size_t most) {   // MSVC's checked copy (pointer form; compat_gcc.h has the array form)
    if (!room) return 22; const size_t n = strnlen(from, most == static_cast<size_t>(-1) ? room - 1 : std::min(most, room - 1)); std::memcpy(to, from, n); to[n] = 0; return 0; }
inline int wsprintfA(char* out, const char* fmt, ...) { va_list a; va_start(a, fmt); const int n = std::vsnprintf(out, 1024, fmt, a); va_end(a); return n; }   // 1024: wsprintf's own limit
inline void OutputDebugStringA(const char* s) { std::fprintf(stderr, "%s\n", s); }
inline void ExitProcess(unsigned code) { std::fflush(nullptr); _exit(static_cast<int>(code)); }
inline DWORD GetEnvironmentVariableA(const char* name, char* out, DWORD n) {
    const char* v = std::getenv(name); if (!v) { SetLastError(203); return 0; }
    const size_t k = std::strlen(v); if (k + 1 > n) return static_cast<DWORD>(k + 1);
    std::memcpy(out, v, k + 1); return static_cast<DWORD>(k);
}
inline DWORD GetModuleFileNameA(void*, char* out, DWORD n) {          // the program itself (/proc/self/exe), with '/' as Linux writes it
    const ssize_t k = readlink("/proc/self/exe", out, n ? n - 1 : 0); if (k <= 0) return 0; out[k] = 0; return static_cast<DWORD>(k);
}

// ---- virtual memory
#define MEM_COMMIT 0x1000
#define MEM_RESERVE 0x2000
#define MEM_DECOMMIT 0x4000
#define MEM_RELEASE 0x8000
#define MEM_FREE 0x10000
#define PAGE_NOACCESS 0x01
#define PAGE_READONLY 0x02
#define PAGE_READWRITE 0x04
#define PAGE_EXECUTE 0x10
#define PAGE_EXECUTE_READ 0x20
#define PAGE_EXECUTE_READWRITE 0x40
#define PAGE_GUARD 0x100
struct MEMORY_BASIC_INFORMATION { LPVOID BaseAddress, AllocationBase; DWORD AllocationProtect; SIZE_T RegionSize; DWORD State, Protect, Type; };

namespace w32vm {
inline bool plantBlind() { static const bool on = [] { const char* p = std::getenv("BOOT_RT_PLANT"); return p && !std::strcmp(p, "blind"); }(); return on; }
inline int prot(DWORD p) {
    if (p & PAGE_GUARD) return PROT_NONE;                               // a guard page faults at the first touch (eh/ turns that fault into a stack overflow)
    if (p & PAGE_EXECUTE_READWRITE) return PROT_READ | PROT_WRITE | PROT_EXEC;
    if (p & PAGE_EXECUTE_READ) return PROT_READ | PROT_EXEC;
    if (p & PAGE_EXECUTE) return PROT_EXEC;
    if (p & PAGE_READWRITE) return PROT_READ | PROT_WRITE;
    if (p & PAGE_READONLY) return PROT_READ;
    return PROT_NONE;
}
inline DWORD winProt(const char* perms) {                                // "rwxp" of /proc/self/maps
    const bool r = perms[0] == 'r', w = perms[1] == 'w', x = perms[2] == 'x';
    return x ? (w ? PAGE_EXECUTE_READWRITE : PAGE_EXECUTE_READ) : w ? PAGE_READWRITE : r ? PAGE_READONLY : PAGE_NOACCESS;
}
constexpr uintptr_t kPage = 4096;
inline uintptr_t down(uintptr_t a) { return a & ~(kPage - 1); }
inline uintptr_t up(uintptr_t a) { return (a + kPage - 1) & ~(kPage - 1); }
// our reservations: start -> size (MEM_RELEASE with size 0 frees a whole reservation, as on Windows); and which pages are committed
inline std::mutex& mx() { static std::mutex m; return m; }
inline std::map<uintptr_t, size_t>& reserved() { static std::map<uintptr_t, size_t> r; return r; }
inline bool ours(uintptr_t a, uintptr_t& base, size_t& size) {
    auto& r = reserved(); auto i = r.upper_bound(a); if (i == r.begin()) return false; --i;
    if (a >= i->first + i->second) return false; base = i->first; size = i->second; return true;
}
inline void* reserve(void* at, size_t n, int pr) {
    const int fixed = plantBlind() ? MAP_FIXED : MAP_FIXED_NOREPLACE;
    void* p = mmap(at, n, pr, MAP_PRIVATE | MAP_ANONYMOUS | MAP_NORESERVE | (at ? fixed : 0), -1, 0);
    if (p == MAP_FAILED) { SetLastError(at ? ERROR_INVALID_ADDRESS : ERROR_NOT_ENOUGH_MEMORY); return nullptr; }
    if (at && p != at) { munmap(p, n); SetLastError(ERROR_INVALID_ADDRESS); return nullptr; }   // an old kernel took MAP_FIXED_NOREPLACE as a hint
    std::lock_guard l(mx()); reserved()[reinterpret_cast<uintptr_t>(p)] = n; return p;
}
}

inline LPVOID VirtualAlloc(LPVOID at, SIZE_T n, DWORD type, DWORD protect) {
    using namespace w32vm;
    if (!n) { SetLastError(ERROR_INVALID_PARAMETER); return nullptr; }
    const uintptr_t a = down(reinterpret_cast<uintptr_t>(at)), e = up(reinterpret_cast<uintptr_t>(at) + n);
    if (type & MEM_RESERVE) return reserve(at ? reinterpret_cast<void*>(a) : nullptr, e - a, (type & MEM_COMMIT) ? prot(protect) : PROT_NONE);
    if (!(type & MEM_COMMIT) || !at) { SetLastError(ERROR_INVALID_PARAMETER); return nullptr; }
    uintptr_t base; size_t size;                                          // commit inside a reservation of ours
    { std::lock_guard l(mx()); if (!ours(a, base, size) || e > base + size) { SetLastError(ERROR_INVALID_ADDRESS); return nullptr; } }
    if (mprotect(reinterpret_cast<void*>(a), e - a, prot(protect)) != 0) { SetLastError(ERROR_NOT_ENOUGH_MEMORY); return nullptr; }
    return at;
}
inline BOOL VirtualFree(LPVOID at, SIZE_T n, DWORD type) {
    using namespace w32vm;
    const uintptr_t a = reinterpret_cast<uintptr_t>(at); uintptr_t base; size_t size;
    std::lock_guard l(mx()); if (!ours(a, base, size)) { SetLastError(ERROR_INVALID_ADDRESS); return FALSE; }
    if (type & MEM_RELEASE) {
        if (a != base || n) { SetLastError(ERROR_INVALID_PARAMETER); return FALSE; }
        munmap(at, size); reserved().erase(base); return TRUE;
    }
    if (!(type & MEM_DECOMMIT)) { SetLastError(ERROR_INVALID_PARAMETER); return FALSE; }
    const uintptr_t s = down(a), e = n ? up(a + n) : base + size;
    if (e > base + size) { SetLastError(ERROR_INVALID_PARAMETER); return FALSE; }
    // new anonymous pages in place: the old ones go back to the system, the range stays ours (MAP_FIXED over our own reservation only)
    return mmap(reinterpret_cast<void*>(s), e - s, PROT_NONE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_NORESERVE | MAP_FIXED, -1, 0) != MAP_FAILED;
}
namespace w32vm {
// default driver hole. Measured 22.12 (vk_probe map, A40, NVIDIA 595, 4 runs): 5 regions, 2,760 KB, all in 0x40000000..0x42100000 (the start
// moves from run to run). Without a hole that driver still starts (its mappings go above 4 GB), so the hole is room, not a must: 64 MB.
constexpr uintptr_t kHoleStart = 0x40000000u; constexpr size_t kHoleMb = 64;
inline void hole(uintptr_t& start, size_t& bytes) {
    start = kHoleStart; bytes = kHoleMb << 20;
    if (const char* p = std::getenv("BOOT_RT_PLANT"); p && !std::strcmp(p, "nohole")) { bytes = 0; return; }
    if (const char* v = std::getenv("G64_DRIVER_HOLE"); v && *v) {
        char* e = nullptr; const uint64_t a = std::strtoull(v, &e, 16);
        if (!a) { bytes = 0; return; }
        start = a & ~uintptr_t(0xFFFF); bytes = (e && *e == ':' ? std::strtoull(e + 1, nullptr, 10) : kHoleMb) << 20;
    }
}
// held while reserve_pages looks for free space (so that it reserves around the hole), released afterwards: the hole is free again for the driver
inline void* holdDriverHole(uintptr_t& start, size_t& bytes) {
    hole(start, bytes); if (!bytes) return nullptr;
    void* p = mmap(reinterpret_cast<void*>(start), bytes, PROT_NONE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_NORESERVE | MAP_FIXED_NOREPLACE, -1, 0);
    return p == MAP_FAILED ? nullptr : p;                                // taken already (a driver loaded first): it is not ours to reserve anyway
}
inline void releaseDriverHole(void* p, size_t bytes) { if (p) munmap(p, bytes); }
}
inline SIZE_T VirtualQuery(LPCVOID at, MEMORY_BASIC_INFORMATION* m, SIZE_T) {
    using namespace w32vm;
    const uintptr_t a = down(reinterpret_cast<uintptr_t>(at)); *m = {};
    m->BaseAddress = reinterpret_cast<LPVOID>(a);
    uintptr_t next = uintptr_t(1) << 47;                                 // start of the first mapping above a
    if (!plantBlind()) if (FILE* f = std::fopen("/proc/self/maps", "r")) {
        char line[512];
        while (std::fgets(line, sizeof line, f)) {
            unsigned long long lo = 0, hi = 0; char perms[8] = "";
            if (std::sscanf(line, "%llx-%llx %7s", &lo, &hi, perms) != 3) continue;
            if (hi <= a) continue;
            if (lo > a) { next = lo; break; }
            // a lies in this mapping: one region of the same kind (merging with neighbours is not needed by the callers)
            uintptr_t base; size_t size; bool mine; { std::lock_guard l(mx()); mine = ours(a, base, size); }
            const DWORD p = winProt(perms);
            m->RegionSize = hi - a; m->Protect = p; m->AllocationProtect = p;
            m->State = mine && p == PAGE_NOACCESS ? MEM_RESERVE : MEM_COMMIT;
            m->AllocationBase = reinterpret_cast<LPVOID>(mine ? base : lo);
            std::fclose(f); return sizeof *m;
        }
        std::fclose(f);
    }
    m->State = MEM_FREE; m->Protect = PAGE_NOACCESS; m->RegionSize = next - a;
    return sizeof *m;
}
inline BOOL VirtualProtect(LPVOID at, SIZE_T n, DWORD protect, DWORD* old) {
    using namespace w32vm;
    if (old) { MEMORY_BASIC_INFORMATION m; VirtualQuery(at, &m, sizeof m); *old = m.Protect; }
    const uintptr_t a = down(reinterpret_cast<uintptr_t>(at)), e = up(reinterpret_cast<uintptr_t>(at) + n);
    if (mprotect(reinterpret_cast<void*>(a), e - a, prot(protect)) != 0) { SetLastError(ERROR_INVALID_ADDRESS); return FALSE; }
    return TRUE;
}
