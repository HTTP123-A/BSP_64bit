#pragma once
#include "h9f9d90_types.h"

namespace game::h9f9d90 {

namespace exe {
inline s32 EntityPose_RefreshWorld(Word self) { return call<s32>(game::exe::fn::entity::refreshWorld, self); }
}
}
