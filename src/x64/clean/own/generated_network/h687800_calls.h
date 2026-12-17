#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h687800_types.h"

namespace game::h687800 {
constexpr u32 kText_GVMultiMenu_SelectInterface_set_s = game::exe::var::text::GVMultiMenu_SelectInterface_set_s;   // "GVMultiMenu::SelectInterface() set:%s"
inline s32* const table_E08CD8 = &global<s32>(game::exe::var::data::data_E08CD8);
inline s32& g_E188A8 = global<s32>(game::exe::var::theGame);
namespace exe {
inline s32 function_4254B0(Word a1, Word a2) { return call<s32>(game::exe::fn::planes::complain, 0, {a1, a2}); }
inline s32 GameInputContexts_SetLevel4Set(Word a1, Word a2, Word a3) { return callVia<s32>(k3_004D8C00, game::exe::fn::menu::inputLevel4, 0, {a1, a2, a3}); }
inline s32 FrontEndScreens_SetLevel4Set(Word a1, Word a2) { return callVia<s32>(k3_004F8710, game::exe::fn::menu::level4, 0, {a1, a2}); }
inline bool FrontEndManager_ApplyInterfaceRequest(Word self, Word a1, Word a2) { return callVia<bool>(k3_00684600, game::exe::fn::other::BSP_FrontEndManager_ApplyInterfaceRequest, self, {a1, a2}); }
inline s32 MultiMenu_MapInterfaceToScreen(Word a1) { return callVia<s32>(k3_00687330, game::exe::fn::hud::BSP_MultiMenu_MapInterfaceToScreen, 0, {a1}); }
}
}
