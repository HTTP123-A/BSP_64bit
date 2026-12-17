// xeffectscd88d0_lc3_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xeffectscd88d0_lc3_types.h"

namespace game::xeffectscd88d0_lc3 {
constexpr u32 kFunction_Static_DestroyPhysicalProviderPool = game::exe::fn::other::BSP_Static_DestroyPhysicalProviderPool;
constexpr u32 kFunction_Static_DestroyTracerPool = game::exe::fn::effects::BSP_Static_DestroyTracerPool;
namespace exe {
inline s32 NativeTracerPool_Construct(Word self) { return callVia<s32>(k3_00BAC3C0, game::exe::fn::effects::BSP_NativeTracerPool_Construct, self); }
inline s32 NativePhysicalProviderPool_Construct(Word self) { return callVia<s32>(k3_00BF3250, game::exe::fn::other::BSP_NativePhysicalProviderPool_Construct, self); }
inline s32 function_BF6FF5(Word a1) { return call<s32>(game::exe::fn::scene::atEnd, 0, {a1}); }
}
}
