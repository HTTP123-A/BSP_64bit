// xrenderce0ca0_lc3_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xrenderce0ca0_lc3_types.h"

namespace game::xrenderce0ca0_lc3 {

namespace exe {
inline s32 D3D9Texture2DPool_Destroy(Word self) { return callVia<s32>(k3_00B3E430, game::exe::fn::render::BSP_D3D9Texture2DPool_Destroy, self); }
inline s32 CubeTexturePool_Destroy(Word self) { return callVia<s32>(k3_00B3E5B0, game::exe::fn::render::BSP_CubeTexturePool_Destroy, self); }
}
}
