#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h990340_types.h"

namespace game::h990340 {
namespace exe {
inline bool Filebuf_WriteLetter(u8 letter, Word file) { return callRegistersVia<bool>(k3_0098F580, game::exe::fn::menu::fn_98F580, letter, file); }
inline s32 LegacySboString_Append(Word self, Word count, Word letter) { return callVia<s32>(k3_0098F9A0, game::exe::fn::menu::fn_98F9A0, self, {count, letter}); }
inline s32 fwrite(Word from, Word size, Word count, Word file) { return call<s32>(game::exe::fn::mission::writeToFile, 0, {from, size, count, file}); }
inline s32 fputc(Word letter, Word file) { return call<s32>(game::exe::fn::other::fn_BFC87F, 0, {letter, file}); }
inline s32 LegacySboString_Destroy(Word self) { return callVia<s32>(k3_004072D0, game::exe::fn::other::BSP_LegacySboString_Destroy, self); }
}
}
