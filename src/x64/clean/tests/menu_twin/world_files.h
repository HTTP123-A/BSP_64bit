// world_files.h - what the file groups share: streams with a made-up table, counting, locks.
//   counting();             InterlockedIncrement / Decrement of Windows
//   u32 s = stream();       {table, users}; its functions 0 (delete), 7 (seek), 9 (read), 10 (write), 12 (size) are written down. A read gives the bytes of content(s), at most as many as are left
//   word(), words(at, bytes)  chance words that never look like an address of a stack
//   locks();                Enter / LeaveCriticalSection; the lock is compared at the call
#pragma once
#include "world.h"
namespace twin {
// chance words that go out to a callee as plain words: one that looks like an address of a stack is drawn again, the test takes it for a pointer of one side.
// Far from our own stack (8 MB on both sides of a local) and not in the arena, behind which the stack of the exe's side lies
inline bool looksLikeStack(u32 w) { const char local = 0; return static_cast<u32>(w - static_cast<u32>(reinterpret_cast<uintptr_t>(&local)) + 0x800000u) < 0x1000000u || w >> 24 == 0x30; }
inline u32 word() { u32 w; do w = (number(65536) << 16) | number(65536); while (looksLikeStack(w)); return w; }
inline void words(u32 address, u32 bytes) { for (u32 at = address; at < address + bytes; at += 4) m32(at) = word(); }
inline void counting() {
    m32(0xCE221C) = madeUp({"InterlockedIncrement", "x x i", 1, Gives::Eax, [](Cpu& c, Answer& r) { r.eax = ++m32(argument(c, 0)); }});
    m32(0xCE2220) = madeUp({"InterlockedDecrement", "x x i", 1, Gives::Eax, [](Cpu& c, Answer& r) { r.eax = --m32(argument(c, 0)); }});
}
inline void locks() {
    m32(0xCE2218) = madeUp({"EnterCriticalSection", "x x p28", 1, Gives::Nothing}); m32(0xCE2210) = madeUp({"LeaveCriticalSection", "x x p28", 1, Gives::Nothing});
}
constexpr u32 kStreamSlots = 24, kStreamBytes = 0x40, kStreamPlace = 0x20, kStreamLeft = 0x24;                               // behind the two words of the game: place in the content, bytes left
inline void readsFrom(Cpu& c, Answer& r) {
    const u32 left = m32(c.ecx + kStreamLeft), n = std::min(argument(c, 1), left), done = argument(c, 2); std::memcpy(&m8(argument(c, 0)), &m8(m32(c.ecx + kStreamPlace)), n);
    m32(c.ecx + kStreamPlace) += n; m32(c.ecx + kStreamLeft) -= n; if (done) m32(done) = n; r.eax = n;
}
inline u32 stream(u32 bytes = 64) {                                        // bytes = how many can be read; they are chance ones
    static const auto slot = [](u32 t, u32 i, Callee f) { m32(t + 4 * i) = madeUp(std::move(f)); };
    const u32 t = arena(4 * kStreamSlots), s = arena(kStreamBytes), content = arena(bytes); fill(content, bytes); for (u32 i = 0; i < kStreamSlots; ++i) m32(t + 4 * i) = 0x00DEAD00 + i;
    m32(s) = t; m32(s + 4) = 1 + number(3); m32(s + kStreamPlace) = content; m32(s + kStreamLeft) = bytes;
    slot(t, 0, {"stream.delete", "i x", 0, Gives::Eax});
    slot(t, 7, {"stream.seek", "i x i i i", 3, Gives::Eax});
    slot(t, 9, {"stream.read", "i x x i x", 3, Gives::Eax, readsFrom});    // where to and where the count goes: seen in what comes out
    slot(t, 10, {"stream.write", "i x p4 i x", 3, Gives::Eax, [](Cpu& c, Answer&) { if (const u32 done = argument(c, 2)) m32(done) = argument(c, 1); }});
    slot(t, 12, {"stream.size", "i x", 0, Gives::EdxEax});
    return s;
}
}  // namespace twin
