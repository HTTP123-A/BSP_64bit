// xrenderb25830_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xrenderb25830_types.h"

namespace game::xrenderb25830 {

namespace exe {
inline s32 RendererCapabilityRecords_Reserve(Word self, Word a1) { return call<s32>(0xB22B30, self, {a1}); }
inline s32 RendererIndexPointerArray_Resize(Word self, Word a1) { return call<s32>(0xB259D0, self, {a1}); }
}
}
