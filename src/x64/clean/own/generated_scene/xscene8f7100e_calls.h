// xscene8f7100e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xscene8f7100e_types.h"

namespace game::xscene8f7100e {
constexpr u32 kText_enums = game::exe::var::text::enums;   // ".enums"
constexpr u32 kText_props = game::exe::var::text::props;   // ".props"
namespace exe {
inline s32 PropTreeLibrary_LoadExtension(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::other::BSP_PropTreeLibrary_LoadExtension, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
}
}
