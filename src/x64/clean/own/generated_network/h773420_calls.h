#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h773420_types.h"

namespace game::h773420 {
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(game::exe::var::theGame);
inline Ref<Object_9>& g_F8A2FC = global<Ref<Object_9>>(game::exe::var::networkSession);
namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline s32 Game_RestoreMissionParticipantRecord(Word self, Word a1) { return callVia<s32>(k3_004BB660, game::exe::fn::script::BSP_Game_RestoreMissionParticipantRecord, self, {a1}); }
inline Object_11* Game_FindParticipantByName(Word self, Word a1) { return callVia<Object_11*>(k3_004BB690, game::exe::fn::other::BSP_Game_FindParticipantByName, self, {a1}); }
inline s32 Game_NotifyPlayerLeft(Word self, Word a1) { return callVia<s32>(k3_004D0FC0, game::exe::fn::other::BSP_Game_NotifyPlayerLeft, self, {a1}); }
inline s32 VoiceMuteTable_Remove(Word self, Word a1, Word a2) { return callVia<s32>(k3_00778690, game::exe::fn::sound::BSP_VoiceMuteTable_Remove, self, {a1, a2}); }
}
}
