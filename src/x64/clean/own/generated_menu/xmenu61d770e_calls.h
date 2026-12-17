// xmenu61d770e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu61d770e_types.h"

namespace game::xmenu61d770e {
constexpr u32 kImport_InterlockedDecrement = game::exe::var::imports::interlockedDecrement;   // import
constexpr u32 kText_GUITestSpeech = game::exe::var::text::GUITestSpeech;   // "GUITestSpeech"
constexpr u32 kText_Name = game::exe::var::text::Name;   // "Name"
constexpr u32 kText_Normal = game::exe::var::text::Normal;   // "Normal"
constexpr u32 kText_Unlock = game::exe::var::text::Unlock;   // "Unlock"
constexpr u32 kText_UnlockID = game::exe::var::text::UnlockID;   // "UnlockID"
constexpr u32 kText_VehicleClass = game::exe::var::text::VehicleClass;   // "VehicleClass"
constexpr u32 kText_globals_continue = game::exe::var::text::globals_continue;   // "globals.continue"
constexpr u32 kText_globals_navigate = game::exe::var::text::globals_navigate;   // "globals.navigate"
constexpr u32 kText_globals_playerreview = game::exe::var::text::globals_playerreview;   // "globals.playerreview"
constexpr u32 kText_globals_showgamercard = game::exe::var::text::globals_showgamercard;   // "globals.showgamercard"
inline s32& g_CE2220 = global<s32>(game::exe::var::imports::interlockedDecrement);
inline Ref<Object_21>& g_E188A8 = global<Ref<Object_21>>(game::exe::var::theGame);
inline Ref<MainMenuCommandBar>& g_E1930C = global<Ref<MainMenuCommandBar>>(game::exe::var::helpBar);
inline s32& g_E196B0 = global<s32>(game::exe::var::data::data_E196B0);
inline u8& g_E196B4 = global<u8>(game::exe::var::data::data_E196B4);
inline s32& g_E196C0 = global<s32>(game::exe::var::data::data_E196C0);
inline s32& g_E196C4 = global<s32>(game::exe::var::data::data_E196C4);
inline Ref<Object_18>& g_E198AC = global<Ref<Object_18>>(game::exe::var::menus::main);
inline Ref<Object_32>& g_F8A2FC = global<Ref<Object_32>>(game::exe::var::networkSession);
inline Ref<XenonSystemManager>& g_F8ABE8 = global<Ref<XenonSystemManager>>(game::exe::var::users);
inline Ref<SoundManager>& g_F8BBD8 = global<Ref<SoundManager>>(game::exe::var::mission::sounds);
inline Ref<SoundSampleCache>& g_F8BBE8 = global<Ref<SoundSampleCache>>(game::exe::var::data::soundSamples);
namespace exe {
inline bool XenonSystemManager_HasSelectedUser(Word self) { return callVia<bool>(k3_00A3E510, game::exe::fn::other::BSP_XenonSystemManager_HasSelectedUser, self); }
inline s32 XenonSystemManager_GetSelectedSignInState(Word self) { return callVia<s32>(k3_00A3EAD0, game::exe::fn::other::BSP_XenonSystemManager_GetSelectedSignInState, self); }
inline u64 XenonSystemManager_GetActiveXuid(Word self) { callVia<u32>(k3_00A3EB00, game::exe::fn::other::BSP_XenonSystemManager_GetActiveXuid, self); return bothWords(); }
inline s32 SoundManager_FindClassByName(Word self, Word a1) { return callVia<s32>(k3_00A7ACF0, game::exe::fn::mission::findSoundClass, self, {a1}); }
inline s32 SoundManager_FindTypeByName(Word self, Word a1) { return callVia<s32>(k3_00A7B0A0, game::exe::fn::sound::BSP_SoundManager_FindTypeByName, self, {a1}); }
inline Ref<Object_20>* SoundManager_CreateTrackedSound(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<Ref<Object_20>*>(k3_00A7E490, game::exe::fn::sound::BSP_SoundManager_CreateTrackedSound, self, {a1, a2, a3, a4, a5}); }
inline Ref<Object_16>* SoundSampleCache_AcquireByName(Word self, Word a1, Word a2) { return callVia<Ref<Object_16>*>(k3_00A83FD0, game::exe::fn::sound::BSP_SoundSampleCache_AcquireByName, self, {a1, a2}); }
inline s32 GuiListbox_GetSelectedIndex(Word self) { return callVia<s32>(k3_00A9C920, game::exe::fn::listbox::selectedRow, self); }
inline s32 LuaObject_Construct(Word self) { return callVia<s32>(k3_00B65F50, game::exe::fn::luaObject::construct, self); }
inline u8 LuaObject_IsNil(Word self) { return callVia<u8>(k3_00B65FB0, game::exe::fn::planes::luaIsNil, self); }
inline u8 LuaObject_IsBoolean(Word self) { return callVia<u8>(k3_00B66000, game::exe::fn::luaObject::isBoolean, self); }
inline u8 LuaObject_IsString(Word self) { return callVia<u8>(k3_00B660A0, game::exe::fn::script::BSP_LuaObject_IsString, self); }
inline bool LuaObject_IsTable(Word self) { return callVia<bool>(k3_00B661B0, game::exe::fn::luaObject::isTable, self); }
inline u8 LuaObject_GetBoolean(Word self) { return callVia<u8>(k3_00B66250, game::exe::fn::mission::yesNo, self); }
inline s32 LuaObject_GetInteger(Word self) { return callVia<s32>(k3_00B66290, game::exe::fn::scriptArgs::toInteger, self); }
inline s32 LuaObject_GetString(Word self) { return callVia<s32>(k3_00B662B0, game::exe::fn::lua::text, self); }
inline u8 LuaObject_IsUnbound(Word a1) { return callVia<u8>(k3_00B66420, game::exe::fn::mission::pairsOver, 0, {a1}); }
inline s32 LuaObject_IterateFirst(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67080, game::exe::fn::mission::firstPair, self, {a1, a2}); }
inline s32 LuaObject_IterateNext(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67190, game::exe::fn::mission::nextPair, self, {a1, a2}); }
inline s32 LuaObject_Assign(Word self, Word a1) { return callVia<s32>(k3_00B67690, game::exe::fn::mission::valueAssign, self, {a1}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 LuaObject_GetByName(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67800, game::exe::fn::lua::byName, self, {a1, a2}); }
inline LuaObject* LuaStateOwner_GetGlobals(Word self, Word a1) { return callVia<LuaObject*>(k3_00B67980, game::exe::fn::lua::globals, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 memmove_s(Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00BF67A7, game::exe::fn::other::memmove_s, 0, {a1, a2, a3, a4}); }
inline s32 strstr(Word a1, Word a2) { return callVia<s32>(k3_00BF9440, game::exe::fn::other::strstr, 0, {a1, a2}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return callVia<char*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_AssignCString(Word self, Word a1) { return callVia<s32>(k3_0041E350, game::exe::fn::other::BSP_NativeString_AssignCString, self, {a1}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 NativeString_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00426060, game::exe::fn::other::BSP_NativeString_CopyConstruct, self, {a1}); }
inline s32 NativeString_ToUpperAscii(Word self, Word eax_) { return callWith<s32>(game::exe::fn::other::BSP_NativeString_ToUpperAscii, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 FrontEndFrame_SetTitle(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::frontEndFrame::setTitle, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 MainMenuCommandBar_Rebuild(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11, Word a12, Word a13, Word a14, Word a15) { return callVia<s32>(k3_0054B530, game::exe::fn::hud::BSP_MainMenuCommandBar_Rebuild, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15}); }
inline Object_28* function_61C960(Word self, Word a1) { return callVia<Object_28*>(k3_0061C960, game::exe::fn::menu::fn_61C960, self, {a1}); }
inline u64 function_61D710(Word self) { callVia<u32>(k3_0061D710, game::exe::fn::menu::selectedXuid, self); return bothWords(); }
inline bool RewardsScreen_IsSelectedEntryFlagged(Word self) { return callVia<bool>(k3_0061D8B0, game::exe::fn::other::BSP_RewardsScreen_IsSelectedEntryFlagged, self); }
inline s32 GuiScroller_SetAutoScroll(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00683300, game::exe::fn::hud::BSP_GuiScroller_SetAutoScroll, self, {a1, a2, a3}); }
inline s32 GuiScroller_EndThumbDrag(Word self) { return callVia<s32>(k3_00683320, game::exe::fn::hud::BSP_GuiScroller_EndThumbDrag, self); }
inline s32 MissionPlayerRecords_Reset(Word self) { return callVia<s32>(k3_00916980, game::exe::fn::missionPlayerRecords::reset, self); }
}
}
