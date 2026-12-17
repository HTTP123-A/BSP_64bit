// xships82b970e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships82b970e_types.h"

namespace game::xships82b970e {
constexpr u32 kTable_length_error_std = game::exe::var::rdata::rdata_D69260;   // table of functions
constexpr u32 kText_vector_T_too_long = game::exe::var::text::vector_T_too_long;   // "vector<T> too long"
namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, game::exe::fn::other::BSP_NativeLegacyLogicError_Construct, self, {a1}); }
inline s32 MSVC_Vector12_PushBack(Word self, Word a1) { return callVia<s32>(k3_004215D0, game::exe::fn::effect::appendMuzzle, self, {a1}); }
inline s32 GameResource_Type54List_InsertOne(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_0071B2C0, game::exe::fn::files::BSP_GameResource_Type54List_InsertOne, self, {a1, a2, a3, a4}); }
inline s32 Vec3Vector_Assign(Word self, Word a1) { return callVia<s32>(k3_0071F9F0, game::exe::fn::other::BSP_Vec3Vector_Assign, self, {a1}); }
inline s32 GameResource_Type44Token() { return callVia<s32>(k3_00721C90, game::exe::fn::files::BSP_GameResource_Type44Token, 0); }
inline s32 PartShape_CopyLocalBounds(Word self, Word a1, Word a2) { return callVia<s32>(k3_00723170, game::exe::fn::other::BSP_PartShape_CopyLocalBounds, self, {a1, a2}); }
inline float ShipClass_SampleHullProfileY(Word a1, Word a2, Word a3, Word a4, Word a5) { return callFloatVia(k3_0082A920, game::exe::fn::ships::BSP_ShipClass_SampleHullProfileY, 0, {a1, a2, a3, a4, a5}); }
inline u32 function_82B220(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<u32>(k3_0082B220, game::exe::fn::ships::fn_82B220, self, {a1, a2, a3, a4, a5}); }
inline u32 STL_Vector_InsertN(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<u32>(k3_0082BFF0, game::exe::fn::other::STL_Vector_InsertN_0082BFF0, self, {a1, a2, a3, a4}); }
inline s32 MSVC_VectorBuoyancyElement_PushBack(Word self, Word a1) { return callVia<s32>(k3_0082C960, game::exe::fn::ships::MSVC_VectorBuoyancyElement_PushBack, self, {a1}); }
}
}
