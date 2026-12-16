// xsceneaed100e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsceneaed100e_types.h"

namespace game::xsceneaed100e {
constexpr u32 kTable_LogicalTextureBase = game::exe::vtable::EffectsCounted;   // table of functions
constexpr u32 kTable_TerrainBlock = game::exe::var::rdata::rdata_D5D6EC;   // table of functions
constexpr u32 kTable_TerrainBlock_ = game::exe::var::rdata::rdata_D5D6B0;   // table of functions
constexpr u32 kTable_TerrainFloatBlock = game::exe::var::rdata::rdata_D5D724;   // table of functions
namespace exe {
inline s32 TerrainGridU8_ResizeFill(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00AED210, game::exe::fn::ocean::BSP_TerrainGridU8_ResizeFill, self, {a1, a2, a3}); }
inline s32 TerrainGridF32_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_00AED2D0, game::exe::fn::ocean::BSP_TerrainGridF32_Resize, self, {a1, a2}); }
inline TerrainBlock* TerrainBlock_ConstructBase(Word self, Word a1, Word a2) { return callVia<TerrainBlock*>(k3_00AED9A0, game::exe::fn::ocean::BSP_TerrainBlock_ConstructBase, self, {a1, a2}); }
inline s32 RefCounted_DestroyBase(Word self) { return callVia<s32>(k3_00BD30F0, game::exe::fn::counted::end, self); }
inline u8* operator_new(Word a1) { return call<u8*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
}
}
