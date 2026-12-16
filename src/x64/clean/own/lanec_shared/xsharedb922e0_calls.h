// xsharedb922e0_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xsharedb922e0_types.h"

namespace game::xsharedb922e0 {
constexpr u32 kTable_ResourceInterface = game::exe::var::rdata::rdata_D63208;   // table of functions
inline s32& g_109042C = global<s32>(game::exe::var::data::data_109042C);
inline s32& g_1090468 = global<s32>(game::exe::var::data::data_1090468);
namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
}
}
