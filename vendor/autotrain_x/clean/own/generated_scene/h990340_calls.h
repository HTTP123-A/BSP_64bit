#pragma once
#include "h990340_types.h"

namespace game::h990340 {
namespace exe {
inline bool Filebuf_WriteLetter(u8 letter, Word file) { return callRegisters<bool>(0x98F580, letter, file); }
inline s32 LegacySboString_Append(Word self, Word count, Word letter) { return call<s32>(0x98F9A0, self, {count, letter}); }
inline s32 fwrite(Word from, Word size, Word count, Word file) { return call<s32>(0xBFB08B, 0, {from, size, count, file}); }
inline s32 fputc(Word letter, Word file) { return call<s32>(0xBFC87F, 0, {letter, file}); }
inline s32 LegacySboString_Destroy(Word self) { return call<s32>(0x4072D0, self); }
}
}
