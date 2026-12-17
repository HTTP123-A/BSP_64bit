#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h5e0db0_types.h"

namespace game::h5e0db0 {
constexpr u32 kTable_BriefingScreen = game::exe::vtable::ListListener;   // table of functions
constexpr u32 kTable_MultiGameLobbyScreen = game::exe::var::rdata::rdata_CF23E4;   // table of functions
constexpr u32 kTable_MultiGameLobbyScreen_ = game::exe::var::rdata::rdata_CF23D0;   // table of functions
constexpr u32 kTable_MultiGameLobbyScreen__ = game::exe::var::rdata::rdata_CF23B0;   // table of functions
inline Ref<Object_3>& g_E198B4 = global<Ref<Object_3>>(game::exe::var::menus::network);
namespace exe {
inline s32 GuiManager_RemoveAndDestroyPage(Word self, Word a1) { return callVia<s32>(k3_00AA31F0, game::exe::fn::gui::removePage, self, {a1}); }
inline s32 function_AA83F0(Word self) { return callVia<s32>(k3_00AA83F0, game::exe::fn::network::fn_AA83F0, self); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return callVia<GuiManager*>(k3_004C12B0, game::exe::fn::gui::managerOf, self); }
inline s32 FrontEndScreen_Destruct(Word self) { return callVia<s32>(k3_004F71A0, game::exe::fn::weaponGroups::endScreen, self); }
inline s32 MultiChatScreen_ClearLogs(Word self) { return callVia<s32>(k3_005CFB80, game::exe::fn::other::BSP_MultiChatScreen_ClearLogs, self); }
inline s32 LobbyMapEntry_Destruct(Word self) { return callVia<s32>(k3_005DACA0, game::exe::fn::network::BSP_LobbyMapEntry_Destruct, self); }
inline s32 GuiScroller_SetScrollRange(Word self, Word a1) { return callVia<s32>(k3_006834A0, game::exe::fn::hud::BSP_GuiScroller_SetScrollRange, self, {a1}); }
inline s32 GuiScroller_AttachContent(Word self, Word a1) { return callVia<s32>(k3_00683790, game::exe::fn::hud::BSP_GuiScroller_AttachContent, self, {a1}); }
}
}
