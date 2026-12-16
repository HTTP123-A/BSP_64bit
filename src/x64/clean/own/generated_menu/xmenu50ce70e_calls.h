// xmenu50ce70e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu50ce70e_types.h"

namespace game::xmenu50ce70e {
constexpr u32 kFunction_TacticalLibraryScreen_StopTutorialMovieCallback = 0x4FAAB0;
constexpr u32 kText_BattleShip = 0xCEB7F0;   // "BattleShip"
constexpr u32 kText_Cruiser = 0xCEB7E8;   // "Cruiser"
constexpr u32 kText_Description = 0xCEBB4C;   // "Description"
constexpr u32 kText_Destroyer = 0xCEB7D4;   // "Destroyer"
constexpr u32 kText_FE_achievement_secret_desc = 0xCEBDA0;   // "FE.achievement_secret_desc"
constexpr u32 kText_Fighter = 0xCEBBE8;   // "Fighter"
constexpr u32 kText_GUITextureBackGround = 0xCEBAC8;   // "GUITextureBackGround"
constexpr u32 kText_GUITextureForeGround = 0xCEBAB0;   // "GUITextureForeGround"
constexpr u32 kText_GroupName = 0xCE55C0;   // "GroupName"
constexpr u32 kText_HeavyCruiser = 0xCEB14C;   // "HeavyCruiser"
constexpr u32 kText_Name = 0xCE8ED0;   // "Name"
constexpr u32 kText_Scripts_datatables_UnitLib_lua = 0xCEBBC0;   // "Scripts\datatables\UnitLib.lua"
constexpr u32 kText_Submarine = 0xCEB7B0;   // "Submarine"
constexpr u32 kText_TorpedoBoat = 0xCEB7C8;   // "TorpedoBoat"
constexpr u32 kText_Type = 0xCE4780;   // "Type"
constexpr u32 kText_UnitLib = 0xCEBBB8;   // "UnitLib"
constexpr u32 kText_VehicleClass = 0xCE5880;   // "VehicleClass"
constexpr u32 kText__0_0_0 = 0xCEBBE0;   // "0_0_0"
constexpr u32 kText_bik = 0xCEC130;   // ".bik"
constexpr u32 kText_common_icons = 0xCEBB9C;   // "common/icons/"
constexpr u32 kText_fe_units = 0xCEBBAC;   // "fe/units/"
constexpr u32 kText_globals_3dview = 0xCEB430;   // "globals.3dview"
constexpr u32 kText_globals_back = 0xCEB3A8;   // "globals.back"
constexpr u32 kText_globals_navigate = 0xCEB394;   // "globals.navigate"
constexpr u32 kText_globals_scroll_menu = 0xCEB3FC;   // "globals.scroll_menu"
constexpr u32 kText_icon_big_BG_Icon = 0xCEBE5C;   // "icon_big_BG_Icon"
constexpr u32 kText_keret_Framebox = 0xCEBE38;   // "keret_Framebox"
constexpr u32 kText_movies_Tutorials = 0xCEC138;   // "movies/Tutorials/"
inline s32& g_E08874 = global<s32>(0xE08874);
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(0xE188A8);
inline Ref<MainMenuCommandBar>& g_E1930C = global<Ref<MainMenuCommandBar>>(0xE1930C);
inline s32& g_E1956C = global<s32>(0xE1956C);
inline Ref<FrontEndManager>& g_E198AC = global<Ref<FrontEndManager>>(0xE198AC);
inline Ref<MenuManager>& g_E198B4 = global<Ref<MenuManager>>(0xE198B4);
namespace exe {
inline s32 LuaObject_ReadStringField_placed(Word self, Word edx_, const void* arguments) { return callPlaced<s32>(0x4FDF20, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}}, {}, arguments); }
inline s32 LuaObject_ReadStringField_placed_4FDFD0(Word self, Word edx_, const void* arguments) { return callPlaced<s32>(0x4FDFD0, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}}, {}, arguments); }
inline s32 LuaObject_ReadStringByIndex_placed(Word self, Word edx_, const void* arguments) { return callPlaced<s32>(0x4FE1E0, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}}, {}, arguments); }
inline s32 TacticalLibrary_ReadLuaStringField_placed(Word self, Word edx_, const void* arguments) { return callPlaced<s32>(0x501D10, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}}, {}, arguments); }
inline Object_10* GUI_ResolveTextureAndAtlasUV(Word a1, Word a2, Word a3, Word a4) { return call<Object_10*>(0xAA2660, 0, {a1, a2, a3, a4}); }
inline Object_50* GuiWidget_GetSize(Word self) { return call<Object_50*>(0xAA6740, self); }
inline s32 GuiWidget_GetResolvedPosition(Word self, Word a1) { return call<s32>(0xAA6750, self, {a1}); }
inline s32 GuiWidget_SetLocalX(Word self, Word a1) { return call<s32>(0xAA78D0, self, {a1}); }
inline s32 GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return call<s32>(0xAA7E00, self, {a1, a2}); }
inline s32 GuiWidget_SetResolvedPosition(Word self, Word a1) { return call<s32>(0xAA8240, self, {a1}); }
inline s32 GuiMovie_Stop(Word self, Word eax_) { return callWith<s32>(0xAAC870, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 GuiMovie_ForwardPlayerSlot10_Provisional(Word self) { return call<s32>(0xAAC8C0, self); }
inline u8 GuiMovie_IsPlaying(Word self) { return call<u8>(0xAAC8E0, self); }
inline s32 GuiMovie_SetSource(Word self, Word a1, Word a2) { return call<s32>(0xAAE320, self, {a1, a2}); }
inline s32 GuiMovie_Start(Word self) { return callVia<s32>(k3_00AB0EB0, 0xAB0EB0, self); }
inline float TextContext_GetNormalizedTextHeight(Word self) { return callFloat(0xAB6BD0, self); }
inline s32 GuiText_SetLocalisedCString(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(0xABBE50, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 LuaObject_Construct(Word self) { return callVia<s32>(k3_00B65F50, 0xB65F50, self); }
inline bool LuaObject_IsNil(Word self) { return call<bool>(0xB65FB0, self); }
inline u8 LuaObject_IsBoolean(Word self) { return call<u8>(0xB66000, self); }
inline u8 LuaObject_GetBoolean(Word self) { return call<u8>(0xB66250, self); }
inline s32 LuaObject_GetInteger(Word self) { return call<s32>(0xB66290, self); }
inline s32 LuaObject_GetString(Word self) { return call<s32>(0xB662B0, self); }
inline s32 LuaStateOwner_Close(Word self) { return call<s32>(0xB669A0, self); }
inline s32 LuaStateOwner_Construct(Word self) { return call<s32>(0xB66BD0, self); }
inline s32 LuaObject_CopyConstruct(Word self, Word a1) { return call<s32>(0xB66FA0, self, {a1}); }
inline s32 LuaObject_Assign(Word self, Word a1) { return call<s32>(0xB67690, self, {a1}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 LuaObject_GetByIndex(Word self, Word a1, Word a2) { return call<s32>(0xB67720, self, {a1, a2}); }
inline s32 LuaObject_GetByName(Word self, Word a1, Word a2) { return call<s32>(0xB67800, self, {a1, a2}); }
inline char* LuaStateOwner_GetGlobals(Word self, Word a1) { return call<char*>(0xB67980, self, {a1}); }
inline s32 LuaStateOwner_RunScriptWithOverrides(Word self, Word a1, Word a2) { return call<s32>(0xB69D40, self, {a1, a2}); }
inline s32 LuaStateOwner_Open(Word self, Word a1) { return call<s32>(0xB6A020, self, {a1}); }
inline s32 SizedStoragePool_AllocateBlock(Word self, Word a1, Word a2) { return call<s32>(0xBD1120, self, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline u32 stricmp(Word a1, Word a2) { return call<u32>(0xBF7FBF, 0, {a1, a2}); }
inline s32 function_BF8417(Word a1) { return call<s32>(0xBF8417, 0, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_DestroyStorage(Word self) { return callVia<s32>(k3_0041DD20, 0x41DD20, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 NativeString_AssignCString(Word self, Word a1) { return callVia<s32>(k3_0041E350, 0x41E350, self, {a1}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline s32 NativeString_Append(Word self, Word a1) { return callVia<s32>(k3_00425E10, 0x425E10, self, {a1}); }
inline s32 NativeString_FromInt(Word self, Word a1) { return call<s32>(0x4260B0, self, {a1}); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return call<String*>(0x4261A0, self, {a1, a2}); }
inline s32 function_441F30(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x441F30, self, {a1, a2, a3, a4}); }
inline bool NativeString_LessCaseInsensitive(Word a1, Word a2) { return callVia<bool>(k3_00443D00, 0x443D00, 0, {a1, a2}); }
inline s32 STL_CheckedNativeStringVector_Append(Word self, Word a1) { return call<s32>(0x450540, self, {a1}); }
inline s32 STL_CheckedNativeStringVector_EraseRange(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x4954F0, self, {a1, a2, a3, a4, a5}); }
inline s32 Game_GetEffectiveGameMode(Word self) { return callVia<s32>(k3_004BCA50, 0x4BCA50, self); }
inline s32 GuiManager_GetOrCreate(Word self) { return call<s32>(0x4C12B0, self); }
inline s32 FrontEndManager_PushInterfaceRequest(Word self, Word a1, Word a2) { return callVia<s32>(k3_004CC460, 0x4CC460, self, {a1, a2}); }
inline u32 function_4F92E0(Word self) { return call<u32>(0x4F92E0, self); }
inline s32 function_4F9300(Word self, Word a1) { return callVia<s32>(k3_004F9300, 0x4F9300, self, {a1}); }
inline s32 function_4F9340(Word self) { return call<s32>(0x4F9340, self); }
inline s32 function_4F9C10(Word self) { return callVia<s32>(k3_004F9C10, 0x4F9C10, self); }
inline Object_34* TacticalLibraryView_PreviousEntry(Word self) { return call<Object_34*>(0x4FA8F0, self); }
inline Object_36* function_4FA960(Word self) { return callVia<Object_36*>(k3_004FA960, 0x4FA960, self); }
inline Object_40* function_4FA9C0(Word self) { return callVia<Object_40*>(k3_004FA9C0, 0x4FA9C0, self); }
inline Object_38* TacticalLibraryView_NextEntry(Word self) { return callVia<Object_38*>(k3_004FAA00, 0x4FAA00, self); }
inline u8 VehicleClassLua_IsHeavyCruiser(Word a1) { return callVia<u8>(k3_004FAB40, 0x4FAB40, 0, {a1}); }
inline s32 TacticalLibrary_FindEntryById(Word self, Word a1) { return callVia<s32>(k3_004FB090, 0x4FB090, self, {a1}); }
inline s32 GuiWidget_SetUniformScale(Word self, Word a1) { return call<s32>(0x4FB9E0, self, {a1}); }
inline s32 function_4FBAD0(Word self, Word a1) { return call<s32>(0x4FBAD0, self, {a1}); }
inline s32 TacticalLibraryCarousel_StepBack(Word self) { return callVia<s32>(k3_004FC720, 0x4FC720, self); }
inline s32 TacticalLibraryCarousel_StepForward(Word self) { return callVia<s32>(k3_004FC7A0, 0x4FC7A0, self); }
inline s32 TacticalLibraryEntry_Destruct(Word self) { return callVia<s32>(k3_004FD1D0, 0x4FD1D0, self); }
inline s32 VehicleClassLua_GetType(Word a1, Word a2) { return callVia<s32>(k3_004FD7C0, 0x4FD7C0, 0, {a1, a2}); }
inline s32 TacticalLibraryScreen_ShowUnlocksPage(Word self, Word ebx_) { return callWith<s32>(0x4FFD00, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 TacticalLibraryScreen_ShowOrderOfBattlePage(Word self, Word ebx_) { return callWith<s32>(0x4FFF20, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 AwardRecord_DestroyActualStorage(Word self) { return call<s32>(0x501FA0, self); }
inline s32 AwardRecord_Destroy(Word self) { return callVia<s32>(k3_005020A0, 0x5020A0, self); }
inline s32 TacticalLibraryScreen_ShowCurrentEntry(Word self) { return call<s32>(0x504C60, self); }
inline s32 function_504FF0() { return callVia<s32>(k3_00504FF0, 0x504FF0, 0); }
inline s32 TMPL_Rec2C_DestroyRange(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_005052B0, 0x5052B0, self, edx_, {a1, a2}); }
inline Object_15* STL_LibraryEntryVector_At(Word self, Word ebx_, Word ebp_, Word a1) { return callWith<Object_15*>(0x5056C0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}, {&Cpu::ebp, ebp_}}, {a1}); }
inline s32 function_505DE0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00505DE0, 0x505DE0, self, {a1, a2, a3, a4, a5}); }
inline s32 TMPL_Rec2C_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00505F10, 0x505F10, self, {a1}); }
inline s32 AwardRecord_Construct(Word self) { return callVia<s32>(k3_00506270, 0x506270, self); }
inline s32 TacticalLibraryScreen_ShowCurrentEntryDetail(Word self) { return call<s32>(0x506550, self); }
inline s32 StringVector_Assign(Word self, Word a1) { return callVia<s32>(k3_00506C80, 0x506C80, self, {a1}); }
inline s32 function_507020(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0x507020, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_5096B0(Word a1, Word a2, Word a3) { return callVia<s32>(k3_005096B0, 0x5096B0, 0, {a1, a2, a3}); }
inline s32 function_50A110(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_0050A110, 0x50A110, self, {a1, a2, a3, a4, a5}); }
inline s32 function_50A1B0(Word a1, Word a2, Word a3) { return call<s32>(0x50A1B0, 0, {a1, a2, a3}); }
inline s32 TacticalLibrary_ReadVehicleClassRow(Word ebx_, Word a1, Word a2, Word a3, Word a4) { return callWith<s32>(0x50A400, {{&Cpu::ebx, ebx_}}, {a1, a2, a3, a4}); }
inline s32 function_50AD00(Word self, Word a1) { return call<s32>(0x50AD00, self, {a1}); }
inline s32 function_50ADF0(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0050ADF0, 0x50ADF0, self, {a1, a2, a3}); }
inline s32 AwardTable_ConstructStringRecordPair(Word self, Word a1, Word a2) { return callVia<s32>(k3_0050AE60, 0x50AE60, self, {a1, a2}); }
inline s32 TacticalLibraryScreen_RebuildEntryList(Word self) { return callVia<s32>(k3_0050B440, 0x50B440, self); }
inline s32 TacticalLibraryScreen_ShowSelectedGroup(Word self) { return callVia<s32>(k3_0050B730, 0x50B730, self); }
inline s32 function_50D810(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x50D810, self, {a1, a2, a3}); }
inline s32 TMPL_Rec2CVector_InsertN(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_0050DA40, 0x50DA40, self, {a1, a2, a3, a4}); }
inline s32 function_50E110(Word self, Word a1) { return call<s32>(0x50E110, self, {a1}); }
inline Object_28* function_50E1C0(Word self, Word a1, Word a2, Word a3, Word a4) { return call<Object_28*>(0x50E1C0, self, {a1, a2, a3, a4}); }
inline s32 TacticalLibraryScreen_OpenEntryAsUnlocks(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0050E3C0, 0x50E3C0, self, {a1, a2, a3}); }
inline s32 TacticalLibraryScreen_RefreshEntryDetail(Word self) { return call<s32>(0x510C20, self); }
inline s32 TacticalLibraryScreen_ToggleView(Word self) { return callVia<s32>(k3_00511B40, 0x511B40, self); }
inline s32 TacticalLibraryScreen_SelectOrderOfBattleSide(Word self, Word a1) { return callVia<s32>(k3_00511BF0, 0x511BF0, self, {a1}); }
inline s32 TacticalLibraryScreen_UpdateTutorialMovie(Word self, Word a1) { return call<s32>(0x515050, self, {a1}); }
inline s32 MainMenuCommandBar_Rebuild(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11, Word a12, Word a13, Word a14, Word a15) { return call<s32>(0x54B530, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15}); }
inline s32 GuiScroller_SetScrollRange(Word self, Word a1) { return callVia<s32>(k3_006834A0, 0x6834A0, self, {a1}); }
inline s32 GuiScroller_AttachContent(Word self, Word a1) { return callVia<s32>(k3_00683790, 0x683790, self, {a1}); }
inline bool MenuManager_HasScreen(Word self, Word a1, Word a2) { return callVia<bool>(k3_00687860, 0x687860, self, {a1, a2}); }
inline s32 MultiMenu_PopRequestInterface(Word self) { return call<s32>(0x6881F0, self); }
}
}
