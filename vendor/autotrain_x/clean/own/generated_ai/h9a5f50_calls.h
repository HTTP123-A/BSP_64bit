#pragma once
#include "h9a5f50_types.h"

namespace game::h9a5f50 {

namespace exe {
inline s32 BotApproachDepthCharge_UpdateFallLead(Word self) { return call<s32>(0x9A3300, self); }
inline s32 BotApproachTargetRef_Update(Word self, Word a1) { return call<s32>(0x9FADA0, self, {a1}); }
inline s32 BotApproachTargetRef_SetTarget(Word self, Word a1) { return call<s32>(0x9FB5E0, self, {a1}); }
inline float Vector2f_LengthWithCutoff(Word self) { return callFloat(0x414C60, self); }
inline s32 EntityPose_RefreshWorld(Word self) { return call<s32>(0x414DB0, self); }
inline float Geometry_HeadingAngle(Word self) { return callFloat(0x414EB0, self); }
inline float Math_MinFloatByRef(Word self, Word edx_) { return callFloatRegisters(0x415510, self, edx_); }
inline float Math_MaxFloatByRef(Word self, Word edx_) { return callFloatRegisters(0x415550, self, edx_); }
inline Vec3* EntityPose_GetWorldPositionRefreshed(Word self) { return call<Vec3*>(0x427EB0, self); }
inline GameTuning* GameTuning_GetSingleton(Word self) { return call<GameTuning*>(0x42E740, self); }
inline float Math_SubtractWrappedAngle(Word a1, Word a2) { return callFloat(0x438B10, 0, {a1, a2}); }
inline s32 BotApproachTargetRef_SetProjTimeClamped(Word self, Word a1) { return call<s32>(0x7B5350, self, {a1}); }
inline bool PilotControl_AltLoadoutActive(Word self) { return call<bool>(0x7B58D0, self); }
inline bool WeaponController_HasDepthChargeOrdnance(Word self, Word a1) { return call<bool>(0x7B94F0, self, {a1}); }
}
}
