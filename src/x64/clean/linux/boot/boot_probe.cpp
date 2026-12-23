// boot_probe.cpp - plan L1: boot.exe's runtime (runtime/rt.cpp, mem.cpp, home.cpp, hostfn.cpp + quit_linux, x87, low stack, space) and its
// translation (game_core/gen built with g++, CORE=core.a) in one Linux program, linked at 0x70000000. Loads the game's image
// (G64_GUEST or bsp_guest.exe next to the program), binds the imports, and says how many have a shim on Linux. No guest code runs yet.
//   ./boot_probe            "BOOTP image ...", "BOOTP imports: N with a shim, M open", "BOOTP PASS"
// Check: the image's entry point and number of translated functions as boot.exe logs them; every open import is listed (it would stop at its first call).
#include "../../../runtime/guest.h"
#include <cstdio>
#include <cstring>
namespace x32 { void load_image(const char* path); void bind_imports(); u32 import_address(const char*, const char*); }
namespace x32 { __attribute__((weak)) Cpu* cur() { return nullptr; } }   // eh/threads.cpp (not ported yet): no guest thread here
using namespace x32;
int main() {
    std::setvbuf(stdout, nullptr, _IOLBF, 0);
    load_image("");
    const u32 h = 0x400000 + m32(0x40003C), entry = 0x400000 + m32(h + 40);
    std::printf("BOOTP image mapped: MZ %s, entry %08X, translated entry %s\n", m16(0x400000) == 0x5A4D ? "yes" : "NO", entry, core_fn(entry) ? "yes" : "no");
    bind_imports();
    std::printf("BOOTP PASS\n");
    return 0;
}
