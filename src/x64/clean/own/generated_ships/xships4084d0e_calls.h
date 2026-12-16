// xships4084d0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships4084d0e_types.h"

namespace game::xships4084d0e {

namespace exe {
inline s32 STL_FloatVector_Allocate(Word self) { return callVia<s32>(k3_00412FD0, game::exe::fn::other::STL_FloatVector_Allocate_00412FD0, self); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 function_41FCF0() { return callVia<s32>(k3_0041FCF0, game::exe::fn::ocean::fn_41FCF0, 0); }
}
}
