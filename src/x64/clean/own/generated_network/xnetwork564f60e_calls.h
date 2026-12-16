// xnetwork564f60e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork564f60e_types.h"

namespace game::xnetwork564f60e {
constexpr u32 kTable_bad_alloc_std = 0xD6923C;   // table of functions
constexpr u32 kText_FE_error_while_reading_leaderboard = 0xCEEB3C;   // "FE.error_while_reading_leaderboard"
constexpr u32 kText_FE_leaderboards_cantaccess = 0xCEEB20;   // "FE.leaderboards_cantaccess"
constexpr u32 kText_FE_multi_createdroprate = 0xCEED10;   // "FE.multi_createdroprate"
constexpr u32 kText_FE_multi_createrankmax = 0xCEED28;   // "FE.multi_createrankmax"
constexpr u32 kText_FE_multi_createrankmin = 0xCEED44;   // "FE.multi_createrankmin"
constexpr u32 kText_FE_pc_multi_liveerrorduplicate = 0xCEEB60;   // "FE_pc.multi_liveerrorduplicate"
constexpr u32 kText_FE_toggle_filter = 0xCEEB98;   // "FE.toggle_filter"
constexpr u32 kText_globals_back = 0xCEB3A8;   // "globals.back"
constexpr u32 kText_globals_navigate = 0xCEB394;   // "globals.navigate"
constexpr u32 kText_globals_scroll_menu = 0xCEB3FC;   // "globals.scroll_menu"
constexpr u32 kText_globals_showgamercard = 0xCEEB80;   // "globals.showgamercard"
inline s32* const table_E086B4 = &global<s32>(0xE086B4);
inline s32& g_E086C0 = global<s32>(0xE086C0);
inline Ref<FrontEnd>& g_E188A8 = global<Ref<FrontEnd>>(0xE188A8);
inline Ref<MainMenuCommandBar>& g_E1930C = global<Ref<MainMenuCommandBar>>(0xE1930C);
inline s32& g_E19430 = global<s32>(0xE19430);
inline Ref<Object_6>& g_E19468 = global<Ref<Object_6>>(0xE19468);
inline s32& g_E1946C = global<s32>(0xE1946C);
inline Ref<Object_8>& g_E19698 = global<Ref<Object_8>>(0xE19698);
inline Ref<Object_24>& g_F8A2FC = global<Ref<Object_24>>(0xF8A2FC);
inline Ref<XenonSystemManager>& g_F8ABE8 = global<Ref<XenonSystemManager>>(0xF8ABE8);
namespace exe {
inline s32 XenonSystemManager_GetActiveUserSlot(Word self) { return callVia<s32>(k3_00A3EAC0, 0xA3EAC0, self); }
inline u64 XenonSystemManager_GetActiveXuid(Word self) { callVia<u32>(k3_00A3EB00, 0xA3EB00, self); return bothWords(); }
inline u8* function_A4D440(Word a1, Word a2, Word a3) { return call<u8*>(0xA4D440, 0, {a1, a2, a3}); }
inline u8* GuiListbox_SelectRow(Word self, Word a1) { return call<u8*>(0xA9C740, self, {a1}); }
inline s32 GuiListbox_SelectIndex(Word self, Word a1) { return call<s32>(0xA9C7C0, self, {a1}); }
inline u8* GuiListbox_GetSelectedIndex(Word self) { return call<u8*>(0xA9C920, self); }
inline GuiListbox* GuiListbox_Clear(Word self) { return call<GuiListbox*>(0xA9CDC0, self); }
inline s32 GuiManager_SetEnabled(Word self, Word a1) { return call<s32>(0xAA0E00, self, {a1}); }
inline s32 GuiManager_SetPointerVisible(Word self, Word a1) { return call<s32>(0xAA0E50, self, {a1}); }
inline Vec3* GuiWidget_GetResolvedPosition(Word self, Word a1) { return call<Vec3*>(0xAA6750, self, {a1}); }
inline s32 GuiWidget_SetResolvedPosition(Word self, Word a1) { return call<s32>(0xAA8240, self, {a1}); }
inline GuiWidget* GuiWidget_CloneSubtree(Word self, Word a1) { return call<GuiWidget*>(0xAAB4C0, self, {a1}); }
inline s32 GuiText_SetEllipsizedSource(Word self, Word ebx_, Word a1, Word a2, Word a3) { return callWith<s32>(0xABB000, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3}); }
inline s32 GuiText_SetLocalisedCString(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(0xABBE50, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 exception(Word self, Word a1) { return call<s32>(0xBF6340, self, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return call<char*>(0x419CC0, self); }
inline s32 NativeString_DestroyStorage(Word self) { return callVia<s32>(k3_0041DD20, 0x41DD20, self); }
inline s32 NativeString_AssignCString(Word self, Word a1) { return callVia<s32>(k3_0041E350, 0x41E350, self, {a1}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline MenuPromptScreen* MenuPromptScreen_GetSingleton(Word self) { return call<MenuPromptScreen*>(0x425D10, self); }
inline u32 function_4B5800(Word self) { return call<u32>(0x4B5800, self); }
inline s32 Game_CancelLeaderboardRead(Word self) { return callVia<s32>(k3_004BC7F0, 0x4BC7F0, self); }
inline Object_12* function_4BCD20(Word self, Word a1) { return callVia<Object_12*>(k3_004BCD20, 0x4BCD20, self, {a1}); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return call<GuiManager*>(0x4C12B0, self); }
inline bool FrontEnd_ActionEdgeOrRepeat(Word self, Word a1) { return call<bool>(0x4D92B0, self, {a1}); }
inline s32 Game_CompleteLeaderboardRead(Word self) { return call<s32>(0x4DD7C0, self); }
inline s32 MenuPromptScreen_Raise(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11) { return callVia<s32>(k3_00531B00, 0x531B00, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11}); }
inline s32 MainMenuCommandBar_Rebuild(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11, Word a12, Word a13, Word a14, Word a15) { return call<s32>(0x54B530, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15}); }
inline s32 LeaderboardsScreen_GetSelectedRow(Word self) { return callVia<s32>(k3_00561300, 0x561300, self); }
inline s32* function_561510(Word self, Word a1) { return callVia<s32*>(k3_00561510, 0x561510, self, {a1}); }
inline s32 LeaderboardsScreen_ShowSelectedBoardName(Word self) { return call<s32>(0x561660, self); }
inline s32 LeaderboardsScreen_MoveSelection(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00561860, 0x561860, self, {a1, a2, a3, a4}); }
inline s32 LeaderboardsScreen_SyncSelection(Word self, Word a1) { return callVia<s32>(k3_00561AD0, 0x561AD0, self, {a1}); }
inline s32 LeaderboardsScreen_FillRows(Word self) { return callVia<s32>(k3_00561EB0, 0x561EB0, self); }
inline u8* LeaderboardsScreen_ReturnToMenu(Word self) { return call<u8*>(0x5629A0, self); }
inline s32 MultiMenu_SetLimboState(Word self, Word a1) { return call<s32>(0x5635F0, self, {a1}); }
inline s32 function_563760(Word self, Word a1) { return callVia<s32>(k3_00563760, 0x563760, self, {a1}); }
inline s32 LeaderboardsScreen_ResetRows(Word self) { return call<s32>(0x564E70, self); }
inline u8* LeaderboardsScreen_CycleFilter(Word self, Word ebx_) { return callWith<u8*>(0x5650C0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline bool MainMenu_CheckAccountGate(Word self) { return callVia<bool>(k3_00585810, 0x585810, self); }
inline bool MainMenu_CheckConnectionGate(Word ebx_) { return callWith<bool>(0x585B40, {{&Cpu::ebx, ebx_}}, {}); }
inline s32 GuiScroller_SetAutoScroll(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00683300, 0x683300, self, {a1, a2, a3}); }
inline s32 GuiScroller_SetScrollRange(Word self, Word a1) { return callVia<s32>(k3_006834A0, 0x6834A0, self, {a1}); }
inline s32 GuiScroller_Update(Word self, Word a1) { return callVia<s32>(k3_00683820, 0x683820, self, {a1}); }
inline s32 GuiScroller_BeginThumbDrag(Word self) { return callVia<s32>(k3_00683A40, 0x683A40, self); }
}
}
