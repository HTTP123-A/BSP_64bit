#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "in_game_interface_collapse_level_3when_spectatin_types.h"

namespace game::menu_in_game_interface_collapse_level_3when_spectatin {
inline s32& g_E188A8 = global<s32>(game::exe::var::theGame);
inline s32& g_E18D1C = global<s32>(game::exe::var::data::data_E18D1C);
inline s32& g_E18D20 = global<s32>(game::exe::var::data::data_E18D20);
inline Ref<Object_2>& g_E198C4 = global<Ref<Object_2>>(game::exe::var::view);
namespace exe {
inline s32 Game_GetControlledVehicle() { return callVia<s32>(k3_004B4B00, game::exe::fn::hud::playerUnit, 0); }
inline s32 GameInputContexts_PushLevel(Word a1, Word a2) { return callVia<s32>(k3_004D8B70, game::exe::fn::screens::openList, 0, {a1, a2}); }
inline s32 FrontEndScreens_SetLevel3Set(Word a1) { return callVia<s32>(k3_004F8670, game::exe::fn::screens::showOnLevel3, 0, {a1}); }
inline bool function_6529E0(Word self) { return callVia<bool>(k3_006529E0, game::exe::fn::shared::fn_6529E0, self); }
inline s32 InGameInterface_RequestSceneForUnit(Word self, Word a1) { return callVia<s32>(k3_0068AA40, game::exe::fn::other::BSP_InGameInterface_RequestSceneForUnit, self, {a1}); }
}
}
