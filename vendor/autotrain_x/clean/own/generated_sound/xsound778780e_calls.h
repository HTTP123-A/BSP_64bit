// xsound778780e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xsound778780e_types.h"

namespace game::xsound778780e {

namespace exe {
inline s32 VoiceMuteTable_Find(Word self, Word a1, Word a2) { return call<s32>(0x7785D0, self, {a1, a2}); }
}
}
