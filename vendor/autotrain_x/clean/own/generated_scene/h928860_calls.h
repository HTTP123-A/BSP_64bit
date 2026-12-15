#pragma once
#include "h928860_types.h"

namespace game::h928860 {
constexpr u32 kImport_EnterCriticalSection = 0xCE2218;   // import
constexpr u32 kImport_LeaveCriticalSection = 0xCE2210;   // import
namespace exe {
inline s32 SceneNode_AttachToParents(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x9258F0, self, {a1, a2, a3}); }
inline Object_2* EntityRegistry_GetSceneLock(Word self) { return call<Object_2*>(0x928240, self); }
}
}
