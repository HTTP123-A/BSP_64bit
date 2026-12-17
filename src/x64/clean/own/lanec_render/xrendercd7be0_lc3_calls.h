// xrendercd7be0_lc3_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xrendercd7be0_lc3_types.h"

namespace game::xrendercd7be0_lc3 {
constexpr u32 kFunction_HardwareVertexLayoutPool_StaticShutdown = game::exe::fn::render::BSP_HardwareVertexLayoutPool_StaticShutdown;
constexpr u32 kFunction_VertexDeclarationPool_StaticShutdown = game::exe::fn::render::BSP_VertexDeclarationPool_StaticShutdown;
namespace exe {
inline s32 VertexDeclarationPool_Construct(Word self) { return callVia<s32>(k3_00B48480, game::exe::fn::render::BSP_VertexDeclarationPool_Construct, self); }
inline s32 HardwareVertexLayoutPool_Construct(Word self) { return callVia<s32>(k3_00B486A0, game::exe::fn::render::BSP_HardwareVertexLayoutPool_Construct, self); }
inline s32 function_BF6FF5(Word a1) { return call<s32>(game::exe::fn::scene::atEnd, 0, {a1}); }
}
}
