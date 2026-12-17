// xrenderb49d00y_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xrenderb49d00y_types.h"

namespace game::xrenderb49d00y {
inline Ref<D3D9Renderer>& g_F8D394 = global<Ref<D3D9Renderer>>(game::exe::var::mission::renderer);
namespace exe {
inline Object_6* D3D9Renderer_GetDevice(Word self) { return callVia<Object_6*>(k3_00B1FEF0, game::exe::fn::render::BSP_D3D9Renderer_GetDevice, self); }
inline s32 PhysicalVertexBuffer_ReleaseForReset(Word self) { return callVia<s32>(k3_00B23270, game::exe::fn::render::lose, self); }
inline s32 operator_new(Word a1) { return call<s32>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
}
}
