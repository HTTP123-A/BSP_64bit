// xnetworka3a320e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetworka3a320e_types.h"

namespace game::xnetworka3a320e {
constexpr u32 kFunction_NetworkConsoleSlot_Destroy = game::exe::fn::network::BSP_NetworkConsoleSlot_Destroy;
namespace exe {
inline s32 cNetworkClient_HandlePacket(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00A3A160, game::exe::fn::network::BSP_cNetworkClient_HandlePacket, self, {a1, a2, a3, a4}); }
inline s32 destroyArray(Word a1, Word a2, Word a3, Word a4) { return call<s32>(game::exe::fn::other::fn_BF7C6E, 0, {a1, a2, a3, a4}); }
}
}
