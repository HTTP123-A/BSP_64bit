// rt_test.cpp - plan L1, first piece: the guest memory of boot.exe (runtime/mem.cpp, unchanged) on Linux through clean/linux/boot/inc/windows.h.
// Built by boot.mk; run by rt_run.sh on big. No guest, no game files. Ends with "RT PASS" or "RT FAIL: ..." (exit 0 / 1).
//   ./rt_test                 every case below
//   ./rt_test low             G64_LOW_MB=300: after 300 MB below 2 GB, blocks go above 2 GB (the game is linked for large addresses)
//   BOOT_RT_PLANT=blind ./rt_test --expect-fail   the reservation does not see what is mapped already: the "driver" mapping must be found overwritten
// Cases:
//   driver  a mapping made before the guest memory (as the NVIDIA driver maps 0x40000000 with MAP_32BIT, N2 21.12) keeps its bytes and
//           no guest block lies in it;
//   late    mappings made after the reservation (MAP_32BIT, as a driver loaded later) find room (the driver hole of inc/windows.h), lie outside
//           every guest block, and guest blocks keep their bytes; BOOT_RT_PLANT=nohole: no room, CAUGHT;
//   heap    32 threads x 20000 gmalloc / grealloc / gfree of random sizes (16 B .. 64 KB, so small classes and own pages), each block filled with
//           its own pattern and checked before it is freed; every block 16-byte aligned, between 0x10000000 and 0xE0000000, no two overlap at once;
//   pages   gpages_free gives the pages back (VirtualQuery: MEM_RESERVE), a new commit there reads zeros, gpages_at sees free / in a block.
#include "../../../runtime/guest.h"
#include <windows.h>
#include <atomic>
#include <cstdarg>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <mutex>
#include <set>
#include <string>
#include <thread>
#include <vector>

namespace x32 {
__declspec(thread) u32 g_fs = 0;
void glog(const char* fmt, ...) { va_list a; va_start(a, fmt); std::printf("log: "); std::vprintf(fmt, a); std::printf("\n"); va_end(a); std::fflush(stdout); }
[[noreturn]] void gstop(Cpu*, const char* fmt, ...) { va_list a; va_start(a, fmt); std::printf("STOP: "); std::vprintf(fmt, a); std::printf("\nRT FAIL: the runtime stopped\n"); va_end(a); std::fflush(stdout); std::_Exit(1); }
Cpu* cur() { return nullptr; }
}
using namespace x32;

namespace {
std::vector<std::string> failures;
std::mutex failMx;
void fail(const char* fmt, ...) {
    char b[400]; va_list a; va_start(a, fmt); std::vsnprintf(b, sizeof b, fmt, a); va_end(a);
    std::lock_guard l(failMx); if (failures.size() < 20) std::printf("  FAIL %s\n", b); failures.push_back(b);
}
constexpr u32 kLowest = 0x10000000u, kEnd = 0xE0000000u;
constexpr uintptr_t kDriverAt = 0x30000000u; constexpr size_t kDriverSize = 0x1000000;   // 16 MB mapped before the guest memory (outside the driver hole, which is left free anyway)
uint8_t* driver = nullptr;

void sentinelFill(uint8_t* p, size_t n, uint32_t seed) { for (size_t i = 0; i < n; i += 4096) std::memcpy(p + i, &seed, 4), seed = seed * 1103515245u + 12345u; }
bool sentinelSame(const uint8_t* p, size_t n, uint32_t seed) { for (size_t i = 0; i < n; i += 4096) { if (std::memcmp(p + i, &seed, 4)) return false; seed = seed * 1103515245u + 12345u; } return true; }
bool readableNow(const void* at) {                                         // /proc/self/maps itself (not windows.h, which the plant blinds): may the test read there?
    const unsigned long a = reinterpret_cast<unsigned long>(at); bool r = false;
    if (FILE* f = std::fopen("/proc/self/maps", "r")) { char line[512]; while (std::fgets(line, sizeof line, f)) { unsigned long lo, hi; char perms[8]; if (std::sscanf(line, "%lx-%lx %7s", &lo, &hi, perms) == 3 && a >= lo && a < hi) { r = perms[0] == 'r'; break; } } std::fclose(f); }
    return r;
}
bool overlaps(u32 a, u32 n, uintptr_t lo, size_t size) { return a < lo + size && lo < uintptr_t(a) + n; }

void caseDriverBefore() {
    void* p = mmap(reinterpret_cast<void*>(kDriverAt), kDriverSize, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0);
    if (p == MAP_FAILED || p != reinterpret_cast<void*>(kDriverAt)) { fail("driver: could not map 0x%lx before the guest memory", static_cast<unsigned long>(kDriverAt)); return; }
    driver = static_cast<uint8_t*>(p); sentinelFill(driver, kDriverSize, 0xD1D1D1D1u);
    const u32 first = gpages(0x100000);                                   // the first call reserves the guest's space
    if (!first) { fail("driver: no first block"); return; }
    if (!readableNow(driver) || !sentinelSame(driver, kDriverSize, 0xD1D1D1D1u)) fail("driver: the mapping made before the guest memory was overwritten by the reservation");
    MEMORY_BASIC_INFORMATION m; VirtualQuery(driver, &m, sizeof m);
    if (m.State != MEM_COMMIT) fail("driver: VirtualQuery says %x for the driver's pages, not MEM_COMMIT", m.State);
    u32 base = 0, bytes = 0; if (gpages_at(static_cast<u32>(kDriverAt), base, bytes) != 0) fail("driver: gpages_at counts the driver's pages as guest memory");
    std::vector<u32> blocks; for (int i = 0; i < 400; ++i) { const u32 b = gpages(0x400000); if (!b) { fail("driver: no room after %d blocks of 4 MB", i); break; } blocks.push_back(b); if (overlaps(b, 0x400000, kDriverAt, kDriverSize)) fail("driver: guest block %08X lies in the driver's mapping", b); }
    for (u32 b : blocks) gpages_free(b);
    gpages_free(first);
    std::printf("driver: %zu blocks of 4 MB, none in the driver's 16 MB at %08lX, its bytes kept\n", blocks.size(), static_cast<unsigned long>(kDriverAt));
}

void caseLateMapping() {
    std::vector<std::pair<u32, u32>> blocks;
    for (int i = 0; i < 16; ++i) { const u32 n = 0x100000u << (i % 4); const u32 b = gpages(n); if (!b) { fail("late: no block"); return; } sentinelFill(gp<uint8_t>(b), n, b); blocks.push_back({b, n}); }
    int outside = 0, none = 0;
    for (int i = 0; i < 8; ++i) {                                         // a driver that loads later asks for memory below 2 GB
        void* p = mmap(nullptr, 0x800000, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_32BIT, -1, 0);
        if (p == MAP_FAILED) { ++none; continue; }
        const uintptr_t a = reinterpret_cast<uintptr_t>(p);
        for (auto& [b, n] : blocks) if (overlaps(b, n, a, 0x800000)) fail("late: a MAP_32BIT mapping at %lx lies on guest block %08X", static_cast<unsigned long>(a), b);
        u32 base = 0, bytes = 0; if (a >= kLowest && a < kEnd && gpages_at(static_cast<u32>(a), base, bytes) != 0) fail("late: MAP_32BIT got %lx inside the guest's reservation", static_cast<unsigned long>(a));
        std::memset(p, 0x5A, 0x800000); munmap(p, 0x800000); ++outside;
    }
    for (auto& [b, n] : blocks) { if (!sentinelSame(gp<uint8_t>(b), n, b)) fail("late: guest block %08X lost its bytes", b); gpages_free(b); }
    if (!outside) fail("late: no MAP_32BIT mapping found room after the guest's reservation (a GPU driver would not start; driver hole missing?)");
    std::printf("late: %d driver mappings outside the guest's space, %d refused (no room below 2 GB), guest blocks kept\n", outside, none);
}

void caseHeap() {
    constexpr int kThreads = 32, kSteps = 20000;
    std::atomic<uint64_t> allocs{0}, bigOnes{0};
    std::mutex liveMx; std::set<std::pair<u32, u32>> live;               // (start, end) of every block alive now, to find overlaps across threads
    auto add = [&](u32 p, u32 n) { std::lock_guard l(liveMx); auto i = live.lower_bound({p, 0}); if (i != live.end() && i->first < p + n) fail("heap: block %08X+%u overlaps %08X", p, n, i->first);
                                   if (i != live.begin()) { auto j = std::prev(i); if (j->second > p) fail("heap: block %08X+%u overlaps %08X..%08X", p, n, j->first, j->second); } live.insert({p, p + (n ? n : 1)}); };
    auto drop = [&](u32 p, u32 n) { std::lock_guard l(liveMx); live.erase({p, p + (n ? n : 1)}); };
    std::vector<std::thread> ts;
    for (int t = 0; t < kThreads; ++t) ts.emplace_back([&, t] {
        uint64_t s = 0x9E3779B97F4A7C15ull * (t + 1); auto rnd = [&] { s ^= s << 13; s ^= s >> 7; s ^= s << 17; return static_cast<u32>(s); };
        struct B { u32 p, n; uint8_t v; }; std::vector<B> mine;
        for (int k = 0; k < kSteps; ++k) {
            const u32 r = rnd();
            if (mine.size() < 64 && (r & 3) != 0) {
                const u32 n = (r >> 8) % 64 == 0 ? 0x8000u + (r >> 16) % 0x8000u : 1u + (r >> 8) % 600u; const bool zero = r & 0x10;
                const u32 p = gmalloc(n, zero); if (!p) { fail("heap: gmalloc(%u) gave 0", n); return; }
                ++allocs; if (n >= 0x8000) ++bigOnes;
                if ((p & 15) || p < kLowest || p + n > kEnd) fail("heap: block %08X+%u not aligned or outside 0x10000000..0xE0000000", p, n);
                if (zero) for (u32 i = 0; i < n; ++i) if (gp<uint8_t>(p)[i]) { fail("heap: gmalloc(%u, zero) at %08X not zero at +%u", n, p, i); break; }
                if (gsize(p) != n) fail("heap: gsize %u, asked %u", gsize(p), n);
                const uint8_t v = static_cast<uint8_t>(r >> 24); std::memset(gp(p), v, n); add(p, n); mine.push_back({p, n, v});
            } else if (!mine.empty()) {
                const size_t i = (r >> 4) % mine.size(); B b = mine[i];
                for (u32 j = 0; j < b.n; ++j) if (gp<uint8_t>(b.p)[j] != b.v) { fail("heap: block %08X+%u changed at +%u", b.p, b.n, j); break; }
                drop(b.p, b.n);
                if ((r & 0x300) == 0x300) {                               // grow or shrink instead of free
                    const u32 n = 1u + (r >> 12) % 3000u; const u32 q = grealloc(b.p, n, false); if (!q) { fail("heap: grealloc gave 0"); return; }
                    for (u32 j = 0; j < (n < b.n ? n : b.n); ++j) if (gp<uint8_t>(q)[j] != b.v) { fail("heap: grealloc %08X -> %08X lost byte %u", b.p, q, j); break; }
                    std::memset(gp(q), b.v, n); add(q, n); mine[i] = {q, n, b.v};
                } else { gfree(b.p); mine[i] = mine.back(); mine.pop_back(); }
            }
        }
        for (B& b : mine) { drop(b.p, b.n); gfree(b.p); }
    });
    for (auto& t : ts) t.join();
    std::printf("heap: %d threads, %llu blocks (%llu of 32 KB and more), all aligned, inside the guest's space, none overlapping, contents kept\n",
                kThreads, static_cast<unsigned long long>(allocs.load()), static_cast<unsigned long long>(bigOnes.load()));
}

void casePages() {
    const u32 n = 0x200000, p = gpages(n); if (!p) { fail("pages: no block"); return; }
    std::memset(gp(p), 0xAB, n);
    u32 base = 0, bytes = 0;
    if (gpages_at(p + 0x1000, base, bytes) != 2 || base != p) fail("pages: gpages_at inside a block: base %08X, not %08X", base, p);
    if (!gpages_free(p)) fail("pages: gpages_free refused its own block");
    MEMORY_BASIC_INFORMATION m; VirtualQuery(gp(p), &m, sizeof m);
    if (m.State != MEM_RESERVE) fail("pages: after gpages_free the pages are %x, not MEM_RESERVE", m.State);
    if (gpages_at(p, base, bytes) != 1) fail("pages: gpages_at does not see the freed block as free");
    if (!VirtualAlloc(gp(p), n, MEM_COMMIT, PAGE_READWRITE)) fail("pages: commit again failed");
    else { for (u32 i = 0; i < n; i += 4096) if (gp<uint8_t>(p)[i]) { fail("pages: a page given back and committed again is not zero (+%u)", i); break; } VirtualFree(gp(p), n, MEM_DECOMMIT); }
    if (gpages_free(p + 0x10000)) fail("pages: gpages_free took an address that starts no block");
    std::printf("pages: freed pages are reserved again, read zeros when committed, gpages_at agrees\n");
}

void caseLow() {
    u32 below = 0, above = 0; std::vector<u32> blocks;
    for (int i = 0; i < 400; ++i) { const u32 b = gpages(0x100000); if (!b) { fail("low: no room after %d MB", i); break; } blocks.push_back(b); (b >= 0x80000000u ? above : below) += 1; }
    if (below > 300 || above < 100) fail("low: G64_LOW_MB=300 gave %u MB below 2 GB and %u MB above (want <= 300 and >= 100)", below, above);
    for (u32 b : blocks) gpages_free(b);
    std::printf("low: %u MB below 2 GB, %u MB above\n", below, above);
}
}

int main(int argc, char** argv) {
    std::setvbuf(stdout, nullptr, _IOLBF, 0);
    bool expectFail = false, low = false;
    for (int i = 1; i < argc; ++i) { if (!std::strcmp(argv[i], "--expect-fail")) expectFail = true; else if (!std::strcmp(argv[i], "low")) low = true; }
    if (low) { setenv("G64_LOW_MB", "300", 1); caseLow(); }
    else { caseDriverBefore(); caseLateMapping(); caseHeap(); casePages(); }
    gpages_report();
    const bool failed = !failures.empty();
    if (expectFail) { std::printf(failed ? "RT PLANT CAUGHT (%zu failures)\n" : "RT PLANT MISSED\n", failures.size()); return failed ? 0 : 1; }
    if (failed) { std::printf("RT FAIL: %zu failures\n", failures.size()); return 1; }
    std::printf("RT PASS%s\n", low ? " (low)" : "");
    return 0;
}
