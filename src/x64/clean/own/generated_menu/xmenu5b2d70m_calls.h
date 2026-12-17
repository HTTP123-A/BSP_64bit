// xmenu5b2d70m_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu5b2d70m_types.h"

namespace game::xmenu5b2d70m {
constexpr u32 kTable_ObserverHandle = game::exe::vtable::EntityWatcher;   // table of functions
constexpr u32 kText_terkep_alap_hdtv_Layer2 = game::exe::var::text::terkep_alap_hdtv_Layer2;   // "terkep_alap_hdtv:Layer2"
inline Ref<Object_9>& g_E188A8 = global<Ref<Object_9>>(game::exe::var::theGame);
inline Ref<Object_15>& g_E198C4 = global<Ref<Object_15>>(game::exe::var::view);
inline float& g_F876A4 = global<float>(game::exe::var::gameTime);
namespace exe {
inline s32 SceneNode_SetVisibilityFactor(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B6DA70, game::exe::fn::node::setVisibility, self, {a1, a2}); }
inline s32 Transform_RefreshWorldMatrix(Word self) { return callVia<s32>(k3_00B6DB70, game::exe::fn::node::refreshWorld, self); }
inline Transform* Node_FindChildByName(Word self, Word a1, Word a2) { return callVia<Transform*>(k3_00B6E750, game::exe::fn::scene::findChild, self, {a1, a2}); }
inline Object_7* MeshObject_GetElement(Word self, Word a1) { return callVia<Object_7*>(k3_00B732C0, game::exe::fn::effects::part, self, {a1}); }
inline MeshObject* GeneratedModel_GetGeometry(Word self, Word a1) { return callVia<MeshObject*>(k3_00B74640, game::exe::fn::effects::geometry, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 function_535110(Word self) { return callVia<s32>(k3_00535110, game::exe::fn::other::fn_535110, self); }
inline s32 function_537F20(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00537F20, game::exe::fn::other::fn_537F20, self, {a1, a2, a3}); }
inline bool HudMapScreen_IsUnitShownAtZoom(Word self, Word a1) { return callVia<bool>(k3_0059D940, game::exe::fn::hud::BSP_HudMapScreen_IsUnitShownAtZoom, self, {a1}); }
inline s32 function_59F160(Word self) { return callVia<s32>(k3_0059F160, game::exe::fn::other::fn_59F160, self); }
inline s32 HudMapScreen_HideUnusedArrowWidgets(Word self) { return callVia<s32>(k3_0059F9B0, game::exe::fn::hud::BSP_HudMapScreen_HideUnusedArrowWidgets, self); }
inline s32 function_59FDB0(Word self, Word a1) { return callVia<s32>(k3_0059FDB0, game::exe::fn::other::fn_59FDB0, self, {a1}); }
inline s32 HudMapScreen_SetSpeakingUnit(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_005A2650, game::exe::fn::weapons::BSP_HudMapScreen_SetSpeakingUnit, self, {a1, a2, a3}); }
inline s32 HudMapScreen_BuildUnitOrderOverlays(Word self, Word a1, Word a2) { return callVia<s32>(k3_005A9DB0, game::exe::fn::hud::BSP_HudMapScreen_BuildUnitOrderOverlays, self, {a1, a2}); }
inline s32 HudMapScreen_UpdateUnitIcon(Word self, Word a1) { return callVia<s32>(k3_005ADDA0, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon, self, {a1}); }
inline s32 HudMapScreen_GetOrCreateLayer(Word self, Word a1) { return callVia<s32>(k3_005B2CB0, game::exe::fn::hud::BSP_HudMapScreen_GetOrCreateLayer, self, {a1}); }
inline s32 OwnedObjectList_Clear(Word self) { return callVia<s32>(k3_005B7840, game::exe::fn::other::BSP_OwnedObjectList_Clear_005b7840, self); }
inline s32 VoiceSlot_Destroy(Word self) { return callVia<s32>(k3_005B7FC0, game::exe::fn::sound::BSP_VoiceSlot_Destroy, self); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_006952A0, game::exe::fn::entity::watchEnds, self, edx_); }
inline s32 CallbackOwner_Destroy(Word self) { return callVia<s32>(k3_00695870, game::exe::fn::observer::end, self); }
inline s32 VoiceSlot_Stop(Word self) { return callVia<s32>(k3_007026F0, game::exe::fn::voice::stop, self); }
inline s32 VoiceSlot_PollState(Word self) { return callVia<s32>(k3_007027B0, game::exe::fn::voice::state, self); }
inline bool SzurkeNyil_ContainsUnit(Word self, Word a1) { return callVia<bool>(k3_008DDF90, game::exe::fn::hud::isTarget, self, {a1}); }
}
}
