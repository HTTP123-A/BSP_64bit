// xrenderb7aa90_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xrenderb7aa90_types.h"

namespace game::xrenderb7aa90 {
constexpr u32 kText_Iq = 0xCFD7DC;   // "`Iq"
inline s32& g_109018C = global<s32>(0x109018C);
inline s32& g_109019C = global<s32>(0x109019C);
namespace exe {
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
}
}
