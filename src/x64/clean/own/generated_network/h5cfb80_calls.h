#pragma once
#include "h5cfb80_types.h"

namespace game::h5cfb80 {

namespace exe {
inline s32 deleteLooseChildren(Word self) { return call<s32>(0xAA83F0, self); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 STL_ChatOverlayList_DestroyNodeValue(Word self) { return call<s32>(0x5CF0F0, self); }
inline s32 STL_ChatHistoryList_DestroyNodeValue(Word self) { return call<s32>(0x5CF180, self); }
}
}
