// xsceneb97560_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsceneb97560_types.h"

namespace game::xsceneb97560 {
constexpr u32 kTable_Coastline = game::exe::var::rdata::rdata_D640DC;   // table of functions
constexpr u32 kTable_GridIndexBuilder = game::exe::var::rdata::rdata_D6391C;   // table of functions
constexpr u32 kTable_WaterSprayObject = game::exe::var::rdata::rdata_D6409C;   // table of functions
constexpr u32 kText_A = game::exe::vtable::NoTable;   // "@$A"
inline s32& g_CE2220 = global<s32>(game::exe::var::imports::interlockedDecrement);
inline s32& g_1090490 = global<s32>(game::exe::var::deleteSingleton::at4);
namespace exe {
inline Object_10* Vector4f_Transform(Word self, Word a1, Word a2) { return callVia<Object_10*>(k3_00B62D10, game::exe::fn::other::BSP_Vector4f_Transform, self, {a1, a2}); }
inline s32 Node_UnlinkAndRelease(Word self) { return callVia<s32>(k3_00B6DFA0, game::exe::fn::effects::endNode, self); }
inline s32 Node_SetParent(Word self, Word a1) { return callVia<s32>(k3_00B6E680, game::exe::fn::node::putBelow, self, {a1}); }
inline s32 Vector14_Reserve(Word self, Word a1) { return callVia<s32>(k3_00B974B0, game::exe::fn::other::BSP_Vector14_Reserve, self, {a1}); }
inline s32 Vector0C_Resize(Word self, Word a1) { return callVia<s32>(k3_00B989F0, game::exe::fn::vector0C::resize, self, {a1}); }
inline s32 OceanCoverageRegion_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00B9ED40, game::exe::fn::ocean::BSP_OceanCoverageRegion_CopyConstruct, self, {a1}); }
inline s32 OceanCoverageRegionVector_Reserve(Word self, Word a1) { return callVia<s32>(k3_00B9EDA0, game::exe::fn::ocean::BSP_OceanCoverageRegionVector_Reserve, self, {a1}); }
inline s32 CoastSegmentVector_Reserve(Word self, Word a1) { return callVia<s32>(k3_00BAEFB0, game::exe::fn::other::BSP_CoastSegmentVector_Reserve, self, {a1}); }
inline s32 CoastPtrVector_Resize(Word self, Word a1) { return callVia<s32>(k3_00BAF070, game::exe::fn::other::BSP_CoastPtrVector_Resize, self, {a1}); }
inline s32 RefCounted_DestroyBase(Word self) { return callVia<s32>(k3_00BD30F0, game::exe::fn::counted::end, self); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 WordArray_Resize(Word self, Word a1) { return callVia<s32>(k3_00529980, game::exe::fn::other::BSP_WordArray_Resize, self, {a1}); }
}
}
