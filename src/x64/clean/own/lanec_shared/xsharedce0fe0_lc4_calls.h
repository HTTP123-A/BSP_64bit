// xsharedce0fe0_lc4_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsharedce0fe0_lc4_types.h"

namespace game::xsharedce0fe0_lc4 {

namespace exe {
inline s32 CloudRenderModelPool_Destroy(Word self) { return callVia<s32>(k3_00BC4FB0, game::exe::fn::render::BSP_CloudRenderModelPool_Destroy, self); }
}
}
