// xrenderb3e190y_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xrenderb3e190y_types.h"

namespace game::xrenderb3e190y {
inline Ref<D3D9Renderer>& g_F8D394 = global<Ref<D3D9Renderer>>(game::exe::var::mission::renderer);
namespace exe {
inline s32 D3D9Renderer_GetDevice(Word self) { return callVia<s32>(k3_00B1FEF0, game::exe::fn::render::BSP_D3D9Renderer_GetDevice, self); }
inline s32 MemoryStream_GetData(Word self) { return callVia<s32>(k3_00BEF610, game::exe::fn::scene::content, self); }
inline s32 function_C2DFE0(Word a1, Word a2, Word a3, Word a4) { return call<s32>(game::exe::fn::scene::makeCube, 0, {a1, a2, a3, a4}); }
inline s32 function_C2DFE6(Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11, Word a12, Word a13, Word a14, Word a15) { return call<s32>(game::exe::fn::scene::makeFlat, 0, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15}); }
}
}
