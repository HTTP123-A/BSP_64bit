// xships809a80e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships809a80e_types.h"

namespace game::xships809a80e {

namespace exe {
inline float Segment2f_PointDistance(Word self, Word edx_, Word a1) { return callFloatRegistersVia(k3_00419AB0, game::exe::fn::other::BSP_Segment2f_PointDistance, self, edx_, {a1}); }
inline s32 Party_RelativeTo(Word self, Word edx_) { return callRegistersVia<s32>(k3_00803510, game::exe::fn::entity::areHostile, self, edx_); }
inline float UnitController_GetBodyAxisSpeed(Word self) { return callFloatVia(k3_0092D730, game::exe::fn::body::axisSpeed, self); }
}
}
