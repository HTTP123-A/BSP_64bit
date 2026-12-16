// xnetwork5df400e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork5df400e_types.h"

namespace game::xnetwork5df400e {
constexpr u32 kText_FE_lobby = 0xCF242C;   // "FE_lobby"
constexpr u32 kText_FE_lobby_settings = 0xCF2418;   // "FE_lobby_settings"
constexpr u32 kText_FE_multi_victorypointlimit_desc = 0xCF2438;   // "FE.multi_victorypointlimit_desc"
constexpr u32 kText_FE_multi_weather_desc = 0xCF2458;   // "FE.multi_weather_desc"
constexpr u32 kText_ID = 0xCE59B4;   // "ID"
constexpr u32 kText_SCRIPTS_datatables_Weather_lua = 0xCE59DC;   // "SCRIPTS\datatables\Weather.lua"
constexpr u32 kText_SubScenes = 0xCE59B8;   // "SubScenes"
constexpr u32 kText_Text = 0xCEC778;   // "Text"
constexpr u32 kText_UniqueID = 0xCF240C;   // "UniqueID"
constexpr u32 kText_Weathers = 0xCE59D0;   // "Weathers"
constexpr u32 kText_comp_desc_map = 0xCF2470;   // "_comp_desc_map"
constexpr u32 kText_escort_desc_map = 0xCF2490;   // "_escort_desc_map"
constexpr u32 kText_mp_hint_duel_desc_map = 0xCF24A4;   // "mp.hint_duel_desc_map"
constexpr u32 kText_mp_hint_ic_desc_map = 0xCF24BC;   // "mp.hint_ic_desc_map"
constexpr u32 kText_siege_desc_map = 0xCF2480;   // "_siege_desc_map"
inline Ref<MultiLobbyOptionRegistry>* const table_E1955C = &global<Ref<MultiLobbyOptionRegistry>>(0xE1955C);
inline u32& g_E19564 = global<u32>(0xE19564);
inline s32& g_E19568 = global<s32>(0xE19568);
inline Ref<MenuRecords>& g_E19594 = global<Ref<MenuRecords>>(0xE19594);
inline Ref<Object_16>& g_E198AC = global<Ref<Object_16>>(0xE198AC);
namespace exe {
inline GuiListbox* GuiListbox_GetSelectedIndex(Word self) { return call<GuiListbox*>(0xA9C920, self); }
inline s32 GuiManager_LoadPage(Word self, Word ebx_, Word a1, Word a2, Word a3) { return callWith<s32>(0xAA5840, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3}); }
inline s32 GuiText_SetLocalisedSource(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(0xABAED0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline GuiListbox* GuiText_SetLocalisedCString(Word self, Word ebx_, Word a1, Word a2) { return callWith<GuiListbox*>(0xABBE50, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline bool LuaObject_IsNil(Word self) { return call<bool>(0xB65FB0, self); }
inline s32 LuaObject_GetInteger(Word self) { return call<s32>(0xB66290, self); }
inline s32 LuaObject_GetString(Word self) { return call<s32>(0xB662B0, self); }
inline s32 LuaStateOwner_Close(Word self) { return call<s32>(0xB669A0, self); }
inline s32 LuaStateOwner_Construct(Word self) { return call<s32>(0xB66BD0, self); }
inline LuaObject* LuaObject_Destruct(Word self, Word eax_) { return callWith<LuaObject*>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaObject_GetByIndex(Word self, Word a1, Word a2) { return call<LuaObject*>(0xB67720, self, {a1, a2}); }
inline LuaObject* LuaObject_GetByName(Word self, Word a1, Word a2) { return call<LuaObject*>(0xB67800, self, {a1, a2}); }
inline LuaObject* LuaStateOwner_GetGlobals(Word self, Word a1) { return call<LuaObject*>(0xB67980, self, {a1}); }
inline s32 LuaStateOwner_RunScriptWithOverrides(Word self, Word a1, Word a2) { return call<s32>(0xB69D40, self, {a1, a2}); }
inline s32 LuaStateOwner_Open(Word self, Word a1) { return call<s32>(0xB6A020, self, {a1}); }
inline LuaObject* SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<LuaObject*>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline GuiListbox* NativeString_DestroyStorage(Word self) { return callVia<GuiListbox*>(k3_0041DD20, 0x41DD20, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 NativeString_AssignCString(Word self, Word a1) { return callVia<s32>(k3_0041E350, 0x41E350, self, {a1}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline s32 NativeString_Append(Word self, Word a1) { return callVia<s32>(k3_00425E10, 0x425E10, self, {a1}); }
inline s32 NativeString_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00426060, 0x426060, self, {a1}); }
inline LuaObject* STL_CheckedNativeStringVector_Append(Word self, Word a1) { return call<LuaObject*>(0x450540, self, {a1}); }
inline Object_17* function_4B4E60(Word self, Word a1) { return callVia<Object_17*>(k3_004B4E60, 0x4B4E60, self, {a1}); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return call<GuiManager*>(0x4C12B0, self); }
inline s32 FrontEndScreen_Register(Word self) { return call<s32>(0x4F71D0, self); }
inline s32 STL_CheckedNativeStringVector_CopyConstruct(Word self, Word a1) { return call<s32>(0x557BC0, self, {a1}); }
inline s32* function_5732C0(Word self, Word a1) { return callVia<s32*>(k3_005732C0, 0x5732C0, self, {a1}); }
inline s32 function_575E80(Word self, Word a1) { return callVia<s32>(k3_00575E80, 0x575E80, self, {a1}); }
inline s32 MultiLobbyOptionRegistry_GetSingleton(Word self) { return call<s32>(0x576B10, self); }
inline s32 function_5D4AD0(Word self) { return call<s32>(0x5D4AD0, self); }
inline LobbyMapEntry* function_5D4E70(Word self) { return call<LobbyMapEntry*>(0x5D4E70, self); }
inline s32 MenuRecords_FindForEntryKind(Word self) { return callVia<s32>(k3_005D7070, 0x5D7070, self); }
inline s32 function_5D86B0() { return callVia<s32>(k3_005D86B0, 0x5D86B0, 0); }
inline s32 function_5DA4C0() { return callVia<s32>(k3_005DA4C0, 0x5DA4C0, 0); }
inline s32 LobbyMapEntry_Destruct(Word self) { return callVia<s32>(k3_005DACA0, 0x5DACA0, self); }
inline s32 LobbyMapEntry_CopyConstruct(Word self, Word a1) { return call<s32>(0x5DAF10, self, {a1}); }
inline s32 function_5DEF80(Word a1, Word a2, Word a3) { return callVia<s32>(k3_005DEF80, 0x5DEF80, 0, {a1, a2, a3}); }
inline LobbyMapEntry* function_5DF0F0(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<LobbyMapEntry*>(k3_005DF0F0, 0x5DF0F0, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_5DF3D0(Word a1, Word a2, Word a3) { return call<s32>(0x5DF3D0, 0, {a1, a2, a3}); }
inline s32 function_5DF400(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_005DF400, 0x5DF400, self, edx_, {a1, a2, a3, a4}); }
inline LobbyMapEntry* function_5E09A0(Word self, Word a1, Word a2, Word a3) { return callVia<LobbyMapEntry*>(k3_005E09A0, 0x5E09A0, self, {a1, a2, a3}); }
inline s32 function_5E09E0(Word a1, Word a2) { return callVia<s32>(k3_005E09E0, 0x5E09E0, 0, {a1, a2}); }
inline LobbyMapEntry* function_5E0A90(Word self, Word a1, Word a2, Word a3) { return call<LobbyMapEntry*>(0x5E0A90, self, {a1, a2, a3}); }
inline s32 function_5E11F0(Word self, Word a1) { return call<s32>(0x5E11F0, self, {a1}); }
inline s32 MultiGameLobby_LoadWeatherTable(Word self) { return callVia<s32>(k3_005E12A0, 0x5E12A0, self); }
}
}
