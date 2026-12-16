// xplanes609bd0_lc1g_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xplanes609bd0_lc1g_types.h"

namespace game::xplanes609bd0_lc1g {
inline Ref<GameTuning>& g_E188A8 = global<Ref<GameTuning>>(0xE188A8);
inline float& g_E1968C = global<float>(0xE1968C);
inline u8& g_E19690 = global<u8>(0xE19690);
inline Ref<Object_11>& g_E198C4 = global<Ref<Object_11>>(0xE198C4);
inline float& g_F8757C = global<float>(0xF8757C);
inline u8& g_F88988 = global<u8>(0xF88988);
inline Ref<Object_25>& g_F8A0C4 = global<Ref<Object_25>>(0xF8A0C4);
namespace exe {
inline Object_23* GuiWidget_GetResolvedPosition(Word self, Word a1) { return call<Object_23*>(0xAA6750, self, {a1}); }
inline s32 GuiWidget_SetLocalY(Word self, Word a1) { return call<s32>(0xAA78F0, self, {a1}); }
inline s32 GuiWidget_SetLocalXYAndBounds(Word self, Word a1, Word a2) { return call<s32>(0xAA7D00, self, {a1, a2}); }
inline s32 GuiWidget_SetResolvedPosition(Word self, Word a1) { return call<s32>(0xAA8240, self, {a1}); }
inline s32 Matrix_BuildRotationX(Word self, Word edx_) { return callRegisters<s32>(0xB64640, self, edx_); }
inline s32 Matrix_BuildRotationY(Word self, Word edx_) { return callRegisters<s32>(0xB646E0, self, edx_); }
inline s32 Matrix_BuildRotationZ(Word self, Word edx_) { return callRegisters<s32>(0xB64780, self, edx_); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloat(0xBD2F10, self, {a1, a2}); }
inline s32 function_122F760(Word self, Word a1, Word a2) { return call<s32>(0x122F760, self, {a1, a2}); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return call<s32>(0x4134F0, self, {a1}); }
inline Matrix* Matrix_Multiply4x4(Word self, Word a1, Word a2) { return call<Matrix*>(0x413920, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline float Math_InterpolateClamped(Word a1, Word a2, Word a3, Word a4, Word a5) { return callFloat(0x419010, 0, {a1, a2, a3, a4, a5}); }
inline Vector3f* Vector3f_SubtractTo(Word self, Word a1, Word a2) { return call<Vector3f*>(0x427C90, self, {a1, a2}); }
inline float Vector3f_LengthSquared(Word self) { return callFloat(0x427E30, self); }
inline Vector3f* EntityPose_GetWorldPositionRefreshed(Word self) { return call<Vector3f*>(0x427EB0, self); }
inline float Vector3_LengthFloatThreshold(Word self) { return callFloat(0x42B2F0, self); }
inline s32 CameraMover_ClampZoom(Word self, Word a1) { return callVia<s32>(k3_0042C450, 0x42C450, self, {a1}); }
inline Object_18* GameTuning_GetSingleton(Word self) { return call<Object_18*>(0x42E740, self); }
inline s32 Camera_ProjectWorldToScreen(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x43A660, self, edx_, {a1, a2}); }
inline s32 HudDigitGauge_Update(Word self, Word a1, Word a2) { return call<s32>(0x43B370, self, {a1, a2}); }
inline s32 EffectReference_AdoptWithoutRetain(Word self, Word a1) { return call<s32>(0x484620, self, {a1}); }
inline s32 HudPlaneScreen_HideIndicatorGrid(Word self) { return call<s32>(0x604C20, self); }
inline s32 HudPlaneScreen_PulseAlpha(Word self) { return callVia<s32>(k3_00604CF0, 0x604CF0, self); }
inline u32 HudGaugeNeedle_SetValue(Word self, Word a1) { return callVia<u32>(k3_00605410, 0x605410, self, {a1}); }
inline s32 HudPlaneScreen_StepLowAltitudeBlink(Word self, Word a1) { return call<s32>(0x605B20, self, {a1}); }
inline s32 HudPlaneScreen_UpdateDropIndicator(Word self) { return call<s32>(0x609620, self); }
inline s32 function_64A520(Word self) { return callVia<s32>(k3_0064A520, 0x64A520, self); }
inline s32 function_64A530(Word self) { return callVia<s32>(k3_0064A530, 0x64A530, self); }
inline Object_14* HudWidgetQuadFade_Update(Word self, Word a1) { return call<Object_14*>(0x64ABD0, self, {a1}); }
inline bool WeaponController_HasGeneralBombOrdnance(Word self, Word a1) { return callVia<bool>(k3_007B9320, 0x7B9320, self, {a1}); }
inline bool WeaponController_HasTorpedoOrdnance(Word self, Word a1) { return call<bool>(0x7B93F0, self, {a1}); }
inline bool WeaponController_HasRocketKind33(Word self, Word a1) { return call<bool>(0x7B9400, self, {a1}); }
inline bool WeaponController_HasDepthChargeOrdnance(Word self, Word a1) { return call<bool>(0x7B94F0, self, {a1}); }
inline bool WeaponController_HasParatrooperOrdnance(Word self, Word a1) { return call<bool>(0x7B9500, self, {a1}); }
inline bool Unit_CanReleaseOrdnance(Word self) { return callVia<bool>(k3_007BB110, 0x7BB110, self); }
inline Vec3* Plane_OrdnanceReleasePointWorld(Word self, Word a1) { return callVia<Vec3*>(k3_007BCCF0, 0x7BCCF0, self, {a1}); }
inline s32 Unit_CountRemainingOrdnanceRounds(Word self) { return callVia<s32>(k3_007C1DB0, 0x7C1DB0, self); }
inline Vec3* Plane_PredictBombImpactPoint(Word self, Word a1) { return callVia<Vec3*>(k3_007C21D0, 0x7C21D0, self, {a1}); }
inline Vec3* Plane_PredictRocketImpactPoint(Word self, Word a1) { return callVia<Vec3*>(k3_007C2450, 0x7C2450, self, {a1}); }
inline s32 Recon_RelationIfIdentified(Word self, Word edx_) { return callRegistersVia<s32>(k3_00803CE0, 0x803CE0, self, edx_); }
inline s32 PointEffect_StopChildren(Word self) { return call<s32>(0x867B10, self); }
}
}
