// xweapons6e3b00e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xweapons6e3b00e_types.h"

namespace game::xweapons6e3b00e {

namespace exe {
inline s32 BitCursor_ReadSignedDword(Word self, Word a1, Word a2) { return call<s32>(0x428D30, self, {a1, a2}); }
inline s32 BitCursor_ReadBoolean(Word self, Word a1) { return call<s32>(0x428D70, self, {a1}); }
inline s32 SessionMessage_ReadExtendedHeader(Word self, Word a1) { return call<s32>(0x75B4C0, self, {a1}); }
}
}
