// xweapons70cb40e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xweapons70cb40e_types.h"

namespace game::xweapons70cb40e {
constexpr u32 kTable_FlakProjectile = game::exe::vtable::FlakShell;   // table of functions
constexpr u32 kTable_FlakProjectile_ = game::exe::vtable::FlakShell_at10;   // table of functions
constexpr u32 kTable_FlakProjectile__ = game::exe::vtable::FlakShell_at24;   // table of functions
constexpr u32 kTable_FlakProjectile___ = game::exe::vtable::FlakShell_at170;   // table of functions
constexpr u32 kTable_FlakProjectile____ = game::exe::vtable::FlakShell_at244;   // table of functions
namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 Bullet_Destruct(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::weapons::BSP_Bullet_Destruct, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
}
}
