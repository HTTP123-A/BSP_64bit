// xships92ca60e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships92ca60e_types.h"

namespace game::xships92ca60e {
constexpr u32 kTable_SessionMessage = game::exe::var::rdata::rdata_D033EC;   // table of functions
namespace exe {
inline Vec3* function_C31F20(Word self, Word a1) { return callVia<Vec3*>(k3_00C31F20, game::exe::fn::ships::fn_C31F20, self, {a1}); }
inline Vec3* function_C31F40(Word self, Word a1) { return callVia<Vec3*>(k3_00C31F40, game::exe::fn::ship::velocity, self, {a1}); }
inline Object_16* Object_FieldAt8Accessor(Word self) { return callVia<Object_16*>(k3_00C32000, game::exe::fn::object::fieldAt8Accessor, self); }
inline s32 Dyn_Body_SetAngularVelocity(Word self, Word a1) { return callVia<s32>(k3_00C37E20, game::exe::fn::physics::setSpin, self, {a1}); }
inline s32 Dyn_Body_SetLinearVelocity(Word self, Word a1) { return callVia<s32>(k3_00C37E50, game::exe::fn::physics::setSpeed, self, {a1}); }
inline s32 Vector3f_TransformAffinePoint(Word self, Word a1, Word a2) { return callVia<s32>(k3_004142E0, game::exe::fn::ship::showImpact, self, {a1, a2}); }
inline s32 Vector3f_TransformDirectionOptionalNormalize(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_0042D0D0, game::exe::fn::entity::intoWorld, self, edx_, {a1, a2}); }
inline float Math_AddWrappedAngle(Word a1, Word a2) { return callFloatVia(k3_00438AA0, game::exe::fn::math::addWrappedAngle, 0, {a1, a2}); }
inline float Math_SubtractWrappedAngle(Word a1, Word a2) { return callFloatVia(k3_00438B10, game::exe::fn::math::turnBetween, 0, {a1, a2}); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, game::exe::fn::message::construct, self, {a1}); }
}
}
