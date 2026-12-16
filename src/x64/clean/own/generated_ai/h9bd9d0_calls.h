#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h9bd9d0_types.h"

namespace game::h9bd9d0 {

namespace exe {
inline s32 BotApproachMoveOnPath_Destroy(Word self) { return callVia<s32>(k3_009BCB70, 0x9BCB70, self); }
inline s32 BotTask_DestructBase(Word self) { return callVia<s32>(k3_007B4030, 0x7B4030, self); }
}
}
