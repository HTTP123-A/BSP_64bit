// xscript827b90e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript827b90e_types.h"

namespace game::xscript827b90e {
constexpr u32 kTable_ShipUnit = game::exe::vtable::ExplosionNote;   // table of functions
constexpr u32 kTable_ShipUnit_ = game::exe::vtable::SteeringJamNote;   // table of functions
constexpr u32 kText_EngineJam = game::exe::var::text::EngineJam;   // "EngineJam"
constexpr u32 kText_Explosion = game::exe::var::text::Explosion;   // "Explosion"
constexpr u32 kText_Fire = game::exe::var::text::Fire;   // "Fire"
constexpr u32 kText_SteeringJam = game::exe::var::text::SteeringJam;   // "SteeringJam"
namespace exe {
inline s32 stricmp(Word a1, Word a2) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
inline Object_6* GameSettings_GetSingleton(Word self) { return callVia<Object_6*>(k3_00424C40, game::exe::fn::settings::get, self); }
inline bool NativeString_EqualsCStringInsensitive(Word self, Word a1) { return callVia<bool>(k3_00425850, game::exe::fn::nativeString::equalsCStringInsensitive, self, {a1}); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, game::exe::fn::message::construct, self, {a1}); }
inline SessionMessage* ShipMessage_SetEngineJamFailure_Construct(Word self) { return callVia<SessionMessage*>(k3_007619B0, game::exe::fn::planes::BSP_ShipMessage_SetEngineJamFailure_Construct, self); }
inline s32 Session_RouteMessage(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0077C2A0, game::exe::fn::message::sendToHost, self, {a1, a2, a3}); }
inline SessionMessage* UnitMessage_SetFireOrWaterDamage_Construct(Word self, Word a1, Word a2, Word a3) { return callVia<SessionMessage*>(k3_0080FA50, game::exe::fn::unitMessage::setFireOrWaterDamageConstruct, self, {a1, a2, a3}); }
}
}
