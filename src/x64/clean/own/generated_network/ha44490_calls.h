#pragma once
#include "ha44490_types.h"

namespace game::ha44490 {

namespace exe {
inline s32 XLiveSystem_ClearFriendsList(Word self) { return call<s32>(0xA43FA0, self); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
}
}
