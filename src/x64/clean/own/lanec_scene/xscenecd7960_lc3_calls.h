// xscenecd7960_lc3_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscenecd7960_lc3_types.h"

namespace game::xscenecd7960_lc3 {
constexpr u32 kFunction_D3D9Texture2DPool_StaticDestroy = game::exe::fn::render::BSP_D3D9Texture2DPool_StaticDestroy;
constexpr u32 kFunction_Static_DestroyHardwareLayoutTree = game::exe::fn::other::BSP_Static_DestroyHardwareLayoutTree;
inline Ref<Object_1>& g_108D534 = global<Ref<Object_1>>(game::exe::var::data::data_108D534);
inline s32& g_108D538 = global<s32>(game::exe::var::data::data_108D538);
namespace exe {
inline Object_1* HardwareLayoutTree_AllocateSentinel() { return callVia<Object_1*>(k3_00B25DC0, game::exe::fn::other::BSP_HardwareLayoutTree_AllocateSentinel, 0); }
inline s32 D3D9Texture2DPool_Construct(Word self) { return callVia<s32>(k3_00B3EE80, game::exe::fn::render::BSP_D3D9Texture2DPool_Construct, self); }
inline s32 function_BF6FF5(Word a1) { return call<s32>(game::exe::fn::scene::atEnd, 0, {a1}); }
}
}
