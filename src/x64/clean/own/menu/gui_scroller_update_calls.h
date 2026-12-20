#pragma once
#include "../shared/owners.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "gui_scroller_update_types.h"

namespace game::menu_gui_scroller_update {
inline Ref<InputBackend>& g_F8BBF4 = owners::inputDevices<Ref<InputBackend>>();
namespace exe {
inline s32 GuiWidget_SetResolvedPosition(Word self, Word a1) { return callVia<s32>(k3_00AA8240, game::exe::fn::widget::setPlace, self, {a1}); }
inline Object_6* InputBackend_GetDeviceByClassAndIndex_Provisional(Word self, Word a1, Word a2) { return callVia<Object_6*>(k3_004BA6D0, game::exe::fn::menu::device, self, {a1, a2}); }
inline Object_4* InputManager_GetSingleton(Word self) { return callVia<Object_4*>(k3_004BEC00, game::exe::fn::input::get, self); }
inline Object_7* GuiManager_GetOrCreate(Word self) { return callVia<Object_7*>(k3_004C12B0, game::exe::fn::gui::managerOf, self); }
inline s32 GuiScroller_ScrollTowardStart(Word self, Word a1) { return callVia<s32>(k3_00683680, game::exe::fn::hud::BSP_GuiScroller_ScrollTowardStart, self, {a1}); }
inline s32 GuiScroller_ScrollTowardEnd(Word self, Word a1) { return callVia<s32>(k3_00683700, game::exe::fn::hud::BSP_GuiScroller_ScrollTowardEnd, self, {a1}); }
}
}
