#pragma once
#include "h5d0770_types.h"

namespace game::h5d0770 {
inline Ref<Object_2>& g_E188A8 = global<Ref<Object_2>>(0xE188A8);
namespace exe {
inline s32 MultiChatScreen_AddMessage(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x5D0050, self, {a1, a2, a3, a4}); }
inline bool VoiceMuteTable_IsMuted(Word self, Word a1, Word a2, Word a3, Word a4) { return call<bool>(0x7786E0, self, {a1, a2, a3, a4}); }
}
}
