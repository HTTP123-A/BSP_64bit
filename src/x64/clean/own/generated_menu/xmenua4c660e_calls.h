// xmenua4c660e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenua4c660e_types.h"

namespace game::xmenua4c660e {
constexpr u32 kTable_MovieDecoder = game::exe::var::rdata::rdata_D24D98;   // table of functions
constexpr u32 kTable_MovieFileBase = game::exe::var::rdata::rdata_D24DF0;   // table of functions
namespace exe {
inline Object_5* MovieDecoder_GetFieldMinus8(Word self, Word a1) { return callVia<Object_5*>(k3_00A4C750, game::exe::fn::other::BSP_MovieDecoder_GetFieldMinus8, self, {a1}); }
inline bool MovieDecoder_ReturnFalse() { return callVia<bool>(k3_00A4C760, game::exe::fn::other::BSP_MovieDecoder_ReturnFalse, 0); }
inline s32 MovieDecoder_ScalarDelete(Word self, Word a1) { return callVia<s32>(k3_00A4C880, game::exe::fn::other::BSP_MovieDecoder_ScalarDelete, self, {a1}); }
inline MovieFileBase* MovieFileBase_Construct(Word self, Word a1) { return callVia<MovieFileBase*>(k3_00A4C8B0, game::exe::fn::other::BSP_MovieFileBase_Construct, self, {a1}); }
inline s32 MovieFileBase_Destruct(Word self) { return callVia<s32>(k3_00A4C920, game::exe::fn::other::BSP_MovieFileBase_Destruct, self); }
inline s32 MovieDecoder_ApplyVolume(Word self, Word a1) { return callVia<s32>(k3_00A4C980, game::exe::fn::other::BSP_MovieDecoder_ApplyVolume, self, {a1}); }
inline s32 MovieDecoder_ConstructState(Word self) { return callVia<s32>(k3_00A4CEE0, game::exe::fn::other::BSP_MovieDecoder_ConstructState, self); }
inline s32 MovieTextureBase_Construct(Word self, Word a1) { return callVia<s32>(k3_00A4D040, game::exe::fn::render::BSP_MovieTextureBase_Construct, self, {a1}); }
inline s32 MovieDecoder_SetFieldMinus8(Word self, Word a1) { return callVia<s32>(k3_00A4D090, game::exe::fn::other::BSP_MovieDecoder_SetFieldMinus8, self, {a1}); }
inline s32 MovieTextureBase_Destruct(Word self) { return callVia<s32>(k3_00A4D0F0, game::exe::fn::render::BSP_MovieTextureBase_Destruct, self); }
inline s32 MovieDecoder_DecodeFrame(Word self) { return callVia<s32>(k3_00A4D1B0, game::exe::fn::app::BSP_MovieDecoder_DecodeFrame, self); }
}
}
