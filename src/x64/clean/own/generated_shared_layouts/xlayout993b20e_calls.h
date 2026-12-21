// xlayout993b20e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xlayout993b20e_types.h"

namespace game::xlayout993b20e {
constexpr u32 kTable_XLiveStatsBlock = game::exe::var::rdata::rdata_D1D5B0;   // table of functions
inline Ref<Object_12>& g_E188A8 = global<Ref<Object_12>>(game::exe::var::theGame);
namespace exe {
inline s32 XLiveStatsField_Construct(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00993140, game::exe::fn::network::BSP_XLiveStatsField_Construct, self, {a1, a2, a3, a4, a5}); }
inline s32 function_993990(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00993990, game::exe::fn::network::fn_993990, self, edx_, {a1, a2}); }
inline s32 function_994240(Word self, Word a1) { return callVia<s32>(k3_00994240, game::exe::fn::other::fn_994240, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
}
}
