// xphysics40d810e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xphysics40d810e_types.h"

namespace game::xphysics40d810e {
constexpr u32 kFunction_ConvexHullArrays2_Construct = game::exe::fn::ships::BSP_ConvexHullArrays2_Construct;
constexpr u32 kFunction_ConvexHullArrays2_Destruct = game::exe::fn::ships::BSP_ConvexHullArrays2_Destruct;
constexpr u32 kFunction_ConvexHullArrays_Construct = game::exe::fn::ships::BSP_ConvexHullArrays_Construct;
constexpr u32 kFunction_ConvexHullArrays_Destruct = game::exe::fn::ships::BSP_ConvexHullArrays_Destruct;
constexpr u32 kTable_ConvexObject = game::exe::vtable::Solid;   // table of functions
constexpr u32 kTable_bad_alloc_std = game::exe::var::rdata::rdata_D6923C;   // table of functions
namespace exe {
inline s32 ResourceItem_DestroyReferenceBase(Word self) { return callVia<s32>(k3_00B86890, game::exe::fn::physics::endResource, self); }
inline s32 ResourceItem_ConstructReferenceBase(Word self) { return callVia<s32>(k3_00B868B0, game::exe::fn::physics::startResource, self); }
inline StructuredNodeHandle* StructuredNodeHandle_ReadFloat(Word self, Word a1) { return callVia<StructuredNodeHandle*>(k3_00BE9A60, game::exe::fn::physics::readFloat, self, {a1}); }
inline s32 StructuredNode_ReadU32ToOutParam(Word self, Word a1) { return callVia<s32>(k3_00BE9A80, game::exe::fn::physics::readNumber, self, {a1}); }
inline s32* operator_new(Word a1) { return call<s32*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 exception(Word self, Word a1) { return call<s32>(game::exe::fn::other::exception_00bf63a6, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 function_BF7CD1(Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(game::exe::fn::other::fn_BF7CD1, 0, {a1, a2, a3, a4, a5}); }
inline s32 function_C32D50(Word self) { return call<s32>(game::exe::fn::other::fn_C32D50, self); }
inline s32 DYN_ConvexHull_Destroy(Word self) { return callVia<s32>(k3_00C37450, game::exe::fn::physics::endHull, self); }
inline s32 ConvexObject_ReadU16Array(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_006F9AC0, game::exe::fn::other::BSP_ConvexObject_ReadU16Array, self, edx_, {a1}); }
}
}
