#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h511f40_types.h"

namespace game::h511f40 {
constexpr u32 kText_FE_taclib_movies_help = 0xCEC004;   // "FE.taclib_movies_help"
constexpr u32 kText_FE_taclib_movies_title = 0xCEC01C;   // "FE.taclib_movies_title"
constexpr u32 kText_FE_taclib_navalacademy_help = 0xCEBF68;   // "FE.taclib_navalacademy_help"
constexpr u32 kText_FE_taclib_navalacademy_title = 0xCEBF84;   // "FE.taclib_navalacademy_title"
constexpr u32 kText_FE_taclib_noseart_help = 0xCEBE90;   // "FE.taclib_noseart_help"
constexpr u32 kText_FE_taclib_noseart_title = 0xCEBEA8;   // "FE.taclib_noseart_title"
constexpr u32 kText_FE_taclib_orderofbattle_help = 0xCEBED8;   // "FE.taclib_orderofbattle_help"
constexpr u32 kText_FE_taclib_orderofbattle_title = 0xCEB440;   // "FE.taclib_orderofbattle_title"
constexpr u32 kText_FE_taclib_personalachievements_help = 0xCEBFA4;   // "FE.taclib_personalachievements_help"
constexpr u32 kText_FE_taclib_personalachievements_title = 0xCEBFC8;   // "FE.taclib_personalachievements_title"
constexpr u32 kText_FE_taclib_powerups_help = 0xCEBF34;   // "FE.taclib_powerups_help"
constexpr u32 kText_FE_taclib_powerups_title = 0xCEBF4C;   // "FE.taclib_powerups_title"
constexpr u32 kText_FE_taclib_unitsweapons_help = 0xCEBEF8;   // "FE.taclib_unitsweapons_help"
constexpr u32 kText_FE_taclib_unitsweapons_title = 0xCEBF14;   // "FE.taclib_unitsweapons_title"
constexpr u32 kText_FE_taclib_unlocks_help = 0xCEBEC0;   // "FE.taclib_unlocks_help"
constexpr u32 kText_INFO_box_Group = 0xCEB220;   // "INFO_box_Group"
constexpr u32 kText_Item_Group = 0xCEC054;   // "Item_Group"
constexpr u32 kText_MainListbox_Text = 0xCEC040;   // "MainListbox_Text"
constexpr u32 kText_Nem_sikerult_vegrehajtani_a_luaLoadContr = 0xCEC0B0;   // "Nem sikerult vegrehajtani a luaLoadControlFunctionNames() lua parancsot a GIAchievements-ben."
constexpr u32 kText_globals_3dview = 0xCEB430;   // "globals.3dview"
constexpr u32 kText_globals_back = 0xCEB3A8;   // "globals.back"
constexpr u32 kText_globals_cancel = 0xCEBE80;   // "globals.cancel"
constexpr u32 kText_globals_navigate = 0xCEB394;   // "globals.navigate"
constexpr u32 kText_globals_playmovie = 0xCEBFF0;   // "globals.playmovie"
constexpr u32 kText_globals_scroll_menu = 0xCEB3FC;   // "globals.scroll_menu"
constexpr u32 kText_globals_select = 0xCEB3EC;   // "globals.select"
constexpr u32 kText_icon_big_BG2_Icon = 0xCEBE48;   // "icon_big_BG2_Icon"
constexpr u32 kText_icon_big_BG_Icon = 0xCEBE5C;   // "icon_big_BG_Icon"
constexpr u32 kText_keret_Framebox = 0xCEBE38;   // "keret_Framebox"
constexpr u32 kText_lock_Icon = 0xCEBE2C;   // "lock_Icon"
constexpr u32 kText_luaLoadControlFunctionNames = 0xCEC110;   // "luaLoadControlFunctionNames()"
constexpr u32 kText_luaLoadControlFunctionNames_lua_parancs = 0xCEC060;   // "luaLoadControlFunctionNames() lua parancs vegrehajtva a a GIAchievements-ben."
constexpr u32 kText_pic_BG_Icon = 0xCEBE70;   // "pic_BG_Icon"
constexpr u32 kText_pic_Hide_Icon = 0xCEBE10;   // "pic_Hide_Icon"
constexpr u32 kText_video_Movie = 0xCEBE20;   // "video_Movie"
inline Ref<Object_5>& g_E188A8 = global<Ref<Object_5>>(0xE188A8);
inline Ref<MainMenuCommandBar>& g_E1930C = global<Ref<MainMenuCommandBar>>(0xE1930C);
namespace exe {
inline s32 GuiListbox_SetListener(Word self, Word a1) { return callVia<s32>(k3_00A9AC40, 0xA9AC40, self, {a1}); }
inline s32 GuiListbox_ClearRows(Word self) { return callVia<s32>(k3_00A9BEC0, 0xA9BEC0, self); }
inline s32 GuiListbox_SelectIndex(Word self, Word a1) { return call<s32>(0xA9C7C0, self, {a1}); }
inline s32 GuiWidget_GetSize(Word self) { return call<s32>(0xAA6740, self); }
inline Vec3* GuiWidget_GetResolvedPosition(Word self, Word a1) { return call<Vec3*>(0xAA6750, self, {a1}); }
inline float* GuiWidget_GetLocalPosition(Word self) { return call<float*>(0xAA67F0, self); }
inline s32 GuiWidget_SetListenerFields(Word self, Word a1, Word a2) { return callVia<s32>(k3_00AA6BC0, 0xAA6BC0, self, {a1, a2}); }
inline s32 GuiWidget_SetLocalX(Word self, Word a1) { return call<s32>(0xAA78D0, self, {a1}); }
inline GuiWidget* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return call<GuiWidget*>(0xAA7E00, self, {a1, a2}); }
inline s32 GuiWidget_SetResolvedPosition(Word self, Word a1) { return call<s32>(0xAA8240, self, {a1}); }
inline s32 GuiWidget_CloneSubtree(Word self, Word a1) { return call<s32>(0xAAB4C0, self, {a1}); }
inline s32 Renderer_SetObservedSynchronizationMode(Word a1) { return callVia<s32>(k3_00B33AC0, 0xB33AC0, 0, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word a1, Word a2, Word a3) { return call<s32>(0xBD1510, self, {a1, a2, a3}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return call<char*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline s32 function_4254B0(Word a1) { return call<s32>(0x4254B0, 0, {a1}); }
inline s32 VehicleClassRegistry_ResetIndexTables(Word self) { return callVia<s32>(k3_004356F0, 0x4356F0, self); }
inline VehicleClassRegistry* VehicleClassRegistry_GetSingleton(Word self) { return call<VehicleClassRegistry*>(0x437F50, self); }
inline s32 TacticalLibraryScreen_ResetOrderState(Word self) { return call<s32>(0x4F8FA0, self); }
inline s32 TacticalLibraryEntries_FindIndexById(Word a1, Word a2) { return callVia<s32>(k3_004FAAC0, 0x4FAAC0, 0, {a1, a2}); }
inline s32 TacticalLibraryScreen_BuildEntryIndex(Word self) { return callVia<s32>(k3_004FAC50, 0x4FAC50, self); }
inline s32 TacticalLibraryScreen_SetMapsAvailable(Word self, Word a1) { return callVia<s32>(k3_004FBE90, 0x4FBE90, self, {a1}); }
inline s32 TacticalLibraryScreen_SelectInitialEntry() { return callVia<s32>(k3_004FC8C0, 0x4FC8C0, 0); }
inline s32 TacticalLibraryScreen_ShowUnlocksPage(Word self, Word ebx_) { return callWith<s32>(0x4FFD00, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 TacticalLibraryScreen_ShowOrderOfBattlePage(Word self, Word ebx_) { return callWith<s32>(0x4FFF20, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 TacticalLibraryScreen_BuildUnlocksList(Word self) { return call<s32>(0x5001A0, self); }
inline s32 TacticalLibraryScreen_BuildMovieList(Word self) { return call<s32>(0x500450, self); }
inline s32 TacticalLibraryScreen_BuildNoseArtList(Word self) { return callVia<s32>(k3_00500640, 0x500640, self); }
inline s32 TacticalLibraryScreen_BuildUnitsWeaponsList(Word self) { return callVia<s32>(k3_00500860, 0x500860, self); }
inline s32 TacticalLibraryScreen_BuildPowerUpList(Word self) { return call<s32>(0x500E90, self); }
inline s32 TacticalLibraryScreen_BuildAcademyList(Word self) { return call<s32>(0x5010C0, self); }
inline s32 TacticalLibraryScreen_BuildAchievementsList(Word self) { return call<s32>(0x5012F0, self); }
inline s32 TacticalLibraryScreen_LoadDownloadableClasses(Word self) { return callVia<s32>(k3_005021E0, 0x5021E0, self); }
inline s32 TacticalLibraryPreview_SetupEnvironment(Word self) { return call<s32>(0x502480, self); }
inline s32 TacticalLibraryScreen_BuildOrderOfBattleList(Word self) { return callVia<s32>(k3_00506660, 0x506660, self); }
inline s32 TacticalLibraryScreen_BuildMapEntries(Word self) { return callVia<s32>(k3_00509DE0, 0x509DE0, self); }
inline s32 TacticalLibraryScreen_ClearList(Word self, Word a1, Word a2) { return callVia<s32>(k3_0050D900, 0x50D900, self, {a1, a2}); }
inline s32 TacticalLibraryScreen_OpenEntryAsUnlocks(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0050E3C0, 0x50E3C0, self, {a1, a2, a3}); }
inline s32 TacticalLibraryScreen_OpenEntryAsOrderOfBattle(Word self, Word a1, Word a2) { return call<s32>(0x50EF80, self, {a1, a2}); }
inline s32 TacticalLibraryScreen_SelectOrderOfBattleSide(Word self, Word a1) { return callVia<s32>(k3_00511BF0, 0x511BF0, self, {a1}); }
inline s32 FrontEndFrame_Select(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x518D60, self, edx_, {a1, a2}); }
inline s32 MainMenuCommandBar_SetHelpLine(Word self, Word a1) { return call<s32>(0x54A0C0, self, {a1}); }
inline s32 MainMenuCommandBar_Rebuild(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11, Word a12, Word a13, Word a14, Word a15) { return call<s32>(0x54B530, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15}); }
inline s32 LuaMachine_RunString(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_006B8AD0, 0x6B8AD0, self, {a1, a2, a3, a4}); }
}
}
