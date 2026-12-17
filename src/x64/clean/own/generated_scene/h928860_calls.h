#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h928860_types.h"

namespace game::h928860 {
constexpr u32 kImport_EnterCriticalSection = game::exe::var::imports::enterCriticalSection;   // import
constexpr u32 kImport_LeaveCriticalSection = game::exe::var::imports::leaveCriticalSection;   // import
namespace exe {
inline s32 SceneNode_AttachToParents(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_009258F0, game::exe::fn::other::BSP_SceneNode_AttachToParents, self, {a1, a2, a3}); }
inline Object_2* EntityRegistry_GetSceneLock(Word self) { return callVia<Object_2*>(k3_00928240, game::exe::fn::other::BSP_EntityRegistry_GetSceneLock, self); }
}
}
