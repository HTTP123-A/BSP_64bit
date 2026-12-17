// xnetwork5d4910e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork5d4910e_types.h"

namespace game::xnetwork5d4910e {
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(game::exe::var::theGame);
inline Ref<Object_12>& g_F8A2FC = global<Ref<Object_12>>(game::exe::var::networkSession);
namespace exe {
inline s32 Game_CountActiveParticipantsBySide(Word self, Word a1, Word a2) { return callVia<s32>(k3_004BB770, game::exe::fn::other::BSP_Game_CountActiveParticipantsBySide, self, {a1, a2}); }
inline u32 Game_GetEffectiveGameMode(Word self) { return callVia<u32>(k3_004BCA50, game::exe::fn::session::gameMode, self); }
inline LobbySettings* LobbySettings_MenuRowForSlot(Word self) { return callVia<LobbySettings*>(k3_005D5500, game::exe::fn::hud::BSP_LobbySettings_MenuRowForSlot, self); }
inline s32 Session_RequestSlotAiEnable(Word self, Word a1, Word a2) { return callVia<s32>(k3_00771E80, game::exe::fn::network::BSP_Session_RequestSlotAiEnable, self, {a1, a2}); }
}
}
