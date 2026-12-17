// xships42eb90e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships42eb90e_types.h"

namespace game::xships42eb90e {

namespace exe {
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return callVia<s32>(k3_004134F0, game::exe::fn::other::BSP_Matrix_Copy4x4X87, self, {a1}); }
inline s32 SubmarineCamera_CopyStateIfSameTarget(Word self, Word a1) { return callVia<s32>(k3_0042DFD0, game::exe::fn::ships::BSP_SubmarineCamera_CopyStateIfSameTarget, self, {a1}); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_006952A0, game::exe::fn::entity::watchEnds, self, edx_); }
inline Object_2* function_798D70(Word self) { return callVia<Object_2*>(k3_00798D70, game::exe::fn::ships::fn_798D70, self); }
inline s32 Entity_InheritRaceAndActivate(Word self) { return callVia<s32>(k3_00923840, game::exe::fn::physics::wakeThing, self); }
}
}
