#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "multi_chat_screen_clear_logs_types.h"

namespace game::net_multi_chat_screen_clear_logs {

namespace exe {
inline s32 deleteLooseChildren(Word self) { return callVia<s32>(k3_00AA83F0, game::exe::fn::network::fn_AA83F0, self); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 STL_ChatOverlayList_DestroyNodeValue(Word self) { return callVia<s32>(k3_005CF0F0, game::exe::fn::other::STL_ChatOverlayList_DestroyNodeValue, self); }
inline s32 STL_ChatHistoryList_DestroyNodeValue(Word self) { return callVia<s32>(k3_005CF180, game::exe::fn::other::STL_ChatHistoryList_DestroyNodeValue, self); }
}
}
