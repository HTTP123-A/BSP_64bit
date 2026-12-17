// xrenderb5b880_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xrenderb5b880_types.h"

namespace game::xrenderb5b880 {
inline s32& g_10900FC = global<s32>(game::exe::var::hotDraw::skinnedAnimator);
namespace exe {
inline s32 function_A673D0(Word self) { return callVia<s32>(k3_00A673D0, game::exe::fn::other::fn_A673D0, self); }
inline s32 function_A67810(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00A67810, game::exe::fn::other::fn_A67810, self, edx_, {a1}); }
inline s32 VertexDeclaration_GetElementCount(Word self) { return callVia<s32>(k3_00B47900, game::exe::fn::scene::elements, self); }
inline s32 PostprocessPairs_Reserve(Word self, Word a1) { return callVia<s32>(k3_00B76890, game::exe::fn::other::BSP_PostprocessPairs_Reserve, self, {a1}); }
inline s32 operator_new(Word a1) { return call<s32>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
}
}
