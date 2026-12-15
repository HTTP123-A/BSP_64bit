#pragma once
#include "h73c240_types.h"

namespace game::h73c240 {
constexpr u32 kImport_EnterCriticalSection = 0xCE2218;   // import
constexpr u32 kImport_LeaveCriticalSection = 0xCE2210;   // import
inline s32& g_E176B0 = global<s32>(0xE176B0);
inline Ref<Ref<NodeBlock>>& g_E176B4 = global<Ref<Ref<NodeBlock>>>(0xE176B4);
inline u32& g_E176C0 = global<u32>(0xE176C0);
namespace exe {
inline void StringMapNode_DestroyPayloads(Word self) { call(0x737CE0, self); }
}
}
