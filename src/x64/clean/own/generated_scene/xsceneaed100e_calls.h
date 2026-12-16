// xsceneaed100e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsceneaed100e_types.h"

namespace game::xsceneaed100e {
constexpr u32 kTable_LogicalTextureBase = 0xCEB130;   // table of functions
constexpr u32 kTable_TerrainBlock = 0xD5D6EC;   // table of functions
constexpr u32 kTable_TerrainBlock_ = 0xD5D6B0;   // table of functions
constexpr u32 kTable_TerrainFloatBlock = 0xD5D724;   // table of functions
namespace exe {
inline s32 TerrainGridU8_ResizeFill(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00AED210, 0xAED210, self, {a1, a2, a3}); }
inline s32 TerrainGridF32_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_00AED2D0, 0xAED2D0, self, {a1, a2}); }
inline TerrainBlock* TerrainBlock_ConstructBase(Word self, Word a1, Word a2) { return callVia<TerrainBlock*>(k3_00AED9A0, 0xAED9A0, self, {a1, a2}); }
inline s32 RefCounted_DestroyBase(Word self) { return callVia<s32>(k3_00BD30F0, 0xBD30F0, self); }
inline u8* operator_new(Word a1) { return call<u8*>(0xBF55BE, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
}
}
