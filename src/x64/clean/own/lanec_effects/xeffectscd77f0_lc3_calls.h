// xeffectscd77f0_lc3_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xeffectscd77f0_lc3_types.h"

namespace game::xeffectscd77f0_lc3 {
constexpr u32 kFunction_StaticNativeTracelinePool_DestroyAtExit = game::exe::fn::other::BSP_StaticNativeTracelinePool_DestroyAtExit;
constexpr u32 kFunction_Static_DestroyParticleModelPool = game::exe::fn::models::BSP_Static_DestroyParticleModelPool;
namespace exe {
inline s32 NativeTracelinePool_Construct(Word self) { return callVia<s32>(k3_00AF3170, game::exe::fn::other::BSP_NativeTracelinePool_Construct, self); }
inline s32 NativeParticleModelPool_Construct(Word self) { return callVia<s32>(k3_00AF6860, game::exe::fn::models::BSP_NativeParticleModelPool_Construct, self); }
inline s32 function_BF6FF5(Word a1) { return call<s32>(game::exe::fn::scene::atEnd, 0, {a1}); }
}
}
