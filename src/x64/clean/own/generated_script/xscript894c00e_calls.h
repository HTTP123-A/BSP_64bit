// xscript894c00e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript894c00e_types.h"

namespace game::xscript894c00e {
constexpr u32 kText_luaMW_IsAreaEmpty_failed = 0xD11CBC;   // "luaMW_IsAreaEmpty failed:"
constexpr u32 kText_luaMW_RemoveAllAirBasePlanes_failed = 0xD11F78;   // "luaMW_RemoveAllAirBasePlanes failed:"
constexpr u32 kText_luakod = 0xD11294;   // "luakod"
inline Ref<Object_7>& g_E188A8 = global<Ref<Object_7>>(0xE188A8);
inline s32& g_F87B78 = global<s32>(0xF87B78);
inline u8& g_F87B7C = global<u8>(0xF87B7C);
inline s32& g_F87C28 = global<s32>(0xF87C28);
inline u8& g_F87C2C = global<u8>(0xF87C2C);
namespace exe {
inline bool spatial_any_ship_in_box(Word self, Word a1, Word a2) { return callVia<bool>(k3_0098B450, 0x98B450, self, {a1, a2}); }
inline float LuaObject_GetNumber(Word self) { return callFloat(0xB66270, self); }
inline AirOps* LuaObject_ResultCount(Word self) { return call<AirOps*>(0xB66400, self); }
inline s32 LuaObject_PushBoolean(Word self, Word a1) { return call<s32>(0xB66450, self, {a1}); }
inline s32 LuaStateOwner_Close(Word self) { return call<s32>(0xB669A0, self); }
inline s32 LuaStateOwner_ConstructBorrowed(Word self, Word a1) { return call<s32>(0xB66C00, self, {a1}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaObject_ArgumentAt(Word self, Word a1, Word a2) { return call<LuaObject*>(0xB677E0, self, {a1, a2}); }
inline s32 LuaObject_OpenCallFrame(Word self, Word a1) { return call<s32>(0xB679B0, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return call<char*>(0x419CC0, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline s32 SpatialIndex_GetSingleton(Word self) { return call<s32>(0x42E630, self); }
inline AirOps* AirOps_GetBlock(Word self, Word edx_) { return callRegistersVia<AirOps*>(k3_006BCD20, 0x6BCD20, self, edx_); }
inline s32 AirOps_RemoveAllStock(Word self) { return callVia<s32>(k3_006C8840, 0x6C8840, self); }
inline AirOps* LuaObject_ReadVector3(Word self, Word edx_) { return callRegistersVia<AirOps*>(k3_00888760, 0x888760, self, edx_); }
inline AirOps* ObjectHandle_FromLuaTable(Word self) { return callVia<AirOps*>(k3_00888AA0, 0x888AA0, self); }
inline bool World_GroundHeightAt(Word self, Word a1, Word a2) { return call<bool>(0x903860, self, {a1, a2}); }
}
}
