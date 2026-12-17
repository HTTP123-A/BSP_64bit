// xeffects47c210e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xeffects47c210e_types.h"

namespace game::xeffects47c210e {
constexpr u32 kTable_bad_alloc_std = game::exe::var::rdata::rdata_D6923C;   // table of functions
constexpr u32 kTable_length_error_std = game::exe::var::rdata::rdata_D69260;   // table of functions
constexpr u32 kText_vector_T_too_long = game::exe::var::text::vector_T_too_long;   // "vector<T> too long"
inline Ref<Object_13>& g_E188A8 = global<Ref<Object_13>>(game::exe::var::theGame);
namespace exe {
inline float Camera_GetFovAspectProduct(Word self) { return callFloatVia(k3_00B6FC30, game::exe::fn::scene::cameraAngle, self); }
inline s32 exception(Word self, Word a1) { return call<s32>(game::exe::fn::other::exception, self, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, game::exe::fn::other::BSP_NativeLegacyLogicError_Construct, self, {a1}); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return callVia<s32>(k3_004134F0, game::exe::fn::other::BSP_Matrix_Copy4x4X87, self, {a1}); }
inline s32 Matrix_Multiply4x4(Word self, Word a1, Word a2) { return callVia<s32>(k3_00413920, game::exe::fn::ship::multiplied, self, {a1, a2}); }
inline PointEffect* EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<PointEffect*>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline float Vector3_LengthFloatThreshold(Word self) { return callFloatVia(k3_0042B2F0, game::exe::fn::math::length, self); }
inline s32 function_440490(Word self, Word a1) { return callVia<s32>(k3_00440490, game::exe::fn::shared::fn_440490, self, {a1}); }
inline s32 RefPtrSlot_Release(Word self) { return callVia<s32>(k3_00440A30, game::exe::fn::planes::releaseEffect, self); }
inline Matrix* Matrix_MultiplyInto(Word self, Word a1) { return callVia<Matrix*>(k3_0047C210, game::exe::fn::other::BSP_Matrix_MultiplyInto, self, {a1}); }
inline s32 Matrix_BuildFromEulerYXZ(Word self, Word edx_) { return callRegistersVia<s32>(k3_0047C2A0, game::exe::fn::other::BSP_Matrix_BuildFromEulerYXZ, self, edx_); }
inline Record54* Record54_Copy(Word self, Word a1) { return callVia<Record54*>(k3_0047D250, game::exe::fn::other::BSP_Record54_Copy, self, {a1}); }
inline s32 Record54_CopyAssign(Word self, Word a1) { return callVia<s32>(k3_0047F930, game::exe::fn::other::BSP_Record54_CopyAssign_0047F930, self, {a1}); }
inline s32 STL_Record54Range_Copy(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00483950, game::exe::fn::other::STL_Record54Range_Copy_00483950, 0, {a1, a2, a3}); }
inline s32 RetainedReference_Assign(Word self, Word a1) { return callVia<s32>(k3_004845D0, game::exe::fn::effect::keepEffect, self, {a1}); }
inline PointEffect* EffectReference_AdoptWithoutRetain(Word self, Word a1) { return callVia<PointEffect*>(k3_00484620, game::exe::fn::other::BSP_EffectReference_AdoptWithoutRetain, self, {a1}); }
inline Object_16* SoldierGlobals_GetSingleton(Word self) { return callVia<Object_16*>(k3_00485520, game::exe::fn::scene::soldierSettings, self); }
inline s32 function_486C30(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_00486C30, game::exe::fn::effects::fn_486C30, self, edx_, {a1, a2, a3, a4}); }
inline bool PointEffect_IsFinished(Word self) { return callVia<bool>(k3_00865FE0, game::exe::fn::other::BSP_PointEffect_IsFinished, self); }
inline s32 PointEffect_StopChildren(Word self) { return callVia<s32>(k3_00867B10, game::exe::fn::pointEffect::stopAllParts, self); }
inline s32 PointEffect_CreateWithParentMatrix(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4, Word a5) { return callRegistersVia<s32>(k3_008687C0, game::exe::fn::effect::startOnNode, self, edx_, {a1, a2, a3, a4, a5}); }
}
}
