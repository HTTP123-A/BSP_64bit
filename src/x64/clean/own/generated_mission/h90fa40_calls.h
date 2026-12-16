#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h90fa40_types.h"

namespace game::h90fa40 {
constexpr u32 kTable_LuaBinding = 0xD035B8;   // table of functions
constexpr u32 kText_Counter_RUA_DBU = 0xD187C4;   // "Counter_RUA_DBU"
constexpr u32 kText_Counter_RUA_DU = 0xD187E4;   // "Counter_RUA_DU"
constexpr u32 kText_Counter_RUA_MU = 0xD187D4;   // "Counter_RUA_MU"
inline Ref<Object_3>& g_E188A8 = global<Ref<Object_3>>(0xE188A8);
namespace exe {
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline s32 Profile_GetNamedCounter(Word self, Word a1) { return callVia<s32>(k3_005097D0, 0x5097D0, self, {a1}); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, 0x75B430, self, {a1}); }
inline s32 Session_SendMessageToSecondaryFirstPeer(Word self, Word a1) { return callVia<s32>(k3_00770AF0, 0x770AF0, self, {a1}); }
inline s32 MissionScoring_GrantAward(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x90EDE0, self, {a1, a2, a3, a4}); }
}
}
