#pragma once
#include "h928860_types.h"

namespace game::h928860 {
constexpr u32 kImport_EnterCriticalSection = game::exe::var::imports::enterCriticalSection;   // import
constexpr u32 kImport_LeaveCriticalSection = game::exe::var::imports::leaveCriticalSection;   // import
namespace exe {
inline s32 SceneNode_AttachToParents(Word self, Word a1, Word a2, Word a3) { return call<s32>(game::exe::fn::other::BSP_SceneNode_AttachToParents, self, {a1, a2, a3}); }
inline Object_2* EntityRegistry_GetSceneLock(Word self) { return call<Object_2*>(game::exe::fn::other::BSP_EntityRegistry_GetSceneLock, self); }
}
}
