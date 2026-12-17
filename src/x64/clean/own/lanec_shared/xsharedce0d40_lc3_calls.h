// xsharedce0d40_lc3_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsharedce0d40_lc3_types.h"

namespace game::xsharedce0d40_lc3 {

namespace exe {
inline s32 HardwareVertexLayoutPool_Destroy(Word self) { return callVia<s32>(k3_00B60270, game::exe::fn::render::BSP_HardwareVertexLayoutPool_Destroy_00b60270, self); }
inline s32 ShaderStateListPool_Destroy(Word self) { return callVia<s32>(k3_00B62500, game::exe::fn::render::BSP_ShaderStateListPool_Destroy, self); }
}
}
