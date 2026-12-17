// xrenderb3d700_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xrenderb3d700_types.h"

namespace game::xrenderb3d700 {

namespace exe {
inline s32 MaterialRenderRows_Copy(Word self, Word a1) { return callVia<s32>(k3_00B41C10, game::exe::fn::render::BSP_MaterialRenderRows_Copy, self, {a1}); }
}
}
