#pragma once
#include "h9f9e40_types.h"

namespace game::h9f9e40 {

namespace exe {
inline s32 EntityPose_RefreshWorld(Word self) { return call<s32>(game::exe::fn::entity::refreshWorld, self); }
}
}
