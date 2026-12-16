// xeffects86b980_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xeffects86b980_types.h"

namespace game::xeffects86b980 {
constexpr u32 kTable_GamepadForce = game::exe::var::rdata::rdata_D0DB64;   // table of functions
namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
}
}
