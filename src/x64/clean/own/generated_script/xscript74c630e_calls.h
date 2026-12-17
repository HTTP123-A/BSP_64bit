// xscript74c630e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript74c630e_types.h"

namespace game::xscript74c630e {
constexpr u32 kText_BigLandingShip = game::exe::var::text::BigLandingShip;   // "BigLandingShip"
constexpr u32 kText_ClassId = game::exe::var::text::ClassId;   // "ClassId"
constexpr u32 kText_ClassName = game::exe::var::text::ClassName;   // "ClassName"
constexpr u32 kText_Classes = game::exe::var::text::Classes;   // "Classes"
constexpr u32 kText_LCVP = game::exe::var::text::LCVP;   // "LCVP"
constexpr u32 kText_LSM = game::exe::var::text::LSM;   // "LSM"
constexpr u32 kText_LandedCapturePower = game::exe::var::text::LandedCapturePower;   // "LandedCapturePower"
constexpr u32 kText_LandedDamage = game::exe::var::text::LandedDamage;   // "LandedDamage"
constexpr u32 kText_LandingTroopClass = game::exe::var::text::LandingTroopClass;   // "LandingTroopClass"
constexpr u32 kText_LandingTroopType = game::exe::var::text::LandingTroopType;   // "LandingTroopType"
constexpr u32 kText_Rocketer = game::exe::var::text::Rocketer;   // "Rocketer"
constexpr u32 kText_Soldier = game::exe::var::text::Soldier;   // "Soldier"
constexpr u32 kText_SubType = game::exe::var::text::SubType;   // "SubType"
constexpr u32 kText_Type = game::exe::var::planes::nameType;   // "Type"
constexpr u32 kText_Vehicle = game::exe::var::text::Vehicle;   // "Vehicle"
inline s32& g_E188A8 = global<s32>(game::exe::var::theGame);
namespace exe {
inline s32 LuaObject_Construct(Word self) { return callVia<s32>(k3_00B65F50, game::exe::fn::luaObject::construct, self); }
inline u8 LuaObject_IsString(Word self) { return callVia<u8>(k3_00B660A0, game::exe::fn::script::BSP_LuaObject_IsString, self); }
inline VehicleClass* LuaObject_GetInteger(Word self) { return callVia<VehicleClass*>(k3_00B66290, game::exe::fn::scriptArgs::toInteger, self); }
inline Object_5* LuaObject_GetString(Word self) { return callVia<Object_5*>(k3_00B662B0, game::exe::fn::lua::text, self); }
inline bool LuaReference_GetBooleanOrDefault(Word self, Word a1) { return callVia<bool>(k3_00B662F0, game::exe::fn::script::BSP_LuaReference_GetBooleanOrDefault, self, {a1}); }
inline s32 LuaReference_GetIntegerOrDefault(Word self, Word a1) { return callVia<s32>(k3_00B66380, game::exe::fn::luaReference::getIntegerOrDefault, self, {a1}); }
inline bool LuaObject_IsUnbound(Word a1) { return callVia<bool>(k3_00B66420, game::exe::fn::mission::pairsOver, 0, {a1}); }
inline s32 LuaObject_IterateFirst(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67080, game::exe::fn::mission::firstPair, self, {a1, a2}); }
inline s32 LuaObject_IterateNext(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67190, game::exe::fn::mission::nextPair, self, {a1, a2}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 LuaObject_GetByIndex(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67720, game::exe::fn::lua::byIndex, self, {a1, a2}); }
inline LuaReference* LuaObject_GetByName(Word self, Word a1, Word a2) { return callVia<LuaReference*>(k3_00B67800, game::exe::fn::lua::byName, self, {a1, a2}); }
inline LuaObject* LuaStateOwner_GetGlobals(Word self, Word a1) { return callVia<LuaObject*>(k3_00B67980, game::exe::fn::lua::globals, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 stricmp(Word a1, Word a2) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline GameplaySettings* GameSettings_GetSingleton(Word self) { return callVia<GameplaySettings*>(k3_00424C40, game::exe::fn::settings::get, self); }
inline s32 VehicleVisualClass_GetOrCreate(Word self) { return callVia<s32>(k3_0047B3C0, game::exe::fn::other::BSP_VehicleVisualClass_GetOrCreate, self); }
inline s32 SoldierClass_GetOrLoad(Word self) { return callVia<s32>(k3_004B1400, game::exe::fn::other::SoldierClass_GetOrLoad_004B1400, self); }
inline s32 ShipClass_ReadLuaFields(Word self, Word a1) { return callVia<s32>(k3_00831840, game::exe::fn::ships::BSP_ShipClass_ReadLuaFields, self, {a1}); }
inline Object_9* GameplaySettings_GetShipTuningBlock(Word self) { return callVia<Object_9*>(k3_00837DE0, game::exe::fn::ships::BSP_GameplaySettings_GetShipTuningBlock, self); }
inline VehicleVisualClass* VehicleClass_GetOrCreate(Word self, Word edx_, Word ebx_) { return callWith<VehicleVisualClass*>(game::exe::fn::unitClass::byNumber, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::ebx, ebx_}}, {}); }
}
}
