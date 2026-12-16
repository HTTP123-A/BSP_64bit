// xplanes95ff10_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xplanes95ff10_types.h"

namespace game::xplanes95ff10 {
constexpr u32 kTable_VehicleClass = 0xD1ACF8;   // table of functions
constexpr u32 kTable_VehicleClass_ = 0xD1ACF4;   // table of functions
constexpr u32 kTable_VehicleClass__ = 0xD1AD38;   // table of functions
constexpr u32 kTable_VehicleClass___ = 0xD1AD34;   // table of functions
constexpr u32 kTable_VehicleClass____ = 0xD1ADBC;   // table of functions
constexpr u32 kTable_VehicleClass_____ = 0xD1ADB8;   // table of functions
constexpr u32 kTable_VehicleClass______ = 0xD1ADF8;   // table of functions
constexpr u32 kTable_VehicleClass_______ = 0xD1ADF4;   // table of functions
constexpr u32 kText_AirField = 0xCE5738;   // "AirField"
constexpr u32 kText_BattleShip = 0xCEB7F0;   // "BattleShip"
constexpr u32 kText_Bomber = 0xCFF608;   // "Bomber"
constexpr u32 kText_Cargo = 0xCEB7E0;   // "Cargo"
constexpr u32 kText_CommandBuilding = 0xCE5870;   // "CommandBuilding"
constexpr u32 kText_Cruiser = 0xCEB7E8;   // "Cruiser"
constexpr u32 kText_Destroyer = 0xCEB7D4;   // "Destroyer"
constexpr u32 kText_DiveBomber = 0xCFF620;   // "DiveBomber"
constexpr u32 kText_Fighter = 0xCEBBE8;   // "Fighter"
constexpr u32 kText_Kamikaze = 0xCFA714;   // "Kamikaze"
constexpr u32 kText_LandFort = 0xCE5864;   // "LandFort"
constexpr u32 kText_LandVehicle = 0xCE5858;   // "LandVehicle"
constexpr u32 kText_MDummyTarget = 0xCFA5F4;   // "MDummyTarget"
constexpr u32 kText_MotherShip = 0xCEB7FC;   // "MotherShip"
constexpr u32 kText_ReconPlane = 0xCFF62C;   // "ReconPlane"
constexpr u32 kText_Shipyard = 0xCE56E8;   // "Shipyard"
constexpr u32 kText_Submarine = 0xCEB7B0;   // "Submarine"
constexpr u32 kText_TorpedoBoat = 0xCEB7C8;   // "TorpedoBoat"
constexpr u32 kText_TorpedoBomber = 0xCFF610;   // "TorpedoBomber"
constexpr u32 kText_Type = 0xCE4780;   // "Type"
constexpr u32 kText_VehicleClass = 0xCE5880;   // "VehicleClass"
inline s32& g_E188A8 = global<s32>(0xE188A8);
namespace exe {
inline s32 LuaObject_Construct(Word self) { return callVia<s32>(k3_00B65F50, 0xB65F50, self); }
inline s32 LuaObject_GetInteger(Word self) { return call<s32>(0xB66290, self); }
inline s32 LuaObject_GetString(Word self) { return call<s32>(0xB662B0, self); }
inline u8 LuaObject_IsUnbound(Word a1) { return callVia<u8>(k3_00B66420, 0xB66420, 0, {a1}); }
inline s32 LuaObject_IterateFirst(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67080, 0xB67080, self, {a1, a2}); }
inline s32 LuaObject_IterateNext(Word self, Word a1, Word a2) { return call<s32>(0xB67190, self, {a1, a2}); }
inline LuaObject* LuaObject_Destruct(Word self, Word eax_) { return callWith<LuaObject*>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaObject_GetByName(Word self, Word a1, Word a2) { return call<LuaObject*>(0xB67800, self, {a1, a2}); }
inline LuaObject* LuaStateOwner_GetGlobals(Word self, Word a1) { return call<LuaObject*>(0xB67980, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline ShipClass* operator_new(Word a1) { return call<ShipClass*>(0xBF55BE, 0, {a1}); }
inline s32 stricmp(Word a1, Word a2) { return call<s32>(0xBF7FBF, 0, {a1, a2}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline LuaObject* NativeString_DestroyStorage(Word self) { return callVia<LuaObject*>(k3_0041DD20, 0x41DD20, self); }
inline LuaObject* NativeString_Resize(Word self, Word a1, Word a2) { return call<LuaObject*>(0x41DD40, self, {a1, a2}); }
inline bool NativeString_EqualsCStringInsensitive(Word self, Word a1) { return callVia<bool>(k3_00425850, 0x425850, self, {a1}); }
inline s32 VehicleClassRegistry_ResizeCache(Word self, Word a1) { return call<s32>(0x437BD0, self, {a1}); }
inline Object_5* VehicleClassRegistry_GetSingleton(Word self) { return call<Object_5*>(0x437F50, self); }
inline VehicleClass* Memory_AllocZeroed(Word self) { return callVia<VehicleClass*>(k3_00470B80, 0x470B80, self); }
inline ShipClass* VehicleClass_ConstructLandFort(Word self) { return callVia<ShipClass*>(k3_00749180, 0x749180, self); }
inline ShipClass* VehicleClass_ConstructReconPlane(Word self) { return callVia<ShipClass*>(k3_00951AA0, 0x951AA0, self); }
inline ShipClass* VehicleClass_ConstructFighter(Word self) { return callVia<ShipClass*>(k3_00951AF0, 0x951AF0, self); }
inline ShipClass* VehicleClass_ConstructDiveBomber(Word self) { return call<ShipClass*>(0x951B40, self); }
inline ShipClass* VehicleClass_ConstructTorpedoBomber(Word self) { return call<ShipClass*>(0x951C20, self); }
inline ShipClass* VehicleClass_ConstructKamikaze(Word self) { return call<ShipClass*>(0x951D00, self); }
inline ShipClass* VehicleClass_ConstructLevelBomber(Word self) { return call<ShipClass*>(0x951DE0, self); }
inline ShipClass* VehicleClass_ConstructCommandBuilding(Word self) { return callVia<ShipClass*>(k3_00951E30, 0x951E30, self); }
inline ShipClass* VehicleClass_ConstructAirField(Word self) { return callVia<ShipClass*>(k3_0095FEE0, 0x95FEE0, self); }
inline ShipClass* VehicleClass_ConstructShipyard(Word self) { return callVia<ShipClass*>(k3_0095FF50, 0x95FF50, self); }
inline ShipClass* VehicleClass_ConstructLandVehicle(Word self) { return call<ShipClass*>(0x95FFC0, self); }
inline s32 ShipClass_ConstructBase(Word self) { return callVia<s32>(k3_00963380, 0x963380, self); }
inline ShipClass* VehicleClass_ConstructSubmarine(Word self) { return callVia<ShipClass*>(k3_00963DB0, 0x963DB0, self); }
inline ShipClass* VehicleClass_ConstructTorpedoBoat(Word self) { return call<ShipClass*>(0x963E40, self); }
inline ShipClass* VehicleClass_ConstructMotherShip(Word self) { return callVia<ShipClass*>(k3_00963EC0, 0x963EC0, self); }
}
}
