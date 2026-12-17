// xsharedcd7c80_lc3_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsharedcd7c80_lc3_types.h"

namespace game::xsharedcd7c80_lc3 {
constexpr u32 kFunction_LogicalIndexBufferPool_StaticShutdown = game::exe::fn::app::BSP_LogicalIndexBufferPool_StaticShutdown;
constexpr u32 kFunction_Static_DestroyHardwareLayoutPool = game::exe::fn::other::BSP_Static_DestroyHardwareLayoutPool;
namespace exe {
inline s32 LogicalIndexBufferPool_Construct(Word self) { return callVia<s32>(k3_00B4AFC0, game::exe::fn::other::BSP_LogicalIndexBufferPool_Construct, self); }
inline s32 HardwareVertexLayoutPool_Initialize(Word self) { return callVia<s32>(k3_00B604D0, game::exe::fn::render::BSP_HardwareVertexLayoutPool_Initialize, self); }
inline s32 function_BF6FF5(Word a1) { return call<s32>(game::exe::fn::scene::atEnd, 0, {a1}); }
}
}
