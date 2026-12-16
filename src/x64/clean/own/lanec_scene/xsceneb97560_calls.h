// xsceneb97560_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsceneb97560_types.h"

namespace game::xsceneb97560 {
constexpr u32 kTable_Coastline = 0xD640DC;   // table of functions
constexpr u32 kTable_GridIndexBuilder = 0xD6391C;   // table of functions
constexpr u32 kTable_WaterSprayObject = 0xD6409C;   // table of functions
constexpr u32 kText_A = 0xCE3818;   // "@$A"
inline s32& g_CE2220 = global<s32>(0xCE2220);
inline s32& g_1090490 = global<s32>(0x1090490);
namespace exe {
inline Object_10* Vector4f_Transform(Word self, Word a1, Word a2) { return call<Object_10*>(0xB62D10, self, {a1, a2}); }
inline s32 Node_UnlinkAndRelease(Word self) { return call<s32>(0xB6DFA0, self); }
inline s32 Node_SetParent(Word self, Word a1) { return call<s32>(0xB6E680, self, {a1}); }
inline s32 Vector14_Reserve(Word self, Word a1) { return call<s32>(0xB974B0, self, {a1}); }
inline s32 Vector0C_Resize(Word self, Word a1) { return callVia<s32>(k3_00B989F0, 0xB989F0, self, {a1}); }
inline s32 OceanCoverageRegion_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00B9ED40, 0xB9ED40, self, {a1}); }
inline s32 OceanCoverageRegionVector_Reserve(Word self, Word a1) { return call<s32>(0xB9EDA0, self, {a1}); }
inline s32 CoastSegmentVector_Reserve(Word self, Word a1) { return call<s32>(0xBAEFB0, self, {a1}); }
inline s32 CoastPtrVector_Resize(Word self, Word a1) { return call<s32>(0xBAF070, self, {a1}); }
inline s32 RefCounted_DestroyBase(Word self) { return callVia<s32>(k3_00BD30F0, 0xBD30F0, self); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 WordArray_Resize(Word self, Word a1) { return callVia<s32>(k3_00529980, 0x529980, self, {a1}); }
}
}
