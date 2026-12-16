// xmenua4c660e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenua4c660e_types.h"

namespace game::xmenua4c660e {
constexpr u32 kTable_MovieDecoder = 0xD24D98;   // table of functions
constexpr u32 kTable_MovieFileBase = 0xD24DF0;   // table of functions
namespace exe {
inline Object_5* MovieDecoder_GetFieldMinus8(Word self, Word a1) { return callVia<Object_5*>(k3_00A4C750, 0xA4C750, self, {a1}); }
inline bool MovieDecoder_ReturnFalse() { return call<bool>(0xA4C760, 0); }
inline s32 MovieDecoder_ScalarDelete(Word self, Word a1) { return call<s32>(0xA4C880, self, {a1}); }
inline MovieFileBase* MovieFileBase_Construct(Word self, Word a1) { return callVia<MovieFileBase*>(k3_00A4C8B0, 0xA4C8B0, self, {a1}); }
inline s32 MovieFileBase_Destruct(Word self) { return callVia<s32>(k3_00A4C920, 0xA4C920, self); }
inline s32 MovieDecoder_ApplyVolume(Word self, Word a1) { return callVia<s32>(k3_00A4C980, 0xA4C980, self, {a1}); }
inline s32 MovieDecoder_ConstructState(Word self) { return callVia<s32>(k3_00A4CEE0, 0xA4CEE0, self); }
inline s32 MovieTextureBase_Construct(Word self, Word a1) { return callVia<s32>(k3_00A4D040, 0xA4D040, self, {a1}); }
inline s32 MovieDecoder_SetFieldMinus8(Word self, Word a1) { return callVia<s32>(k3_00A4D090, 0xA4D090, self, {a1}); }
inline s32 MovieTextureBase_Destruct(Word self) { return callVia<s32>(k3_00A4D0F0, 0xA4D0F0, self); }
inline s32 MovieDecoder_DecodeFrame(Word self) { return call<s32>(0xA4D1B0, self); }
}
}
