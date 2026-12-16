// xscript827b90e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript827b90e_types.h"

namespace game::xscript827b90e {
constexpr u32 kTable_ShipUnit = 0xD03414;   // table of functions
constexpr u32 kTable_ShipUnit_ = 0xD03428;   // table of functions
constexpr u32 kText_EngineJam = 0xCF6124;   // "EngineJam"
constexpr u32 kText_Explosion = 0xD080C8;   // "Explosion"
constexpr u32 kText_Fire = 0xCE7310;   // "Fire"
constexpr u32 kText_SteeringJam = 0xD09460;   // "SteeringJam"
namespace exe {
inline s32 stricmp(Word a1, Word a2) { return call<s32>(0xBF7FBF, 0, {a1, a2}); }
inline Object_6* GameSettings_GetSingleton(Word self) { return call<Object_6*>(0x424C40, self); }
inline bool NativeString_EqualsCStringInsensitive(Word self, Word a1) { return callVia<bool>(k3_00425850, 0x425850, self, {a1}); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, 0x75B430, self, {a1}); }
inline SessionMessage* ShipMessage_SetEngineJamFailure_Construct(Word self) { return callVia<SessionMessage*>(k3_007619B0, 0x7619B0, self); }
inline s32 Session_RouteMessage(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x77C2A0, self, {a1, a2, a3}); }
inline SessionMessage* UnitMessage_SetFireOrWaterDamage_Construct(Word self, Word a1, Word a2, Word a3) { return callVia<SessionMessage*>(k3_0080FA50, 0x80FA50, self, {a1, a2, a3}); }
}
}
