// xshared952950_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xshared952950_types.h"

namespace game::xshared952950 {
constexpr u32 kImport_InterlockedDecrement = game::exe::var::imports::interlockedDecrement;   // import
constexpr u32 kTable_SessionMessageRoot = game::exe::vtable::Message;   // table of functions
inline s32& g_CE221C = global<s32>(game::exe::var::imports::interlockedIncrement);
namespace exe {
inline s32 free_BF65AC(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return callVia<s32>(k3_004134F0, game::exe::fn::other::BSP_Matrix_Copy4x4X87, self, {a1}); }
inline float Math_MinFloatByRef(Word self, Word edx_) { return callFloatRegistersVia(k3_00415510, game::exe::fn::other::BSP_Math_MinFloatByRef, self, edx_); }
inline s32 Math_ClampInPlace(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00415690, game::exe::fn::other::BSP_Math_ClampInPlace, self, edx_, {a1}); }
inline float Math_InterpolateClamped(Word a1, Word a2, Word a3, Word a4, Word a5) { return callFloatVia(k3_00419010, game::exe::fn::math::rampThroughTwo, 0, {a1, a2, a3, a4, a5}); }
inline Object_31* GameSettings_GetSingleton(Word self) { return callVia<Object_31*>(k3_00424C40, game::exe::fn::settings::get, self); }
inline s32 function_440D90(Word self, Word a1) { return callVia<s32>(k3_00440D90, game::exe::fn::other::fn_440D90, self, {a1}); }
inline s32 function_441E50(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00441E50, game::exe::fn::other::fn_441E50, self, {a1, a2, a3, a4, a5}); }
inline s32 RetainedReference_Assign(Word self, Word a1) { return callVia<s32>(k3_004845D0, game::exe::fn::effect::keepEffect, self, {a1}); }
inline s32 EffectReference_AdoptWithoutRetain(Word self, Word a1) { return callVia<s32>(k3_00484620, game::exe::fn::other::BSP_EffectReference_AdoptWithoutRetain, self, {a1}); }
inline s32 Math_WrapAngleInPlace_Provisional(Word self) { return callVia<s32>(k3_00605070, game::exe::fn::other::BSP_Math_WrapAngleInPlace_Provisional, self); }
inline float Weapon_HitProbabilityForRange(Word self, Word a1, Word a2) { return callFloatVia(k3_006EB060, game::exe::fn::weapons::BSP_Weapon_HitProbabilityForRange, self, {a1, a2}); }
inline s32 Gun_CountReadyBarrels(Word self, Word a1) { return callVia<s32>(k3_00727D70, game::exe::fn::weapons::BSP_Gun_CountReadyBarrels, self, {a1}); }
inline bool Gun_IsOperational(Word self) { return callVia<bool>(k3_00729F10, game::exe::fn::gun::isOperational, self); }
inline s32 PlaneUnitInstance_Destruct(Word self) { return callVia<s32>(k3_007D03A0, game::exe::fn::planes::BSP_PlaneUnitInstance_Destruct, self); }
inline bool Gun_CanBearAtRange(Word self, Word a1, Word a2, Word a3) { return callVia<bool>(k3_0085B7D0, game::exe::fn::weapons::BSP_Gun_CanBearAtRange, self, {a1, a2, a3}); }
inline s32 PointEffect_StopChildren(Word self) { return callVia<s32>(k3_00867B10, game::exe::fn::pointEffect::stopAllParts, self); }
inline s32 PointEffect_CreateWithParentMatrix(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4, Word a5) { return callRegistersVia<s32>(k3_008687C0, game::exe::fn::effect::startOnNode, self, edx_, {a1, a2, a3, a4, a5}); }
inline s32 GunCategoryList_Clear(Word self) { return callVia<s32>(k3_00955EB0, game::exe::fn::weapons::BSP_GunCategoryList_Clear, self); }
inline Object_17* ammo_record_assign(Word self, Word a1) { return callVia<Object_17*>(k3_0095CF80, game::exe::fn::weapons::ammo_record_assign_0095cf80, self, {a1}); }
}
}
