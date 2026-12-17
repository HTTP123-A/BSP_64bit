// xships49c940e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships49c940e_types.h"

namespace game::xships49c940e {

namespace exe {
inline s32 function_4914A0(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_004914A0, game::exe::fn::scene::fn_4914A0, self, edx_, {a1, a2}); }
inline s32 function_499CA0(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00499CA0, game::exe::fn::ships::fn_499CA0, 0, {a1, a2, a3}); }
inline s32 STL_Construct_VectorCopy(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_0049A060, game::exe::fn::other::STL_Construct_VectorCopy_0049A060, self, edx_, {a1, a2, a3, a4}); }
inline s32 PointAnnouncement_Construct_Provisional(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_0049C000, game::exe::fn::other::BSP_PointAnnouncement_Construct_Provisional, self, {a1, a2, a3, a4}); }
}
}
