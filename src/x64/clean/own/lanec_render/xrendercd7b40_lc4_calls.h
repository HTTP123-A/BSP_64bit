// xrendercd7b40_lc4_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xrendercd7b40_lc4_types.h"

namespace game::xrendercd7b40_lc4 {
constexpr u32 kFunction_CE0DD0 = 0xCE0DD0;
constexpr u32 kFunction_D3D9SurfacePool_StaticDestroy = 0xCE0C90;
namespace exe {
inline s32 D3D9SurfacePool_Construct(Word self) { return call<s32>(0xB3EC60, self); }
inline s32 function_BF6FF5(Word a1) { return call<s32>(0xBF6FF5, 0, {a1}); }
}
}
