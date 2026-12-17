// xrenderb3df40y_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xrenderb3df40y_types.h"

namespace game::xrenderb3df40y {
inline Ref<D3D9Renderer>& g_F8D394 = global<Ref<D3D9Renderer>>(game::exe::var::mission::renderer);
inline Ref<Object_10>& g_109CEEC = global<Ref<Object_10>>(game::exe::var::mission::fileSystem);
namespace exe {
inline s32 D3D9Renderer_GetDevice(Word self) { return callVia<s32>(k3_00B1FEF0, game::exe::fn::render::BSP_D3D9Renderer_GetDevice, self); }
inline s32 LogicalTextureBase_GetNameAddress(Word self) { return callVia<s32>(k3_00B33E40, game::exe::fn::render::BSP_LogicalTextureBase_GetNameAddress, self); }
inline s32 MemoryStream_GetData(Word self) { return callVia<s32>(k3_00BEF610, game::exe::fn::scene::content, self); }
inline MemoryStream* Stream_ConvertToMemory(Word self) { return callVia<MemoryStream*>(k3_00BEF750, game::exe::fn::scene::toMemory, self); }
inline s32 function_C2DFDA(Word a1, Word a2, Word a3, Word a4) { return call<s32>(game::exe::fn::scene::makeVolume, 0, {a1, a2, a3, a4}); }
inline s32 function_C2DFE0(Word a1, Word a2, Word a3, Word a4) { return call<s32>(game::exe::fn::scene::makeCube, 0, {a1, a2, a3, a4}); }
}
}
