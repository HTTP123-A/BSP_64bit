#pragma once
#include "../shared/owners.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "local_session_types.h"

namespace game::net_local_session {
inline Ref<Game>& g_E188A8 = owners::game<Ref<Game>>();
inline u32& g_E0AF1C = global<u32>(game::exe::var::data::data_E0AF1C);   // the default receivers of a send (1 alone and host)
inline u8& g_E18DB7 = global<u8>(game::exe::var::data::data_E18DB7);
inline s32& g_stepNumber = global<s32>(game::exe::var::stepNumber);
namespace exe {
inline s32 Session_SendMessageToNonlocalPeer(Word self, Word a1, Word a2) { return callVia<s32>(k3_00770B50, game::exe::fn::mission::sendToPeer, self, {a1, a2}); }
inline SessionMessage* SessionMessage_CreateFromBitStream(Word self) { return callVia<SessionMessage*>(k3_00768530, game::exe::fn::files::BSP_SessionMessage_CreateFromBitStream, self); }
inline s32 freeBlock(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
}  // namespace exe
}  // namespace game::net_local_session
