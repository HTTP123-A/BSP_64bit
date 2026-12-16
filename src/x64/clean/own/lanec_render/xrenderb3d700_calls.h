// xrenderb3d700_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xrenderb3d700_types.h"

namespace game::xrenderb3d700 {

namespace exe {
inline s32 MaterialRenderRows_Copy(Word self, Word a1) { return call<s32>(game::exe::fn::render::BSP_MaterialRenderRows_Copy, self, {a1}); }
}
}
