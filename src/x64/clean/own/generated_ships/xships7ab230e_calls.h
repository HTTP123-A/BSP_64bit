// xships7ab230e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships7ab230e_types.h"

namespace game::xships7ab230e {
constexpr u32 kTable_SessionMessage = game::exe::var::rdata::rdata_D03590;   // table of functions
inline Ref<Object_3>& g_E188A8 = global<Ref<Object_3>>(game::exe::var::theGame);
namespace exe {
inline bool BombProjectile_HandleMessage(Word self, Word a1) { return callVia<bool>(k3_006E09F0, game::exe::fn::weapons::BSP_BombProjectile_HandleMessage, self, {a1}); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, game::exe::fn::message::construct, self, {a1}); }
inline s32 Session_RouteMessage(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0077C2A0, game::exe::fn::message::sendToHost, self, {a1, a2, a3}); }
inline s32 MParatrooper_SetLandingPos(Word self, Word a1) { return callVia<s32>(k3_007AB230, game::exe::fn::planes::BSP_MParatrooper_SetLandingPos, self, {a1}); }
inline bool World_GroundHeightAt(Word self, Word a1, Word a2) { return callVia<bool>(k3_00903860, game::exe::fn::planes::groundHeight, self, {a1, a2}); }
}
}
