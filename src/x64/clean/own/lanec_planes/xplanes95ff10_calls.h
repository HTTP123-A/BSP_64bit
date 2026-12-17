// xplanes95ff10_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xplanes95ff10_types.h"

namespace game::xplanes95ff10 {
constexpr u32 kTable_VehicleClass = game::exe::var::rdata::rdata_D1ACF8;   // table of functions
constexpr u32 kTable_VehicleClass_ = game::exe::var::rdata::rdata_D1ACF4;   // table of functions
constexpr u32 kTable_VehicleClass__ = game::exe::var::rdata::rdata_D1AD38;   // table of functions
constexpr u32 kTable_VehicleClass___ = game::exe::var::rdata::rdata_D1AD34;   // table of functions
constexpr u32 kTable_VehicleClass____ = game::exe::var::rdata::rdata_D1ADBC;   // table of functions
constexpr u32 kTable_VehicleClass_____ = game::exe::var::rdata::rdata_D1ADB8;   // table of functions
constexpr u32 kTable_VehicleClass______ = game::exe::var::rdata::rdata_D1ADF8;   // table of functions
constexpr u32 kTable_VehicleClass_______ = game::exe::var::rdata::rdata_D1ADF4;   // table of functions
constexpr u32 kText_AirField = game::exe::var::text::AirField;   // "AirField"
constexpr u32 kText_BattleShip = game::exe::var::text::BattleShip;   // "BattleShip"
constexpr u32 kText_Bomber = game::exe::var::text::Bomber;   // "Bomber"
constexpr u32 kText_Cargo = game::exe::var::text::Cargo;   // "Cargo"
constexpr u32 kText_CommandBuilding = game::exe::var::text::CommandBuilding;   // "CommandBuilding"
constexpr u32 kText_Cruiser = game::exe::var::text::Cruiser;   // "Cruiser"
constexpr u32 kText_Destroyer = game::exe::var::text::Destroyer;   // "Destroyer"
constexpr u32 kText_DiveBomber = game::exe::var::text::DiveBomber;   // "DiveBomber"
constexpr u32 kText_Fighter = game::exe::var::text::Fighter;   // "Fighter"
constexpr u32 kText_Kamikaze = game::exe::var::text::Kamikaze;   // "Kamikaze"
constexpr u32 kText_LandFort = game::exe::var::text::LandFort;   // "LandFort"
constexpr u32 kText_LandVehicle = game::exe::var::text::LandVehicle;   // "LandVehicle"
constexpr u32 kText_MDummyTarget = game::exe::var::text::MDummyTarget;   // "MDummyTarget"
constexpr u32 kText_MotherShip = game::exe::var::text::MotherShip;   // "MotherShip"
constexpr u32 kText_ReconPlane = game::exe::var::text::ReconPlane;   // "ReconPlane"
constexpr u32 kText_Shipyard = game::exe::var::text::Shipyard;   // "Shipyard"
constexpr u32 kText_Submarine = game::exe::var::text::Submarine;   // "Submarine"
constexpr u32 kText_TorpedoBoat = game::exe::var::text::TorpedoBoat;   // "TorpedoBoat"
constexpr u32 kText_TorpedoBomber = game::exe::var::text::TorpedoBomber;   // "TorpedoBomber"
constexpr u32 kText_Type = game::exe::var::planes::nameType;   // "Type"
constexpr u32 kText_VehicleClass = game::exe::var::text::VehicleClass;   // "VehicleClass"
inline s32& g_E188A8 = global<s32>(game::exe::var::theGame);
namespace exe {
inline s32 LuaObject_Construct(Word self) { return callVia<s32>(k3_00B65F50, game::exe::fn::luaObject::construct, self); }
inline s32 LuaObject_GetInteger(Word self) { return callVia<s32>(k3_00B66290, game::exe::fn::scriptArgs::toInteger, self); }
inline s32 LuaObject_GetString(Word self) { return callVia<s32>(k3_00B662B0, game::exe::fn::lua::text, self); }
inline u8 LuaObject_IsUnbound(Word a1) { return callVia<u8>(k3_00B66420, game::exe::fn::mission::pairsOver, 0, {a1}); }
inline s32 LuaObject_IterateFirst(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67080, game::exe::fn::mission::firstPair, self, {a1, a2}); }
inline s32 LuaObject_IterateNext(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67190, game::exe::fn::mission::nextPair, self, {a1, a2}); }
inline LuaObject* LuaObject_Destruct(Word self, Word eax_) { return callWith<LuaObject*>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaObject_GetByName(Word self, Word a1, Word a2) { return callVia<LuaObject*>(k3_00B67800, game::exe::fn::lua::byName, self, {a1, a2}); }
inline LuaObject* LuaStateOwner_GetGlobals(Word self, Word a1) { return callVia<LuaObject*>(k3_00B67980, game::exe::fn::lua::globals, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline ShipClass* operator_new(Word a1) { return call<ShipClass*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 stricmp(Word a1, Word a2) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline LuaObject* NativeString_DestroyStorage(Word self) { return callVia<LuaObject*>(k3_0041DD20, game::exe::fn::other::BSP_NativeString_DestroyStorage, self); }
inline LuaObject* NativeString_Resize(Word self, Word a1, Word a2) { return callVia<LuaObject*>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline bool NativeString_EqualsCStringInsensitive(Word self, Word a1) { return callVia<bool>(k3_00425850, game::exe::fn::nativeString::equalsCStringInsensitive, self, {a1}); }
inline s32 VehicleClassRegistry_ResizeCache(Word self, Word a1) { return callVia<s32>(k3_00437BD0, game::exe::fn::vehicleClassRegistry::resizeCache, self, {a1}); }
inline Object_5* VehicleClassRegistry_GetSingleton(Word self) { return callVia<Object_5*>(k3_00437F50, game::exe::fn::mission::unitClasses, self); }
inline VehicleClass* Memory_AllocZeroed(Word self) { return callVia<VehicleClass*>(k3_00470B80, game::exe::fn::other::BSP_Memory_AllocZeroed, self); }
inline ShipClass* VehicleClass_ConstructLandFort(Word self) { return callVia<ShipClass*>(k3_00749180, game::exe::fn::other::BSP_VehicleClass_ConstructLandFort, self); }
inline ShipClass* VehicleClass_ConstructReconPlane(Word self) { return callVia<ShipClass*>(k3_00951AA0, game::exe::fn::planes::BSP_VehicleClass_ConstructReconPlane, self); }
inline ShipClass* VehicleClass_ConstructFighter(Word self) { return callVia<ShipClass*>(k3_00951AF0, game::exe::fn::other::BSP_VehicleClass_ConstructFighter, self); }
inline ShipClass* VehicleClass_ConstructDiveBomber(Word self) { return callVia<ShipClass*>(k3_00951B40, game::exe::fn::weapons::BSP_VehicleClass_ConstructDiveBomber, self); }
inline ShipClass* VehicleClass_ConstructTorpedoBomber(Word self) { return callVia<ShipClass*>(k3_00951C20, game::exe::fn::weapons::BSP_VehicleClass_ConstructTorpedoBomber, self); }
inline ShipClass* VehicleClass_ConstructKamikaze(Word self) { return callVia<ShipClass*>(k3_00951D00, game::exe::fn::other::BSP_VehicleClass_ConstructKamikaze, self); }
inline ShipClass* VehicleClass_ConstructLevelBomber(Word self) { return callVia<ShipClass*>(k3_00951DE0, game::exe::fn::weapons::BSP_VehicleClass_ConstructLevelBomber, self); }
inline ShipClass* VehicleClass_ConstructCommandBuilding(Word self) { return callVia<ShipClass*>(k3_00951E30, game::exe::fn::other::BSP_VehicleClass_ConstructCommandBuilding, self); }
inline ShipClass* VehicleClass_ConstructAirField(Word self) { return callVia<ShipClass*>(k3_0095FEE0, game::exe::fn::planes::BSP_VehicleClass_ConstructAirField, self); }
inline ShipClass* VehicleClass_ConstructShipyard(Word self) { return callVia<ShipClass*>(k3_0095FF50, game::exe::fn::ships::BSP_VehicleClass_ConstructShipyard, self); }
inline ShipClass* VehicleClass_ConstructLandVehicle(Word self) { return callVia<ShipClass*>(k3_0095FFC0, game::exe::fn::other::BSP_VehicleClass_ConstructLandVehicle, self); }
inline s32 ShipClass_ConstructBase(Word self) { return callVia<s32>(k3_00963380, game::exe::fn::shipClass::construct, self); }
inline ShipClass* VehicleClass_ConstructSubmarine(Word self) { return callVia<ShipClass*>(k3_00963DB0, game::exe::fn::ships::BSP_VehicleClass_ConstructSubmarine, self); }
inline ShipClass* VehicleClass_ConstructTorpedoBoat(Word self) { return callVia<ShipClass*>(k3_00963E40, game::exe::fn::weapons::BSP_VehicleClass_ConstructTorpedoBoat, self); }
inline ShipClass* VehicleClass_ConstructMotherShip(Word self) { return callVia<ShipClass*>(k3_00963EC0, game::exe::fn::ships::BSP_VehicleClass_ConstructMotherShip, self); }
}
}
