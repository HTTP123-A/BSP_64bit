// xshared850860_lc3_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xshared850860_lc3_types.h"

namespace game::xshared850860_lc3 {

namespace exe {
inline s32 NativeDwordVector_Reserve(Word self, Word a1) { return call<s32>(0x86A220, self, {a1}); }
inline s32 NativeDwordVector_Resize(Word self, Word a1) { return call<s32>(0x86A430, self, {a1}); }
}
}
