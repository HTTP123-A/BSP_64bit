#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "in_game_interface_restore_hud_screen_set_types.h"

namespace game::menu_in_game_interface_restore_hud_screen_set {
inline u8& g_E08880 = global<u8>(game::exe::var::data::data_E08880);
inline s32& g_E188A8 = global<s32>(game::exe::var::theGame);
inline s32& g_E188D8 = global<s32>(game::exe::var::playerObject);
namespace exe {
inline Object_2* SoundRequestQueue_GetSingleton(Word self) { return callVia<Object_2*>(k3_004C1B90, game::exe::fn::sound::requests, self); }
inline Object_2* GameInputContexts_PushLevel(Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callVia<Object_2*>(k3_004D8AE0, game::exe::fn::screens::closeList, 0, {a1, a2, a3, a4, a5, a6}); }
inline s32 FrontEndScreens_SetLevel2Set(Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callVia<s32>(k3_004F85D0, game::exe::fn::frontEndScreens::setLevel2Set, 0, {a1, a2, a3, a4, a5, a6}); }
inline s32 InGameInterface_LeaveUnitRequestLevel(Word self) { return callVia<s32>(k3_0068AB30, game::exe::fn::hud::stopBeforeLeaving, self); }
}
}
