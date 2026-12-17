#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h9a5f50_types.h"

namespace game::h9a5f50 {

namespace exe {
inline s32 BotApproachDepthCharge_UpdateFallLead(Word self) { return callVia<s32>(k3_009A3300, game::exe::fn::other::BSP_BotApproachDepthCharge_UpdateFallLead, self); }
inline s32 BotApproachTargetRef_Update(Word self, Word a1) { return callVia<s32>(k3_009FADA0, game::exe::fn::ai::BSP_BotApproachTargetRef_Update, self, {a1}); }
inline s32 BotApproachTargetRef_SetTarget(Word self, Word a1) { return callVia<s32>(k3_009FB5E0, game::exe::fn::ai::BSP_BotApproachTargetRef_SetTarget, self, {a1}); }
inline float Vector2f_LengthWithCutoff(Word self) { return callFloatVia(k3_00414C60, game::exe::fn::other::BSP_Vector2f_LengthWithCutoff, self); }
inline s32 EntityPose_RefreshWorld(Word self) { return callVia<s32>(k3_00414DB0, game::exe::fn::entity::refreshWorld, self); }
inline float Geometry_HeadingAngle(Word self) { return callFloatVia(k3_00414EB0, game::exe::fn::other::BSP_Geometry_HeadingAngle, self); }
inline float Math_MinFloatByRef(Word self, Word edx_) { return callFloatRegistersVia(k3_00415510, game::exe::fn::other::BSP_Math_MinFloatByRef, self, edx_); }
inline float Math_MaxFloatByRef(Word self, Word edx_) { return callFloatRegistersVia(k3_00415550, game::exe::fn::other::BSP_Math_MaxFloatByRef, self, edx_); }
inline Vec3* EntityPose_GetWorldPositionRefreshed(Word self) { return callVia<Vec3*>(k3_00427EB0, game::exe::fn::entity::worldPosition, self); }
inline GameTuning* GameTuning_GetSingleton(Word self) { return callVia<GameTuning*>(k3_0042E740, game::exe::fn::settings::tuning, self); }
inline float Math_SubtractWrappedAngle(Word a1, Word a2) { return callFloatVia(k3_00438B10, game::exe::fn::math::turnBetween, 0, {a1, a2}); }
inline s32 BotApproachTargetRef_SetProjTimeClamped(Word self, Word a1) { return callVia<s32>(k3_007B5350, game::exe::fn::ai::BSP_BotApproachTargetRef_SetProjTimeClamped, self, {a1}); }
inline bool PilotControl_AltLoadoutActive(Word self) { return callVia<bool>(k3_007B58D0, game::exe::fn::pilotControl::altLoadoutActive, self); }
inline bool WeaponController_HasDepthChargeOrdnance(Word self, Word a1) { return callVia<bool>(k3_007B94F0, game::exe::fn::armedPlane::carriesDepthCharge, self, {a1}); }
}
}
