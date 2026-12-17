// xrenderce0c90_lc4_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xrenderce0c90_lc4_types.h"

namespace game::xrenderce0c90_lc4 {
inline s32& g_108FF44 = global<s32>(game::exe::var::data::data_108FF44);
inline s32& g_108FF48 = global<s32>(game::exe::var::data::data_108FF48);
inline s32& g_108FF4C = global<s32>(game::exe::var::data::data_108FF4C);
namespace exe {
inline s32 D3D9SurfacePool_Destroy(Word self) { return callVia<s32>(k3_00B3E2B0, game::exe::fn::render::D3D9SurfacePool_Destroy, self); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
}
}
