#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h57a0f0_types.h"

namespace game::h57a0f0 {
constexpr u32 kText_globals_back = game::exe::var::text::globals_back;   // "globals.back"
inline u8& g_E08702 = global<u8>(game::exe::var::data::data_E08702);
inline s32& g_E08710 = global<s32>(game::exe::var::data::data_E08710);
inline s32& g_E08714 = global<s32>(game::exe::var::data::data_E08714);
inline u32& g_E08730 = global<u32>(game::exe::var::data::data_E08730);
inline Ref<Object_5>& g_E188A8 = global<Ref<Object_5>>(game::exe::var::theGame);
inline Ref<MainMenuCommandBar>& g_E1930C = global<Ref<MainMenuCommandBar>>(game::exe::var::helpBar);
inline Ref<FrontEndScreen>& g_E19698 = global<Ref<FrontEndScreen>>(game::exe::var::menu::pleaseWait);
inline Ref<Object_15>& g_F8A2FC = global<Ref<Object_15>>(game::exe::var::networkSession);
namespace exe {
inline s32 InputManager_Update(Word self, Word a1) { return callVia<s32>(k3_00A92C40, game::exe::fn::input::update, self, {a1}); }
inline s32 GuiListbox_SetListener(Word self, Word a1) { return callVia<s32>(k3_00A9AC40, game::exe::fn::hud::BSP_GuiListbox_SetListener, self, {a1}); }
inline Object_9* function_A9AC50(Word self) { return callVia<Object_9*>(k3_00A9AC50, game::exe::fn::other::fn_A9AC50, self); }
inline s32 NativeString_DestroyStorage(Word self) { return callVia<s32>(k3_0041DD20, game::exe::fn::other::BSP_NativeString_DestroyStorage, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 FrontEndScreen_MarkVisibleAndRefresh(Word self) { return callVia<s32>(k3_004B6E30, game::exe::fn::other::BSP_FrontEndScreen_MarkVisibleAndRefresh, self); }
inline InputManager* InputManager_GetSingleton(Word self) { return callVia<InputManager*>(k3_004BEC00, game::exe::fn::input::get, self); }
inline s32 MainMenuCommandBar_Rebuild(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11, Word a12, Word a13, Word a14, Word a15) { return callVia<s32>(k3_0054B530, game::exe::fn::hud::BSP_MainMenuCommandBar_Rebuild, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15}); }
inline s32 MultiSessionBrowserScreen_GetSelectedSessionIndex(Word self) { return callVia<s32>(k3_005661C0, game::exe::fn::network::BSP_MultiSessionBrowserScreen_GetSelectedSession, self); }
inline u32 function_566310(Word self) { return callVia<u32>(k3_00566310, game::exe::fn::other::fn_566310, self); }
inline Object_6* function_5663B0(Word self, Word a1) { return callVia<Object_6*>(k3_005663B0, game::exe::fn::network::fn_5663B0, self, {a1}); }
inline s32 MultiSessionBrowserScreen_FocusList(Word self, Word a1) { return callVia<s32>(k3_0056AA70, game::exe::fn::network::BSP_MultiSessionBrowserScreen_FocusList, self, {a1}); }
inline s32 function_56AC40(Word self) { return callVia<s32>(k3_0056AC40, game::exe::fn::network::fn_56AC40, self); }
inline s32 MultiSessionBrowserScreen_UpdateSelectedRow(Word self) { return callVia<s32>(k3_00576D20, game::exe::fn::network::BSP_MultiSessionBrowserScreen_UpdateSelectedRow, self); }
inline s32 MultiSessionBrowserScreen_RefreshRowDetails(Word self) { return callVia<s32>(k3_00577650, game::exe::fn::network::BSP_MultiSessionBrowserScreen_RefreshRowDetails, self); }
inline s32 MultiSessionBrowserScreen_BuildRows(Word self, Word a1) { return callVia<s32>(k3_005789C0, game::exe::fn::network::BSP_MultiSessionBrowserScreen_BuildRows, self, {a1}); }
}
}
