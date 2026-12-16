// xsharedb542b0_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsharedb542b0_types.h"

namespace game::xsharedb542b0 {
constexpr u32 kTable_MshdLodPhase = game::exe::var::rdata::rdata_D621F0;   // table of functions
namespace exe {
inline s32 MshdVersionPointers_Resize(Word self, Word a1) { return callVia<s32>(k3_00B56420, game::exe::fn::other::BSP_MshdVersionPointers_Resize, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
}
}
