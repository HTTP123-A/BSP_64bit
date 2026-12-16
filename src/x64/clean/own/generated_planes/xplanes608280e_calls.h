// xplanes608280e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xplanes608280e_types.h"

namespace game::xplanes608280e {
constexpr u32 kTable_HudPlaneScreen = game::exe::var::rdata::rdata_CF4544;   // table of functions
inline Ref<Object_15>& g_E198C4 = global<Ref<Object_15>>(game::exe::var::view);
namespace exe {
inline s32 GuiWidget_SetLocalY(Word self, Word a1) { return call<s32>(game::exe::fn::hud::BSP_GuiWidget_SetLocalY, self, {a1}); }
inline s32 GuiWidget_SetLocalPositionAndBounds(Word self, Word a1) { return call<s32>(game::exe::fn::widget::setLocalPlace, self, {a1}); }
inline GuiWidget* GuiWidget_CloneSubtree(Word self, Word a1) { return call<GuiWidget*>(game::exe::fn::widget::clone, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 memmove_s(Word a1, Word a2, Word a3, Word a4) { return call<s32>(game::exe::fn::other::memmove_s, 0, {a1, a2, a3, a4}); }
inline s32 Camera_SetAngles(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0042AA00, game::exe::fn::camera::BSP_Camera_SetAngles, self, {a1, a2, a3}); }
inline Object_28* GameTuning_GetSingleton(Word self) { return call<Object_28*>(game::exe::fn::settings::tuning, self); }
inline s32 function_43DB60(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(game::exe::fn::other::addPowerUpIcon, self, {a1, a2, a3, a4}); }
inline Object_9* HudObserverSet_Construct_43DF90(Word self, Word a1, Word a2) { return call<Object_9*>(game::exe::fn::hud::BSP_HudObserverSet_Construct_0043df90, self, {a1, a2}); }
inline Object_8* HudObserverSet_Construct(Word self, Word a1, Word a2, Word a3) { return call<Object_8*>(game::exe::fn::hud::BSP_HudObserverSet_Construct_0043dff0, self, {a1, a2, a3}); }
inline Object_19* InputManager_GetSingleton(Word self) { return call<Object_19*>(game::exe::fn::input::get, self); }
inline s32 function_4D6790(Word self, Word a1) { return callVia<s32>(k3_004D6790, game::exe::fn::gui::addPage, self, {a1}); }
inline s32 FrontEndScreen_Construct(Word self) { return callVia<s32>(k3_004F7180, game::exe::fn::other::BSP_FrontEndScreen_Construct, self); }
inline s32 function_52EB90(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(game::exe::fn::other::fn_52EB90, self, {a1, a2, a3, a4}); }
inline s32 PlaneHudScreen_ReleasePlaneView(Word self) { return callVia<s32>(k3_00604DF0, game::exe::fn::planes::BSP_PlaneHudScreen_ReleasePlaneView, self); }
inline s32 HudPlaneScreen_UpdatePayloadIcon(Word self) { return callVia<s32>(k3_00605380, game::exe::fn::weapons::BSP_HudPlaneScreen_UpdatePayloadIcon, self); }
inline s32 HudGaugeNeedle_SetValue(Word self, Word a1) { return callVia<s32>(k3_00605410, game::exe::fn::hud::BSP_HudGaugeNeedle_SetValue, self, {a1}); }
inline s32 PlaneHudScreen_EnsureChaseCamera(Word self) { return callVia<s32>(k3_00605E50, game::exe::fn::planes::BSP_PlaneHudScreen_EnsureChaseCamera, self); }
inline s32 PlaneHudScreen_UpdateViewFov(Word self) { return callVia<s32>(k3_006068A0, game::exe::fn::planes::BSP_PlaneHudScreen_UpdateViewFov, self); }
inline s32 PlaneHudScreen_EnsureCockpitCamera(Word self) { return call<s32>(game::exe::fn::planes::BSP_PlaneHudScreen_EnsureCockpitCamera, self); }
inline s32 PlaneHudScreen_SelectCamera(Word self) { return callVia<s32>(k3_00608B60, game::exe::fn::planes::BSP_PlaneHudScreen_SelectCamera, self); }
inline s32 HudPlaneScreen_RebuildWidgets(Word self) { return call<s32>(game::exe::fn::planes::BSP_HudPlaneScreen_RebuildWidgets, self); }
inline s32 HudMarkersScreen_SetViewCentre(Word self, Word a1, Word a2) { return call<s32>(game::exe::fn::hud::BSP_HudMarkersScreen_SetViewCentre, self, {a1, a2}); }
inline s32 HudWidgetQuadFade_Construct(Word self) { return callVia<s32>(k3_0064A4F0, game::exe::fn::hud::BSP_HudWidgetQuadFade_Construct, self); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegisters<s32>(game::exe::fn::entity::watch, self, edx_); }
inline bool Observer_IsPairRegistered(Word self, Word edx_) { return callRegisters<bool>(game::exe::fn::entity::isWatching, self, edx_); }
inline Object_16* Observer_UnregisterPair(Word self, Word edx_) { return callRegisters<Object_16*>(game::exe::fn::entity::watchEnds, self, edx_); }
inline s32 function_6E3520(Word self) { return callVia<s32>(k3_006E3520, game::exe::fn::planes::fn_6E3520, self); }
inline s32 PointEffect_StopChildren(Word self) { return call<s32>(game::exe::fn::pointEffect::stopAllParts, self); }
}
}
