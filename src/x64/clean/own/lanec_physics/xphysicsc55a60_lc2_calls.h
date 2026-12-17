// xphysicsc55a60_lc2_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xphysicsc55a60_lc2_types.h"

namespace game::xphysicsc55a60_lc2 {

namespace exe {
inline s32* operator_new(Word a1) { return call<s32*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline Object_2* malloc(Word a1) { return call<Object_2*>(game::exe::fn::shared::malloc, 0, {a1}); }
inline s32 DynSap_InitializeEndpoint(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00C4CE60, game::exe::fn::app::BSP_DynSap_InitializeEndpoint_00C4CE60, self, edx_, {a1, a2}); }
}
}
