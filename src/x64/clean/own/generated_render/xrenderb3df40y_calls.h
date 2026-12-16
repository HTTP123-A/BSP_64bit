// xrenderb3df40y_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xrenderb3df40y_types.h"

namespace game::xrenderb3df40y {
inline Ref<D3D9Renderer>& g_F8D394 = global<Ref<D3D9Renderer>>(0xF8D394);
inline Ref<Object_10>& g_109CEEC = global<Ref<Object_10>>(0x109CEEC);
namespace exe {
inline s32 D3D9Renderer_GetDevice(Word self) { return call<s32>(0xB1FEF0, self); }
inline s32 LogicalTextureBase_GetNameAddress(Word self) { return call<s32>(0xB33E40, self); }
inline s32 MemoryStream_GetData(Word self) { return callVia<s32>(k3_00BEF610, 0xBEF610, self); }
inline MemoryStream* Stream_ConvertToMemory(Word self) { return callVia<MemoryStream*>(k3_00BEF750, 0xBEF750, self); }
inline s32 function_C2DFDA(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xC2DFDA, 0, {a1, a2, a3, a4}); }
inline s32 function_C2DFE0(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xC2DFE0, 0, {a1, a2, a3, a4}); }
}
}
