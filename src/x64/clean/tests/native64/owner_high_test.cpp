// owner_high_test.cpp - Step 2a S2: the memory of the 64-bit owners (own/shared/handles.h) is never below 4 GB.
//   1. ownerAllocate(n) >> 32 != 0 for sampled sizes from 1 B to 64 MB; a failing block is named by its address.
//   2. ownerHeapStart() gives the first block (at or above 4 GB) and logs "native64: owner heap at 0x<hex>" once.
//   3. (BSP_CHECK_ADDRESSES) a pointer cut to 32 bits and zero-extended back lands in memory that is not free and that faults
//      (the low image of every owner block is reserved with no access); no block had its low image taken.
//   4. (BSP_CHECK_ADDRESSES) addressOf(owner pointer) aborts with "lies above 4 GB" (run as a child of this program).
//   5. (Linux) 40000 living owners take a handful of mappings in the game's build (BSP_CHECK_ADDRESSES + BSP_LINUX_BOOT), and 3. holds for its shared regions, too.
// Exit code 77 and "no memory": the machine could not give the memory, nothing is said about the owners (owner_high.py runs it again later).
// Build (MSVC):  cl /nologo /EHsc /std:c++20 /O1 /DBSP_CHECK_ADDRESSES /I src/x64/clean /I src/x64 owner_high_test.cpp
// Build (g++):   g++ -std=c++20 -O1 -pthread -DBSP_CHECK_ADDRESSES -I src/x64/clean -I src/x64 owner_high_test.cpp
#if defined(_WIN32) && !defined(BSP_CHECK_ADDRESSES)
#define NOMINMAX
#include <windows.h>
#include <atomic>
#include <thread>
#include <barrier>
static std::atomic<bool> missingFloor{};
static void* observeRegion(HANDLE process, void* base, SIZE_T size, ULONG flags, ULONG protection,
                           MEM_EXTENDED_PARAMETER* params, ULONG count) {
    if (!count || !params || params->Type != MemExtendedParameterAddressRequirements ||
        !params->Pointer || reinterpret_cast<ULONG_PTR>(
            static_cast<MEM_ADDRESS_REQUIREMENTS*>(params->Pointer)->LowestStartingAddress) != (8ull << 30))
        missingFloor = true;
    return VirtualAlloc2(process, base, size, flags, protection, params, count);
}
#define VirtualAlloc2 observeRegion
#endif
#include "own/shared/handles.h"
#undef VirtualAlloc2
#if defined(BSP_CHECK_ADDRESSES)
#if !defined(_WIN32)
#include "linux/native/compat_gcc.h"
#endif
#include "own/hot.h"
#endif
#include <csetjmp>
#include <csignal>
#include <cstdlib>
#include <exception>
#include <new>
#include <thread>
#include <atomic>
#include <barrier>
#include <chrono>
#include <cstring>
#include <string>
#if !defined(_WIN32)
#include <unistd.h>
#endif

namespace {
constexpr int kNoMemory = 77;
int failures = 0;
// A bad_alloc may come from any thread, also from one of the workers: it ends here and not in an abort without a word.
[[noreturn]] void stopped() {
    const char* why = "an exception of another kind";
    int code = 3;
    try { if (auto thrown = std::current_exception()) std::rethrow_exception(thrown); else why = "terminate without an exception"; }
    catch (const std::bad_alloc&) { why = "no memory"; code = kNoMemory; }
    catch (...) {}
    std::printf("owner_high_test: stopped: %s\n", why);
    std::fflush(stdout);
    std::_Exit(code);
}
void fail(const char* what, const void* at, std::size_t bytes) {
    ++failures;
    std::printf("FAIL %s: owner block %p of %zu bytes\n", what, at, bytes);
}
std::string capturedLine;
void capture(const char* text, bool fatal) { if (!fatal && std::strstr(text, "native64: owner heap at")) capturedLine = text; }

#if defined(BSP_CHECK_ADDRESSES)
// 0 = the access faults, 1 = it works.
#if defined(_WIN32)
int touches(std::uintptr_t at) {
    __try { *reinterpret_cast<volatile char*>(at) = 1; return 1; }
    __except (EXCEPTION_EXECUTE_HANDLER) { return 0; }
}
#else
sigjmp_buf jump;
void onSegv(int) { siglongjmp(jump, 1); }
int touches(std::uintptr_t at) {
    struct sigaction act {}, old {}; act.sa_handler = onSegv; sigemptyset(&act.sa_mask); sigaction(SIGSEGV, &act, &old);
    int result = 1;
    if (sigsetjmp(jump, 1) == 0) *reinterpret_cast<volatile char*>(at) = 1; else result = 0;
    sigaction(SIGSEGV, &old, nullptr);
    return result;
}
#endif

// Model a competing writable mapping. Without a guard an unmapped address
// would still fault, hiding the regression. Never write into an unknown mapping.
void checkGuard(std::uintptr_t at, const char* name) {
    const auto page = at & ~(game::kOwnerGranule - 1);
    void* claimed = game::ownerMap(page, game::kOwnerGranule, true);
    if (touches(at)) fail(name, reinterpret_cast<void*>(at), 1);
    if (claimed) {
#if defined(_WIN32)
        VirtualFree(claimed, 0, MEM_RELEASE);
#else
        munmap(claimed, game::kOwnerGranule);
#endif
    }
}
void cutPointers() {
    checkGuard(game::kOwnerLimit, "4-8 GB guard writable");
    checkGuard(2 * game::kOwnerLimit - 1, "4-8 GB guard writable");
    void* block = game::ownerAllocate(64);
    const auto cut = static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(block));
    if (cut < game::kOwnerLow || cut >= game::kOwnerLow + game::kOwnerWindow) {
        fail("outside truncated pointer guard", block, 64);
        game::ownerRelease(block);
        return;
    }
    checkGuard(cut, "truncated pointer writable");
    checkGuard(game::kOwnerLimit + cut, "4-8 GB guard writable");
    game::ownerRelease(block);
}

int addressOfChild() {                                                         // must not return
    void* block = game::ownerAllocate(64);
    (void)hot::addressOf(block);
    return 0;
}
void addressOfAborts(const char* self) {
    const std::string command = std::string("\"") + self + "\" address-of 2>&1";
#if defined(_WIN32)
    FILE* pipe = _popen(command.c_str(), "r");
#else
    FILE* pipe = popen(command.c_str(), "r");
#endif
    if (!pipe) { ++failures; std::printf("FAIL cannot start the child of the addressOf test\n"); return; }
    std::string out; char buffer[256];
    while (std::fgets(buffer, sizeof buffer, pipe)) out += buffer;
#if defined(_WIN32)
    const int code = _pclose(pipe);
#else
    const int code = pclose(pipe);
#endif
    if (out.find("stopped: no memory") != std::string::npos) throw std::bad_alloc();
    if (code == 0 || code == -1 || out.find("lies above 4 GB") == std::string::npos) {
        ++failures; std::printf("FAIL addressOf(owner pointer) did not abort with \"lies above 4 GB\" (exit %d): %s\n", code, out.c_str());
    }
}
#endif
#if !defined(BSP_OWNER_PAGES)
// the region of a large block is given back
bool gone(void* p) {
#if defined(_WIN32)
    MEMORY_BASIC_INFORMATION info{};
    return VirtualQuery(p, &info, sizeof info) && info.State == MEM_FREE;
#else
    unsigned char in = 0;
    return mincore(reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(p) & ~std::uintptr_t(4095)), 4096, &in) != 0;
#endif
}
// a vector that grows and goes, as every order of a ship makes them: the memory comes from the thread's cache, not from the system. The test
// flavour (a mapping per block, 64 KB apart) ends at Linux's vm.max_map_count, 65,530
void manyBlocks() {
    std::vector<void*> all;
    try { while (all.size() < 70000) { all.push_back(game::ownerAllocate(48)); *static_cast<std::size_t*>(all.back()) = all.size(); } }
    catch (const std::bad_alloc&) { fail("no memory at 70,000 small blocks", nullptr, all.size()); }
    for (std::size_t i = 0; i < all.size(); ++i) if (*static_cast<std::size_t*>(all[i]) != i + 1) return fail("a block was written by another", all[i], 48);
    for (auto p : all) game::ownerRelease(p);
}
bool high(void* p) {
    auto address = reinterpret_cast<std::uintptr_t>(p);
    return address >= (8ull << 30) && !(address & 15);
}
void exerciseArena() {
    auto p = game::ownerAllocate(64);
    game::ownerRelease(p);
    auto q = game::ownerAllocate(64);
    if (q != p || !high(q)) fail("reuse", q, 64);
    game::ownerRelease(q);
    auto big = game::ownerAllocate(65537);
    if (!high(big)) fail("large block", big, 65537);
    game::ownerRelease(big);
    if (!gone(big)) fail("large region retained", big, 65537);

    constexpr int n = 144;
    char* blocks[8][n]{};
    std::thread threads[8];
    std::barrier ready(8);
    std::atomic<bool> bad{};
    for (int t = 0; t < 8; ++t) threads[t] = std::thread([&, t] {
        std::set_terminate(stopped);                                           // MSVC keeps the handler per thread
        for (int i = 0; i < n; ++i) {
            auto b = static_cast<char*>(game::ownerAllocate(65536));
            blocks[t][i] = b;
            if (!high(b)) bad = true;
            b[0] = char(t);
            b[65535] = char(i);
        }
        ready.arrive_and_wait();
        int other = (t + 1) % 8;
        for (int i = 0; i < n; ++i) {
            auto b = blocks[other][i];
            if (b[0] != other || b[65535] != char(i)) bad = true;
            game::ownerRelease(b);
        }
    });
    for (auto& t : threads) t.join();
    if (bad) fail("concurrent growth", nullptr, 65536);
#if defined(_WIN32)
    if (missingFloor) fail("missing 8 GB requirement", nullptr, 0);
#endif
}
#endif
#if defined(__linux__)
// How many mappings 40000 living owners take (a process may have 65530) and how long 400000 owners take that come and go.
int mappings() { int n = 0; if (FILE* f = std::fopen("/proc/self/maps", "r")) { for (int c; (c = std::fgetc(f)) != EOF;) n += c == '\n'; std::fclose(f); } return n; }
void countMappings() {
    constexpr int kOwners = 40000, kTurns = 10; const int before = mappings(); std::vector<char*> owners; owners.reserve(kOwners);
    const auto bytes = [](int i) { return 24 + std::size_t(i) * 37 % 900; }; const auto start = std::chrono::steady_clock::now(); int more = 0;
    for (int turn = 0; turn < kTurns; ++turn) {
        for (int i = 0; i < kOwners; ++i) { owners.push_back(static_cast<char*>(game::ownerAllocate(bytes(i)))); std::memset(owners.back(), i & 0xFF, bytes(i)); }
        if (turn == 0) more = mappings() - before;
        for (int i = 0; i < kOwners; ++i) { if (owners[i][bytes(i) - 1] != char(i)) fail("a block was written by another", owners[i], bytes(i)); game::ownerRelease(owners[i]); }
        owners.clear();
    }
    const double ns = std::chrono::duration<double, std::nano>(std::chrono::steady_clock::now() - start).count() / (kOwners * kTurns);
    std::printf("mappings: %d for %d living owners; %.0f ns for one that comes, is written and goes\n", more, kOwners, ns);
#if defined(BSP_LINUX_BOOT)
    if (more > 100) { ++failures; std::printf("FAIL %d mappings for %d owners: the game ends at 65530\n", more, kOwners); }
#endif
}
#endif
}  // namespace

int main(int argc, char** argv) {
    std::setvbuf(stdout, nullptr, _IONBF, 0);                                  // a stop must not swallow what was found before it
    std::set_terminate(stopped);
    if (argc > 1 && !std::strcmp(argv[1], "no-memory")) std::thread([] { std::set_terminate(stopped); throw std::bad_alloc(); }).join();
#if defined(BSP_CHECK_ADDRESSES)
    if (argc > 1 && !std::strcmp(argv[1], "address-of")) return addressOfChild();
#endif
    (void)argc; (void)argv;
    game::ownerSink() = capture;
    const std::uintptr_t first = game::ownerHeapStart();
#if !defined(BSP_OWNER_PAGES)
    if (first < (8ull << 30)) fail("first below 8 GB", reinterpret_cast<void*>(first), 1);
    if (first >> 32) { exerciseArena(); manyBlocks(); }
#endif
    if (first >> 32 == 0) { ++failures; std::printf("FAIL the owner heap starts at 0x%llx, below 4 GB\n", static_cast<unsigned long long>(first)); }
    char want[80]; std::snprintf(want, sizeof want, "native64: owner heap at 0x%llx", static_cast<unsigned long long>(first));
    if (capturedLine != want) { ++failures; std::printf("FAIL the log line is \"%s\", not \"%s\"\n", capturedLine.c_str(), want); }
    capturedLine.clear(); game::ownerHeapStart();
    if (!capturedLine.empty()) { ++failures; std::printf("FAIL the log line came twice\n"); }

    constexpr std::size_t largest = std::size_t(64) << 20;
    for (std::size_t bytes = 1; ; ) {
        void* block = game::ownerAllocate(bytes);
#if !defined(BSP_OWNER_PAGES)
        if (!high(block)) fail("below 8 GB or unaligned", block, bytes);
#endif
        if (!(reinterpret_cast<std::uintptr_t>(block) >> 32)) fail("owner block below 4 GB", block, bytes);
        static_cast<volatile char*>(block)[0] = 1;
        static_cast<volatile char*>(block)[bytes - 1] = 2;
        game::ownerRelease(block);
        if (bytes == largest) break;
        bytes = bytes < 4096 ? bytes + 1 + bytes / 3 : bytes * 3 + 7;
        if (bytes > largest) bytes = largest;
    }
#if defined(__linux__)
    countMappings();
#endif
    game::OwnedVector<int> list; for (int i = 0; i < 1000; ++i) list.push_back(i);
    if (!(reinterpret_cast<std::uintptr_t>(list.data()) >> 32)) fail("OwnedVector storage below 4 GB", list.data(), 4000);

#if defined(BSP_CHECK_ADDRESSES)
    cutPointers();
    addressOfAborts(argv[0]);
#endif
    if (failures) std::printf("owner_high_test: %d FAILED\n", failures);
    else std::printf("owner_high_test: ok (owner heap at 0x%llx)\n", static_cast<unsigned long long>(first));
    return failures ? 1 : 0;
}
