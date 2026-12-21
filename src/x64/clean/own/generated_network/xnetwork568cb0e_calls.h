#pragma once
#include "../generated_shared_layouts/xlayout568cb0e_calls.h"

namespace game::xlayout568cb0e::exe {
inline s32 InputManager_Update(Word self, Word a1) { return callVia<s32>(k3_00A92C40, game::exe::fn::input::update, self, {a1}); }
inline Object_19* function_A9AC50(Word self) { return callVia<Object_19*>(k3_00A9AC50, game::exe::fn::other::fn_A9AC50, self); }
inline GuiWidget* STL_inst(Word self, Word a1) { return callVia<GuiWidget*>(k3_00A9BE00, game::exe::fn::other::STL_inst_00a9be00, self, {a1}); }
inline s32 GuiListbox_SelectIndexSilently(Word self, Word a1) { return callVia<s32>(k3_00A9C8F0, game::exe::fn::hud::BSP_GuiListbox_SelectIndexSilently, self, {a1}); }
inline s32 GuiListbox_GetSelectedIndex(Word self) { return callVia<s32>(k3_00A9C920, game::exe::fn::listbox::selectedRow, self); }
inline s32 GuiListbox_Clear(Word self) { return callVia<s32>(k3_00A9CDC0, game::exe::fn::hud::BSP_GuiListbox_Clear, self); }
inline Object_27* GuiWidget_GetSize(Word self) { return callVia<Object_27*>(k3_00AA6740, game::exe::fn::hud::BSP_GuiWidget_GetSize, self); }
inline s32 GuiWidget_GetResolvedPosition(Word self, Word a1) { return callVia<s32>(k3_00AA6750, game::exe::fn::widget::place, self, {a1}); }
inline s32 wcsicmp(Word a1, Word a2) { return callVia<s32>(k3_00C03A39, game::exe::fn::menu::smallCall, 0, {a1, a2}); }
inline GuiWidget* STL_inst_425E50(Word self) { return callVia<GuiWidget*>(k3_00425E50, game::exe::fn::other::STL_inst_00425e50, self); }
inline InputManager* InputManager_GetSingleton(Word self) { return callVia<InputManager*>(k3_004BEC00, game::exe::fn::input::get, self); }
inline s32 MultiSessionBrowserScreen_GetSelectedSessionIndex(Word self) { return callVia<s32>(k3_005661C0, game::exe::fn::network::BSP_MultiSessionBrowserScreen_GetSelectedSession, self); }
inline Object_6* function_5663B0(Word self, Word a1) { return callVia<Object_6*>(k3_005663B0, game::exe::fn::network::fn_5663B0, self, {a1}); }
inline s32 function_56A090(Word self, Word a1) { return callVia<s32>(k3_0056A090, game::exe::fn::other::fn_56A090, self, {a1}); }
inline s32 MultiSessionBrowserScreen_FocusList(Word self, Word a1) { return callVia<s32>(k3_0056AA70, game::exe::fn::network::BSP_MultiSessionBrowserScreen_FocusList, self, {a1}); }
inline s32 GuiScroller_ScrollTowardStart(Word self, Word a1) { return callVia<s32>(k3_00683680, game::exe::fn::hud::BSP_GuiScroller_ScrollTowardStart, self, {a1}); }
inline s32 GuiScroller_ScrollTowardEnd(Word self, Word a1) { return callVia<s32>(k3_00683700, game::exe::fn::hud::BSP_GuiScroller_ScrollTowardEnd, self, {a1}); }
inline s32 MultiMenu_PopRequestInterface(Word self) { return callVia<s32>(k3_006881F0, game::exe::fn::menu::popNetworkScreen, self); }
inline s32 Session_SetMode(Word self, Word a1) { return callVia<s32>(k3_0076FAD0, game::exe::fn::menu::setSession, self, {a1}); }
}
