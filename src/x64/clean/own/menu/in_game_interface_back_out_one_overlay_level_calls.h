#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "in_game_interface_back_out_one_overlay_level_types.h"

namespace game::menu_in_game_interface_back_out_one_overlay_level {
inline s32& g_E188A8 = global<s32>(game::exe::var::theGame);
inline s32& g_E18D1C = global<s32>(game::exe::var::data::data_E18D1C);
inline s32& g_E18D20 = global<s32>(game::exe::var::data::data_E18D20);
inline Ref<Object_2>& g_E198C4 = global<Ref<Object_2>>(game::exe::var::view);
namespace exe {
inline s32 Game_GetControlledVehicle() { return callVia<s32>(k3_004B4B00, game::exe::fn::hud::playerUnit, 0); }
inline s32 GameInputContexts_PushLevel_4D8AE0(Word a1, Word a2) { return callVia<s32>(k3_004D8AE0, game::exe::fn::screens::closeList, 0, {a1, a2}); }
inline s32 GameInputContexts_PushLevel(Word a1, Word a2) { return callVia<s32>(k3_004D8B70, game::exe::fn::screens::openList, 0, {a1, a2}); }
inline s32 FrontEndScreens_SetLevel2Set(Word a1) { return callVia<s32>(k3_004F85D0, game::exe::fn::frontEndScreens::setLevel2Set, 0, {a1}); }
inline s32 FrontEndScreens_SetLevel3Set(Word a1) { return callVia<s32>(k3_004F8670, game::exe::fn::screens::showOnLevel3, 0, {a1}); }
inline s32 HudBinoculars_Reset(Word self) { return callVia<s32>(k3_0051E8E0, game::exe::fn::binoculars::reset, self); }
inline s32 InGameInterface_RequestSceneForUnit(Word self, Word a1) { return callVia<s32>(k3_0068AA40, game::exe::fn::other::BSP_InGameInterface_RequestSceneForUnit, self, {a1}); }
inline s32 InGameInterface_RestoreHudScreenSet(Word self) { return callVia<s32>(k3_0068AC30, game::exe::fn::hud::BSP_InGameInterface_RestoreHudScreenSet, self); }
}
}
