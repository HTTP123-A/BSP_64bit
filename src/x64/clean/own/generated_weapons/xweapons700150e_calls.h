// xweapons700150e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xweapons700150e_types.h"

namespace game::xweapons700150e {

namespace exe {
inline s32 BulletClass_ResolveLinkedClass(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::weapons::BSP_BulletClass_ResolveLinkedClass, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
}
}
