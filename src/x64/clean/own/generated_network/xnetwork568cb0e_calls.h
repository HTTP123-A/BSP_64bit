// xnetwork568cb0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork568cb0e_types.h"

namespace game::xnetwork568cb0e {
constexpr u32 kTable_SessionSearchResult = game::exe::var::rdata::rdata_CEED04;   // table of functions
constexpr u32 kText_A = game::exe::vtable::NoTable;   // "@$A"
inline Ref<Object_1>& g_E188A8 = global<Ref<Object_1>>(game::exe::var::theGame);
inline Ref<MultiMenu>& g_E198B4 = global<Ref<MultiMenu>>(game::exe::var::menus::network);
inline s32& g_F8894C = global<s32>(game::exe::var::data::data_F8894C);
inline Ref<Object_32>& g_F8A2FC = global<Ref<Object_32>>(game::exe::var::networkSession);
namespace exe {
inline s32 InputManager_Update(Word self, Word a1) { return callVia<s32>(k3_00A92C40, game::exe::fn::input::update, self, {a1}); }
inline Object_19* function_A9AC50(Word self) { return callVia<Object_19*>(k3_00A9AC50, game::exe::fn::other::fn_A9AC50, self); }
inline GuiWidget* STL_inst(Word self, Word a1) { return callVia<GuiWidget*>(k3_00A9BE00, game::exe::fn::other::STL_inst_00a9be00, self, {a1}); }
inline s32 GuiListbox_SelectIndexSilently(Word self, Word a1) { return callVia<s32>(k3_00A9C8F0, game::exe::fn::hud::BSP_GuiListbox_SelectIndexSilently, self, {a1}); }
inline s32 GuiListbox_GetSelectedIndex(Word self) { return callVia<s32>(k3_00A9C920, game::exe::fn::listbox::selectedRow, self); }
inline s32 GuiListbox_Clear(Word self) { return callVia<s32>(k3_00A9CDC0, game::exe::fn::hud::BSP_GuiListbox_Clear, self); }
inline Object_27* GuiWidget_GetSize(Word self) { return callVia<Object_27*>(k3_00AA6740, game::exe::fn::hud::BSP_GuiWidget_GetSize, self); }
inline s32 GuiWidget_GetResolvedPosition(Word self, Word a1) { return callVia<s32>(k3_00AA6750, game::exe::fn::widget::place, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 function_BF672C(Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00BF672C, game::exe::fn::other::fn_BF672C, 0, {a1, a2, a3, a4}); }
inline s32 wcsicmp(Word a1, Word a2) { return callVia<s32>(k3_00C03A39, game::exe::fn::menu::smallCall, 0, {a1, a2}); }
inline GuiWidget* STL_inst_425E50(Word self) { return callVia<GuiWidget*>(k3_00425E50, game::exe::fn::other::STL_inst_00425e50, self); }
inline InputManager* InputManager_GetSingleton(Word self) { return callVia<InputManager*>(k3_004BEC00, game::exe::fn::input::get, self); }
inline s32 MultiSessionBrowserScreen_GetSelectedSessionIndex(Word self) { return callVia<s32>(k3_005661C0, game::exe::fn::network::BSP_MultiSessionBrowserScreen_GetSelectedSession, self); }
inline Object_6* function_5663B0(Word self, Word a1) { return callVia<Object_6*>(k3_005663B0, game::exe::fn::network::fn_5663B0, self, {a1}); }
inline Object_23* function_567EE0(Word self) { return callVia<Object_23*>(k3_00567EE0, game::exe::fn::network::fn_567EE0, self); }
inline s32 function_56A090(Word self, Word a1) { return callVia<s32>(k3_0056A090, game::exe::fn::other::fn_56A090, self, {a1}); }
inline s32 MultiSessionBrowserScreen_FocusList(Word self, Word a1) { return callVia<s32>(k3_0056AA70, game::exe::fn::network::BSP_MultiSessionBrowserScreen_FocusList, self, {a1}); }
inline s32 GuiScroller_ScrollTowardStart(Word self, Word a1) { return callVia<s32>(k3_00683680, game::exe::fn::hud::BSP_GuiScroller_ScrollTowardStart, self, {a1}); }
inline s32 GuiScroller_ScrollTowardEnd(Word self, Word a1) { return callVia<s32>(k3_00683700, game::exe::fn::hud::BSP_GuiScroller_ScrollTowardEnd, self, {a1}); }
inline s32 MultiMenu_PopRequestInterface(Word self) { return callVia<s32>(k3_006881F0, game::exe::fn::menu::popNetworkScreen, self); }
inline s32 Session_SetMode(Word self, Word a1) { return callVia<s32>(k3_0076FAD0, game::exe::fn::menu::setSession, self, {a1}); }
}
}
