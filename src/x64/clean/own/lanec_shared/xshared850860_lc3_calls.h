// xshared850860_lc3_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xshared850860_lc3_types.h"

namespace game::xshared850860_lc3 {

namespace exe {
inline s32 NativeDwordVector_Reserve(Word self, Word a1) { return callVia<s32>(k3_0086A220, game::exe::fn::other::BSP_NativeDwordVector_Reserve_0086A220, self, {a1}); }
inline s32 NativeDwordVector_Resize(Word self, Word a1) { return callVia<s32>(k3_0086A430, game::exe::fn::other::BSP_NativeDwordVector_Resize_0086A430, self, {a1}); }
}
}
