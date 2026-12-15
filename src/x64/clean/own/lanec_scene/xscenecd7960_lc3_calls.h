// xscenecd7960_lc3_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xscenecd7960_lc3_types.h"

namespace game::xscenecd7960_lc3 {
constexpr u32 kFunction_D3D9Texture2DPool_StaticDestroy = 0xCE0CA0;
constexpr u32 kFunction_Static_DestroyHardwareLayoutTree = 0xCE0C50;
inline Ref<Object_1>& g_108D534 = global<Ref<Object_1>>(0x108D534);
inline s32& g_108D538 = global<s32>(0x108D538);
namespace exe {
inline Object_1* HardwareLayoutTree_AllocateSentinel() { return call<Object_1*>(0xB25DC0, 0); }
inline s32 D3D9Texture2DPool_Construct(Word self) { return call<s32>(0xB3EE80, self); }
inline s32 function_BF6FF5(Word a1) { return call<s32>(0xBF6FF5, 0, {a1}); }
}
}
