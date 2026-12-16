// xnetwork5d4910e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork5d4910e_types.h"

namespace game::xnetwork5d4910e {
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(0xE188A8);
inline Ref<Object_12>& g_F8A2FC = global<Ref<Object_12>>(0xF8A2FC);
namespace exe {
inline s32 Game_CountActiveParticipantsBySide(Word self, Word a1, Word a2) { return callVia<s32>(k3_004BB770, 0x4BB770, self, {a1, a2}); }
inline u32 Game_GetEffectiveGameMode(Word self) { return callVia<u32>(k3_004BCA50, 0x4BCA50, self); }
inline LobbySettings* LobbySettings_MenuRowForSlot(Word self) { return callVia<LobbySettings*>(k3_005D5500, 0x5D5500, self); }
inline s32 Session_RequestSlotAiEnable(Word self, Word a1, Word a2) { return call<s32>(0x771E80, self, {a1, a2}); }
}
}
