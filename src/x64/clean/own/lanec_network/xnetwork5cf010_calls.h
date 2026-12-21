#pragma once
#include "../lanec_shared_layouts/xlayout5cf010_calls.h"

namespace game::xlayout5cf010::exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 STL_ChatOverlayList_DestroyNodeValue(Word self) { return callVia<s32>(k3_005CF0F0, game::exe::fn::other::STL_ChatOverlayList_DestroyNodeValue, self); }
inline s32 STL_ChatHistoryList_DestroyNodeValue(Word self) { return callVia<s32>(k3_005CF180, game::exe::fn::other::STL_ChatHistoryList_DestroyNodeValue, self); }
inline s32 ChatOverlayLine_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_005CF460, game::exe::fn::other::BSP_ChatOverlayLine_CopyConstruct, self, {a1}); }
inline s32 ChatHistoryLine_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_005CF4F0, game::exe::fn::other::BSP_ChatHistoryLine_CopyConstruct, self, {a1}); }
}
