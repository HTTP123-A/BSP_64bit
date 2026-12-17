// xeffectsbc04b0_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xeffectsbc04b0_types.h"

namespace game::xeffectsbc04b0 {
constexpr u32 kFunction_BCCDA0 = game::exe::fn::shared::fn_BCCDA0;
constexpr u32 kFunction_BCCDC0 = game::exe::fn::shared::fn_BCCDC0;
constexpr u32 kText__1_2_1 = game::exe::var::rdata::rdata_D643F8;   // "1.2.1"
constexpr u32 kText_crc_mismatch = game::exe::var::text::crc_mismatch;   // " crc mismatch"
namespace exe {
inline s32 inflateReset(Word self) { return callVia<s32>(k3_00BC9650, game::exe::fn::scene::inflateReset, self); }
inline s32 inflateInit2(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00BC96A0, game::exe::fn::scene::inflateInit2, self, edx_, {a1, a2}); }
inline s32 function_BC9770(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00BC9770, game::exe::fn::script::fn_BC9770, self, edx_, {a1}); }
inline s32 function_BC9890(Word self, Word edx_) { return callRegistersVia<s32>(k3_00BC9890, game::exe::fn::scene::fn_BC9890, self, edx_); }
inline s32 function_BCACB0(Word self) { return callVia<s32>(k3_00BCACB0, game::exe::fn::scene::fn_BCACB0, self); }
}
}
