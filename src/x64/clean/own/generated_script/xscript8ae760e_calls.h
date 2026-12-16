// xscript8ae760e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript8ae760e_types.h"

namespace game::xscript8ae760e {
constexpr u32 kText_luaMW_GetAirbaseOrders_failed = 0xD138E0;   // "luaMW_GetAirbaseOrders failed:"
constexpr u32 kText_luaMW_SetAirbaseOrders_failed = 0xD13900;   // "luaMW_SetAirbaseOrders failed:"
constexpr u32 kText_luakod = 0xD11294;   // "luakod"
inline s32& g_F88248 = global<s32>(0xF88248);
inline u8& g_F8824C = global<u8>(0xF8824C);
inline s32& g_F88250 = global<s32>(0xF88250);
inline u8& g_F88254 = global<u8>(0xF88254);
namespace exe {
inline bool LuaObject_GetBoolean(Word self) { return call<bool>(0xB66250, self); }
inline s32 LuaObject_GetInteger(Word self) { return call<s32>(0xB66290, self); }
inline AirOpsBlock* LuaObject_ResultCount(Word self) { return call<AirOpsBlock*>(0xB66400, self); }
inline s32 LuaObject_PushBoolean(Word self, Word a1) { return call<s32>(0xB66450, self, {a1}); }
inline s32 LuaObject_PushInteger(Word self, Word a1) { return call<s32>(0xB664B0, self, {a1}); }
inline s32 LuaStateOwner_Close(Word self) { return call<s32>(0xB669A0, self); }
inline s32 LuaStateOwner_ConstructBorrowed(Word self, Word a1) { return call<s32>(0xB66C00, self, {a1}); }
inline AirOpsBlock* LuaObject_Destruct(Word self, Word eax_) { return callWith<AirOpsBlock*>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline ObjectHandle* LuaObject_ArgumentAt(Word self, Word a1, Word a2) { return call<ObjectHandle*>(0xB677E0, self, {a1, a2}); }
inline s32 LuaObject_OpenCallFrame(Word self, Word a1) { return call<s32>(0xB679B0, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return call<char*>(0x419CC0, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline AirOpsBlock* AirOps_GetBlock(Word self, Word edx_) { return callRegistersVia<AirOpsBlock*>(k3_006BCD20, 0x6BCD20, self, edx_); }
inline AirOpsBlock* AirOpsBlock_SetOrders(Word self, Word a1, Word a2, Word a3) { return callVia<AirOpsBlock*>(k3_006BF650, 0x6BF650, self, {a1, a2, a3}); }
inline AirOps* ObjectHandle_FromLuaTable(Word self) { return callVia<AirOps*>(k3_00888AA0, 0x888AA0, self); }
}
}
