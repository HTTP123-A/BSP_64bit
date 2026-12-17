#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h5e74b0_types.h"

namespace game::h5e74b0 {
constexpr u32 kText_FE_multi_cablelost_live = game::exe::var::text::FE_multi_cablelost_live;   // "FE.multi_cablelost_live"
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(game::exe::var::theGame);
inline Ref<Object_3>& g_F8A2FC = global<Ref<Object_3>>(game::exe::var::networkSession);
namespace exe {
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline MenuPromptScreen* MenuPromptScreen_GetSingleton(Word self) { return callVia<MenuPromptScreen*>(k3_00425D10, game::exe::fn::mission::promptScreen, self); }
inline s32 function_4BC830() { return callVia<s32>(k3_004BC830, game::exe::fn::menu::fn_4BC830, 0); }
inline s32 Game_RequestState(Word self, Word a1) { return callVia<s32>(k3_004D7920, game::exe::fn::menu::requestState, self, {a1}); }
inline s32 MenuPromptScreen_Raise(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11) { return callVia<s32>(k3_00531B00, game::exe::fn::menuPromptScreen::raise, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11}); }
inline s32 PlayerProfile_SetDisplayName(Word self, Word a1) { return callVia<s32>(k3_007F9340, game::exe::fn::files::BSP_PlayerProfile_SetDisplayName, self, {a1}); }
}
}
