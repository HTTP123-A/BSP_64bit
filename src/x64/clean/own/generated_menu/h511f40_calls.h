#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h511f40_types.h"

namespace game::h511f40 {
constexpr u32 kText_FE_taclib_movies_help = game::exe::var::text::FE_taclib_movies_help;   // "FE.taclib_movies_help"
constexpr u32 kText_FE_taclib_movies_title = game::exe::var::text::FE_taclib_movies_title;   // "FE.taclib_movies_title"
constexpr u32 kText_FE_taclib_navalacademy_help = game::exe::var::text::FE_taclib_navalacademy_help;   // "FE.taclib_navalacademy_help"
constexpr u32 kText_FE_taclib_navalacademy_title = game::exe::var::text::FE_taclib_navalacademy_title;   // "FE.taclib_navalacademy_title"
constexpr u32 kText_FE_taclib_noseart_help = game::exe::var::text::FE_taclib_noseart_help;   // "FE.taclib_noseart_help"
constexpr u32 kText_FE_taclib_noseart_title = game::exe::var::text::FE_taclib_noseart_title;   // "FE.taclib_noseart_title"
constexpr u32 kText_FE_taclib_orderofbattle_help = game::exe::var::text::FE_taclib_orderofbattle_help;   // "FE.taclib_orderofbattle_help"
constexpr u32 kText_FE_taclib_orderofbattle_title = game::exe::var::text::FE_taclib_orderofbattle_title;   // "FE.taclib_orderofbattle_title"
constexpr u32 kText_FE_taclib_personalachievements_help = game::exe::var::text::FE_taclib_personalachievements_help;   // "FE.taclib_personalachievements_help"
constexpr u32 kText_FE_taclib_personalachievements_title = game::exe::var::text::FE_taclib_personalachievements_title;   // "FE.taclib_personalachievements_title"
constexpr u32 kText_FE_taclib_powerups_help = game::exe::var::text::FE_taclib_powerups_help;   // "FE.taclib_powerups_help"
constexpr u32 kText_FE_taclib_powerups_title = game::exe::var::text::FE_taclib_powerups_title;   // "FE.taclib_powerups_title"
constexpr u32 kText_FE_taclib_unitsweapons_help = game::exe::var::text::FE_taclib_unitsweapons_help;   // "FE.taclib_unitsweapons_help"
constexpr u32 kText_FE_taclib_unitsweapons_title = game::exe::var::text::FE_taclib_unitsweapons_title;   // "FE.taclib_unitsweapons_title"
constexpr u32 kText_FE_taclib_unlocks_help = game::exe::var::text::FE_taclib_unlocks_help;   // "FE.taclib_unlocks_help"
constexpr u32 kText_INFO_box_Group = game::exe::var::text::INFO_box_Group;   // "INFO_box_Group"
constexpr u32 kText_Item_Group = game::exe::var::text::Item_Group;   // "Item_Group"
constexpr u32 kText_MainListbox_Text = game::exe::var::text::MainListbox_Text;   // "MainListbox_Text"
constexpr u32 kText_Nem_sikerult_vegrehajtani_a_luaLoadContr = game::exe::var::text::Nem_sikerult_vegrehajtani_a_luaLoadContr;   // "Nem sikerult vegrehajtani a luaLoadControlFunctionNames() lua parancsot a GIAchievements-ben."
constexpr u32 kText_globals_3dview = game::exe::var::text::globals_3dview;   // "globals.3dview"
constexpr u32 kText_globals_back = game::exe::var::text::globals_back;   // "globals.back"
constexpr u32 kText_globals_cancel = game::exe::var::text::globals_cancel;   // "globals.cancel"
constexpr u32 kText_globals_navigate = game::exe::var::text::globals_navigate;   // "globals.navigate"
constexpr u32 kText_globals_playmovie = game::exe::var::text::globals_playmovie;   // "globals.playmovie"
constexpr u32 kText_globals_scroll_menu = game::exe::var::text::globals_scroll_menu;   // "globals.scroll_menu"
constexpr u32 kText_globals_select = game::exe::var::text::globals_select;   // "globals.select"
constexpr u32 kText_icon_big_BG2_Icon = game::exe::var::text::icon_big_BG2_Icon;   // "icon_big_BG2_Icon"
constexpr u32 kText_icon_big_BG_Icon = game::exe::var::text::icon_big_BG_Icon;   // "icon_big_BG_Icon"
constexpr u32 kText_keret_Framebox = game::exe::var::text::keret_Framebox;   // "keret_Framebox"
constexpr u32 kText_lock_Icon = game::exe::var::text::lock_Icon;   // "lock_Icon"
constexpr u32 kText_luaLoadControlFunctionNames = game::exe::var::text::luaLoadControlFunctionNames;   // "luaLoadControlFunctionNames()"
constexpr u32 kText_luaLoadControlFunctionNames_lua_parancs = game::exe::var::text::luaLoadControlFunctionNames_lua_parancs;   // "luaLoadControlFunctionNames() lua parancs vegrehajtva a a GIAchievements-ben."
constexpr u32 kText_pic_BG_Icon = game::exe::var::text::pic_BG_Icon;   // "pic_BG_Icon"
constexpr u32 kText_pic_Hide_Icon = game::exe::var::text::pic_Hide_Icon;   // "pic_Hide_Icon"
constexpr u32 kText_video_Movie = game::exe::var::text::video_Movie;   // "video_Movie"
inline Ref<Object_5>& g_E188A8 = global<Ref<Object_5>>(game::exe::var::theGame);
inline Ref<MainMenuCommandBar>& g_E1930C = global<Ref<MainMenuCommandBar>>(game::exe::var::helpBar);
namespace exe {
inline s32 GuiListbox_SetListener(Word self, Word a1) { return callVia<s32>(k3_00A9AC40, game::exe::fn::hud::BSP_GuiListbox_SetListener, self, {a1}); }
inline s32 GuiListbox_ClearRows(Word self) { return callVia<s32>(k3_00A9BEC0, game::exe::fn::hud::BSP_GuiListbox_ClearRows, self); }
inline s32 GuiListbox_SelectIndex(Word self, Word a1) { return callVia<s32>(k3_00A9C7C0, game::exe::fn::listbox::selectRow, self, {a1}); }
inline s32 GuiWidget_GetSize(Word self) { return callVia<s32>(k3_00AA6740, game::exe::fn::hud::BSP_GuiWidget_GetSize, self); }
inline Vec3* GuiWidget_GetResolvedPosition(Word self, Word a1) { return callVia<Vec3*>(k3_00AA6750, game::exe::fn::widget::place, self, {a1}); }
inline float* GuiWidget_GetLocalPosition(Word self) { return callVia<float*>(k3_00AA67F0, game::exe::fn::hud::BSP_GuiWidget_GetLocalPosition, self); }
inline s32 GuiWidget_SetListenerFields(Word self, Word a1, Word a2) { return callVia<s32>(k3_00AA6BC0, game::exe::fn::menu::setListener, self, {a1, a2}); }
inline s32 GuiWidget_SetLocalX(Word self, Word a1) { return callVia<s32>(k3_00AA78D0, game::exe::fn::hud::BSP_GuiWidget_SetLocalX, self, {a1}); }
inline GuiWidget* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return callVia<GuiWidget*>(k3_00AA7E00, game::exe::fn::widget::findChild, self, {a1, a2}); }
inline s32 GuiWidget_SetResolvedPosition(Word self, Word a1) { return callVia<s32>(k3_00AA8240, game::exe::fn::widget::setPlace, self, {a1}); }
inline s32 GuiWidget_CloneSubtree(Word self, Word a1) { return callVia<s32>(k3_00AAB4C0, game::exe::fn::widget::clone, self, {a1}); }
inline s32 Renderer_SetObservedSynchronizationMode(Word a1) { return callVia<s32>(k3_00B33AC0, game::exe::fn::render::BSP_Renderer_SetObservedSynchronizationMode, 0, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00BD1510, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, self, {a1, a2, a3}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return callVia<char*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 function_4254B0(Word a1) { return call<s32>(game::exe::fn::planes::complain, 0, {a1}); }
inline s32 VehicleClassRegistry_ResetIndexTables(Word self) { return callVia<s32>(k3_004356F0, game::exe::fn::other::BSP_VehicleClassRegistry_ResetIndexTables, self); }
inline VehicleClassRegistry* VehicleClassRegistry_GetSingleton(Word self) { return callVia<VehicleClassRegistry*>(k3_00437F50, game::exe::fn::mission::unitClasses, self); }
inline s32 TacticalLibraryScreen_ResetOrderState(Word self) { return callVia<s32>(k3_004F8FA0, game::exe::fn::tacticalLibraryScreen::resetOrderState, self); }
inline s32 TacticalLibraryEntries_FindIndexById(Word a1, Word a2) { return callVia<s32>(k3_004FAAC0, game::exe::fn::other::BSP_TacticalLibraryEntries_FindIndexById, 0, {a1, a2}); }
inline s32 TacticalLibraryScreen_BuildEntryIndex(Word self) { return callVia<s32>(k3_004FAC50, game::exe::fn::other::BSP_TacticalLibraryScreen_BuildEntryIndex, self); }
inline s32 TacticalLibraryScreen_SetMapsAvailable(Word self, Word a1) { return callVia<s32>(k3_004FBE90, game::exe::fn::other::BSP_TacticalLibraryScreen_SetMapsAvailable, self, {a1}); }
inline s32 TacticalLibraryScreen_SelectInitialEntry() { return callVia<s32>(k3_004FC8C0, game::exe::fn::app::BSP_TacticalLibraryScreen_SelectInitialEntry, 0); }
inline s32 TacticalLibraryScreen_ShowUnlocksPage(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::other::BSP_TacticalLibraryScreen_ShowUnlocksPage, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 TacticalLibraryScreen_ShowOrderOfBattlePage(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::other::BSP_TacticalLibraryScreen_ShowOrderOfBattlePage, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 TacticalLibraryScreen_BuildUnlocksList(Word self) { return callVia<s32>(k3_005001A0, game::exe::fn::other::BSP_TacticalLibraryScreen_BuildUnlocksList, self); }
inline s32 TacticalLibraryScreen_BuildMovieList(Word self) { return callVia<s32>(k3_00500450, game::exe::fn::other::BSP_TacticalLibraryScreen_BuildMovieList, self); }
inline s32 TacticalLibraryScreen_BuildNoseArtList(Word self) { return callVia<s32>(k3_00500640, game::exe::fn::other::BSP_TacticalLibraryScreen_BuildNoseArtList, self); }
inline s32 TacticalLibraryScreen_BuildUnitsWeaponsList(Word self) { return callVia<s32>(k3_00500860, game::exe::fn::weapons::BSP_TacticalLibraryScreen_BuildUnitsWeaponsList, self); }
inline s32 TacticalLibraryScreen_BuildPowerUpList(Word self) { return callVia<s32>(k3_00500E90, game::exe::fn::other::BSP_TacticalLibraryScreen_BuildPowerUpList, self); }
inline s32 TacticalLibraryScreen_BuildAcademyList(Word self) { return callVia<s32>(k3_005010C0, game::exe::fn::other::BSP_TacticalLibraryScreen_BuildAcademyList, self); }
inline s32 TacticalLibraryScreen_BuildAchievementsList(Word self) { return callVia<s32>(k3_005012F0, game::exe::fn::other::BSP_TacticalLibraryScreen_BuildAchievementsList, self); }
inline s32 TacticalLibraryScreen_LoadDownloadableClasses(Word self) { return callVia<s32>(k3_005021E0, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadDownloadableClasse, self); }
inline s32 TacticalLibraryPreview_SetupEnvironment(Word self) { return callVia<s32>(k3_00502480, game::exe::fn::other::BSP_TacticalLibraryPreview_SetupEnvironment, self); }
inline s32 TacticalLibraryScreen_BuildOrderOfBattleList(Word self) { return callVia<s32>(k3_00506660, game::exe::fn::other::BSP_TacticalLibraryScreen_BuildOrderOfBattleList, self); }
inline s32 TacticalLibraryScreen_BuildMapEntries(Word self) { return callVia<s32>(k3_00509DE0, game::exe::fn::other::BSP_TacticalLibraryScreen_BuildMapEntries, self); }
inline s32 TacticalLibraryScreen_ClearList(Word self, Word a1, Word a2) { return callVia<s32>(k3_0050D900, game::exe::fn::other::BSP_TacticalLibraryScreen_ClearList, self, {a1, a2}); }
inline s32 TacticalLibraryScreen_OpenEntryAsUnlocks(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0050E3C0, game::exe::fn::other::BSP_TacticalLibraryScreen_OpenEntryAsUnlocks, self, {a1, a2, a3}); }
inline s32 TacticalLibraryScreen_OpenEntryAsOrderOfBattle(Word self, Word a1, Word a2) { return callVia<s32>(k3_0050EF80, game::exe::fn::other::BSP_TacticalLibraryScreen_OpenEntryAsOrderOfBatt, self, {a1, a2}); }
inline s32 TacticalLibraryScreen_SelectOrderOfBattleSide(Word self, Word a1) { return callVia<s32>(k3_00511BF0, game::exe::fn::other::BSP_TacticalLibraryScreen_SelectOrderOfBattleSid, self, {a1}); }
inline s32 FrontEndFrame_Select(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00518D60, game::exe::fn::app::BSP_FrontEndFrame_Select, self, edx_, {a1, a2}); }
inline s32 MainMenuCommandBar_SetHelpLine(Word self, Word a1) { return callVia<s32>(k3_0054A0C0, game::exe::fn::hud::BSP_MainMenuCommandBar_SetHelpLine, self, {a1}); }
inline s32 MainMenuCommandBar_Rebuild(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11, Word a12, Word a13, Word a14, Word a15) { return callVia<s32>(k3_0054B530, game::exe::fn::hud::BSP_MainMenuCommandBar_Rebuild, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15}); }
inline s32 LuaMachine_RunString(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_006B8AD0, game::exe::fn::script::BSP_LuaMachine_RunString, self, {a1, a2, a3, a4}); }
}
}
