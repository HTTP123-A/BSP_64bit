// xplanes609bd0_lc1g_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xplanes609bd0_lc1g_types.h"

namespace game::xplanes609bd0_lc1g {
inline Ref<GameTuning>& g_E188A8 = global<Ref<GameTuning>>(game::exe::var::theGame);
inline float& g_E1968C = global<float>(game::exe::var::data::data_E1968C);
inline u8& g_E19690 = global<u8>(game::exe::var::data::data_E19690);
inline Ref<Object_11>& g_E198C4 = global<Ref<Object_11>>(game::exe::var::view);
inline float& g_F8757C = global<float>(game::exe::var::data::data_F8757C);
inline u8& g_F88988 = global<u8>(game::exe::var::script::miles);
inline Ref<Object_25>& g_F8A0C4 = global<Ref<Object_25>>(game::exe::var::missionEvents);
namespace exe {
inline Object_23* GuiWidget_GetResolvedPosition(Word self, Word a1) { return callVia<Object_23*>(k3_00AA6750, game::exe::fn::widget::place, self, {a1}); }
inline s32 GuiWidget_SetLocalY(Word self, Word a1) { return callVia<s32>(k3_00AA78F0, game::exe::fn::hud::BSP_GuiWidget_SetLocalY, self, {a1}); }
inline s32 GuiWidget_SetLocalXYAndBounds(Word self, Word a1, Word a2) { return callVia<s32>(k3_00AA7D00, game::exe::fn::hud::BSP_GuiWidget_SetLocalXYAndBounds, self, {a1, a2}); }
inline s32 GuiWidget_SetResolvedPosition(Word self, Word a1) { return callVia<s32>(k3_00AA8240, game::exe::fn::widget::setPlace, self, {a1}); }
inline s32 Matrix_BuildRotationX(Word self, Word edx_) { return callRegistersVia<s32>(k3_00B64640, game::exe::fn::ship::moveRamps, self, edx_); }
inline s32 Matrix_BuildRotationY(Word self, Word edx_) { return callRegistersVia<s32>(k3_00B646E0, game::exe::fn::matrix::buildRotationY, self, edx_); }
inline s32 Matrix_BuildRotationZ(Word self, Word edx_) { return callRegistersVia<s32>(k3_00B64780, game::exe::fn::matrix::buildRotationZ, self, edx_); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloatVia(k3_00BD2F10, game::exe::fn::random::between, self, {a1, a2}); }
inline s32 function_122F760(Word self, Word a1, Word a2) { return call<s32>(0x122F760, self, {a1, a2}); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return callVia<s32>(k3_004134F0, game::exe::fn::other::BSP_Matrix_Copy4x4X87, self, {a1}); }
inline Matrix* Matrix_Multiply4x4(Word self, Word a1, Word a2) { return callVia<Matrix*>(k3_00413920, game::exe::fn::ship::multiplied, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline float Math_InterpolateClamped(Word a1, Word a2, Word a3, Word a4, Word a5) { return callFloatVia(k3_00419010, game::exe::fn::math::rampThroughTwo, 0, {a1, a2, a3, a4, a5}); }
inline Vector3f* Vector3f_SubtractTo(Word self, Word a1, Word a2) { return callVia<Vector3f*>(k3_00427C90, game::exe::fn::other::BSP_Vector3f_SubtractTo, self, {a1, a2}); }
inline float Vector3f_LengthSquared(Word self) { return callFloatVia(k3_00427E30, game::exe::fn::other::BSP_Vector3f_LengthSquared_00427e30, self); }
inline Vector3f* EntityPose_GetWorldPositionRefreshed(Word self) { return callVia<Vector3f*>(k3_00427EB0, game::exe::fn::entity::worldPosition, self); }
inline float Vector3_LengthFloatThreshold(Word self) { return callFloatVia(k3_0042B2F0, game::exe::fn::math::length, self); }
inline s32 CameraMover_ClampZoom(Word self, Word a1) { return callVia<s32>(k3_0042C450, game::exe::fn::camera::BSP_CameraMover_ClampZoom, self, {a1}); }
inline Object_18* GameTuning_GetSingleton(Word self) { return callVia<Object_18*>(k3_0042E740, game::exe::fn::settings::tuning, self); }
inline s32 Camera_ProjectWorldToScreen(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_0043A660, game::exe::fn::camera::BSP_Camera_ProjectWorldToScreen, self, edx_, {a1, a2}); }
inline s32 HudDigitGauge_Update(Word self, Word a1, Word a2) { return callVia<s32>(k3_0043B370, game::exe::fn::hud::BSP_HudDigitGauge_Update, self, {a1, a2}); }
inline s32 EffectReference_AdoptWithoutRetain(Word self, Word a1) { return callVia<s32>(k3_00484620, game::exe::fn::other::BSP_EffectReference_AdoptWithoutRetain, self, {a1}); }
inline s32 HudPlaneScreen_HideIndicatorGrid(Word self) { return callVia<s32>(k3_00604C20, game::exe::fn::planes::BSP_HudPlaneScreen_HideIndicatorGrid, self); }
inline s32 HudPlaneScreen_PulseAlpha(Word self) { return callVia<s32>(k3_00604CF0, game::exe::fn::planes::BSP_HudPlaneScreen_PulseAlpha, self); }
inline u32 HudGaugeNeedle_SetValue(Word self, Word a1) { return callVia<u32>(k3_00605410, game::exe::fn::hud::BSP_HudGaugeNeedle_SetValue, self, {a1}); }
inline s32 HudPlaneScreen_StepLowAltitudeBlink(Word self, Word a1) { return callVia<s32>(k3_00605B20, game::exe::fn::planes::BSP_HudPlaneScreen_StepLowAltitudeBlink, self, {a1}); }
inline s32 HudPlaneScreen_UpdateDropIndicator(Word self) { return callVia<s32>(k3_00609620, game::exe::fn::planes::BSP_HudPlaneScreen_UpdateDropIndicator, self); }
inline s32 function_64A520(Word self) { return callVia<s32>(k3_0064A520, game::exe::fn::planes::fn_64A520, self); }
inline s32 function_64A530(Word self) { return callVia<s32>(k3_0064A530, game::exe::fn::planes::fn_64A530, self); }
inline Object_14* HudWidgetQuadFade_Update(Word self, Word a1) { return callVia<Object_14*>(k3_0064ABD0, game::exe::fn::hud::BSP_HudWidgetQuadFade_Update, self, {a1}); }
inline bool WeaponController_HasGeneralBombOrdnance(Word self, Word a1) { return callVia<bool>(k3_007B9320, game::exe::fn::armedPlane::carriesBombs, self, {a1}); }
inline bool WeaponController_HasTorpedoOrdnance(Word self, Word a1) { return callVia<bool>(k3_007B93F0, game::exe::fn::armedPlane::carriesTorpedo, self, {a1}); }
inline bool WeaponController_HasRocketKind33(Word self, Word a1) { return callVia<bool>(k3_007B9400, game::exe::fn::armedPlane::carriesRocket, self, {a1}); }
inline bool WeaponController_HasDepthChargeOrdnance(Word self, Word a1) { return callVia<bool>(k3_007B94F0, game::exe::fn::armedPlane::carriesDepthCharge, self, {a1}); }
inline bool WeaponController_HasParatrooperOrdnance(Word self, Word a1) { return callVia<bool>(k3_007B9500, game::exe::fn::armedPlane::carriesMen, self, {a1}); }
inline bool Unit_CanReleaseOrdnance(Word self) { return callVia<bool>(k3_007BB110, game::exe::fn::other::BSP_Unit_CanReleaseOrdnance, self); }
inline Vec3* Plane_OrdnanceReleasePointWorld(Word self, Word a1) { return callVia<Vec3*>(k3_007BCCF0, game::exe::fn::planes::BSP_Plane_OrdnanceReleasePointWorld, self, {a1}); }
inline s32 Unit_CountRemainingOrdnanceRounds(Word self) { return callVia<s32>(k3_007C1DB0, game::exe::fn::other::BSP_Unit_CountRemainingOrdnanceRounds, self); }
inline Vec3* Plane_PredictBombImpactPoint(Word self, Word a1) { return callVia<Vec3*>(k3_007C21D0, game::exe::fn::weapons::BSP_Plane_PredictBombImpactPoint, self, {a1}); }
inline Vec3* Plane_PredictRocketImpactPoint(Word self, Word a1) { return callVia<Vec3*>(k3_007C2450, game::exe::fn::weapons::BSP_Plane_PredictRocketImpactPoint, self, {a1}); }
inline s32 Recon_RelationIfIdentified(Word self, Word edx_) { return callRegistersVia<s32>(k3_00803CE0, game::exe::fn::side::relation, self, edx_); }
inline s32 PointEffect_StopChildren(Word self) { return callVia<s32>(k3_00867B10, game::exe::fn::pointEffect::stopAllParts, self); }
}
}
