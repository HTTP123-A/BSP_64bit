// xscenebf3930_lc2_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xscenebf3930_lc2_types.h"

namespace game::xscenebf3930_lc2 {

namespace exe {
inline s32 PhysicalStreamPool_ResizeSlots(Word self, Word a1) { return call<s32>(0xBF3670, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 free_BF6989(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
}
}
