// xeffectscd88d0_lc3_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xeffectscd88d0_lc3_types.h"

namespace game::xeffectscd88d0_lc3 {
constexpr u32 kFunction_Static_DestroyPhysicalProviderPool = 0xCE10F0;
constexpr u32 kFunction_Static_DestroyTracerPool = 0xCE0F90;
namespace exe {
inline s32 NativeTracerPool_Construct(Word self) { return call<s32>(0xBAC3C0, self); }
inline s32 NativePhysicalProviderPool_Construct(Word self) { return call<s32>(0xBF3250, self); }
inline s32 function_BF6FF5(Word a1) { return call<s32>(0xBF6FF5, 0, {a1}); }
}
}
