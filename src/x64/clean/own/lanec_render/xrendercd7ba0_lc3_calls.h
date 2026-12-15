// xrendercd7ba0_lc3_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xrendercd7ba0_lc3_types.h"

namespace game::xrendercd7ba0_lc3 {
constexpr u32 kFunction_MaterialPassPool_StaticShutdown = 0xCE0CD0;
constexpr u32 kFunction_Static_DestroyVolumeTexturePool = 0xCE0CC0;
namespace exe {
inline s32 D3D9SurfacePool_Construct(Word self) { return call<s32>(0xB3EC60, self); }
inline s32 MaterialPassPool_Construct(Word self) { return call<s32>(0xB41090, self); }
inline s32 function_BF6FF5(Word a1) { return call<s32>(0xBF6FF5, 0, {a1}); }
}
}
