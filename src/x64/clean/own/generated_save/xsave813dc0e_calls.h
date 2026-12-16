// xsave813dc0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsave813dc0e_types.h"

namespace game::xsave813dc0e {
constexpr u32 kText_entity = 0xCE5818;   // "entity"
constexpr u32 kText_globals = 0xCF7774;   // "globals"
constexpr u32 kText_initialMatrix = 0xD18488;   // "initialMatrix"
constexpr u32 kText_initialTime = 0xD1847C;   // "initialTime"
constexpr u32 kText_lastFiredBarrel = 0xD0B9D4;   // "lastFiredBarrel"
constexpr u32 kText_luaMW_LoadCheckpoint_failed = 0xD136E8;   // "luaMW_LoadCheckpoint failed:"
constexpr u32 kText_luaMW_SaveCheckpoint_failed = 0xD13708;   // "luaMW_SaveCheckpoint failed:"
constexpr u32 kText_luakod = 0xD11294;   // "luakod"
constexpr u32 kText_msg = 0xCE4AD8;   // "msg"
constexpr u32 kText_rotation = 0xD18498;   // "rotation"
constexpr u32 kText_singleShot = 0xD0B9C8;   // "singleShot"
constexpr u32 kText_singleTurningGun = 0xD0B9E4;   // "_singleTurningGun"
constexpr u32 kText_time = 0xCE37A8;   // "time"
constexpr u32 kText_translation = 0xD184A4;   // "translation"
inline s32& g_F881C8 = global<s32>(0xF881C8);
inline u8& g_F881CC = global<u8>(0xF881CC);
inline s32& g_F881D0 = global<s32>(0xF881D0);
inline u8& g_F881D4 = global<u8>(0xF881D4);
inline s32& g_F88958 = global<s32>(0xF88958);
inline Settings& g_F88980 = global<Settings>(0xF88980);
inline Ref<DownloadManager>& g_F8A304 = global<Ref<DownloadManager>>(0xF8A304);
inline Ref<XenonSystemManager>& g_F8ABE8 = global<Ref<XenonSystemManager>>(0xF8ABE8);
inline Ref<Localization>& g_F8BC4C = global<Ref<Localization>>(0xF8BC4C);
inline Ref<Object_19>& g_109CECC = global<Ref<Object_19>>(0x109CECC);
namespace exe {
inline s32 LuaReader_Construct_placed(Word self, const void* arguments) { return callPlaced<s32>(0x4425C0, {{&Cpu::ecx, self}}, {}, arguments); }
inline s32 DownloadManager_Construct(Word self) { return callVia<s32>(k3_009955F0, 0x9955F0, self); }
inline bool XenonSystemManager_HasSelectedUser(Word self) { return callVia<bool>(k3_00A3E510, 0xA3E510, self); }
inline s32 InputManager_Update(Word self, Word a1) { return call<s32>(0xA92C40, self, {a1}); }
inline s32 GamepadForce_SetEnabled(Word self) { return callVia<s32>(k3_00A94C50, 0xA94C50, self); }
inline s32 Localization_ReloadTables(Word self, Word ebx_, Word a1) { return callWith<s32>(0xAA06D0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 Localization_RegisterTableName(Word self, Word a1) { return callVia<s32>(k3_00AA0D30, 0xAA0D30, self, {a1}); }
inline s32 LuaStateOwner_Close_B65E80(Word self) { return callVia<s32>(k3_00B65E80, 0xB65E80, self); }
inline s32 LuaObject_ResultCount(Word self) { return call<s32>(0xB66400, self); }
inline s32 LuaObject_PushBoolean(Word self, Word a1) { return call<s32>(0xB66450, self, {a1}); }
inline s32 LuaStateOwner_Close(Word self) { return call<s32>(0xB669A0, self); }
inline s32 LuaStateOwner_ConstructBorrowed(Word self, Word a1) { return call<s32>(0xB66C00, self, {a1}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 LuaObject_ArgumentAt(Word self, Word a1, Word a2) { return call<s32>(0xB677E0, self, {a1, a2}); }
inline s32 LuaStateOwner_GetGlobals(Word self, Word a1) { return call<s32>(0xB67980, self, {a1}); }
inline s32 LuaObject_OpenCallFrame(Word self, Word a1) { return call<s32>(0xB679B0, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 LuaReader_ReadField(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xBD6830, self, {a1, a2, a3, a4}); }
inline s32 LuaReader_LeaveKeyThunk(Word self) { return call<s32>(0xBD7A20, self); }
inline s32 LuaReader_EnterKey(Word self, Word a1, Word a2) { return call<s32>(0xBD8E20, self, {a1, a2}); }
inline s32 TextScanner_Destruct(Word self) { return call<s32>(0xBEF220, self); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 free_BF6989(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return call<char*>(0x419CC0, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline ProfileManager* ProfileManager_GetSingleton(Word self) { return call<ProfileManager*>(0x425C20, self); }
inline s32 BitCursor_WriteBoolean(Word self, Word a1) { return call<s32>(0x4290B0, self, {a1}); }
inline s32 BitCursor_WriteNumericFloat(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x4295C0, self, {a1, a2, a3, a4, a5}); }
inline s32 ProfileManager_LoadCheckpoint(Word self, Word a1) { return callVia<s32>(k3_004379C0, 0x4379C0, self, {a1}); }
inline s32 ProfileManager_RequestSaveCheckpoint(Word self, Word a1) { return callVia<s32>(k3_00438A00, 0x438A00, self, {a1}); }
inline s32 DownloadManager_FilterKnownNames(Word self, Word a1) { return callVia<s32>(k3_0043EA80, 0x43EA80, self, {a1}); }
inline s32 LuaReader_DestroyStackInstance(Word self) { return callVia<s32>(k3_00441A20, 0x441A20, self); }
inline s32 LuaReader_Construct(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x4425C0, self, {a1, a2, a3, a4, a5}); }
inline InputManager* InputManager_GetSingleton(Word self) { return call<InputManager*>(0x4BEC00, self); }
inline s32 SessionMessage_WriteExtendedHeader(Word self, Word a1) { return callVia<s32>(k3_0075B480, 0x75B480, self, {a1}); }
inline s32 TurningGun_LoadInstanceState(Word self) { return call<s32>(0x85BB50, self); }
inline s32 Settings_ReadArchive(Word self, Word a1) { return call<s32>(0x8D6DC0, self, {a1}); }
inline s32 SEntity_GetSavedEntityLuaData(Word self, Word a1) { return callVia<s32>(k3_009238A0, 0x9238A0, self, {a1}); }
inline s32 Warning_SaveArchive(Word self, Word a1) { return call<s32>(0x96CF10, self, {a1}); }
}
}
