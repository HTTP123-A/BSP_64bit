// xplanes608280e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xplanes608280e_types.h"

namespace game::xplanes608280e {
constexpr u32 kTable_HudPlaneScreen = 0xCF4544;   // table of functions
inline Ref<Object_15>& g_E198C4 = global<Ref<Object_15>>(0xE198C4);
namespace exe {
inline s32 GuiWidget_SetLocalY(Word self, Word a1) { return call<s32>(0xAA78F0, self, {a1}); }
inline s32 GuiWidget_SetLocalPositionAndBounds(Word self, Word a1) { return call<s32>(0xAA7DC0, self, {a1}); }
inline GuiWidget* GuiWidget_CloneSubtree(Word self, Word a1) { return call<GuiWidget*>(0xAAB4C0, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 memmove_s(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xBF67A7, 0, {a1, a2, a3, a4}); }
inline s32 Camera_SetAngles(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0042AA00, 0x42AA00, self, {a1, a2, a3}); }
inline Object_28* GameTuning_GetSingleton(Word self) { return call<Object_28*>(0x42E740, self); }
inline s32 function_43DB60(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x43DB60, self, {a1, a2, a3, a4}); }
inline Object_9* HudObserverSet_Construct_43DF90(Word self, Word a1, Word a2) { return call<Object_9*>(0x43DF90, self, {a1, a2}); }
inline Object_8* HudObserverSet_Construct(Word self, Word a1, Word a2, Word a3) { return call<Object_8*>(0x43DFF0, self, {a1, a2, a3}); }
inline Object_19* InputManager_GetSingleton(Word self) { return call<Object_19*>(0x4BEC00, self); }
inline s32 function_4D6790(Word self, Word a1) { return call<s32>(0x4D6790, self, {a1}); }
inline s32 FrontEndScreen_Construct(Word self) { return call<s32>(0x4F7180, self); }
inline s32 function_52EB90(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x52EB90, self, {a1, a2, a3, a4}); }
inline s32 PlaneHudScreen_ReleasePlaneView(Word self) { return callVia<s32>(k3_00604DF0, 0x604DF0, self); }
inline s32 HudPlaneScreen_UpdatePayloadIcon(Word self) { return callVia<s32>(k3_00605380, 0x605380, self); }
inline s32 HudGaugeNeedle_SetValue(Word self, Word a1) { return callVia<s32>(k3_00605410, 0x605410, self, {a1}); }
inline s32 PlaneHudScreen_EnsureChaseCamera(Word self) { return callVia<s32>(k3_00605E50, 0x605E50, self); }
inline s32 PlaneHudScreen_UpdateViewFov(Word self) { return callVia<s32>(k3_006068A0, 0x6068A0, self); }
inline s32 PlaneHudScreen_EnsureCockpitCamera(Word self) { return call<s32>(0x607F60, self); }
inline s32 PlaneHudScreen_SelectCamera(Word self) { return callVia<s32>(k3_00608B60, 0x608B60, self); }
inline s32 HudPlaneScreen_RebuildWidgets(Word self) { return call<s32>(0x608F30, self); }
inline s32 HudMarkersScreen_SetViewCentre(Word self, Word a1, Word a2) { return call<s32>(0x637620, self, {a1, a2}); }
inline s32 HudWidgetQuadFade_Construct(Word self) { return callVia<s32>(k3_0064A4F0, 0x64A4F0, self); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegisters<s32>(0x694A60, self, edx_); }
inline bool Observer_IsPairRegistered(Word self, Word edx_) { return callRegisters<bool>(0x694AF0, self, edx_); }
inline Object_16* Observer_UnregisterPair(Word self, Word edx_) { return callRegisters<Object_16*>(0x6952A0, self, edx_); }
inline s32 function_6E3520(Word self) { return callVia<s32>(k3_006E3520, 0x6E3520, self); }
inline s32 PointEffect_StopChildren(Word self) { return call<s32>(0x867B10, self); }
}
}
