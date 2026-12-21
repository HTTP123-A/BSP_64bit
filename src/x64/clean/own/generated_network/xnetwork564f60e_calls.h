#pragma once
#include "../generated_shared_layouts/xlayout564f60e_calls.h"

namespace game::xlayout564f60e::exe {
inline s32 XenonSystemManager_GetActiveUserSlot(Word self) { return callVia<s32>(k3_00A3EAC0, game::exe::fn::other::BSP_XenonSystemManager_GetActiveUserSlot, self); }
inline u64 XenonSystemManager_GetActiveXuid(Word self) { callVia<u32>(k3_00A3EB00, game::exe::fn::other::BSP_XenonSystemManager_GetActiveXuid, self); return bothWords(); }
inline u8* function_A4D440(Word a1, Word a2, Word a3) { return callVia<u8*>(k3_00A4D440, game::exe::fn::network::showGamerCard, 0, {a1, a2, a3}); }
inline u8* GuiListbox_SelectRow(Word self, Word a1) { return callVia<u8*>(k3_00A9C740, game::exe::fn::hud::BSP_GuiListbox_SelectRow, self, {a1}); }
inline s32 GuiListbox_SelectIndex(Word self, Word a1) { return callVia<s32>(k3_00A9C7C0, game::exe::fn::listbox::selectRow, self, {a1}); }
inline u8* GuiListbox_GetSelectedIndex(Word self) { return callVia<u8*>(k3_00A9C920, game::exe::fn::listbox::selectedRow, self); }
inline GuiListbox* GuiListbox_Clear(Word self) { return callVia<GuiListbox*>(k3_00A9CDC0, game::exe::fn::hud::BSP_GuiListbox_Clear, self); }
inline s32 GuiManager_SetEnabled(Word self, Word a1) { return callVia<s32>(k3_00AA0E00, game::exe::fn::guiManager::setEnabled, self, {a1}); }
inline s32 GuiManager_SetPointerVisible(Word self, Word a1) { return callVia<s32>(k3_00AA0E50, game::exe::fn::hud::BSP_GuiManager_SetPointerVisible, self, {a1}); }
inline s32 GuiText_SetEllipsizedSource(Word self, Word ebx_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::hud::BSP_GuiText_SetEllipsizedSource, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return callVia<char*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_DestroyStorage(Word self) { return callVia<s32>(k3_0041DD20, game::exe::fn::other::BSP_NativeString_DestroyStorage, self); }
inline s32 NativeString_AssignCString(Word self, Word a1) { return callVia<s32>(k3_0041E350, game::exe::fn::other::BSP_NativeString_AssignCString, self, {a1}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline MenuPromptScreen* MenuPromptScreen_GetSingleton(Word self) { return callVia<MenuPromptScreen*>(k3_00425D10, game::exe::fn::mission::promptScreen, self); }
inline u32 function_4B5800(Word self) { return callVia<u32>(k3_004B5800, game::exe::fn::other::fn_4B5800, self); }
inline Object_12* function_4BCD20(Word self, Word a1) { return callVia<Object_12*>(k3_004BCD20, game::exe::fn::network::fn_4BCD20, self, {a1}); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return callVia<GuiManager*>(k3_004C12B0, game::exe::fn::gui::managerOf, self); }
inline bool FrontEnd_ActionEdgeOrRepeat(Word self, Word a1) { return callVia<bool>(k3_004D92B0, game::exe::fn::input::actionRepeats, self, {a1}); }
inline s32 MenuPromptScreen_Raise(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11) { return callVia<s32>(k3_00531B00, game::exe::fn::menuPromptScreen::raise, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11}); }
inline s32 MainMenuCommandBar_Rebuild(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11, Word a12, Word a13, Word a14, Word a15) { return callVia<s32>(k3_0054B530, game::exe::fn::hud::BSP_MainMenuCommandBar_Rebuild, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15}); }
inline s32 LeaderboardsScreen_GetSelectedRow(Word self) { return callVia<s32>(k3_00561300, game::exe::fn::other::BSP_LeaderboardsScreen_GetSelectedRow, self); }
inline s32* function_561510(Word self, Word a1) { return callVia<s32*>(k3_00561510, game::exe::fn::network::fn_561510, self, {a1}); }
inline s32 LeaderboardsScreen_ShowSelectedBoardName(Word self) { return callVia<s32>(k3_00561660, game::exe::fn::other::BSP_LeaderboardsScreen_ShowSelectedBoardName, self); }
inline s32 LeaderboardsScreen_MoveSelection(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00561860, game::exe::fn::other::BSP_LeaderboardsScreen_MoveSelection, self, {a1, a2, a3, a4}); }
inline s32 LeaderboardsScreen_SyncSelection(Word self, Word a1) { return callVia<s32>(k3_00561AD0, game::exe::fn::other::BSP_LeaderboardsScreen_SyncSelection, self, {a1}); }
inline s32 LeaderboardsScreen_FillRows(Word self) { return callVia<s32>(k3_00561EB0, game::exe::fn::other::BSP_LeaderboardsScreen_FillRows, self); }
inline u8* LeaderboardsScreen_ReturnToMenu(Word self) { return callVia<u8*>(k3_005629A0, game::exe::fn::hud::BSP_LeaderboardsScreen_ReturnToMenu, self); }
inline s32 MultiMenu_SetLimboState(Word self, Word a1) { return callVia<s32>(k3_005635F0, game::exe::fn::hud::BSP_MultiMenu_SetLimboState, self, {a1}); }
inline s32 function_563760(Word self, Word a1) { return callVia<s32>(k3_00563760, game::exe::fn::network::fn_563760, self, {a1}); }
inline s32 LeaderboardsScreen_ResetRows(Word self) { return callVia<s32>(k3_00564E70, game::exe::fn::other::BSP_LeaderboardsScreen_ResetRows, self); }
inline u8* LeaderboardsScreen_CycleFilter(Word self, Word ebx_) { return callWith<u8*>(game::exe::fn::other::BSP_LeaderboardsScreen_CycleFilter, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline bool MainMenu_CheckAccountGate(Word self) { return callVia<bool>(k3_00585810, game::exe::fn::hud::BSP_MainMenu_CheckAccountGate, self); }
inline bool MainMenu_CheckConnectionGate(Word ebx_) { return callWith<bool>(game::exe::fn::hud::BSP_MainMenu_CheckConnectionGate, {{&Cpu::ebx, ebx_}}, {}); }
inline s32 GuiScroller_SetAutoScroll(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00683300, game::exe::fn::hud::BSP_GuiScroller_SetAutoScroll, self, {a1, a2, a3}); }
inline s32 GuiScroller_Update(Word self, Word a1) { return callVia<s32>(k3_00683820, game::exe::fn::hud::BSP_GuiScroller_Update, self, {a1}); }
inline s32 GuiScroller_BeginThumbDrag(Word self) { return callVia<s32>(k3_00683A40, game::exe::fn::hud::BSP_GuiScroller_BeginThumbDrag, self); }
}
