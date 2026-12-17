// xscenece0f00_lc3_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscenece0f00_lc3_types.h"

namespace game::xscenece0f00_lc3 {

namespace exe {
inline s32 GroupPool_Destroy(Word self) { return callVia<s32>(k3_00B8EC80, game::exe::fn::other::BSP_GroupPool_Destroy, self); }
inline s32 Mit_PoolAllocator_400_32_Destruct(Word self) { return callVia<s32>(k3_00B90090, game::exe::fn::other::Mit_PoolAllocator_400_32_Destruct, self); }
}
}
