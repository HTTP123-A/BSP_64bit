// windows.h of the Linux boot (plan L1, docs/proposals/linux_native_plan.md): the Win32 subset that runtime/ and eh/ (the guest runtime of
// boot.exe) use, made of POSIX calls, so those files build on Linux unchanged. Only on the include path of clean/linux/boot/boot.mk;
// the Windows build and the Linux test host (clean/linux/native/inc/windows.h) never see it.
// Memory keeps the Windows rules that runtime/mem.cpp relies on:
//   MEM_RESERVE = mmap PROT_NONE with MAP_FIXED_NOREPLACE (an address already taken, e.g. by a GPU driver, is refused, never overwritten);
//   MEM_COMMIT on reserved pages = mprotect; MEM_DECOMMIT = fresh PROT_NONE pages (the content is gone, a later commit reads zeros);
//   VirtualQuery = our own page table inside our reservations, /proc/self/maps anywhere else (MEM_FREE / MEM_RESERVE / MEM_COMMIT, region size).
// Page table (mthread, 24.12): reading /proc/self/maps for every question was 6-14 % of the game thread (cave CE1C00 asks about locked vertex buffers,
// which gmalloc takes from our reservations). Why it can be trusted: nobody else can put, move or remove pages inside a reservation of ours - the kernel
// gives other callers (malloc, thread stacks, dlopen, drivers) only free addresses - and every change of our own goes through VirtualAlloc /
// VirtualFree / VirtualProtect below, which change the pages and the table under one lock. tools/checks/vq_check.py keeps it so (a direct mprotect /
// munmap / MAP_FIXED in the boot's sources is a fault). A system call that failed half way: that reservation is read from /proc/self/maps from then on.
// Whole-map caching with a generation counter is NOT done: mappings outside our reservations change without passing any code of ours.
// G64_VQ=maps: the table is not used; G64_VQ=check: every answer is compared with /proc/self/maps (differences on stderr, count at the end).
// BOOT_RT_PLANT=vqcommit / vqdecommit / vqprotect (faults put in on purpose, for vq_test): that kind of change is left out of the table.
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
#include <atomic>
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
// mthread (23.12): gettid was a system call on every call; gfx::Lock (each D3D9 facade call), packet tid() and cs_enter ask it all the time
// (Linux profile, big: 25-38 % of the game thread). The answer is fixed for the life of a thread: kept per thread, read once. A fork child
// keeps the parent's thread_local but is a new thread: pthread_atfork clears the cache of the forking thread (the only one in the child).
inline DWORD& tidCache() { thread_local DWORD t = 0; return t; }
inline DWORD GetCurrentThreadId() {
    static const bool forkReset = (pthread_atfork(nullptr, nullptr, [] { tidCache() = 0; }), true); (void)forkReset;
    DWORD& t = tidCache(); if (!t) t = static_cast<DWORD>(syscall(SYS_gettid)); return t;
}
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
// our reservations: start -> size (MEM_RELEASE with size 0 frees a whole reservation, as on Windows) and the protection of every page in it:
// runs = first address -> PROT_ bits, up to the next run or the end; neighbours differ
struct Reservation { size_t size = 0; std::map<uintptr_t, int> runs; bool known = true; };
inline std::mutex& mx() { static std::mutex m; return m; }
inline std::map<uintptr_t, Reservation>& reserved() { static std::map<uintptr_t, Reservation> r; return r; }
inline Reservation* ours(uintptr_t a, uintptr_t& base) {
    auto& r = reserved(); auto i = r.upper_bound(a);
    if (i == r.begin()) return nullptr;
    --i;
    if (a >= i->first + i->second.size) return nullptr;
    base = i->first; return &i->second;
}
inline bool plantVq(const char* what) { static const std::string on = [] { const char* p = std::getenv("BOOT_RT_PLANT"); return std::string(p ? p : ""); }(); return on == what; }
// under the lock, after the system call: [a, e) of every reservation it touches has protection pr now (ok), or nobody knows (the call failed)
inline void changed(uintptr_t a, uintptr_t e, int pr, bool ok, const char* plant) {
    if (plantVq(plant)) return;
    auto& all = reserved(); auto i = all.upper_bound(a); if (i != all.begin()) --i;
    for (; i != all.end() && i->first < e; ++i) {
        const uintptr_t base = i->first, end = base + i->second.size, from = std::max(a, base), to = std::min(e, end);
        if (from >= to) continue;
        if (!ok) { i->second.known = false; continue; }
        auto& runs = i->second.runs;
        const int after = std::prev(runs.upper_bound(to - 1))->second;   // what the pages behind the range keep
        runs.erase(runs.lower_bound(from), runs.lower_bound(to));
        if (to < end && !runs.count(to)) runs[to] = after;
        runs[from] = pr;
        if (auto k = runs.find(to); k != runs.end() && k->second == pr) runs.erase(k);
        if (auto k = runs.find(from); k != runs.begin() && std::prev(k)->second == pr) runs.erase(k);
    }
}
inline void* reserve(void* at, size_t n, int pr) {
    std::lock_guard l(mx());                                             // before the call: the address must not be ours in the table and somebody else's in fact
    const int fixed = plantBlind() ? MAP_FIXED : MAP_FIXED_NOREPLACE;
    void* p = mmap(at, n, pr, MAP_PRIVATE | MAP_ANONYMOUS | MAP_NORESERVE | (at ? fixed : 0), -1, 0);
    if (p == MAP_FAILED) { SetLastError(at ? ERROR_INVALID_ADDRESS : ERROR_NOT_ENOUGH_MEMORY); return nullptr; }
    if (at && p != at) { munmap(p, n); SetLastError(ERROR_INVALID_ADDRESS); return nullptr; }   // an old kernel took MAP_FIXED_NOREPLACE as a hint
    auto& r = reserved()[reinterpret_cast<uintptr_t>(p)]; r = {}; r.size = n; r.runs[reinterpret_cast<uintptr_t>(p)] = pr; return p;
}
}

// names of their own (w32boot::...): the units built with clean/linux/native/inc have functions of the same names and arguments in the same program, and the
// linker would keep one of the two
inline namespace w32boot {
inline LPVOID VirtualAlloc(LPVOID at, SIZE_T n, DWORD type, DWORD protect) {
    using namespace w32vm;
    if (!n) { SetLastError(ERROR_INVALID_PARAMETER); return nullptr; }
    const uintptr_t a = down(reinterpret_cast<uintptr_t>(at)), e = up(reinterpret_cast<uintptr_t>(at) + n);
    if (type & MEM_RESERVE) return reserve(at ? reinterpret_cast<void*>(a) : nullptr, e - a, (type & MEM_COMMIT) ? prot(protect) : PROT_NONE);
    if (!(type & MEM_COMMIT) || !at) { SetLastError(ERROR_INVALID_PARAMETER); return nullptr; }
    uintptr_t base; std::lock_guard l(mx()); const Reservation* r = ours(a, base);   // commit inside a reservation of ours
    if (!r || e > base + r->size) { SetLastError(ERROR_INVALID_ADDRESS); return nullptr; }
    const bool ok = mprotect(reinterpret_cast<void*>(a), e - a, prot(protect)) == 0; changed(a, e, prot(protect), ok, "vqcommit");
    if (!ok) { SetLastError(ERROR_NOT_ENOUGH_MEMORY); return nullptr; }
    return at;
}
inline BOOL VirtualFree(LPVOID at, SIZE_T n, DWORD type) {
    using namespace w32vm;
    const uintptr_t a = reinterpret_cast<uintptr_t>(at); uintptr_t base;
    std::lock_guard l(mx()); const Reservation* r = ours(a, base); if (!r) { SetLastError(ERROR_INVALID_ADDRESS); return FALSE; }
    const size_t size = r->size;
    if (type & MEM_RELEASE) {
        if (a != base || n) { SetLastError(ERROR_INVALID_PARAMETER); return FALSE; }
        munmap(at, size); reserved().erase(base); return TRUE;
    }
    if (!(type & MEM_DECOMMIT)) { SetLastError(ERROR_INVALID_PARAMETER); return FALSE; }
    const uintptr_t s = down(a), e = n ? up(a + n) : base + size;
    if (e > base + size) { SetLastError(ERROR_INVALID_PARAMETER); return FALSE; }
    // new anonymous pages in place: the old ones go back to the system, the range stays ours (MAP_FIXED over our own reservation only)
    const bool ok = mmap(reinterpret_cast<void*>(s), e - s, PROT_NONE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_NORESERVE | MAP_FIXED, -1, 0) != MAP_FAILED;
    changed(s, e, PROT_NONE, ok, "vqdecommit"); return ok;
}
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
namespace w32vm {
// /proc/self/maps itself; base = start of our reservation around a, 0 = not ours
inline void queryMaps(uintptr_t a, uintptr_t base, MEMORY_BASIC_INFORMATION* m) {
    *m = {}; m->BaseAddress = reinterpret_cast<LPVOID>(a);
    uintptr_t next = uintptr_t(1) << 47;                                 // start of the first mapping above a
    if (!plantBlind()) if (FILE* f = std::fopen("/proc/self/maps", "r")) {
        char line[512];
        while (std::fgets(line, sizeof line, f)) {
            unsigned long long lo = 0, hi = 0; char perms[8] = "";
            if (std::sscanf(line, "%llx-%llx %7s", &lo, &hi, perms) != 3) continue;
            if (hi <= a) continue;
            if (lo > a) { next = lo; break; }
            // a lies in this mapping: one region of the same kind (merging with neighbours is not needed by the callers)
            const DWORD p = winProt(perms);
            m->RegionSize = hi - a; m->Protect = p; m->AllocationProtect = p;
            m->State = base && p == PAGE_NOACCESS ? MEM_RESERVE : MEM_COMMIT;
            m->AllocationBase = reinterpret_cast<LPVOID>(base ? base : lo);
            std::fclose(f); return;
        }
        std::fclose(f);
    }
    m->State = MEM_FREE; m->Protect = PAGE_NOACCESS; m->RegionSize = next - a;
}
// our own table, under the lock: false = a is not in a reservation of ours (base 0), or its pages are not known
inline bool queryTable(uintptr_t a, uintptr_t& base, MEMORY_BASIC_INFORMATION* m) {
    base = 0; const Reservation* r = ours(a, base); if (!r || !r->known) return false;
    const auto next = r->runs.upper_bound(a); const int pr = std::prev(next)->second;
    const char perms[4] = {pr & PROT_READ ? 'r' : '-', pr & PROT_WRITE ? 'w' : '-', pr & PROT_EXEC ? 'x' : '-', 0};
    *m = {}; m->BaseAddress = reinterpret_cast<LPVOID>(a); m->AllocationBase = reinterpret_cast<LPVOID>(base);
    m->Protect = m->AllocationProtect = winProt(perms); m->State = pr == PROT_NONE ? MEM_RESERVE : MEM_COMMIT;
    m->RegionSize = (next == r->runs.end() ? base + r->size : next->first) - a; return true;
}
// the table's answer against /proc/self/maps: same state, protection and owner at a, and the same protection on every page up to the region's end and
// not on the page behind it (the kernel may show one region of ours in pieces, or joined with a neighbour that is not ours). The caller holds the lock
inline bool sameAsMaps(uintptr_t a, const MEMORY_BASIC_INFORMATION& t) {
    uintptr_t base = 0; const Reservation* r = ours(a, base); if (!r) return false;
    const uintptr_t end = base + r->size; MEMORY_BASIC_INFORMATION m; uintptr_t at = a;
    for (bool first = true; at < end; first = false) {
        queryMaps(at, base, &m);
        if (first && (m.State != t.State || m.Protect != t.Protect || m.AllocationBase != t.AllocationBase || m.AllocationProtect != t.AllocationProtect)) return false;
        if (m.State != t.State || m.Protect != t.Protect) break;
        at += m.RegionSize;
    }
    return std::min(at, end) == a + t.RegionSize;
}
inline bool protectPages(uintptr_t a, uintptr_t e, int pr) {
    std::lock_guard l(mx()); const bool ok = mprotect(reinterpret_cast<void*>(a), e - a, pr) == 0; changed(a, e, pr, ok, "vqprotect"); return ok;
}
inline std::atomic<long long> vqAsked{0}, vqTable{0}, vqWrong{0};             // counted with G64_VQ=check only
inline int vqMode() {                                                    // 0 the table, 1 maps, 2 check
    static const int mode = [] {
        const char* p = std::getenv("G64_VQ"); const int k = !p ? 0 : !std::strcmp(p, "maps") ? 1 : !std::strcmp(p, "check") ? 2 : 0;
        if (k == 2) std::atexit([] { std::fprintf(stderr, "VQ CHECK: %lld questions, %lld from the table, %lld wrong\n", vqAsked.load(), vqTable.load(), vqWrong.load()); });
        return k;
    }();
    return mode;
}
}
inline namespace w32boot {
inline SIZE_T VirtualQuery(LPCVOID at, MEMORY_BASIC_INFORMATION* m, SIZE_T) {
    using namespace w32vm;
    const uintptr_t a = down(reinterpret_cast<uintptr_t>(at)); const int mode = plantBlind() ? 1 : vqMode();
    uintptr_t base; std::unique_lock l(mx()); const bool table = queryTable(a, base, m) && mode != 1;
    if (mode != 2) l.unlock();                                           // the check compares under the lock: the pages must not change between the two answers
    if (!table) queryMaps(a, base, m);
    if (mode == 2) {
        const long long n = ++vqAsked; if (table) ++vqTable;
        if (table && !sameAsMaps(a, *m) && ++vqWrong <= 20) std::fprintf(stderr, "VQ CHECK: WRONG at %llx: the table says state %x protection %x, %zu KB\n", static_cast<unsigned long long>(a), m->State, m->Protect, m->RegionSize >> 10);
        if (n % 100000 == 0) std::fprintf(stderr, "VQ CHECK: %lld questions, %lld from the table, %lld wrong\n", n, vqTable.load(), vqWrong.load());
    }
    return sizeof *m;
}
inline BOOL VirtualProtect(LPVOID at, SIZE_T n, DWORD protect, DWORD* old) {
    using namespace w32vm;
    if (old) { MEMORY_BASIC_INFORMATION m; VirtualQuery(at, &m, sizeof m); *old = m.Protect; }
    const uintptr_t a = down(reinterpret_cast<uintptr_t>(at)), e = up(reinterpret_cast<uintptr_t>(at) + n);
    if (!w32vm::protectPages(a, e, prot(protect))) { SetLastError(ERROR_INVALID_ADDRESS); return FALSE; }
    return TRUE;
}
}
// VirtualProtect of the units built with clean/linux/native/inc (x32::port_protect: the guard pages of the lifted modules' stacks) comes through here
extern "C" __attribute__((used)) inline int bsp_vm_protect(uintptr_t from, uintptr_t end, int pr) { return w32vm::protectPages(from, end, pr); }
