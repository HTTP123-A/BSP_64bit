// xships953e60e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xships953e60e_types.h"

namespace game::xships953e60e {
constexpr u32 kText_InferiorFailure = game::exe::var::text::InferiorFailure;   // "InferiorFailure"
namespace exe {
inline s32 stricmp(Word a1, Word a2) { return call<s32>(game::exe::fn::other::stricmp, 0, {a1, a2}); }
}
}
