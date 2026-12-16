// xweaponsbe9710e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xweaponsbe9710e_types.h"

namespace game::xweaponsbe9710e {
constexpr u32 kTable_FingerprintPayload = game::exe::var::rdata::rdata_D68BB0;   // table of functions
constexpr u32 kText_A = game::exe::vtable::NoTable;   // "@$A"
constexpr u32 kText_fonts_arial19_dat = game::exe::var::text::fonts_arial19_dat;   // "fonts/arial19.dat"
inline Ref<Object_4>& g_109CEEC = global<Ref<Object_4>>(game::exe::var::mission::fileSystem);
inline s32& g_109DB78 = global<s32>(game::exe::var::data::data_109DB78);
namespace exe {
inline s32 FingerprintPayload_DecodeDefinedPrefix(Word a1, Word a2) { return callVia<s32>(k3_00BE9630, game::exe::fn::weapons::BSP_FingerprintPayload_DecodeDefinedPrefix, 0, {a1, a2}); }
}
}
