// retired_range_test.cpp - Step 2a S4: the stop mode of own/shared/retired_watch.cpp (retiredStopNow), without the game.
//   retired_range_test clean   : a neighbour of the retired bytes on the same page is read and written, nothing stops (exit 0)
//   retired_range_test read    : oldTaker() reads a retired byte: the report names it, exit 86
//   retired_range_test write   : oldWriter() writes one: the report names it, exit 86
// Built and run by tools/checks/retired_ranges.py (MSVC with a pdb here, g++ -rdynamic where there is no cl). Exit 86 = the watch stopped the program.
#include "own/shared/retired_watch.h"
#include <cstdio>
#include <cstring>
#if defined(_WIN32)
#include <windows.h>
#define KEEP __declspec(noinline)
namespace ultra { void IniString(const char*, const char*, const char* value, char* out, unsigned size) { std::snprintf(out, size, "%s", value); } }   // no bsp_ultra.ini in the test
#else
#include <sys/mman.h>
#define KEEP __attribute__((noinline, used))
#endif

constexpr unsigned kBase = 0x2F000000;                                     // a page below 4 GB, as the exe's fixed data
KEEP unsigned oldTaker(volatile unsigned* word) { return *word; }          // code that was left on the old pool
KEEP void oldWriter(volatile unsigned* word) { *word = 7; }

int main(int argc, char** argv) {
    const char* mode = argc > 1 ? argv[1] : "clean";
#if defined(_WIN32)
    void* page = VirtualAlloc(reinterpret_cast<void*>(kBase), 0x2000, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
#else
    void* page = mmap(reinterpret_cast<void*>(kBase), 0x2000, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0);
    if (page == MAP_FAILED) page = nullptr;
#endif
    if (!page || reinterpret_cast<std::uintptr_t>(page) != kBase) { std::printf("no memory at the test's address\n"); return 3; }
    auto* words = static_cast<volatile unsigned*>(page);
    game::retire(kBase + 0x40, 0x38, "test::pool");                         // the object is 0x38 bytes at +40
    for (unsigned i = 0; i < 0x2000 / 4; ++i) words[i] = i;
    if (!game::retiredStopNow()) { std::printf("no watch on this platform\n"); return 3; }
    words[0] = 1; words[0x3F] = words[0x3F] + 1; words[0x4E] = words[0x4E] + 1;   // neighbours: before the object (+0, +FC), behind it (+138) - same page
    std::printf("neighbour ok\n"); std::fflush(stdout);
    if (!std::strcmp(mode, "read")) std::printf("%u\n", oldTaker(&words[0x11]));        // +44: inside
    if (!std::strcmp(mode, "write")) oldWriter(&words[0x1D]);                          // +74: its last dword
    std::printf("nothing stopped\n");
    return 0;
}
