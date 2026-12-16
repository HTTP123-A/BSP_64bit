#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h9ed6b0_types.h"

namespace game::h9ed6b0 {
inline float& g_E0E304 = global<float>(0xE0E304);
inline Ref<Object_14>& g_E188A8 = global<Ref<Object_14>>(0xE188A8);
namespace exe {
inline float ShipAiPathPlan_RemainingLength(Word self, Word a1) { return callFloat(0x9D9E50, self, {a1}); }
inline Unit* LinkedList_ElementAt(Word self, Word a1) { return callVia<Unit*>(k3_009DBBC0, 0x9DBBC0, self, {a1}); }
inline s32 ShipAi_HeadingTargetFinalPass(Word self, Word a1) { return call<s32>(0x9DE5B0, self, {a1}); }
inline s32 ShipAiPathPlan_NextPathPoint(Word self, Word a1) { return call<s32>(0x9E3C00, self, {a1}); }
inline s32 ShipAi_RefreshPathPlan(Word self, Word a1) { return callVia<s32>(k3_009ED3E0, 0x9ED3E0, self, {a1}); }
inline float Vector2f_LengthWithCutoff(Word self) { return callFloatVia(k3_00414C60, 0x414C60, self); }
inline float Geometry_HeadingAngle(Word self) { return callFloat(0x414EB0, self); }
inline float Math_MinFloatByRef(Word self, Word edx_) { return callFloatRegisters(0x415510, self, edx_); }
inline float Math_MaxFloatByRef(Word self, Word edx_) { return callFloatRegisters(0x415550, self, edx_); }
inline float Math_ClampFloatByRef(Word self, Word edx_, Word a1) { return callFloatRegisters(0x415620, self, edx_, {a1}); }
inline Object_13* Vector2f_Normalize(Word self, Word edx_) { return callRegistersVia<Object_13*>(k3_004192E0, 0x4192E0, self, edx_); }
inline Vec3* EntityPose_GetWorldPositionRefreshed(Word self) { return call<Vec3*>(0x427EB0, self); }
inline float Math_AddWrappedAngle(Word a1, Word a2) { return callFloat(0x438AA0, 0, {a1, a2}); }
inline float Math_SubtractWrappedAngle(Word a1, Word a2) { return callFloat(0x438B10, 0, {a1, a2}); }
template <class... A> bool Unit_IsFormationFollower(Word self, A... a) { return call<bool>(0x7788B0, self, {Word(a)...}); }
inline float function_7789D0(Word a1) { return callFloatVia(k3_007789D0, 0x7789D0, 0, {a1}); }
inline s32 UnitAiOrderSlot_Step(Word self, Word a1) { return call<s32>(0x80E000, self, {a1}); }
inline float UnitInstance_GetCurrentCommandYawRate(Word self) { return callFloatVia(k3_00811940, 0x811940, self); }
inline s32 UnitAiOrder_PushTurnLimit(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x815F30, self, {a1, a2, a3, a4}); }
inline float ShipClass_GetTurnRadius(Word self) { return callFloatVia(k3_0082E850, 0x82E850, self); }
inline float UnitController_GetBodyAxisSpeed(Word self) { return callFloat(0x92D730, self); }
}
}
