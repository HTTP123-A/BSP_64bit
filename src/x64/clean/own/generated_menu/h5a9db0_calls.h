#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h5a9db0_types.h"

namespace game::h5a9db0 {
inline float& g_E08890 = global<float>(0xE08890);
inline float& g_E08894 = global<float>(0xE08894);
inline Ref<Object_18>& g_E188A8 = global<Ref<Object_18>>(0xE188A8);
inline s32& g_E188D8 = global<s32>(0xE188D8);
namespace exe {
inline s32 Vector4f_Transform(Word self, Word a1, Word a2) { return call<s32>(0xB62D10, self, {a1, a2}); }
inline s32 Matrix_InvertOrthogonalScaledAffine(Word self, Word edx_) { return callRegisters<s32>(0xB63B30, self, edx_); }
inline Object_14* GuiManager_GetOrCreate(Word self) { return call<Object_14*>(0x4C12B0, self); }
inline s32 CommandTarget_ResolveObject(Word self) { return callVia<s32>(k3_00521EA0, 0x521EA0, self); }
inline float Math_PiecewiseLerp4(Word a1, Word a2, Word a3, Word a4, Word a5) { return callFloatVia(k3_0059AA40, 0x59AA40, 0, {a1, a2, a3, a4, a5}); }
inline s32 function_59CAC0(Word self) { return call<s32>(0x59CAC0, self); }
inline Vec3* function_59CAE0(Word self, Word a1, Word a2) { return callVia<Vec3*>(k3_0059CAE0, 0x59CAE0, self, {a1, a2}); }
inline s32 HudMapArrowWidget_SetLine(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x59DD20, self, {a1, a2, a3, a4}); }
inline Object_20* function_5A16F0(Word self, Word a1, Word a2) { return call<Object_20*>(0x5A16F0, self, {a1, a2}); }
inline s32 function_5A1800(Word self, Word a1, Word a2) { return callVia<s32>(k3_005A1800, 0x5A1800, self, {a1, a2}); }
inline s32 HudMapArrowWidget_SetAiArrow(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_005A3830, 0x5A3830, self, {a1, a2, a3, a4, a5}); }
inline s32 HudMapScreen_AcquireArrowWidget(Word self) { return call<s32>(0x5A4A00, self); }
inline s32 HudMapArrowWidget_SetWaypointPath(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return call<s32>(0x5A7550, self, {a1, a2, a3, a4, a5, a6}); }
inline s32 HudMapScreen_AcquireLineModel(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x5A8F50, self, {a1, a2, a3}); }
inline s32 HudMap_BuildCaptureRadiusModel(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callVia<s32>(k3_005A91E0, 0x5A91E0, self, {a1, a2, a3, a4, a5, a6}); }
inline s32 HudMapScreen_AcquireConeModel(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7) { return call<s32>(0x5A9770, self, {a1, a2, a3, a4, a5, a6, a7}); }
inline Object_23* WeaponDirector_SlotHasMoveOnPathPath(Word self, Word a1) { return callVia<Object_23*>(k3_0071BDE0, 0x71BDE0, self, {a1}); }
inline s32 WeaponDirector_FilledSlotCount(Word self) { return callVia<s32>(k3_0071BE60, 0x71BE60, self); }
template <class... A> bool Unit_IsFormationFollower(Word self, A... a) { return call<bool>(0x7788B0, self, {Word(a)...}); }
inline s32 Recon_RelationIfIdentified(Word self, Word edx_) { return callRegistersVia<s32>(k3_00803CE0, 0x803CE0, self, edx_); }
}
}
