#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h5a9db0_types.h"

namespace game::h5a9db0 {
inline float& g_E08890 = global<float>(game::exe::var::data::mapOriginX);
inline float& g_E08894 = global<float>(game::exe::var::data::mapOriginY);
inline Ref<Object_18>& g_E188A8 = global<Ref<Object_18>>(game::exe::var::theGame);
inline s32& g_E188D8 = global<s32>(game::exe::var::playerObject);
namespace exe {
inline s32 Vector4f_Transform(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B62D10, game::exe::fn::other::BSP_Vector4f_Transform, self, {a1, a2}); }
inline s32 Matrix_InvertOrthogonalScaledAffine(Word self, Word edx_) { return callRegistersVia<s32>(k3_00B63B30, game::exe::fn::cameraInput::inverseOfPose, self, edx_); }
inline Object_14* GuiManager_GetOrCreate(Word self) { return callVia<Object_14*>(k3_004C12B0, game::exe::fn::gui::managerOf, self); }
inline s32 CommandTarget_ResolveObject(Word self) { return callVia<s32>(k3_00521EA0, game::exe::fn::crew::orderedTarget, self); }
inline float Math_PiecewiseLerp4(Word a1, Word a2, Word a3, Word a4, Word a5) { return callFloatVia(k3_0059AA40, game::exe::fn::other::BSP_Math_PiecewiseLerp4, 0, {a1, a2, a3, a4, a5}); }
inline s32 function_59CAC0(Word self) { return callVia<s32>(k3_0059CAC0, game::exe::fn::planes::countPoints, self); }
inline Vec3* function_59CAE0(Word self, Word a1, Word a2) { return callVia<Vec3*>(k3_0059CAE0, game::exe::fn::shared::fn_59CAE0, self, {a1, a2}); }
inline s32 HudMapArrowWidget_SetLine(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_0059DD20, game::exe::fn::hud::BSP_HudMapArrowWidget_SetLine, self, {a1, a2, a3, a4}); }
inline Object_20* function_5A16F0(Word self, Word a1, Word a2) { return callVia<Object_20*>(k3_005A16F0, game::exe::fn::script::removeFromArrowsCall, self, {a1, a2}); }
inline s32 function_5A1800(Word self, Word a1, Word a2) { return callVia<s32>(k3_005A1800, game::exe::fn::menu::fn_5A1800, self, {a1, a2}); }
inline s32 HudMapArrowWidget_SetAiArrow(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_005A3830, game::exe::fn::hud::BSP_HudMapArrowWidget_SetAiArrow, self, {a1, a2, a3, a4, a5}); }
inline s32 HudMapScreen_AcquireArrowWidget(Word self) { return callVia<s32>(k3_005A4A00, game::exe::fn::hud::BSP_HudMapScreen_AcquireArrowWidget, self); }
inline s32 HudMapArrowWidget_SetWaypointPath(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callVia<s32>(k3_005A7550, game::exe::fn::hud::BSP_HudMapArrowWidget_SetWaypointPath, self, {a1, a2, a3, a4, a5, a6}); }
inline s32 HudMapScreen_AcquireLineModel(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_005A8F50, game::exe::fn::models::BSP_HudMapScreen_AcquireLineModel, self, {a1, a2, a3}); }
inline s32 HudMap_BuildCaptureRadiusModel(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callVia<s32>(k3_005A91E0, game::exe::fn::models::BSP_HudMap_BuildCaptureRadiusModel, self, {a1, a2, a3, a4, a5, a6}); }
inline s32 HudMapScreen_AcquireConeModel(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7) { return callVia<s32>(k3_005A9770, game::exe::fn::models::BSP_HudMapScreen_AcquireConeModel, self, {a1, a2, a3, a4, a5, a6, a7}); }
inline Object_23* WeaponDirector_SlotHasMoveOnPathPath(Word self, Word a1) { return callVia<Object_23*>(k3_0071BDE0, game::exe::fn::weapons::BSP_WeaponDirector_SlotHasMoveOnPathPath, self, {a1}); }
inline s32 WeaponDirector_FilledSlotCount(Word self) { return callVia<s32>(k3_0071BE60, game::exe::fn::planes::countOrders, self); }
template <class... A> bool Unit_IsFormationFollower(Word self, A... a) { return callVia<bool>(k3_007788B0, game::exe::fn::unit::isFormationFollower, self, {Word(a)...}); }
inline s32 Recon_RelationIfIdentified(Word self, Word edx_) { return callRegistersVia<s32>(k3_00803CE0, game::exe::fn::side::relation, self, edx_); }
}
}
