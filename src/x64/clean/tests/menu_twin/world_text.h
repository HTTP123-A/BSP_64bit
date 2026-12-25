// world_text.h - what the text groups add to world.h: wide strings, the string of the C++ library
#pragma once
#include "world.h"
namespace twin {
inline u32 putWide(u32 at, const char* text, u32 stray = 0) {             // stray: that many chance characters behind a 0 in the middle, all inside the length
    const u32 n = static_cast<u32>(std::strlen(text)), length = n + stray;
    m32(at) = length; if (!length) { m32(at + 4) = 0; return at; }
    const u32 block = newBlock(2 * length + 2); for (u32 i = 0; i < n; ++i) m16(block + 2 * i) = static_cast<x32::u8>(text[i]);
    m16(block + 2 * length) = 0; if (stray) m16(block + 2 * n) = 0;
    m32(at + 4) = block; return at;
}
inline u32 newWide(const char* text, u32 stray = 0) { return putWide(arena(8), text, stray); }
inline u32 wideLiteral(const char* text) { const u32 n = static_cast<u32>(std::strlen(text)) + 1, at = arena(2 * n); for (u32 i = 0; i < n; ++i) m16(at + 2 * i) = static_cast<x32::u8>(text[i]); return at; }
inline u32 strayLength() { return chance(0.15f) ? 1 + number(4) : 0; }
}  // namespace twin
