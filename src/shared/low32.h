// low32.h - a host address handed to the 32-bit game as one word. Only for memory below 4 GB: the game's own memory and our stacks
// (lowstack keeps every host stack there). Host heap and globals may lie higher: give those to the game through game memory or a
// handle instead. Built with -DBSP_CHECK_ADDRESSES, an address above 4 GB stops the program at once.
#pragma once
#include <cstdint>
#include <cstdio>
#include <cstdlib>

namespace x32 {
inline std::uint32_t low32(const void* p) {
    const std::uintptr_t at = reinterpret_cast<std::uintptr_t>(p);
#if defined(BSP_CHECK_ADDRESSES)
    if (at >> 32) { std::fprintf(stderr, "low32: %p lies above 4 GB; the game would get a cut pointer\n", p); std::fflush(stderr); std::abort(); }
#endif
    return static_cast<std::uint32_t>(at);
}
}  // namespace x32
