// xnetwork562e60e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork562e60e_types.h"

namespace game::xnetwork562e60e {
constexpr u32 kTable_BriefingScreen = game::exe::vtable::ListListener;   // table of functions
constexpr u32 kTable_BriefingScreen_ = game::exe::vtable::WidgetListener;   // table of functions
constexpr u32 kTable_LeaderboardsScreen = game::exe::var::rdata::rdata_CEE9CC;   // table of functions
constexpr u32 kTable_LeaderboardsScreen_ = game::exe::var::rdata::rdata_CEE998;   // table of functions
constexpr u32 kText__4V = game::exe::var::rdata::rdata_CEE9B8;   // " 4V"
inline Ref<Object_9>& g_E19468 = global<Ref<Object_9>>(game::exe::var::data::data_E19468);
inline s32& g_E1946C = global<s32>(game::exe::var::data::data_E1946C);
namespace exe {
inline s32 GuiListbox_SetListener(Word self, Word a1) { return callVia<s32>(k3_00A9AC40, game::exe::fn::hud::BSP_GuiListbox_SetListener, self, {a1}); }
inline s32 GuiListbox_ClearRows(Word self) { return callVia<s32>(k3_00A9BEC0, game::exe::fn::hud::BSP_GuiListbox_ClearRows, self); }
inline u32 GuiListbox_GetSelectedIndex(Word self) { return callVia<u32>(k3_00A9C920, game::exe::fn::listbox::selectedRow, self); }
inline s32 GuiManager_RemoveAndDestroyPage(Word self, Word a1) { return callVia<s32>(k3_00AA31F0, game::exe::fn::gui::removePage, self, {a1}); }
inline s32 GuiText_SetEllipsizedSource(Word self, Word ebx_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::hud::BSP_GuiText_SetEllipsizedSource, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 function_4B5800(Word self) { return callVia<s32>(k3_004B5800, game::exe::fn::other::fn_4B5800, self); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return callVia<GuiManager*>(k3_004C12B0, game::exe::fn::gui::managerOf, self); }
inline s32 function_4CC7A0(Word a1, Word a2, Word a3) { return callVia<s32>(k3_004CC7A0, game::exe::fn::network::fn_4CC7A0, 0, {a1, a2, a3}); }
inline s32 function_4CE1E0(Word a1, Word a2, Word a3) { return callVia<s32>(k3_004CE1E0, game::exe::fn::network::fn_4CE1E0, 0, {a1, a2, a3}); }
inline s32 function_4D0B80(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_004D0B80, game::exe::fn::network::fn_4D0B80, self, edx_, {a1, a2}); }
inline bool function_4D19C0(Word self, Word a1) { return callVia<bool>(k3_004D19C0, game::exe::fn::network::fn_4D19C0, self, {a1}); }
inline s32 function_4D4580(Word self, Word a1, Word a2) { return callVia<s32>(k3_004D4580, game::exe::fn::network::fn_4D4580, self, {a1, a2}); }
inline s32 function_4D6790(Word self, Word a1) { return callVia<s32>(k3_004D6790, game::exe::fn::gui::addPage, self, {a1}); }
inline s32 STL_LocalisedEntryVector_EraseRange(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_004D6EA0, game::exe::fn::other::STL_LocalisedEntryVector_EraseRange_004d6ea0, self, {a1, a2, a3, a4, a5}); }
inline s32 FrontEndScreen_Construct(Word self) { return callVia<s32>(k3_004F7180, game::exe::fn::other::BSP_FrontEndScreen_Construct, self); }
inline s32 FrontEndScreen_Destruct(Word self) { return callVia<s32>(k3_004F71A0, game::exe::fn::weaponGroups::endScreen, self); }
inline LeaderboardRow* function_561250(Word self) { return callVia<LeaderboardRow*>(k3_00561250, game::exe::fn::network::fn_561250, self); }
inline s32 LeaderboardRow_Destroy(Word self) { return callVia<s32>(k3_005617C0, game::exe::fn::other::BSP_LeaderboardRow_Destroy, self); }
inline s32 LeaderboardRow_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00562490, game::exe::fn::other::BSP_LeaderboardRow_CopyConstruct, self, {a1}); }
inline s32 LeaderboardRow_Assign(Word self, Word a1) { return callVia<s32>(k3_005625A0, game::exe::fn::other::BSP_LeaderboardRow_Assign, self, {a1}); }
inline LeaderboardRow* function_562B10(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<LeaderboardRow*>(k3_00562B10, game::exe::fn::other::fn_562B10, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_562BA0() { return callVia<s32>(k3_00562BA0, game::exe::fn::network::fn_562BA0, 0); }
inline s32 function_562C50(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00562C50, game::exe::fn::network::fn_562C50, 0, {a1, a2, a3}); }
inline s32 function_562C80(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_00562C80, game::exe::fn::other::fn_562C80, self, edx_, {a1, a2, a3, a4}); }
inline s32 TMPL_LeaderboardRow_CopyBackward(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00562E60, game::exe::fn::other::TMPL_LeaderboardRow_CopyBackward_00562e60, 0, {a1, a2, a3}); }
inline LeaderboardRow* function_562EE0(Word self, Word a1, Word a2, Word a3) { return callVia<LeaderboardRow*>(k3_00562EE0, game::exe::fn::network::fn_562EE0, self, {a1, a2, a3}); }
inline s32 function_562F20(Word a1, Word a2) { return callVia<s32>(k3_00562F20, game::exe::fn::network::fn_562F20, 0, {a1, a2}); }
inline s32 function_563040(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00563040, game::exe::fn::other::fn_563040, self, {a1, a2, a3}); }
inline LeaderboardRow* function_563070(Word self, Word a1, Word a2, Word a3) { return callVia<LeaderboardRow*>(k3_00563070, game::exe::fn::other::fn_563070, self, {a1, a2, a3}); }
inline s32 function_563500(Word self) { return callVia<s32>(k3_00563500, game::exe::fn::network::fn_563500, self); }
inline s32 MultiMenu_SetLimboState(Word self, Word a1) { return callVia<s32>(k3_005635F0, game::exe::fn::hud::BSP_MultiMenu_SetLimboState, self, {a1}); }
inline s32 GuiScroller_Construct(Word self) { return callVia<s32>(k3_00683610, game::exe::fn::menu::constructScroller, self); }
}
}
