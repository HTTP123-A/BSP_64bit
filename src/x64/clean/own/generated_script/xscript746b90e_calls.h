// xscript746b90e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript746b90e_types.h"

namespace game::xscript746b90e {
constexpr u32 kTable_length_error_std = 0xD69260;   // table of functions
constexpr u32 kText_AirField = 0xCE5738;   // "AirField"
constexpr u32 kText_BattleShip = 0xCEB7F0;   // "BattleShip"
constexpr u32 kText_Bomber = 0xCFF608;   // "Bomber"
constexpr u32 kText_Cargo = 0xCEB7E0;   // "Cargo"
constexpr u32 kText_Cruiser = 0xCEB7E8;   // "Cruiser"
constexpr u32 kText_Destroyer = 0xCEB7D4;   // "Destroyer"
constexpr u32 kText_DiveBomber = 0xCFF620;   // "DiveBomber"
constexpr u32 kText_Fighter = 0xCEBBE8;   // "Fighter"
constexpr u32 kText_Kamikaze = 0xCFA714;   // "Kamikaze"
constexpr u32 kText_LandFort = 0xCE5864;   // "LandFort"
constexpr u32 kText_LandVehicle = 0xCE5858;   // "LandVehicle"
constexpr u32 kText_LandingShip = 0xCEB7BC;   // "LandingShip"
constexpr u32 kText_MotherShip = 0xCEB7FC;   // "MotherShip"
constexpr u32 kText_ReconPlane = 0xCFF62C;   // "ReconPlane"
constexpr u32 kText_Shipyard = 0xCE56E8;   // "Shipyard"
constexpr u32 kText_Submarine = 0xCEB7B0;   // "Submarine"
constexpr u32 kText_TorpedoBoat = 0xCEB7C8;   // "TorpedoBoat"
constexpr u32 kText_TorpedoBomber = 0xCFF610;   // "TorpedoBomber"
constexpr u32 kText_vector_T_too_long = 0xCE37E0;   // "vector<T> too long"
namespace exe {
inline bool LuaObject_IsNil(Word self) { return call<bool>(0xB65FB0, self); }
inline s32 LuaObject_GetString(Word self) { return call<s32>(0xB662B0, self); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, 0x411700, self, {a1}); }
inline s32 NativeString_DestroyStorage(Word self) { return callVia<s32>(k3_0041DD20, 0x41DD20, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline bool NativeString_EqualsCStringInsensitive(Word self, Word a1) { return callVia<bool>(k3_00425850, 0x425850, self, {a1}); }
}
}
