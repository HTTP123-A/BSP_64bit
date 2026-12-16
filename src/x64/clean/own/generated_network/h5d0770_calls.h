#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h5d0770_types.h"

namespace game::h5d0770 {
inline Ref<Object_2>& g_E188A8 = global<Ref<Object_2>>(0xE188A8);
namespace exe {
inline s32 MultiChatScreen_AddMessage(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_005D0050, 0x5D0050, self, {a1, a2, a3, a4}); }
inline bool VoiceMuteTable_IsMuted(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<bool>(k3_007786E0, 0x7786E0, self, {a1, a2, a3, a4}); }
}
}
