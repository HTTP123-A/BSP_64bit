#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "x_live_system_on_voice_packet_types.h"

namespace game::net_x_live_system_on_voice_packet {
inline Ref<MenuManager>& g_E198B4 = global<Ref<MenuManager>>(game::exe::var::menus::network);
namespace exe {
inline bool function_A43F40(Word self, Word a1, Word a2) { return callVia<bool>(k3_00A43F40, game::exe::fn::network::fn_A43F40, self, {a1, a2}); }
inline s32 XLiveVoice_SubmitIncomingChatData(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A49040, game::exe::fn::sound::BSP_XLiveVoice_SubmitIncomingChatData, self, {a1, a2, a3}); }
inline bool MenuManager_HasScreen(Word self, Word a1, Word a2) { return callVia<bool>(k3_00687860, game::exe::fn::hud::BSP_MenuManager_HasScreen, self, {a1, a2}); }
}
}
