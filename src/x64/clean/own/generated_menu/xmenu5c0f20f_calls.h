// xmenu5c0f20f_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu5c0f20f_types.h"

namespace game::xmenu5c0f20f {
inline Ref<GlobalConfig>& g_E188A8 = global<Ref<GlobalConfig>>(game::exe::var::theGame);
inline Ref<BSP>& g_E188D8 = global<Ref<BSP>>(game::exe::var::playerObject);
inline Ref<Object_25>& g_E198C4 = global<Ref<Object_25>>(game::exe::var::view);
inline float& g_F876A4 = global<float>(game::exe::var::gameTime);
namespace exe {
inline s32 GuiWidget_SetLocalPositionAndBounds(Word self, Word a1) { return call<s32>(game::exe::fn::widget::setLocalPlace, self, {a1}); }
inline s32 GuiWidget_SetQuadFloats(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(game::exe::fn::hud::BSP_GuiWidget_SetQuadFloats, self, {a1, a2, a3, a4}); }
inline GlobalConfig* Transform_RefreshWorldMatrix(Word self) { return call<GlobalConfig*>(game::exe::fn::node::refreshWorld, self); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline float Vector3f_LengthSquared(Word self) { return callFloat(game::exe::fn::other::BSP_Vector3f_LengthSquared_00427e30, self); }
inline Vec3* EntityPose_GetWorldPositionRefreshed(Word self) { return call<Vec3*>(game::exe::fn::entity::worldPosition, self); }
inline Object_14* GlobalConfig_GetSingleton(Word self) { return callVia<Object_14*>(k3_00432650, game::exe::fn::score::settings, self); }
inline bool Vector4_ExactEquals(Word self, Word a1) { return call<bool>(game::exe::fn::other::BSP_Vector4_ExactEquals, self, {a1}); }
inline s32 Game_GetControlledVehicle() { return call<s32>(game::exe::fn::hud::playerUnit, 0); }
inline s32 HudMinimapMarker_Construct(Word self, Word a1) { return call<s32>(game::exe::fn::hud::BSP_HudMinimapMarker_Construct, self, {a1}); }
inline bool function_5BCC00(Word self, Word a1) { return callVia<bool>(k3_005BCC00, game::exe::fn::other::fn_5BCC00, self, {a1}); }
inline s32 function_5BCF70(Word self) { return callVia<s32>(k3_005BCF70, game::exe::fn::other::fn_5BCF70, self); }
inline s32 HudMinimapScreen_SelectNearbyCapturePoint(Word self) { return call<s32>(game::exe::fn::hud::BSP_HudMinimapScreen_SelectNearbyCapturePoint, self); }
inline s32 HudMinimapIconEntry_Construct(Word self, Word a1) { return call<s32>(game::exe::fn::hud::BSP_HudMinimapIconEntry_Construct, self, {a1}); }
inline s32 HudMinimapIconMap_Find(Word self, Word a1, Word a2) { return call<s32>(game::exe::fn::hud::BSP_HudMinimapIconMap_Find, self, {a1, a2}); }
inline s32 function_5BF810(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_005BF810, game::exe::fn::other::fn_5BF810, self, {a1, a2, a3}); }
inline s32 function_5C0450(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(game::exe::fn::other::fn_5C0450, self, {a1, a2, a3, a4}); }
inline s32* STL_HudMinimapIconMap_Subscript(Word self, Word a1) { return call<s32*>(game::exe::fn::script::STL_HudMinimapIconMap_Subscript_005c0700, self, {a1}); }
inline Object_28* HudMinimapScreen_AcquireMarker(Word self, Word a1) { return call<Object_28*>(game::exe::fn::hud::BSP_HudMinimapScreen_AcquireMarker, self, {a1}); }
inline s32 HudMinimapScreen_HideUnusedMarkers(Word self) { return call<s32>(game::exe::fn::hud::BSP_HudMinimapScreen_HideUnusedMarkers, self); }
inline bool Unit_IsLocalPlayerUnit(Word a1) { return call<bool>(game::exe::fn::other::BSP_Unit_IsLocalPlayerUnit, 0, {a1}); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegisters<s32>(game::exe::fn::entity::watch, self, edx_); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegisters<s32>(game::exe::fn::entity::watchEnds, self, edx_); }
inline float CommandBuilding_CaptureRingFill(Word self) { return callFloat(game::exe::fn::commandBuilding::captureRingFill, self); }
inline bool Objective_IsActive(Word self) { return call<bool>(game::exe::fn::script::BSP_Objective_IsActive, self); }
inline bool Objective_IsShownInHud(Word self) { return call<bool>(game::exe::fn::script::BSP_Objective_IsShownInHud, self); }
inline s32 function_8DA180(Word self) { return callVia<s32>(k3_008DA180, game::exe::fn::menu::fn_8DA180, self); }
inline bool ObjectiveEntry_IsRevealedToLocalSide_Provisional(Word self) { return call<bool>(game::exe::fn::script::BSP_ObjectiveEntry_IsRevealedToLocalSide_Provisi, self); }
inline s32 ObjectiveEntry_GetPosition(Word self, Word a1) { return call<s32>(game::exe::fn::script::BSP_ObjectiveEntry_GetPosition, self, {a1}); }
inline s32 MapPingList_PruneExpired(Word self) { return call<s32>(game::exe::fn::other::BSP_MapPingList_PruneExpired, self); }
inline s32 ControlledTarget(Word self) { return call<s32>(game::exe::fn::ai::BSP_ControlledTarget, self); }
}
}
