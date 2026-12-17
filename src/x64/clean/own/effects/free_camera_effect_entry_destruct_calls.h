#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "free_camera_effect_entry_destruct_types.h"

namespace game::effects_free_camera_effect_entry_destruct {
namespace exe {
inline s32 PointEffect_StopChildren(Word self) { return callVia<s32>(k3_00867B10, game::exe::fn::pointEffect::stopAllParts, self); }
}
}
