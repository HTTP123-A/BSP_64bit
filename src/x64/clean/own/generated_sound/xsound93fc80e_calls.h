// xsound93fc80e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsound93fc80e_types.h"

namespace game::xsound93fc80e {
constexpr u32 kText_A = 0xCE3818;   // "@$A"
inline s32& g_F89B24 = global<s32>(0xF89B24);
namespace exe {
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 array12_resize(Word self, Word a1) { return callVia<s32>(k3_0093F840, 0x93F840, self, {a1}); }
}
}
