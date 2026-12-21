// xnetworka40020e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../profile/profile_pump_types.h"

namespace game::xnetworka40020e {
namespace exe {
inline s32 cNetworkServer_Update(Word self, Word a1) { return callVia<s32>(k3_00A3D6F0, game::exe::fn::network::BSP_cNetworkServer_Update, self, {a1}); }
inline s32 MNetwork_QueueIncomingPeer(Word self, Word a1) { return callVia<s32>(k3_00785790, game::exe::fn::network::BSP_MNetwork_QueueIncomingPeer, self, {a1}); }
inline s32 MNetwork_ReceivePacket(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_007858C0, game::exe::fn::network::BSP_MNetwork_ReceivePacket, self, {a1, a2, a3}); }
}
}
