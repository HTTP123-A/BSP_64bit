#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h9ed6b0_types.h"

namespace game::h9ed6b0 {
inline float& g_E0E304 = global<float>(game::exe::var::data::data_E0E304);
inline Ref<Object_14>& g_E188A8 = global<Ref<Object_14>>(game::exe::var::theGame);
namespace exe {
inline float ShipAiPathPlan_RemainingLength(Word self, Word a1) { return callFloatVia(k3_009D9E50, game::exe::fn::ships::BSP_ShipAiPathPlan_RemainingLength, self, {a1}); }
inline Unit* LinkedList_ElementAt(Word self, Word a1) { return callVia<Unit*>(k3_009DBBC0, game::exe::fn::other::BSP_LinkedList_ElementAt, self, {a1}); }
inline s32 ShipAi_HeadingTargetFinalPass(Word self, Word a1) { return callVia<s32>(k3_009DE5B0, game::exe::fn::ships::BSP_ShipAi_HeadingTargetFinalPass, self, {a1}); }
inline s32 ShipAiPathPlan_NextPathPoint(Word self, Word a1) { return callVia<s32>(k3_009E3C00, game::exe::fn::shipAiPathPlan::nextPathPoint, self, {a1}); }
inline s32 ShipAi_RefreshPathPlan(Word self, Word a1) { return callVia<s32>(k3_009ED3E0, game::exe::fn::ships::BSP_ShipAi_RefreshPathPlan, self, {a1}); }
inline float Vector2f_LengthWithCutoff(Word self) { return callFloatVia(k3_00414C60, game::exe::fn::other::BSP_Vector2f_LengthWithCutoff, self); }
inline float Geometry_HeadingAngle(Word self) { return callFloatVia(k3_00414EB0, game::exe::fn::other::BSP_Geometry_HeadingAngle, self); }
inline float Math_MinFloatByRef(Word self, Word edx_) { return callFloatRegistersVia(k3_00415510, game::exe::fn::other::BSP_Math_MinFloatByRef, self, edx_); }
inline float Math_MaxFloatByRef(Word self, Word edx_) { return callFloatRegistersVia(k3_00415550, game::exe::fn::other::BSP_Math_MaxFloatByRef, self, edx_); }
inline float Math_ClampFloatByRef(Word self, Word edx_, Word a1) { return callFloatRegistersVia(k3_00415620, game::exe::fn::other::BSP_Math_ClampFloatByRef, self, edx_, {a1}); }
inline Object_13* Vector2f_Normalize(Word self, Word edx_) { return callRegistersVia<Object_13*>(k3_004192E0, game::exe::fn::other::BSP_Vector2f_Normalize, self, edx_); }
inline Vec3* EntityPose_GetWorldPositionRefreshed(Word self) { return callVia<Vec3*>(k3_00427EB0, game::exe::fn::entity::worldPosition, self); }
inline float Math_AddWrappedAngle(Word a1, Word a2) { return callFloatVia(k3_00438AA0, game::exe::fn::math::addWrappedAngle, 0, {a1, a2}); }
inline float Math_SubtractWrappedAngle(Word a1, Word a2) { return callFloatVia(k3_00438B10, game::exe::fn::math::turnBetween, 0, {a1, a2}); }
template <class... A> bool Unit_IsFormationFollower(Word self, A... a) { return callVia<bool>(k3_007788B0, game::exe::fn::unit::isFormationFollower, self, {Word(a)...}); }
inline float function_7789D0(Word a1) { return callFloatVia(k3_007789D0, game::exe::fn::network::fn_7789D0, 0, {a1}); }
inline s32 UnitAiOrderSlot_Step(Word self, Word a1) { return callVia<s32>(k3_0080E000, game::exe::fn::other::BSP_UnitAiOrderSlot_Step, self, {a1}); }
inline float UnitInstance_GetCurrentCommandYawRate(Word self) { return callFloatVia(k3_00811940, game::exe::fn::unitInstance::getCurrentCommandYawRate, self); }
inline s32 UnitAiOrder_PushTurnLimit(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00815F30, game::exe::fn::other::BSP_UnitAiOrder_PushTurnLimit, self, {a1, a2, a3, a4}); }
inline float ShipClass_GetTurnRadius(Word self) { return callFloatVia(k3_0082E850, game::exe::fn::ship::turnRadius, self); }
inline float UnitController_GetBodyAxisSpeed(Word self) { return callFloatVia(k3_0092D730, game::exe::fn::body::axisSpeed, self); }
}
}
