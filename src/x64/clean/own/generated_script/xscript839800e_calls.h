// xscript839800e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xscript839800e_types.h"

namespace game::xscript839800e {
inline s32& g_CE221C = global<s32>(0xCE221C);
namespace exe {
inline s32 STL_CopySettingsKeyedStrings(Word a1, Word a2, Word a3) { return call<s32>(0x839590, 0, {a1, a2, a3}); }
inline s32 STL_CopyBackwardSettingsKeyedStrings(Word a1, Word a2, Word a3) { return call<s32>(0x839640, 0, {a1, a2, a3}); }
}
}
