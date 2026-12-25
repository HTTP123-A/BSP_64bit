// world_lists.h - rows of strings for a test: the game's arrays and tables, vector, list and set of its library
#pragma once
#include "world_text.h"
namespace twin {
inline int compare(u32 a, u32 b) { for (;; ++a, ++b) { int x = m8(a), y = m8(b); if (x >= 'A' && x <= 'Z') x += 32; if (y >= 'A' && y <= 'Z') y += 32; if (x != y || !x) return x < y ? -1 : x > y; } }
inline void lists() {
    memory(); for (u32 va : {0x426060u, 0x426520u, 0x427110u, 0x4CDC20u, 0x543E50u, 0xB80C70u, 0xBF0BD0u, 0x4D05E0u, 0x4D48A0u, 0x4C3020u, 0x4D26A0u, 0x4CE6F0u, 0x4CE780u, 0x76E990u, 0x7745A0u, 0x7740B0u, 0x770FA0u, 0x4D0990u, 0x443D00u,
                        0x498FF0u, 0x4954F0u, 0x48F400u, 0x48DA50u, 0x432050u, 0x432360u, 0x505AD0u, 0x44D0C0u, 0x432090u, 0x42BF40u, 0x4C2140u, 0x44BCB0u, 0x773740u}) if (x32::find(va)) through(va);
    callee(0xBF7FBF, {"stricmp", "x x i i", 2, Gives::Eax, [](Cpu& c, Answer& r) { r.eax = static_cast<u32>(compare(argument(c, 0), argument(c, 1))); }, Pops::None, false});
    callee(0xBF6713, {"invalidParameter", "x x", 0, Gives::Nothing});
}
inline const char* someName() { return oneOf<const char*>({"", "a", "A", "hood", "Hood", "Kongo", "kongou", "Akagi", "hull", "Bismarck, second line of the page"}); }
inline u32 stringArray(u32 at, u32 count, u32 room) { m32(at) = room ? newBlock(8 * room) : 0; m32(at + 4) = count; m32(at + 8) = room; for (u32 i = 0; i < count; ++i) putString(m32(at) + 8 * i, someName()); return at; }
inline u32 stringArray(u32 at) { const u32 n = number(5); return stringArray(at, n, n + number(3)); }
inline u32 stringTable(u32 at, u32 count, u32 room) { m32(at) = room ? newBlock(12 * room) : 0; m32(at + 4) = count; m32(at + 8) = room; for (u32 i = 0; i < count; ++i) stringArray(m32(at) + 12 * i); return at; }
inline u32 stringVector(u32 at, u32 count, u32 room) { const u32 b = room ? newBlock(8 * room) : 0; m32(at) = 0x7E57; m32(at + 4) = b; m32(at + 8) = b + 8 * count; m32(at + 12) = b + 8 * room; for (u32 i = 0; i < count; ++i) putString(b + 8 * i, someName()); return at; }
inline u32 stringList(u32 at, u32 count, u32 more = 0) {                  // {allocator, head, count}; node = {next, previous, value and more words}
    const u32 head = newBlock(16 + 4 * more); m32(at) = 0x7E57; m32(at + 4) = head; m32(at + 8) = count; u32 last = head;
    for (u32 i = 0; i < count; ++i) { const u32 node = newBlock(16 + 4 * more); putString(node + 8, someName()); for (u32 k = 0; k < more; ++k) m32(node + 16 + 4 * k) = number(3); m32(last) = node; m32(node + 4) = last; last = node; }
    m32(last) = head; m32(head + 4) = last; return at;
}
}  // namespace twin
