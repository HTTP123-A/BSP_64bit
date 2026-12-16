#pragma once
#include "h4814c0_types.h"

namespace game::h4814c0 {

namespace exe {
inline s32 SceneEntityLayer_ResetChild(Word self, Word a1, Word a2) { return call<s32>(game::exe::fn::other::BSP_SceneEntityLayer_ResetChild, self, {a1, a2}); }
}
}
