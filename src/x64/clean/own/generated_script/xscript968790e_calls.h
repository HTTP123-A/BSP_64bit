// xscript968790e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xscript968790e_types.h"

namespace game::xscript968790e {
constexpr u32 kText_LuaListener_Kill_matched_s_callback_func = game::exe::var::text::LuaListener_Kill_matched_s_callback_func;   // "LuaListener Kill matched, '%s' callback function called"
constexpr u32 kText_callback = game::exe::var::text::callback;   // "callback"
constexpr u32 kText_max = game::exe::var::text::max_;   // "max"
constexpr u32 kText_min = game::exe::var::text::min_;   // "min"
namespace exe {
inline s32 function_4254B0(Word eax_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::planes::complain, {{&Cpu::eax, eax_}}, {a1, a2}); }
}
}
