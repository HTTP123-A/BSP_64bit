// xnetwork5df400e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork5df400e_types.h"

namespace game::xnetwork5df400e {
constexpr u32 kText_FE_lobby = game::exe::var::text::FE_lobby;   // "FE_lobby"
constexpr u32 kText_FE_lobby_settings = game::exe::var::text::FE_lobby_settings;   // "FE_lobby_settings"
constexpr u32 kText_FE_multi_victorypointlimit_desc = game::exe::var::text::FE_multi_victorypointlimit_desc;   // "FE.multi_victorypointlimit_desc"
constexpr u32 kText_FE_multi_weather_desc = game::exe::var::text::FE_multi_weather_desc;   // "FE.multi_weather_desc"
constexpr u32 kText_ID = game::exe::var::text::ID;   // "ID"
constexpr u32 kText_SCRIPTS_datatables_Weather_lua = game::exe::var::text::SCRIPTS_datatables_Weather_lua;   // "SCRIPTS\datatables\Weather.lua"
constexpr u32 kText_SubScenes = game::exe::var::text::SubScenes;   // "SubScenes"
constexpr u32 kText_Text = game::exe::var::text::Text;   // "Text"
constexpr u32 kText_UniqueID = game::exe::var::text::UniqueID;   // "UniqueID"
constexpr u32 kText_Weathers = game::exe::var::text::Weathers;   // "Weathers"
constexpr u32 kText_comp_desc_map = game::exe::var::text::comp_desc_map;   // "_comp_desc_map"
constexpr u32 kText_escort_desc_map = game::exe::var::text::escort_desc_map;   // "_escort_desc_map"
constexpr u32 kText_mp_hint_duel_desc_map = game::exe::var::text::mp_hint_duel_desc_map;   // "mp.hint_duel_desc_map"
constexpr u32 kText_mp_hint_ic_desc_map = game::exe::var::text::mp_hint_ic_desc_map;   // "mp.hint_ic_desc_map"
constexpr u32 kText_siege_desc_map = game::exe::var::text::siege_desc_map;   // "_siege_desc_map"
inline Ref<MultiLobbyOptionRegistry>* const table_E1955C = &global<Ref<MultiLobbyOptionRegistry>>(game::exe::var::data::data_E1955C);
inline u32& g_E19564 = global<u32>(game::exe::var::menu::setModeValue);
inline s32& g_E19568 = global<s32>(game::exe::var::menu::setModeValue2);
inline Ref<MenuRecords>& g_E19594 = global<Ref<MenuRecords>>(game::exe::var::data::data_E19594);
inline Ref<Object_16>& g_E198AC = global<Ref<Object_16>>(game::exe::var::menus::main);
namespace exe {
inline GuiListbox* GuiListbox_GetSelectedIndex(Word self) { return callVia<GuiListbox*>(k3_00A9C920, game::exe::fn::listbox::selectedRow, self); }
inline s32 GuiManager_LoadPage(Word self, Word ebx_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::weaponGroups::loadPage, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3}); }
inline s32 GuiText_SetLocalisedSource(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::widget::setTextSource, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline GuiListbox* GuiText_SetLocalisedCString(Word self, Word ebx_, Word a1, Word a2) { return callWith<GuiListbox*>(game::exe::fn::widget::setText, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline bool LuaObject_IsNil(Word self) { return callVia<bool>(k3_00B65FB0, game::exe::fn::planes::luaIsNil, self); }
inline s32 LuaObject_GetInteger(Word self) { return callVia<s32>(k3_00B66290, game::exe::fn::scriptArgs::toInteger, self); }
inline s32 LuaObject_GetString(Word self) { return callVia<s32>(k3_00B662B0, game::exe::fn::lua::text, self); }
inline s32 LuaStateOwner_Close(Word self) { return callVia<s32>(k3_00B669A0, game::exe::fn::mission::endScripts, self); }
inline s32 LuaStateOwner_Construct(Word self) { return callVia<s32>(k3_00B66BD0, game::exe::fn::mission::constructScripts, self); }
inline LuaObject* LuaObject_Destruct(Word self, Word eax_) { return callWith<LuaObject*>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaObject_GetByIndex(Word self, Word a1, Word a2) { return callVia<LuaObject*>(k3_00B67720, game::exe::fn::lua::byIndex, self, {a1, a2}); }
inline LuaObject* LuaObject_GetByName(Word self, Word a1, Word a2) { return callVia<LuaObject*>(k3_00B67800, game::exe::fn::lua::byName, self, {a1, a2}); }
inline LuaObject* LuaStateOwner_GetGlobals(Word self, Word a1) { return callVia<LuaObject*>(k3_00B67980, game::exe::fn::lua::globals, self, {a1}); }
inline s32 LuaStateOwner_RunScriptWithOverrides(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B69D40, game::exe::fn::mission::runFile, self, {a1, a2}); }
inline s32 LuaStateOwner_Open(Word self, Word a1) { return callVia<s32>(k3_00B6A020, game::exe::fn::mission::openScripts, self, {a1}); }
inline LuaObject* SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<LuaObject*>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline GuiListbox* NativeString_DestroyStorage(Word self) { return callVia<GuiListbox*>(k3_0041DD20, game::exe::fn::other::BSP_NativeString_DestroyStorage, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 NativeString_AssignCString(Word self, Word a1) { return callVia<s32>(k3_0041E350, game::exe::fn::other::BSP_NativeString_AssignCString, self, {a1}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 NativeString_Append(Word self, Word a1) { return callVia<s32>(k3_00425E10, game::exe::fn::other::BSP_NativeString_Append, self, {a1}); }
inline s32 NativeString_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00426060, game::exe::fn::other::BSP_NativeString_CopyConstruct, self, {a1}); }
inline LuaObject* STL_CheckedNativeStringVector_Append(Word self, Word a1) { return callVia<LuaObject*>(k3_00450540, game::exe::fn::other::STL_CheckedNativeStringVector_Append_00450540, self, {a1}); }
inline Object_17* function_4B4E60(Word self, Word a1) { return callVia<Object_17*>(k3_004B4E60, game::exe::fn::network::fn_4B4E60, self, {a1}); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return callVia<GuiManager*>(k3_004C12B0, game::exe::fn::gui::managerOf, self); }
inline s32 FrontEndScreen_Register(Word self) { return callVia<s32>(k3_004F71D0, game::exe::fn::weaponGroups::beginScreen, self); }
inline s32 STL_CheckedNativeStringVector_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00557BC0, game::exe::fn::other::STL_CheckedNativeStringVector_CopyConstruct_0055, self, {a1}); }
inline s32* function_5732C0(Word self, Word a1) { return callVia<s32*>(k3_005732C0, game::exe::fn::network::fn_5732C0, self, {a1}); }
inline s32 function_575E80(Word self, Word a1) { return callVia<s32>(k3_00575E80, game::exe::fn::network::fn_575E80, self, {a1}); }
inline s32 MultiLobbyOptionRegistry_GetSingleton(Word self) { return callVia<s32>(k3_00576B10, game::exe::fn::network::BSP_MultiLobbyOptionRegistry_GetSingleton, self); }
inline s32 function_5D4AD0(Word self) { return callVia<s32>(k3_005D4AD0, game::exe::fn::other::fn_5D4AD0, self); }
inline LobbyMapEntry* function_5D4E70(Word self) { return callVia<LobbyMapEntry*>(k3_005D4E70, game::exe::fn::other::fn_5D4E70, self); }
inline s32 MenuRecords_FindForEntryKind(Word self) { return callVia<s32>(k3_005D7070, game::exe::fn::hud::BSP_MenuRecords_FindForEntryKind, self); }
inline s32 function_5D86B0() { return callVia<s32>(k3_005D86B0, game::exe::fn::network::fn_5D86B0, 0); }
inline s32 function_5DA4C0() { return callVia<s32>(k3_005DA4C0, game::exe::fn::network::fn_5DA4C0, 0); }
inline s32 LobbyMapEntry_Destruct(Word self) { return callVia<s32>(k3_005DACA0, game::exe::fn::network::BSP_LobbyMapEntry_Destruct, self); }
inline s32 LobbyMapEntry_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_005DAF10, game::exe::fn::network::BSP_LobbyMapEntry_CopyConstruct, self, {a1}); }
inline s32 function_5DEF80(Word a1, Word a2, Word a3) { return callVia<s32>(k3_005DEF80, game::exe::fn::network::fn_5DEF80, 0, {a1, a2, a3}); }
inline LobbyMapEntry* function_5DF0F0(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<LobbyMapEntry*>(k3_005DF0F0, game::exe::fn::network::fn_5DF0F0, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_5DF3D0(Word a1, Word a2, Word a3) { return callVia<s32>(k3_005DF3D0, game::exe::fn::other::fn_5DF3D0, 0, {a1, a2, a3}); }
inline s32 function_5DF400(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_005DF400, game::exe::fn::network::fn_5DF400, self, edx_, {a1, a2, a3, a4}); }
inline LobbyMapEntry* function_5E09A0(Word self, Word a1, Word a2, Word a3) { return callVia<LobbyMapEntry*>(k3_005E09A0, game::exe::fn::network::fn_5E09A0, self, {a1, a2, a3}); }
inline s32 function_5E09E0(Word a1, Word a2) { return callVia<s32>(k3_005E09E0, game::exe::fn::network::fn_5E09E0, 0, {a1, a2}); }
inline LobbyMapEntry* function_5E0A90(Word self, Word a1, Word a2, Word a3) { return callVia<LobbyMapEntry*>(k3_005E0A90, game::exe::fn::other::fn_5E0A90, self, {a1, a2, a3}); }
inline s32 function_5E11F0(Word self, Word a1) { return callVia<s32>(k3_005E11F0, game::exe::fn::other::fn_5E11F0, self, {a1}); }
inline s32 MultiGameLobby_LoadWeatherTable(Word self) { return callVia<s32>(k3_005E12A0, game::exe::fn::ocean::BSP_MultiGameLobby_LoadWeatherTable, self); }
}
}
