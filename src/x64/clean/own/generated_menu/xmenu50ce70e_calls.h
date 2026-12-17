// xmenu50ce70e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu50ce70e_types.h"

namespace game::xmenu50ce70e {
constexpr u32 kFunction_TacticalLibraryScreen_StopTutorialMovieCallback = game::exe::fn::other::BSP_TacticalLibraryScreen_StopTutorialMovieCallb;
constexpr u32 kText_BattleShip = game::exe::var::text::BattleShip;   // "BattleShip"
constexpr u32 kText_Cruiser = game::exe::var::text::Cruiser;   // "Cruiser"
constexpr u32 kText_Description = game::exe::var::text::Description;   // "Description"
constexpr u32 kText_Destroyer = game::exe::var::text::Destroyer;   // "Destroyer"
constexpr u32 kText_FE_achievement_secret_desc = game::exe::var::text::FE_achievement_secret_desc;   // "FE.achievement_secret_desc"
constexpr u32 kText_Fighter = game::exe::var::text::Fighter;   // "Fighter"
constexpr u32 kText_GUITextureBackGround = game::exe::var::text::GUITextureBackGround;   // "GUITextureBackGround"
constexpr u32 kText_GUITextureForeGround = game::exe::var::text::GUITextureForeGround;   // "GUITextureForeGround"
constexpr u32 kText_GroupName = game::exe::var::text::GroupName;   // "GroupName"
constexpr u32 kText_HeavyCruiser = game::exe::var::text::HeavyCruiser;   // "HeavyCruiser"
constexpr u32 kText_Name = game::exe::var::text::Name;   // "Name"
constexpr u32 kText_Scripts_datatables_UnitLib_lua = game::exe::var::text::Scripts_datatables_UnitLib_lua;   // "Scripts\datatables\UnitLib.lua"
constexpr u32 kText_Submarine = game::exe::var::text::Submarine;   // "Submarine"
constexpr u32 kText_TorpedoBoat = game::exe::var::text::TorpedoBoat;   // "TorpedoBoat"
constexpr u32 kText_Type = game::exe::var::planes::nameType;   // "Type"
constexpr u32 kText_UnitLib = game::exe::var::text::UnitLib;   // "UnitLib"
constexpr u32 kText_VehicleClass = game::exe::var::text::VehicleClass;   // "VehicleClass"
constexpr u32 kText__0_0_0 = game::exe::var::rdata::rdata_CEBBE0;   // "0_0_0"
constexpr u32 kText_bik = game::exe::var::text::bik;   // ".bik"
constexpr u32 kText_common_icons = game::exe::var::text::common_icons;   // "common/icons/"
constexpr u32 kText_fe_units = game::exe::var::text::fe_units;   // "fe/units/"
constexpr u32 kText_globals_3dview = game::exe::var::text::globals_3dview;   // "globals.3dview"
constexpr u32 kText_globals_back = game::exe::var::text::globals_back;   // "globals.back"
constexpr u32 kText_globals_navigate = game::exe::var::text::globals_navigate;   // "globals.navigate"
constexpr u32 kText_globals_scroll_menu = game::exe::var::text::globals_scroll_menu;   // "globals.scroll_menu"
constexpr u32 kText_icon_big_BG_Icon = game::exe::var::text::icon_big_BG_Icon;   // "icon_big_BG_Icon"
constexpr u32 kText_keret_Framebox = game::exe::var::text::keret_Framebox;   // "keret_Framebox"
constexpr u32 kText_movies_Tutorials = game::exe::var::text::movies_Tutorials;   // "movies/Tutorials/"
inline s32& g_E08874 = global<s32>(game::exe::var::menu::menuState);
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(game::exe::var::theGame);
inline Ref<MainMenuCommandBar>& g_E1930C = global<Ref<MainMenuCommandBar>>(game::exe::var::helpBar);
inline s32& g_E1956C = global<s32>(game::exe::var::data::data_E1956C);
inline Ref<FrontEndManager>& g_E198AC = global<Ref<FrontEndManager>>(game::exe::var::menus::main);
inline Ref<MenuManager>& g_E198B4 = global<Ref<MenuManager>>(game::exe::var::menus::network);
namespace exe {
inline s32 LuaObject_ReadStringField_placed(Word self, Word edx_, const void* arguments) { return callPlaced<s32>(game::exe::fn::script::BSP_LuaObject_ReadStringField_004fdf20, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}}, {}, arguments); }
inline s32 LuaObject_ReadStringField_placed_4FDFD0(Word self, Word edx_, const void* arguments) { return callPlaced<s32>(game::exe::fn::script::BSP_LuaObject_ReadStringField_004fdfd0, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}}, {}, arguments); }
inline s32 LuaObject_ReadStringByIndex_placed(Word self, Word edx_, const void* arguments) { return callPlaced<s32>(game::exe::fn::script::BSP_LuaObject_ReadStringByIndex_004fe1e0, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}}, {}, arguments); }
inline s32 TacticalLibrary_ReadLuaStringField_placed(Word self, Word edx_, const void* arguments) { return callPlaced<s32>(game::exe::fn::script::BSP_TacticalLibrary_ReadLuaStringField, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}}, {}, arguments); }
inline Object_10* GUI_ResolveTextureAndAtlasUV(Word a1, Word a2, Word a3, Word a4) { return callVia<Object_10*>(k3_00AA2660, game::exe::fn::gui::textureOf, 0, {a1, a2, a3, a4}); }
inline Object_50* GuiWidget_GetSize(Word self) { return callVia<Object_50*>(k3_00AA6740, game::exe::fn::hud::BSP_GuiWidget_GetSize, self); }
inline s32 GuiWidget_GetResolvedPosition(Word self, Word a1) { return callVia<s32>(k3_00AA6750, game::exe::fn::widget::place, self, {a1}); }
inline s32 GuiWidget_SetLocalX(Word self, Word a1) { return callVia<s32>(k3_00AA78D0, game::exe::fn::hud::BSP_GuiWidget_SetLocalX, self, {a1}); }
inline s32 GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return callVia<s32>(k3_00AA7E00, game::exe::fn::widget::findChild, self, {a1, a2}); }
inline s32 GuiWidget_SetResolvedPosition(Word self, Word a1) { return callVia<s32>(k3_00AA8240, game::exe::fn::widget::setPlace, self, {a1}); }
inline s32 GuiMovie_Stop(Word self, Word eax_) { return callWith<s32>(game::exe::fn::menu::stopMovie, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 GuiMovie_ForwardPlayerSlot10_Provisional(Word self) { return callVia<s32>(k3_00AAC8C0, game::exe::fn::hud::BSP_GuiMovie_ForwardPlayerSlot10_Provisional, self); }
inline u8 GuiMovie_IsPlaying(Word self) { return callVia<u8>(k3_00AAC8E0, game::exe::fn::menu::moviePlays, self); }
inline s32 GuiMovie_SetSource(Word self, Word a1, Word a2) { return callVia<s32>(k3_00AAE320, game::exe::fn::hud::BSP_GuiMovie_SetSource, self, {a1, a2}); }
inline s32 GuiMovie_Start(Word self) { return callVia<s32>(k3_00AB0EB0, game::exe::fn::guiMovie::start, self); }
inline float TextContext_GetNormalizedTextHeight(Word self) { return callFloatVia(k3_00AB6BD0, game::exe::fn::hud::BSP_TextContext_GetNormalizedTextHeight, self); }
inline s32 GuiText_SetLocalisedCString(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::widget::setText, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 LuaObject_Construct(Word self) { return callVia<s32>(k3_00B65F50, game::exe::fn::luaObject::construct, self); }
inline bool LuaObject_IsNil(Word self) { return callVia<bool>(k3_00B65FB0, game::exe::fn::planes::luaIsNil, self); }
inline u8 LuaObject_IsBoolean(Word self) { return callVia<u8>(k3_00B66000, game::exe::fn::luaObject::isBoolean, self); }
inline u8 LuaObject_GetBoolean(Word self) { return callVia<u8>(k3_00B66250, game::exe::fn::mission::yesNo, self); }
inline s32 LuaObject_GetInteger(Word self) { return callVia<s32>(k3_00B66290, game::exe::fn::scriptArgs::toInteger, self); }
inline s32 LuaObject_GetString(Word self) { return callVia<s32>(k3_00B662B0, game::exe::fn::lua::text, self); }
inline s32 LuaStateOwner_Close(Word self) { return callVia<s32>(k3_00B669A0, game::exe::fn::mission::endScripts, self); }
inline s32 LuaStateOwner_Construct(Word self) { return callVia<s32>(k3_00B66BD0, game::exe::fn::mission::constructScripts, self); }
inline s32 LuaObject_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00B66FA0, game::exe::fn::luaObject::copyConstruct, self, {a1}); }
inline s32 LuaObject_Assign(Word self, Word a1) { return callVia<s32>(k3_00B67690, game::exe::fn::mission::valueAssign, self, {a1}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 LuaObject_GetByIndex(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67720, game::exe::fn::lua::byIndex, self, {a1, a2}); }
inline s32 LuaObject_GetByName(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67800, game::exe::fn::lua::byName, self, {a1, a2}); }
inline char* LuaStateOwner_GetGlobals(Word self, Word a1) { return callVia<char*>(k3_00B67980, game::exe::fn::lua::globals, self, {a1}); }
inline s32 LuaStateOwner_RunScriptWithOverrides(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B69D40, game::exe::fn::mission::runFile, self, {a1, a2}); }
inline s32 LuaStateOwner_Open(Word self, Word a1) { return callVia<s32>(k3_00B6A020, game::exe::fn::mission::openScripts, self, {a1}); }
inline s32 SizedStoragePool_AllocateBlock(Word self, Word a1, Word a2) { return callVia<s32>(k3_00BD1120, game::exe::fn::other::BSP_SizedStoragePool_AllocateBlock, self, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline u32 stricmp(Word a1, Word a2) { return callVia<u32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
inline s32 function_BF8417(Word a1) { return callVia<s32>(k3_00BF8417, game::exe::fn::other::fn_BF8417, 0, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_DestroyStorage(Word self) { return callVia<s32>(k3_0041DD20, game::exe::fn::other::BSP_NativeString_DestroyStorage, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 NativeString_AssignCString(Word self, Word a1) { return callVia<s32>(k3_0041E350, game::exe::fn::other::BSP_NativeString_AssignCString, self, {a1}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 NativeString_Append(Word self, Word a1) { return callVia<s32>(k3_00425E10, game::exe::fn::other::BSP_NativeString_Append, self, {a1}); }
inline s32 NativeString_FromInt(Word self, Word a1) { return callVia<s32>(k3_004260B0, game::exe::fn::other::BSP_NativeString_FromInt, self, {a1}); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return callVia<String*>(k3_004261A0, game::exe::fn::other::BSP_NativeString_Concat, self, {a1, a2}); }
inline s32 function_441F30(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00441F30, game::exe::fn::other::fn_441F30, self, {a1, a2, a3, a4}); }
inline bool NativeString_LessCaseInsensitive(Word a1, Word a2) { return callVia<bool>(k3_00443D00, game::exe::fn::other::BSP_NativeString_LessCaseInsensitive, 0, {a1, a2}); }
inline s32 STL_CheckedNativeStringVector_Append(Word self, Word a1) { return callVia<s32>(k3_00450540, game::exe::fn::other::STL_CheckedNativeStringVector_Append_00450540, self, {a1}); }
inline s32 STL_CheckedNativeStringVector_EraseRange(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_004954F0, game::exe::fn::other::STL_CheckedNativeStringVector_EraseRange_004954f, self, {a1, a2, a3, a4, a5}); }
inline s32 Game_GetEffectiveGameMode(Word self) { return callVia<s32>(k3_004BCA50, game::exe::fn::session::gameMode, self); }
inline s32 GuiManager_GetOrCreate(Word self) { return callVia<s32>(k3_004C12B0, game::exe::fn::gui::managerOf, self); }
inline s32 FrontEndManager_PushInterfaceRequest(Word self, Word a1, Word a2) { return callVia<s32>(k3_004CC460, game::exe::fn::screen::open, self, {a1, a2}); }
inline u32 function_4F92E0(Word self) { return callVia<u32>(k3_004F92E0, game::exe::fn::other::fn_4F92E0, self); }
inline s32 function_4F9300(Word self, Word a1) { return callVia<s32>(k3_004F9300, game::exe::fn::menu::fn_4F9300, self, {a1}); }
inline s32 function_4F9340(Word self) { return callVia<s32>(k3_004F9340, game::exe::fn::other::fn_4F9340, self); }
inline s32 function_4F9C10(Word self) { return callVia<s32>(k3_004F9C10, game::exe::fn::menu::fn_4F9C10, self); }
inline Object_34* TacticalLibraryView_PreviousEntry(Word self) { return callVia<Object_34*>(k3_004FA8F0, game::exe::fn::other::BSP_TacticalLibraryView_PreviousEntry, self); }
inline Object_36* function_4FA960(Word self) { return callVia<Object_36*>(k3_004FA960, game::exe::fn::menu::fn_4FA960, self); }
inline Object_40* function_4FA9C0(Word self) { return callVia<Object_40*>(k3_004FA9C0, game::exe::fn::menu::fn_4FA9C0, self); }
inline Object_38* TacticalLibraryView_NextEntry(Word self) { return callVia<Object_38*>(k3_004FAA00, game::exe::fn::other::BSP_TacticalLibraryView_NextEntry, self); }
inline u8 VehicleClassLua_IsHeavyCruiser(Word a1) { return callVia<u8>(k3_004FAB40, game::exe::fn::script::BSP_VehicleClassLua_IsHeavyCruiser, 0, {a1}); }
inline s32 TacticalLibrary_FindEntryById(Word self, Word a1) { return callVia<s32>(k3_004FB090, game::exe::fn::other::BSP_TacticalLibrary_FindEntryById, self, {a1}); }
inline s32 GuiWidget_SetUniformScale(Word self, Word a1) { return callVia<s32>(k3_004FB9E0, game::exe::fn::hud::BSP_GuiWidget_SetUniformScale, self, {a1}); }
inline s32 function_4FBAD0(Word self, Word a1) { return callVia<s32>(k3_004FBAD0, game::exe::fn::other::fn_4FBAD0, self, {a1}); }
inline s32 TacticalLibraryCarousel_StepBack(Word self) { return callVia<s32>(k3_004FC720, game::exe::fn::other::BSP_TacticalLibraryCarousel_StepBack, self); }
inline s32 TacticalLibraryCarousel_StepForward(Word self) { return callVia<s32>(k3_004FC7A0, game::exe::fn::other::BSP_TacticalLibraryCarousel_StepForward, self); }
inline s32 TacticalLibraryEntry_Destruct(Word self) { return callVia<s32>(k3_004FD1D0, game::exe::fn::other::BSP_TacticalLibraryEntry_Destruct, self); }
inline s32 VehicleClassLua_GetType(Word a1, Word a2) { return callVia<s32>(k3_004FD7C0, game::exe::fn::script::BSP_VehicleClassLua_GetType, 0, {a1, a2}); }
inline s32 TacticalLibraryScreen_ShowUnlocksPage(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::other::BSP_TacticalLibraryScreen_ShowUnlocksPage, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 TacticalLibraryScreen_ShowOrderOfBattlePage(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::other::BSP_TacticalLibraryScreen_ShowOrderOfBattlePage, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 AwardRecord_DestroyActualStorage(Word self) { return callVia<s32>(k3_00501FA0, game::exe::fn::other::BSP_AwardRecord_DestroyActualStorage, self); }
inline s32 AwardRecord_Destroy(Word self) { return callVia<s32>(k3_005020A0, game::exe::fn::other::BSP_AwardRecord_Destroy, self); }
inline s32 TacticalLibraryScreen_ShowCurrentEntry(Word self) { return callVia<s32>(k3_00504C60, game::exe::fn::other::BSP_TacticalLibraryScreen_ShowCurrentEntry, self); }
inline s32 function_504FF0() { return callVia<s32>(k3_00504FF0, game::exe::fn::menu::fn_504FF0, 0); }
inline s32 TMPL_Rec2C_DestroyRange(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_005052B0, game::exe::fn::other::TMPL_Rec2C_DestroyRange_005052b0, self, edx_, {a1, a2}); }
inline Object_15* STL_LibraryEntryVector_At(Word self, Word ebx_, Word ebp_, Word a1) { return callWith<Object_15*>(game::exe::fn::other::STL_LibraryEntryVector_At_005056c0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}, {&Cpu::ebp, ebp_}}, {a1}); }
inline s32 function_505DE0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00505DE0, game::exe::fn::menu::fn_505DE0, self, {a1, a2, a3, a4, a5}); }
inline s32 TMPL_Rec2C_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00505F10, game::exe::fn::other::TMPL_Rec2C_CopyConstruct_00505f10, self, {a1}); }
inline s32 AwardRecord_Construct(Word self) { return callVia<s32>(k3_00506270, game::exe::fn::other::BSP_AwardRecord_Construct, self); }
inline s32 TacticalLibraryScreen_ShowCurrentEntryDetail(Word self) { return callVia<s32>(k3_00506550, game::exe::fn::other::BSP_TacticalLibraryScreen_ShowCurrentEntryDetail, self); }
inline s32 StringVector_Assign(Word self, Word a1) { return callVia<s32>(k3_00506C80, game::exe::fn::other::BSP_StringVector_Assign, self, {a1}); }
inline s32 function_507020(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_00507020, game::exe::fn::other::fn_507020, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_5096B0(Word a1, Word a2, Word a3) { return callVia<s32>(k3_005096B0, game::exe::fn::menu::fn_5096B0, 0, {a1, a2, a3}); }
inline s32 function_50A110(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_0050A110, game::exe::fn::menu::fn_50A110, self, {a1, a2, a3, a4, a5}); }
inline s32 function_50A1B0(Word a1, Word a2, Word a3) { return callVia<s32>(k3_0050A1B0, game::exe::fn::other::fn_50A1B0, 0, {a1, a2, a3}); }
inline s32 TacticalLibrary_ReadVehicleClassRow(Word ebx_, Word a1, Word a2, Word a3, Word a4) { return callWith<s32>(game::exe::fn::other::BSP_TacticalLibrary_ReadVehicleClassRow, {{&Cpu::ebx, ebx_}}, {a1, a2, a3, a4}); }
inline s32 function_50AD00(Word self, Word a1) { return callVia<s32>(k3_0050AD00, game::exe::fn::other::fn_50AD00, self, {a1}); }
inline s32 function_50ADF0(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0050ADF0, game::exe::fn::menu::fn_50ADF0, self, {a1, a2, a3}); }
inline s32 AwardTable_ConstructStringRecordPair(Word self, Word a1, Word a2) { return callVia<s32>(k3_0050AE60, game::exe::fn::other::BSP_AwardTable_ConstructStringRecordPair, self, {a1, a2}); }
inline s32 TacticalLibraryScreen_RebuildEntryList(Word self) { return callVia<s32>(k3_0050B440, game::exe::fn::other::BSP_TacticalLibraryScreen_RebuildEntryList, self); }
inline s32 TacticalLibraryScreen_ShowSelectedGroup(Word self) { return callVia<s32>(k3_0050B730, game::exe::fn::other::BSP_TacticalLibraryScreen_ShowSelectedGroup, self); }
inline s32 function_50D810(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0050D810, game::exe::fn::other::fn_50D810, self, {a1, a2, a3}); }
inline s32 TMPL_Rec2CVector_InsertN(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_0050DA40, game::exe::fn::other::TMPL_Rec2CVector_InsertN_0050da40, self, {a1, a2, a3, a4}); }
inline s32 function_50E110(Word self, Word a1) { return callVia<s32>(k3_0050E110, game::exe::fn::other::fn_50E110, self, {a1}); }
inline Object_28* function_50E1C0(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_28*>(k3_0050E1C0, game::exe::fn::other::fn_50E1C0, self, {a1, a2, a3, a4}); }
inline s32 TacticalLibraryScreen_OpenEntryAsUnlocks(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0050E3C0, game::exe::fn::other::BSP_TacticalLibraryScreen_OpenEntryAsUnlocks, self, {a1, a2, a3}); }
inline s32 TacticalLibraryScreen_RefreshEntryDetail(Word self) { return callVia<s32>(k3_00510C20, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail, self); }
inline s32 TacticalLibraryScreen_ToggleView(Word self) { return callVia<s32>(k3_00511B40, game::exe::fn::other::BSP_TacticalLibraryScreen_ToggleView, self); }
inline s32 TacticalLibraryScreen_SelectOrderOfBattleSide(Word self, Word a1) { return callVia<s32>(k3_00511BF0, game::exe::fn::other::BSP_TacticalLibraryScreen_SelectOrderOfBattleSid, self, {a1}); }
inline s32 TacticalLibraryScreen_UpdateTutorialMovie(Word self, Word a1) { return callVia<s32>(k3_00515050, game::exe::fn::other::BSP_TacticalLibraryScreen_UpdateTutorialMovie, self, {a1}); }
inline s32 MainMenuCommandBar_Rebuild(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11, Word a12, Word a13, Word a14, Word a15) { return callVia<s32>(k3_0054B530, game::exe::fn::hud::BSP_MainMenuCommandBar_Rebuild, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15}); }
inline s32 GuiScroller_SetScrollRange(Word self, Word a1) { return callVia<s32>(k3_006834A0, game::exe::fn::hud::BSP_GuiScroller_SetScrollRange, self, {a1}); }
inline s32 GuiScroller_AttachContent(Word self, Word a1) { return callVia<s32>(k3_00683790, game::exe::fn::hud::BSP_GuiScroller_AttachContent, self, {a1}); }
inline bool MenuManager_HasScreen(Word self, Word a1, Word a2) { return callVia<bool>(k3_00687860, game::exe::fn::hud::BSP_MenuManager_HasScreen, self, {a1, a2}); }
inline s32 MultiMenu_PopRequestInterface(Word self) { return callVia<s32>(k3_006881F0, game::exe::fn::menu::popNetworkScreen, self); }
}
}
