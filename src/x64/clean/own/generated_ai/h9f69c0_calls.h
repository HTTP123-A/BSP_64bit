#pragma once
#include "h9f69c0_types.h"

namespace game::h9f69c0 {

namespace exe {
inline s32 AutoTarget_BuildPriorityList(Word a1, Word a2) { return call<s32>(game::exe::fn::ai::BSP_AutoTarget_BuildPriorityList, 0, {a1, a2}); }
}
}
