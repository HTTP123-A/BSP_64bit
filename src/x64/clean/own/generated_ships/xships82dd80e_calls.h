// xships82dd80e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships82dd80e_types.h"

namespace game::xships82dd80e {

namespace exe {
inline Object_6* STL_StringFloatMap_AllocateBlankNode() { return callVia<Object_6*>(k3_00443E20, game::exe::fn::other::STL_StringFloatMap_AllocateBlankNode_00443e20, 0); }
inline Object_5* function_4858D0() { return callVia<Object_5*>(k3_004858D0, game::exe::fn::other::fn_4858D0, 0); }
inline s32 function_82C830(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_0082C830, game::exe::fn::ships::fn_82C830, self, edx_, {a1, a2}); }
inline s32 function_82CDE0(Word a1, Word a2, Word a3) { return callVia<s32>(k3_0082CDE0, game::exe::fn::ships::fn_82CDE0, 0, {a1, a2, a3}); }
inline s32 STL_UninitializedFillNVector(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_0082CE70, game::exe::fn::app::STL_UninitializedFillNVector_0082CE70, self, edx_, {a1, a2, a3, a4}); }
}
}
