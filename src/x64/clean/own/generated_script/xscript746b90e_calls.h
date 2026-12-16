// xscript746b90e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript746b90e_types.h"

namespace game::xscript746b90e {
constexpr u32 kTable_length_error_std = game::exe::var::rdata::rdata_D69260;   // table of functions
constexpr u32 kText_AirField = game::exe::var::text::AirField;   // "AirField"
constexpr u32 kText_BattleShip = game::exe::var::text::BattleShip;   // "BattleShip"
constexpr u32 kText_Bomber = game::exe::var::text::Bomber;   // "Bomber"
constexpr u32 kText_Cargo = game::exe::var::text::Cargo;   // "Cargo"
constexpr u32 kText_Cruiser = game::exe::var::text::Cruiser;   // "Cruiser"
constexpr u32 kText_Destroyer = game::exe::var::text::Destroyer;   // "Destroyer"
constexpr u32 kText_DiveBomber = game::exe::var::text::DiveBomber;   // "DiveBomber"
constexpr u32 kText_Fighter = game::exe::var::text::Fighter;   // "Fighter"
constexpr u32 kText_Kamikaze = game::exe::var::text::Kamikaze;   // "Kamikaze"
constexpr u32 kText_LandFort = game::exe::var::text::LandFort;   // "LandFort"
constexpr u32 kText_LandVehicle = game::exe::var::text::LandVehicle;   // "LandVehicle"
constexpr u32 kText_LandingShip = game::exe::var::text::LandingShip;   // "LandingShip"
constexpr u32 kText_MotherShip = game::exe::var::text::MotherShip;   // "MotherShip"
constexpr u32 kText_ReconPlane = game::exe::var::text::ReconPlane;   // "ReconPlane"
constexpr u32 kText_Shipyard = game::exe::var::text::Shipyard;   // "Shipyard"
constexpr u32 kText_Submarine = game::exe::var::text::Submarine;   // "Submarine"
constexpr u32 kText_TorpedoBoat = game::exe::var::text::TorpedoBoat;   // "TorpedoBoat"
constexpr u32 kText_TorpedoBomber = game::exe::var::text::TorpedoBomber;   // "TorpedoBomber"
constexpr u32 kText_vector_T_too_long = game::exe::var::text::vector_T_too_long;   // "vector<T> too long"
namespace exe {
inline bool LuaObject_IsNil(Word self) { return callVia<bool>(k3_00B65FB0, game::exe::fn::planes::luaIsNil, self); }
inline s32 LuaObject_GetString(Word self) { return callVia<s32>(k3_00B662B0, game::exe::fn::lua::text, self); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, game::exe::fn::other::BSP_NativeLegacyLogicError_Construct, self, {a1}); }
inline s32 NativeString_DestroyStorage(Word self) { return callVia<s32>(k3_0041DD20, game::exe::fn::other::BSP_NativeString_DestroyStorage, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline bool NativeString_EqualsCStringInsensitive(Word self, Word a1) { return callVia<bool>(k3_00425850, game::exe::fn::nativeString::equalsCStringInsensitive, self, {a1}); }
}
}
