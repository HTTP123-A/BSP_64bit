#pragma once
#include "h9bd9d0_types.h"

namespace game::h9bd9d0 {

namespace exe {
inline s32 BotApproachMoveOnPath_Destroy(Word self) { return call<s32>(0x9BCB70, self); }
inline s32 BotTask_DestructBase(Word self) { return call<s32>(0x7B4030, self); }
}
}
