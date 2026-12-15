// xcamera_and_inputcd7dd0_lc3_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xcamera_and_inputcd7dd0_lc3_types.h"

namespace game::xcamera_and_inputcd7dd0_lc3 {
constexpr u32 kFunction_CameraPool_DestroyStatic = 0xCE0E30;
namespace exe {
inline s32 CameraPool_Construct(Word self) { return call<s32>(0xB715F0, self); }
inline s32 function_BF6FF5(Word a1) { return call<s32>(0xBF6FF5, 0, {a1}); }
}
}
