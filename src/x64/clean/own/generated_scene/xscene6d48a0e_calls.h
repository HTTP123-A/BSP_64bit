// xscene6d48a0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene6d48a0e_types.h"

namespace game::xscene6d48a0e {
constexpr u32 kTable_MarkerManager = game::exe::var::rdata::rdata_CF8FF8;   // table of functions
constexpr u32 kTable_length_error_std = game::exe::var::rdata::rdata_D69260;   // table of functions
constexpr u32 kText_vector_T_too_long = game::exe::var::text::vector_T_too_long;   // "vector<T> too long"
namespace exe {
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, game::exe::fn::other::BSP_NativeLegacyLogicError_Construct, self, {a1}); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return callVia<s32>(k3_004134F0, game::exe::fn::other::BSP_Matrix_Copy4x4X87, self, {a1}); }
inline s32 SceneNode_InvalidateSubtreePose(Word self) { return callVia<s32>(k3_0042ED50, game::exe::fn::entity::forgetWorld, self); }
inline s32 Matrix_SetRotationFromEuler(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00467050, game::exe::fn::matrix::setRotationFromEuler, self, {a1, a2, a3}); }
inline s32 UnitList_PushBack(Word self, Word a1) { return callVia<s32>(k3_00484540, game::exe::fn::list::append, self, {a1}); }
inline s32 RefCountedPointerArray_Resize(Word self, Word a1) { return callVia<s32>(k3_005471B0, game::exe::fn::mountArray::resize, self, {a1}); }
inline s32 function_6D3A50(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_006D3A50, game::exe::fn::other::fn_6D3A50, self, {a1, a2, a3, a4, a5}); }
inline s32 function_6D4E40(Word self, Word a1) { return callVia<s32>(k3_006D4E40, game::exe::fn::other::fn_6D4E40, self, {a1}); }
inline Object_17* function_6D8590() { return callVia<Object_17*>(k3_006D8590, game::exe::fn::other::fn_6D8590, 0); }
inline Object_18* function_6D85E0() { return callVia<Object_18*>(k3_006D85E0, game::exe::fn::other::fn_6D85E0, 0); }
inline Object_19* function_6D8660() { return callVia<Object_19*>(k3_006D8660, game::exe::fn::other::fn_6D8660, 0); }
inline s32 DamageableClass_BindModelPoints(Word self) { return callVia<s32>(k3_00879AD0, game::exe::fn::models::BSP_DamageableClass_BindModelPoints_00879ad0, self); }
inline s32 GameEntity_RegisterInParentEntityList(Word self) { return callVia<s32>(k3_00928560, game::exe::fn::entity::enterWorld, self); }
inline s32 GameEntity_PlaceInWorld(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00928860, game::exe::fn::other::BSP_GameEntity_PlaceInWorld_00928860, self, {a1, a2, a3}); }
}
}
