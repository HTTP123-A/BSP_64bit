// xscript74c630e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript74c630e_types.h"

namespace game::xscript74c630e {
constexpr u32 kText_BigLandingShip = 0xCFFD08;   // "BigLandingShip"
constexpr u32 kText_ClassId = 0xCE6920;   // "ClassId"
constexpr u32 kText_ClassName = 0xCE6930;   // "ClassName"
constexpr u32 kText_Classes = 0xCE6944;   // "Classes"
constexpr u32 kText_LCVP = 0xCFFCBC;   // "LCVP"
constexpr u32 kText_LSM = 0xCFFCB8;   // "LSM"
constexpr u32 kText_LandedCapturePower = 0xCFFCE4;   // "LandedCapturePower"
constexpr u32 kText_LandedDamage = 0xCFFCF8;   // "LandedDamage"
constexpr u32 kText_LandingTroopClass = 0xCE69AC;   // "LandingTroopClass"
constexpr u32 kText_LandingTroopType = 0xCFFCD0;   // "LandingTroopType"
constexpr u32 kText_Rocketer = 0xCFFCC4;   // "Rocketer"
constexpr u32 kText_Soldier = 0xCE693C;   // "Soldier"
constexpr u32 kText_SubType = 0xCFA9D0;   // "SubType"
constexpr u32 kText_Type = 0xCE4780;   // "Type"
constexpr u32 kText_Vehicle = 0xCE6928;   // "Vehicle"
inline s32& g_E188A8 = global<s32>(0xE188A8);
namespace exe {
inline s32 LuaObject_Construct(Word self) { return callVia<s32>(k3_00B65F50, 0xB65F50, self); }
inline u8 LuaObject_IsString(Word self) { return call<u8>(0xB660A0, self); }
inline VehicleClass* LuaObject_GetInteger(Word self) { return call<VehicleClass*>(0xB66290, self); }
inline Object_5* LuaObject_GetString(Word self) { return call<Object_5*>(0xB662B0, self); }
inline bool LuaReference_GetBooleanOrDefault(Word self, Word a1) { return callVia<bool>(k3_00B662F0, 0xB662F0, self, {a1}); }
inline s32 LuaReference_GetIntegerOrDefault(Word self, Word a1) { return callVia<s32>(k3_00B66380, 0xB66380, self, {a1}); }
inline bool LuaObject_IsUnbound(Word a1) { return callVia<bool>(k3_00B66420, 0xB66420, 0, {a1}); }
inline s32 LuaObject_IterateFirst(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67080, 0xB67080, self, {a1, a2}); }
inline s32 LuaObject_IterateNext(Word self, Word a1, Word a2) { return call<s32>(0xB67190, self, {a1, a2}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 LuaObject_GetByIndex(Word self, Word a1, Word a2) { return call<s32>(0xB67720, self, {a1, a2}); }
inline LuaReference* LuaObject_GetByName(Word self, Word a1, Word a2) { return call<LuaReference*>(0xB67800, self, {a1, a2}); }
inline LuaObject* LuaStateOwner_GetGlobals(Word self, Word a1) { return call<LuaObject*>(0xB67980, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 stricmp(Word a1, Word a2) { return call<s32>(0xBF7FBF, 0, {a1, a2}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline GameplaySettings* GameSettings_GetSingleton(Word self) { return call<GameplaySettings*>(0x424C40, self); }
inline s32 VehicleVisualClass_GetOrCreate(Word self) { return callVia<s32>(k3_0047B3C0, 0x47B3C0, self); }
inline s32 SoldierClass_GetOrLoad(Word self) { return callVia<s32>(k3_004B1400, 0x4B1400, self); }
inline s32 ShipClass_ReadLuaFields(Word self, Word a1) { return call<s32>(0x831840, self, {a1}); }
inline Object_9* GameplaySettings_GetShipTuningBlock(Word self) { return call<Object_9*>(0x837DE0, self); }
inline VehicleVisualClass* VehicleClass_GetOrCreate(Word self, Word edx_, Word ebx_) { return callWith<VehicleVisualClass*>(0x964790, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::ebx, ebx_}}, {}); }
}
}
