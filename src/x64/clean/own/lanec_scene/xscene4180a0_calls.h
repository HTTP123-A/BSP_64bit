// xscene4180a0_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene4180a0_types.h"

namespace game::xscene4180a0 {
constexpr u32 kText_Default = game::exe::var::text::Default;   // "Default"
constexpr u32 kText_TerrainGrid = game::exe::var::text::TerrainGrid;   // "TerrainGrid"
constexpr u32 kText_TerrainGridLayer = game::exe::var::text::TerrainGridLayer;   // "TerrainGridLayer"
namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 TerrainGridLayer_Serialize(Word self, Word a1) { return callVia<s32>(k3_0041EF90, game::exe::fn::ocean::BSP_TerrainGridLayer_Serialize, self, {a1}); }
inline s32 BitCursor_WriteBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428F50, game::exe::fn::other::BSP_BitCursor_WriteBits, self, {a1, a2}); }
inline s32 function_429340(Word self) { return callVia<s32>(k3_00429340, game::exe::fn::other::fn_429340, self); }
inline s32 function_429390(Word self) { return callVia<s32>(k3_00429390, game::exe::fn::network::fn_429390, self); }
inline s32 STL_Pod10Range_UninitializedCopy(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_004299D0, game::exe::fn::app::STL_Pod10Range_UninitializedCopy_004299D0, self, edx_, {a1, a2, a3, a4}); }
inline s32 STL_Pod10Range_Fill(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00429C80, game::exe::fn::other::STL_Pod10Range_Fill_00429C80, 0, {a1, a2, a3}); }
inline s32 function_429DB0(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00429DB0, game::exe::fn::other::fn_429DB0, 0, {a1, a2, a3}); }
inline s32 function_429EB0(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00429EB0, game::exe::fn::weapons::fn_429EB0, self, {a1, a2, a3}); }
inline s32 function_429FA0(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00429FA0, game::exe::fn::other::fn_429FA0, self, {a1, a2, a3}); }
inline s32 function_42A000() { return callVia<s32>(k3_0042A000, game::exe::fn::network::fn_42A000, 0); }
}
}
