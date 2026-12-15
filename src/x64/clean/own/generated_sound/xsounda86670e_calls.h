// xsounda86670e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xsounda86670e_types.h"

namespace game::xsounda86670e {

namespace exe {
inline s32 DialogTable_FindRecordByName(Word self, Word a1) { return call<s32>(0xA865F0, self, {a1}); }
}
}
