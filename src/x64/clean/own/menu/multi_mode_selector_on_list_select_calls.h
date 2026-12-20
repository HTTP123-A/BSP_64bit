#pragma once
#include "../shared/owners.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "multi_mode_selector_on_list_select_types.h"

namespace game::menu_multi_mode_selector_on_list_select {
inline s32& g_E188A8 = owners::game<s32>();
inline s32& g_E19610 = global<s32>(game::exe::var::menu::modeResetValue);
inline s32& g_E19614 = global<s32>(game::exe::var::menu::modeResetValue2);
inline Ref<MultiMenu>& g_E198B4 = global<Ref<MultiMenu>>(game::exe::var::menus::network);
namespace exe {
inline s32 GuiListbox_GetSelectedIndex(Word self) { return callVia<s32>(k3_00A9C920, game::exe::fn::listbox::selectedRow, self); }
inline s32 function_5662F0(Word self) { return callVia<s32>(k3_005662F0, game::exe::fn::network::fn_5662F0, self); }
inline MultiMenu* MultiModeSelector_SetMode(Word self) { return callVia<MultiMenu*>(k3_005D5660, game::exe::fn::other::BSP_MultiModeSelector_SetMode, self); }
inline s32 MultiModeSelectorScreen_SetCustomMode(Word self, Word a1) { return callVia<s32>(k3_005EC4C0, game::exe::fn::models::BSP_MultiModeSelectorScreen_SetCustomMode, self, {a1}); }
inline s32 MultiMenu_PushRequestInterfaceLogged(Word self, Word a1) { return callVia<s32>(k3_00688AD0, game::exe::fn::menu::pushNetworkScreen, self, {a1}); }
inline s32 Session_SetMode(Word self, Word a1) { return callVia<s32>(k3_0076FAD0, game::exe::fn::menu::setSession, self, {a1}); }
inline s32 Session_SetModeHost(Word self) { return callVia<s32>(k3_00770E40, game::exe::fn::network::BSP_Session_SetModeHost, self); }
}
}
