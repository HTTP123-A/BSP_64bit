// xsound93fc80e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsound93fc80e_types.h"

namespace game::xsound93fc80e {
constexpr u32 kText_A = game::exe::vtable::NoTable;   // "@$A"
inline s32& g_F89B24 = global<s32>(game::exe::var::data::data_F89B24);
namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 array12_resize(Word self, Word a1) { return callVia<s32>(k3_0093F840, game::exe::fn::other::array12_resize_0093f840, self, {a1}); }
}
}
