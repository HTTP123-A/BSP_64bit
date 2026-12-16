#pragma once
#include "h9ac0b0_types.h"

namespace game::h9ac0b0 {

namespace exe {
inline s32 EntityPose_RefreshWorld(Word self) { return call<s32>(game::exe::fn::entity::refreshWorld, self); }
}
}
