// xscript8ab850e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript8ab850e_types.h"

namespace game::xscript8ab850e {
constexpr u32 kTable_SessionMessage76 = 0xD02CA4;   // table of functions
constexpr u32 kTable_SessionMessageRoot = 0xCE4974;   // table of functions
constexpr u32 kText_luaMW_FailureRepairEnable_failed = 0xD13794;   // "luaMW_FailureRepairEnable failed:"
constexpr u32 kText_luaMW_Save_failed = 0xD136D4;   // "luaMW_Save failed:"
constexpr u32 kText_luaMW_SetRoleAvailable_failed = 0xD13598;   // "luaMW_SetRoleAvailable failed:"
constexpr u32 kText_luakod = 0xD11294;   // "luakod"
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(0xE188A8);
inline s32& g_F88178 = global<s32>(0xF88178);
inline u8& g_F8817C = global<u8>(0xF8817C);
inline s32& g_F881F8 = global<s32>(0xF881F8);
inline u8& g_F881FC = global<u8>(0xF881FC);
namespace exe {
inline bool LuaObject_GetBoolean(Word self) { return call<bool>(0xB66250, self); }
inline Session* LuaObject_GetInteger(Word self) { return call<Session*>(0xB66290, self); }
inline Session* LuaObject_ResultCount(Word self) { return call<Session*>(0xB66400, self); }
inline s32 LuaStateOwner_Close(Word self) { return call<s32>(0xB669A0, self); }
inline s32 LuaStateOwner_ConstructBorrowed(Word self, Word a1) { return call<s32>(0xB66C00, self, {a1}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaTable* LuaObject_ArgumentAt(Word self, Word a1, Word a2) { return call<LuaTable*>(0xB677E0, self, {a1, a2}); }
inline s32 LuaObject_OpenCallFrame(Word self, Word a1) { return call<s32>(0xB679B0, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return call<char*>(0x419CC0, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline u32 Game_GetEffectiveGameMode(Word self) { return callVia<u32>(k3_004BCA50, 0x4BCA50, self); }
inline s32 Game_AssignPartyPlayerSlots(Word self, Word a1) { return call<s32>(0x4C3840, self, {a1}); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, 0x75B430, self, {a1}); }
inline s32 Session_RouteMessage(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x77C2A0, self, {a1, a2, a3}); }
inline Session* ObjectHandle_FromLuaTable(Word self) { return callVia<Session*>(k3_00888AA0, 0x888AA0, self); }
inline Session* LuaTable_GetPtrField(Word self) { return callVia<Session*>(k3_00888D20, 0x888D20, self); }
inline s32 RepairTask_SetFailureRepairEnabled(Word self, Word a1) { return call<s32>(0x939FE0, self, {a1}); }
}
}
