// guest_text.h - texts that the game's Lua reads. The Lua API runs as the exe's (or lua64's) 32-bit functions: a const char* goes over as 4 bytes
// (guestfn.h), so it must lie below 4 GB. Our stack and the image do (shared/game.h), but std::string / new of the 64-bit program do not: such a
// text, cut to 32 bits, was the read at 3C331370 in lua_pushstring (B10.38 TRN9, missile_flight drain: MSL log lines of missile_host.h).
// withGuestText copies a text above 4 GB onto the guest stack for the one call, as lua64.cpp write_exe does with a dump block.
// No game headers here so the offline test runs the exact same code (with a stack of its own below 4 GB).
#pragma once
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <type_traits>

namespace weapons::missile {
constexpr size_t kMostGuestText = 16 * 1024;                                // bytes of a copied text (log lines are far shorter); longer ones are cut
inline bool guestCanRead(const void* text) { return (reinterpret_cast<uintptr_t>(text) >> 32) == 0; }

// Stack: uint32_t& top() = the guest esp; char* at(uint32_t) = the host pointer of a guest address. use(const char*) is the Lua call.
template <class Stack, class Use> decltype(auto) withGuestText(Stack& stack, const char* text, Use&& use) {
    if (!text || guestCanRead(text)) return use(text);
    const uint32_t saved = stack.top();
    size_t n = std::strlen(text);
    if (n >= kMostGuestText) n = kMostGuestText - 1;
    stack.top() = (saved - static_cast<uint32_t>(n + 1)) & ~15u;          // below what the guest uses; the call itself pushes below the copy
    char* const low = stack.at(stack.top());
    std::memcpy(low, text, n);
    low[n] = 0;
    struct Restore { Stack& s; uint32_t to; ~Restore() { s.top() = to; } } restore{stack, saved};
    return use(static_cast<const char*>(low));
}
}  // namespace weapons::missile
