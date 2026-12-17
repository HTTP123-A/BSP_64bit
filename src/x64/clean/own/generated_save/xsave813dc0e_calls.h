// xsave813dc0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsave813dc0e_types.h"

namespace game::xsave813dc0e {
constexpr u32 kText_entity = game::exe::var::text::entity;   // "entity"
constexpr u32 kText_globals = game::exe::var::text::globals;   // "globals"
constexpr u32 kText_initialMatrix = game::exe::var::text::initialMatrix;   // "initialMatrix"
constexpr u32 kText_initialTime = game::exe::var::text::initialTime;   // "initialTime"
constexpr u32 kText_lastFiredBarrel = game::exe::var::text::lastFiredBarrel;   // "lastFiredBarrel"
constexpr u32 kText_luaMW_LoadCheckpoint_failed = game::exe::var::text::luaMW_LoadCheckpoint_failed;   // "luaMW_LoadCheckpoint failed:"
constexpr u32 kText_luaMW_SaveCheckpoint_failed = game::exe::var::text::luaMW_SaveCheckpoint_failed;   // "luaMW_SaveCheckpoint failed:"
constexpr u32 kText_luakod = game::exe::var::text::luakod;   // "luakod"
constexpr u32 kText_msg = game::exe::var::text::msg;   // "msg"
constexpr u32 kText_rotation = game::exe::var::text::rotation;   // "rotation"
constexpr u32 kText_singleShot = game::exe::var::text::singleShot;   // "singleShot"
constexpr u32 kText_singleTurningGun = game::exe::var::text::singleTurningGun;   // "_singleTurningGun"
constexpr u32 kText_time = game::exe::var::text::time;   // "time"
constexpr u32 kText_translation = game::exe::var::text::translation;   // "translation"
inline s32& g_F881C8 = global<s32>(game::exe::var::data::data_F881C8);
inline u8& g_F881CC = global<u8>(game::exe::var::data::data_F881CC);
inline s32& g_F881D0 = global<s32>(game::exe::var::data::data_F881D0);
inline u8& g_F881D4 = global<u8>(game::exe::var::data::data_F881D4);
inline s32& g_F88958 = global<s32>(game::exe::var::mission::whenSettingsRead);
inline Settings& g_F88980 = global<Settings>(game::exe::var::settingsObject);
inline Ref<DownloadManager>& g_F8A304 = global<Ref<DownloadManager>>(game::exe::var::data::onlineEntry);
inline Ref<XenonSystemManager>& g_F8ABE8 = global<Ref<XenonSystemManager>>(game::exe::var::users);
inline Ref<Localization>& g_F8BC4C = global<Ref<Localization>>(game::exe::var::mission::translator);
inline Ref<Object_19>& g_109CECC = global<Ref<Object_19>>(game::exe::var::mission::storage);
namespace exe {
inline s32 LuaReader_Construct_placed(Word self, const void* arguments) { return callPlaced<s32>(game::exe::fn::script::BSP_LuaReader_Construct, {{&Cpu::ecx, self}}, {}, arguments); }
inline s32 DownloadManager_Construct(Word self) { return callVia<s32>(k3_009955F0, game::exe::fn::other::BSP_DownloadManager_Construct, self); }
inline bool XenonSystemManager_HasSelectedUser(Word self) { return callVia<bool>(k3_00A3E510, game::exe::fn::other::BSP_XenonSystemManager_HasSelectedUser, self); }
inline s32 InputManager_Update(Word self, Word a1) { return callVia<s32>(k3_00A92C40, game::exe::fn::input::update, self, {a1}); }
inline s32 GamepadForce_SetEnabled(Word self) { return callVia<s32>(k3_00A94C50, game::exe::fn::input::setPadShaking, self); }
inline s32 Localization_ReloadTables(Word self, Word ebx_, Word a1) { return callWith<s32>(game::exe::fn::localization::reloadTables, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 Localization_RegisterTableName(Word self, Word a1) { return callVia<s32>(k3_00AA0D30, game::exe::fn::localization::registerTableName, self, {a1}); }
inline s32 LuaStateOwner_Close_B65E80(Word self) { return callVia<s32>(k3_00B65E80, game::exe::fn::mission::closeScripts, self); }
inline s32 LuaObject_ResultCount(Word self) { return callVia<s32>(k3_00B66400, game::exe::fn::script::BSP_LuaObject_ResultCount, self); }
inline s32 LuaObject_PushBoolean(Word self, Word a1) { return callVia<s32>(k3_00B66450, game::exe::fn::planes::pushYesNo, self, {a1}); }
inline s32 LuaStateOwner_Close(Word self) { return callVia<s32>(k3_00B669A0, game::exe::fn::mission::endScripts, self); }
inline s32 LuaStateOwner_ConstructBorrowed(Word self, Word a1) { return callVia<s32>(k3_00B66C00, game::exe::fn::script::BSP_LuaStateOwner_ConstructBorrowed, self, {a1}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 LuaObject_ArgumentAt(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B677E0, game::exe::fn::scriptArgs::argument, self, {a1, a2}); }
inline s32 LuaStateOwner_GetGlobals(Word self, Word a1) { return callVia<s32>(k3_00B67980, game::exe::fn::lua::globals, self, {a1}); }
inline s32 LuaObject_OpenCallFrame(Word self, Word a1) { return callVia<s32>(k3_00B679B0, game::exe::fn::script::BSP_LuaObject_OpenCallFrame, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 LuaReader_ReadField(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00BD6830, game::exe::fn::saved::readField, self, {a1, a2, a3, a4}); }
inline s32 LuaReader_LeaveKeyThunk(Word self) { return callVia<s32>(k3_00BD7A20, game::exe::fn::saved::leaveKey, self); }
inline s32 LuaReader_EnterKey(Word self, Word a1, Word a2) { return callVia<s32>(k3_00BD8E20, game::exe::fn::saved::enterKey, self, {a1, a2}); }
inline s32 TextScanner_Destruct(Word self) { return callVia<s32>(k3_00BEF220, game::exe::fn::mission::endScanner, self); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free_BF6989(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return callVia<char*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline ProfileManager* ProfileManager_GetSingleton(Word self) { return callVia<ProfileManager*>(k3_00425C20, game::exe::fn::mission::checkpoints, self); }
inline s32 BitCursor_WriteBoolean(Word self, Word a1) { return callVia<s32>(k3_004290B0, game::exe::fn::other::BSP_BitCursor_WriteBoolean, self, {a1}); }
inline s32 BitCursor_WriteNumericFloat(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_004295C0, game::exe::fn::other::BSP_BitCursor_WriteNumericFloat, self, {a1, a2, a3, a4, a5}); }
inline s32 ProfileManager_LoadCheckpoint(Word self, Word a1) { return callVia<s32>(k3_004379C0, game::exe::fn::other::BSP_ProfileManager_LoadCheckpoint, self, {a1}); }
inline s32 ProfileManager_RequestSaveCheckpoint(Word self, Word a1) { return callVia<s32>(k3_00438A00, game::exe::fn::other::BSP_ProfileManager_RequestSaveCheckpoint, self, {a1}); }
inline s32 DownloadManager_FilterKnownNames(Word self, Word a1) { return callVia<s32>(k3_0043EA80, game::exe::fn::other::BSP_DownloadManager_FilterKnownNames, self, {a1}); }
inline s32 LuaReader_DestroyStackInstance(Word self) { return callVia<s32>(k3_00441A20, game::exe::fn::saved::endReader, self); }
inline s32 LuaReader_Construct(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_004425C0, game::exe::fn::script::BSP_LuaReader_Construct, self, {a1, a2, a3, a4, a5}); }
inline InputManager* InputManager_GetSingleton(Word self) { return callVia<InputManager*>(k3_004BEC00, game::exe::fn::input::get, self); }
inline s32 SessionMessage_WriteExtendedHeader(Word self, Word a1) { return callVia<s32>(k3_0075B480, game::exe::fn::network::BSP_SessionMessage_WriteExtendedHeader, self, {a1}); }
inline s32 TurningGun_LoadInstanceState(Word self) { return callVia<s32>(k3_0085BB50, game::exe::fn::weapons::BSP_TurningGun_LoadInstanceState, self); }
inline s32 Settings_ReadArchive(Word self, Word a1) { return callVia<s32>(k3_008D6DC0, game::exe::fn::files::BSP_Settings_ReadArchive, self, {a1}); }
inline s32 SEntity_GetSavedEntityLuaData(Word self, Word a1) { return callVia<s32>(k3_009238A0, game::exe::fn::saved::data, self, {a1}); }
inline s32 Warning_SaveArchive(Word self, Word a1) { return callVia<s32>(k3_0096CF10, game::exe::fn::files::BSP_Warning_SaveArchive, self, {a1}); }
}
}
