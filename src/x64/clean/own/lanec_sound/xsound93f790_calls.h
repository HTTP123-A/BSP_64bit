// xsound93f790_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsound93f790_types.h"

namespace game::xsound93f790 {
constexpr u32 kTable_ZMemoryPooledObject_iostdnet = 0xD24F84;   // table of functions
namespace exe {
inline s32 function_A51E70(Word a1) { return call<s32>(0xA51E70, 0, {a1}); }
inline s32 array12_reserve(Word self, Word a1) { return callVia<s32>(k3_0093F590, 0x93F590, self, {a1}); }
}
}
