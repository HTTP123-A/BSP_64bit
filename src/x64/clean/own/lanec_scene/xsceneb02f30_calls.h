// xsceneb02f30_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xsceneb02f30_types.h"

namespace game::xsceneb02f30 {

namespace exe {
inline u32 Node_GetLocalMatrix(Word self) { return call<u32>(game::exe::fn::ship::movePeriscope, self); }
inline s32 Transform_RefreshWorldMatrix(Word self) { return call<s32>(game::exe::fn::node::refreshWorld, self); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return call<s32>(game::exe::fn::other::BSP_Matrix_Copy4x4X87, self, {a1}); }
}
}
