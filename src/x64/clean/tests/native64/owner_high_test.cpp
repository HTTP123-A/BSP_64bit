// owner_high_test.cpp - Step 2a S2: the memory of the 64-bit owners (own/shared/handles.h) is never below 4 GB.
//   1. ownerAllocate(n) >> 32 != 0 for sampled sizes from 1 B to 64 MB; a failing block is named by its address.
//   2. ownerHeapStart() gives the first block (at or above 4 GB) and logs "native64: owner heap at 0x<hex>" once.
//   3. (BSP_CHECK_ADDRESSES) a pointer cut to 32 bits and zero-extended back lands in memory that is not free and that faults
//      (the low image of every owner block is reserved with no access); no block had its low image taken.
//   4. (BSP_CHECK_ADDRESSES) addressOf(owner pointer) aborts with "lies above 4 GB" (run as a child of this program).
// Build (MSVC):  cl /nologo /EHsc /std:c++20 /O1 /DBSP_CHECK_ADDRESSES /I src/x64/clean /I src/x64 owner_high_test.cpp
// Build (g++):   g++ -std=c++20 -O1 -pthread -DBSP_CHECK_ADDRESSES -I src/x64/clean -I src/x64 owner_high_test.cpp
// Without BSP_CHECK_ADDRESSES only 1 and 2 run. Exit 0 = pass; every failure prints one FAIL line.
#include "own/shared/handles.h"
#if defined(BSP_CHECK_ADDRESSES)
#if !defined(_WIN32)
#include "linux/native/compat_gcc.h"
#endif
#include "own/hot.h"
#endif
#include <csetjmp>
#include <csignal>
#include <cstring>
#include <string>
#if !defined(_WIN32)
#include <unistd.h>
#endif

namespace {
int failures = 0;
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
    if (code == 0 || code == -1 || out.find("lies above 4 GB") == std::string::npos) {
        ++failures; std::printf("FAIL addressOf(owner pointer) did not abort with \"lies above 4 GB\" (exit %d): %s\n", code, out.c_str());
    }
}
#endif
}  // namespace

int main(int argc, char** argv) {
#if defined(BSP_CHECK_ADDRESSES)
    if (argc > 1 && !std::strcmp(argv[1], "address-of")) return addressOfChild();
#endif
    (void)argc; (void)argv;
    game::ownerSink() = capture;
    const std::uintptr_t first = game::ownerHeapStart();
    if (first >> 32 == 0) { ++failures; std::printf("FAIL the owner heap starts at 0x%llx, below 4 GB\n", static_cast<unsigned long long>(first)); }
    char want[80]; std::snprintf(want, sizeof want, "native64: owner heap at 0x%llx", static_cast<unsigned long long>(first));
    if (capturedLine != want) { ++failures; std::printf("FAIL the log line is \"%s\", not \"%s\"\n", capturedLine.c_str(), want); }
    capturedLine.clear(); game::ownerHeapStart();
    if (!capturedLine.empty()) { ++failures; std::printf("FAIL the log line came twice\n"); }

    constexpr std::size_t largest = std::size_t(64) << 20;
    for (std::size_t bytes = 1; ; ) {
        void* block = game::ownerAllocate(bytes);
        if (!(reinterpret_cast<std::uintptr_t>(block) >> 32)) fail("owner block below 4 GB", block, bytes);
        static_cast<volatile char*>(block)[0] = 1;
        static_cast<volatile char*>(block)[bytes - 1] = 2;
        game::ownerRelease(block);
        if (bytes == largest) break;
        bytes = bytes < 4096 ? bytes + 1 + bytes / 3 : bytes * 3 + 7;
        if (bytes > largest) bytes = largest;
    }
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
