#pragma once
#include "ha44000_types.h"

namespace game::ha44000 {
inline Ref<MenuManager>& g_E198B4 = global<Ref<MenuManager>>(0xE198B4);
namespace exe {
inline bool function_A43F40(Word self, Word a1, Word a2) { return call<bool>(0xA43F40, self, {a1, a2}); }
inline s32 XLiveVoice_SubmitIncomingChatData(Word self, Word a1, Word a2, Word a3) { return call<s32>(0xA49040, self, {a1, a2, a3}); }
inline bool MenuManager_HasScreen(Word self, Word a1, Word a2) { return call<bool>(0x687860, self, {a1, a2}); }
}
}
