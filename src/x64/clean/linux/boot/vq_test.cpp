// vq_test.cpp - VirtualQuery of the Linux boot (inc/windows.h: our own page table) against /proc/self/maps, read here by code of the test's own.
// Built and run by vq_test.sh (with runtime/mem.cpp). Ends with "VQ PASS" or "VQ FAIL" (exit 0 / 1).
//   ops      one thread: 6000 random reserve / commit / decommit / protect / release steps on eight reservations, compared after every step
//   half     a protection change that runs over the end of a reservation into nothing: Linux changes the first part and fails; the answers stay true
//   units    a change from a unit built with native/inc (x32::port_protect's way) and low_stack are seen
//   threads  8 threads with gpages / gmalloc / VirtualProtect, 4 that map around us (mmap MAP_32BIT, malloc, threads), 4 that ask all the time; each
//            answer compared under the lock; at the end every page of the guest's space
//   fork     the child's answers
#include "../../../runtime/guest.h"
#include <windows.h>
#include "../../lowstack.h"
#include <chrono>
#include <random>
#include <sys/wait.h>
#include <thread>
#include <vector>
namespace x32 {
__declspec(thread) u32 g_fs = 0;
void glog(const char* fmt, ...) { va_list a; va_start(a, fmt); std::printf("log: "); std::vprintf(fmt, a); std::printf("\n"); va_end(a); }
[[noreturn]] void gstop(Cpu*, const char* fmt, ...) { va_list a; va_start(a, fmt); std::vprintf(fmt, a); std::printf("\nVQ FAIL: the runtime stopped\n"); va_end(a); std::fflush(stdout); _exit(1); }
Cpu* cur() { return nullptr; }
}
using namespace x32;
bool nativeProtect(void* p, size_t n, bool open);                        // vq_test_native.cpp
namespace {
std::atomic<long long> bad{0}, compared{0};
struct Line { uintptr_t lo, hi; DWORD protect; };
std::vector<Line> maps() {
    std::vector<Line> v; FILE* f = std::fopen("/proc/self/maps", "r"); char line[512];
    while (std::fgets(line, sizeof line, f)) { unsigned long long lo, hi; char p[8]; if (std::sscanf(line, "%llx-%llx %7s", &lo, &hi, p) == 3) v.push_back({lo, hi, w32vm::winProt(p)}); }
    std::fclose(f); return v;
}
// what must be answered at a inside the reservation [base, end), from the lines alone
void compare(const std::vector<Line>& v, uintptr_t a, uintptr_t base, uintptr_t end, const char* where) {
    MEMORY_BASIC_INFORMATION m; VirtualQuery(reinterpret_cast<void*>(a), &m, sizeof m); ++compared;
    size_t k = 0; while (k < v.size() && v[k].hi <= a) ++k;
    const DWORD protect = k < v.size() && v[k].lo <= a ? v[k].protect : 0; uintptr_t to = a & ~uintptr_t(4095);
    for (; k < v.size() && v[k].lo <= to && v[k].protect == protect && to < end; ++k) to = v[k].hi;
    to = std::min(to, end);
    const DWORD state = protect == PAGE_NOACCESS ? MEM_RESERVE : MEM_COMMIT;
    if (m.Protect != protect || m.State != state || reinterpret_cast<uintptr_t>(m.AllocationBase) != base || reinterpret_cast<uintptr_t>(m.BaseAddress) + m.RegionSize != to)
        if (++bad <= 8) std::printf("  WRONG (%s) at %lx: answer state %x protection %x owner %p to %lx, the system: %x %x %lx to %lx\n", where, a, m.State, m.Protect, m.AllocationBase,
                                    reinterpret_cast<uintptr_t>(m.BaseAddress) + m.RegionSize, state, protect, base, to);
}
void whole(const char* where) {                                          // every page of every reservation
    const auto v = maps(); std::vector<std::pair<uintptr_t, size_t>> all; { std::lock_guard l(w32vm::mx()); for (auto& [b, r] : w32vm::reserved()) all.push_back({b, r.size}); }
    for (auto [b, n] : all) if (n < (size_t(1) << 32)) for (uintptr_t a = b; a < b + n; a += n > 0x4000000 ? 0x10000 : 0x1000) compare(v, a, b, b + n, where);
}
const DWORD kProtect[] = {PAGE_NOACCESS, PAGE_READONLY, PAGE_READWRITE, PAGE_EXECUTE_READ, PAGE_EXECUTE_READWRITE, PAGE_READWRITE | PAGE_GUARD};
void ops() {
    std::mt19937 rnd(20261224); struct R { uintptr_t base = 0; size_t n = 0; } r[8]; DWORD old;
    for (int step = 0; step < 6000; ++step) {
        R& x = r[rnd() % 8];
        if (!x.base) { x.n = (1 + rnd() % 64) * 4096; x.base = reinterpret_cast<uintptr_t>(VirtualAlloc(nullptr, x.n, rnd() % 2 ? MEM_RESERVE : MEM_RESERVE | MEM_COMMIT, kProtect[rnd() % 6])); }
        else {
            const size_t pages = x.n / 4096, from = rnd() % pages, n = 1 + rnd() % (pages - from); void* const at = reinterpret_cast<void*>(x.base + from * 4096 + (rnd() % 2 ? rnd() % 4096 : 0));
            const size_t bytes = std::min(n * 4096, x.base + x.n - reinterpret_cast<uintptr_t>(at));
            switch (rnd() % 9) {
            case 0: if (rnd() % 4 == 0) { VirtualFree(reinterpret_cast<void*>(x.base), 0, MEM_RELEASE); x = {}; } break;
            case 1: case 2: VirtualFree(at, bytes, MEM_DECOMMIT); break;
            case 3: case 4: case 5: VirtualAlloc(at, bytes, MEM_COMMIT, kProtect[rnd() % 6]); break;
            default: VirtualProtect(at, bytes, kProtect[rnd() % 6], &old); }
        }
        const auto v = maps(); for (auto& y : r) if (y.base) for (int k = 0; k < 6; ++k) compare(v, y.base + rnd() % y.n, y.base, y.base + y.n, "ops");
    }
    for (auto& x : r) if (x.base) VirtualFree(reinterpret_cast<void*>(x.base), 0, MEM_RELEASE);
}
void half() {
    char* const hole = static_cast<char*>(mmap(nullptr, 0x40000, PROT_NONE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0)); munmap(hole, 0x40000);
    char* const p = static_cast<char*>(VirtualAlloc(hole, 0x10000, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE)); DWORD old;
    if (p != hole) { std::printf("half: no place, skipped\n"); ++bad; return; }
    if (VirtualProtect(p + 0x8000, 0x10000, PAGE_READONLY, &old)) { std::printf("half: the change was meant to fail\n"); ++bad; }
    const auto v = maps(); for (int k = 0; k < 16; ++k) { const uintptr_t b = reinterpret_cast<uintptr_t>(p); MEMORY_BASIC_INFORMATION m; VirtualQuery(p + k * 4096, &m, sizeof m); ++compared;
        DWORD want = 0; for (auto& l : v) if (l.lo <= b + k * 4096 && b + k * 4096 < l.hi) want = l.protect; if (m.Protect != want && ++bad <= 8) std::printf("  WRONG (half) page %d: %x, the system %x\n", k, m.Protect, want); }
    VirtualFree(p, 0, MEM_RELEASE);
}
void units() {
    const u32 a = gpages(0x100000), b = gpages(0x100000); nativeProtect(gp(a + 0x3000), 0x2000, false); low_stack(gp(b), 0x100000); whole("units"); nativeProtect(gp(a + 0x3000), 0x2000, true); whole("units");
    gpages_free(a); gpages_free(b);
}
void threads() {
    std::atomic<bool> stop{false}; std::vector<std::thread> work, ask; std::atomic<u32> seen[64]{}; std::atomic<long long> asked{0};
    for (int t = 0; t < 8; ++t) work.emplace_back([&, t] {
        std::mt19937 rnd(t); DWORD old; std::vector<u32> small;
        for (int i = 0; i < 4000; ++i) {
            const u32 n = 0x10000u * (1 + rnd() % 40), p = gpages(n); if (!p) continue; seen[rnd() % 64] = p + rnd() % n;
            VirtualProtect(gp(p + 0x1000 * (rnd() % (n >> 12))), 0x1000, kProtect[rnd() % 6], &old); if (rnd() % 8 == 0) nativeProtect(gp(p), 0x1000, rnd() % 2);
            if (const u32 q = gmalloc(16 + rnd() % 200000)) { seen[rnd() % 64] = q; small.push_back(q); } if (small.size() > 40) { gfree(small.back()); small.pop_back(); gfree(small[0]); small.erase(small.begin()); }
            gpages_free(p);
        }
        for (u32 q : small) gfree(q);
    });
    for (int t = 0; t < 4; ++t) ask.emplace_back([&, t] {                // maps around us: nothing of it may change an answer
        std::mt19937 rnd(100 + t);
        while (!stop) {
            const size_t bytes = 0x1000 * (1 + rnd() % 500); void* p = mmap(nullptr, bytes, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | (rnd() % 2 ? MAP_32BIT : 0), -1, 0); const size_t n = 0x20000 + rnd() % 0x400000; char* q = static_cast<char*>(std::malloc(n)); q[n / 2] = 1;
            std::thread([] { char b[9000]; std::memset(b, 1, sizeof b); __asm__ volatile("" : : "r"(b) : "memory"); }).join(); std::free(q); if (p != MAP_FAILED) munmap(p, bytes);
        }
    });
    for (int t = 0; t < 4; ++t) ask.emplace_back([&, t] {
        std::mt19937 rnd(200 + t);
        while (!stop) {
            const uintptr_t a = w32vm::down(rnd() % 4 ? seen[rnd() % 64].load() : 0x10000000u + rnd() % 0x60000000u); MEMORY_BASIC_INFORMATION m;
            uintptr_t base; std::unique_lock l(w32vm::mx()); if (w32vm::queryTable(a, base, &m)) { ++asked; if (!w32vm::sameAsMaps(a, m) && ++bad <= 8) std::printf("  WRONG (threads) at %lx: state %x protection %x size %zx\n", a, m.State, m.Protect, m.RegionSize); }
            l.unlock(); std::this_thread::sleep_for(std::chrono::microseconds(100));
        }
    });
    for (auto& t : work) t.join();
    stop = true; for (auto& t : ask) t.join();
    compared += asked; whole("after threads"); std::printf("threads: %lld answers compared while the others mapped\n", asked.load()); for (auto& [b, r] : w32vm::reserved()) if (!r.known) { ++bad; std::printf("  a system call failed at %lx: that reservation is not kept any more\n", b); }
    if (asked < 1000) { ++bad; std::printf("  too few\n"); }
}
void forks() {
    const u32 p = gpages(0x40000); std::fflush(stdout);
    if (const pid_t c = fork(); !c) { DWORD old; VirtualProtect(gp(p), 0x2000, PAGE_READONLY, &old); const long long before = bad; whole("fork child"); std::fflush(stdout); _exit(bad != before); }
    else { int s; waitpid(c, &s, 0); if (s) { ++bad; std::printf("  fork child: wrong answers\n"); } }
    whole("parent after fork"); gpages_free(p);
}
void cost() {
    const u32 p = gmalloc(300000); MEMORY_BASIC_INFORMATION m; const auto now = [] { return std::chrono::steady_clock::now(); }; auto t = now();
    for (int i = 0; i < 1000000; ++i) VirtualQuery(gp(p + (i & 0xFFFF)), &m, sizeof m); const double a = std::chrono::duration<double>(now() - t).count() * 1e3; t = now();
    for (int i = 0; i < 2000; ++i) w32vm::queryMaps(p + (i & 0xF000), 1, &m); const double b = std::chrono::duration<double>(now() - t).count() * 1e6 / 2000;
    std::printf("cost: %.0f ns from the table, %.0f ns from /proc/self/maps\n", a, b * 1e3 / 1e0); gfree(p);
}
}
int main(int argc, char** argv) {
    const bool brief = argc > 1 && !std::strcmp(argv[1], "short");         // ops, half, units only: for G64_VQ=check, where every answer costs two more looks
    const u32 first = gpages(0x100000);
    ops(); std::printf("ops: %lld wrong\n", bad.load()); half(); units(); std::printf("half, units: %lld wrong\n", bad.load()); if (!brief) { threads(); forks(); cost(); } gpages_free(first);
    std::printf("%lld answers compared, %lld wrong\nVQ %s\n", compared.load(), bad.load(), bad ? "FAIL" : "PASS"); std::fflush(stdout); return bad ? 1 : 0;
}
