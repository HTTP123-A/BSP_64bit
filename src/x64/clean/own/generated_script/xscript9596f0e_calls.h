// xscript9596f0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript9596f0e_types.h"

namespace game::xscript9596f0e {
constexpr u32 kText_Class = 0xD1A95C;   // "Class_"
constexpr u32 kText_DiveBomber = 0xCFF620;   // "DiveBomber"
constexpr u32 kText_Fighter = 0xCEBBE8;   // "Fighter"
constexpr u32 kText_Kamikaze = 0xCFA714;   // "Kamikaze"
constexpr u32 kText_LargeReconPlane = 0xD0D074;   // "LargeReconPlane"
constexpr u32 kText_LevelBomber = 0xD0D068;   // "LevelBomber"
constexpr u32 kText_Race = 0xCE8EE0;   // "Race"
constexpr u32 kText_ReconPlane = 0xCFF62C;   // "ReconPlane"
constexpr u32 kText_SmallReconPlane = 0xD0D084;   // "SmallReconPlane"
constexpr u32 kText_TorpedoBomber = 0xCFF610;   // "TorpedoBomber"
constexpr u32 kText_Type = 0xCE4780;   // "Type"
constexpr u32 kText_VehicleClass = 0xCE5880;   // "VehicleClass"
constexpr u32 kText_enemy = 0xD1A954;   // "enemy_"
constexpr u32 kText_own = 0xD1A94C;   // "own_"
inline s32& g_E188A8 = global<s32>(0xE188A8);
namespace exe {
inline s32 LuaObject_GetString(Word self) { return call<s32>(0xB662B0, self); }
inline LuaObject* LuaReference_GetIntegerOrDefault(Word self, Word a1) { return callVia<LuaObject*>(k3_00B66380, 0xB66380, self, {a1}); }
inline LuaObject* LuaObject_Destruct(Word self, Word eax_) { return callWith<LuaObject*>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 LuaObject_GetByIndex(Word self, Word a1, Word a2) { return call<s32>(0xB67720, self, {a1, a2}); }
inline LuaObject* LuaObject_GetByName(Word self, Word a1, Word a2) { return call<LuaObject*>(0xB67800, self, {a1, a2}); }
inline LuaObject* LuaStateOwner_GetGlobals(Word self, Word a1) { return call<LuaObject*>(0xB67980, self, {a1}); }
inline LuaObject* SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<LuaObject*>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 stricmp(Word a1, Word a2) { return call<s32>(0xBF7FBF, 0, {a1, a2}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline LuaObject* NativeString_Assign(Word self, Word a1) { return callVia<LuaObject*>(k3_0041E870, 0x41E870, self, {a1}); }
inline bool NativeString_EqualsCStringInsensitive(Word self, Word a1) { return callVia<bool>(k3_00425850, 0x425850, self, {a1}); }
inline s32 VehicleClassPartyRows_Resize(Word self, Word a1) { return callVia<s32>(k3_004359E0, 0x4359E0, self, {a1}); }
inline Object_10* VehicleClassRegistry_GetSingleton(Word self) { return call<Object_10*>(0x437F50, self); }
inline LuaObject* NativeString_AppendInt(Word self, Word a1) { return callVia<LuaObject*>(k3_004CACA0, 0x4CACA0, self, {a1}); }
inline s32 function_7480A0(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_007480A0, 0x7480A0, self, edx_, {a1, a2}); }
inline s32 copy_14(Word a1, Word a2, Word a3) { return callVia<s32>(k3_009588A0, 0x9588A0, 0, {a1, a2, a3}); }
inline s32 function_9596F0(Word a1, Word a2, Word a3) { return callVia<s32>(k3_009596F0, 0x9596F0, 0, {a1, a2, a3}); }
inline s32 uninitialized_fill_n_14(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_0095A740, 0x95A740, self, edx_, {a1, a2, a3, a4}); }
inline bool VehicleClass_IsEnemyOfLocalParty(Word self) { return callVia<bool>(k3_0095BAB0, 0x95BAB0, self); }
}
}
