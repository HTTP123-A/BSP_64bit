#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h50e3c0_types.h"

namespace game::h50e3c0 {
constexpr u32 kText_BattleShip = 0xCEB7F0;   // "BattleShip"
constexpr u32 kText_Cruiser = 0xCEB7E8;   // "Cruiser"
constexpr u32 kText_Destroyer = 0xCEB7D4;   // "Destroyer"
constexpr u32 kText_Fighter = 0xCEBBE8;   // "Fighter"
constexpr u32 kText_HeavyCruiser = 0xCEB14C;   // "HeavyCruiser"
constexpr u32 kText_Submarine = 0xCEB7B0;   // "Submarine"
constexpr u32 kText_TorpedoBoat = 0xCEB7C8;   // "TorpedoBoat"
constexpr u32 kText_Type = 0xCE4780;   // "Type"
constexpr u32 kText_VehicleClass = 0xCE5880;   // "VehicleClass"
constexpr u32 kText__0_0_0 = 0xCEBBE0;   // "0_0_0"
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(0xE188A8);
inline s32& g_E1956C = global<s32>(0xE1956C);
namespace exe {
inline s32 LuaObject_Construct(Word self) { return callVia<s32>(k3_00B65F50, 0xB65F50, self); }
inline bool LuaObject_IsBoolean(Word self) { return call<bool>(0xB66000, self); }
inline bool LuaObject_GetBoolean(Word self) { return call<bool>(0xB66250, self); }
inline s32 LuaObject_GetString(Word self) { return call<s32>(0xB662B0, self); }
inline s32 LuaObject_Assign(Word self, Word a1) { return call<s32>(0xB67690, self, {a1}); }
inline s32 LuaObject_Destruct(Word self) { return call<s32>(0xB67700, self); }
inline s32 LuaObject_GetByIndex(Word self, Word a1, Word a2) { return call<s32>(0xB67720, self, {a1, a2}); }
inline LuaObject* LuaObject_GetByName(Word self, Word a1, Word a2) { return call<LuaObject*>(0xB67800, self, {a1, a2}); }
inline LuaObject* LuaStateOwner_GetGlobals(Word self, Word a1) { return call<LuaObject*>(0xB67980, self, {a1}); }
inline char* SizedStoragePool_AllocateBlock(Word self, Word a1, Word a2) { return call<char*>(0xBD1120, self, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word a1, Word a2, Word a3) { return call<s32>(0xBD1510, self, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 stricmp(Word a1, Word a2) { return call<s32>(0xBF7FBF, 0, {a1, a2}); }
inline s32 function_BF8417(Word a1) { return call<s32>(0xBF8417, 0, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 NativeString_AssignCString(Word self, Word a1) { return callVia<s32>(k3_0041E350, 0x41E350, self, {a1}); }
inline s32 NativeString_FromInt(Word self, Word a1) { return call<s32>(0x4260B0, self, {a1}); }
inline s32 function_441F30(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x441F30, self, {a1, a2, a3, a4}); }
inline s32 STL_CheckedNativeStringVector_Append(Word self, Word a1) { return call<s32>(0x450540, self, {a1}); }
inline s32 STL_CheckedNativeStringVector_EraseRange(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x4954F0, self, {a1, a2, a3, a4, a5}); }
inline s32 Game_GetEffectiveGameMode(Word self) { return callVia<s32>(k3_004BCA50, 0x4BCA50, self); }
inline u8 VehicleClassLua_IsHeavyCruiser(Word a1) { return callVia<u8>(k3_004FAB40, 0x4FAB40, 0, {a1}); }
inline s32 TacticalLibrary_FindEntryById(Word self, Word a1) { return callVia<s32>(k3_004FB090, 0x4FB090, self, {a1}); }
inline s32 VehicleClassLua_GetType(Word a1, Word a2) { return callVia<s32>(k3_004FD7C0, 0x4FD7C0, 0, {a1, a2}); }
inline s32 StringVector_Assign(Word self, Word a1) { return callVia<s32>(k3_00506C80, 0x506C80, self, {a1}); }
inline s32 function_50A110(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_0050A110, 0x50A110, self, {a1, a2, a3, a4, a5}); }
inline s32 TacticalLibrary_ReadVehicleClassRow(Word ebx_, Word a1, Word a2, Word a3, Word a4) { return callWith<s32>(0x50A400, {{&Cpu::ebx, ebx_}}, {a1, a2, a3, a4}); }
inline s32 function_50E110(Word self, Word a1) { return call<s32>(0x50E110, self, {a1}); }
}
}
