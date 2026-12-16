// xphysics40d810e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xphysics40d810e_types.h"

namespace game::xphysics40d810e {
constexpr u32 kFunction_ConvexHullArrays2_Construct = 0x6F9C80;
constexpr u32 kFunction_ConvexHullArrays2_Destruct = 0x6F9CA0;
constexpr u32 kFunction_ConvexHullArrays_Construct = 0x6F9C20;
constexpr u32 kFunction_ConvexHullArrays_Destruct = 0x6F9C40;
constexpr u32 kTable_ConvexObject = 0xCFB6A4;   // table of functions
constexpr u32 kTable_bad_alloc_std = 0xD6923C;   // table of functions
namespace exe {
inline s32 ResourceItem_DestroyReferenceBase(Word self) { return call<s32>(0xB86890, self); }
inline s32 ResourceItem_ConstructReferenceBase(Word self) { return call<s32>(0xB868B0, self); }
inline StructuredNodeHandle* StructuredNodeHandle_ReadFloat(Word self, Word a1) { return callVia<StructuredNodeHandle*>(k3_00BE9A60, 0xBE9A60, self, {a1}); }
inline s32 StructuredNode_ReadU32ToOutParam(Word self, Word a1) { return call<s32>(0xBE9A80, self, {a1}); }
inline s32* operator_new(Word a1) { return call<s32*>(0xBF55BE, 0, {a1}); }
inline s32 exception(Word self, Word a1) { return call<s32>(0xBF63A6, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 function_BF7CD1(Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0xBF7CD1, 0, {a1, a2, a3, a4, a5}); }
inline s32 function_C32D50(Word self) { return call<s32>(0xC32D50, self); }
inline s32 DYN_ConvexHull_Destroy(Word self) { return callVia<s32>(k3_00C37450, 0xC37450, self); }
inline s32 ConvexObject_ReadU16Array(Word self, Word edx_, Word a1) { return callRegisters<s32>(0x6F9AC0, self, edx_, {a1}); }
}
}
