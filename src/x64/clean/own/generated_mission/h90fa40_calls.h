#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h90fa40_types.h"

namespace game::h90fa40 {
constexpr u32 kTable_LuaBinding = game::exe::vtable::LuaBinding2;   // table of functions
constexpr u32 kText_Counter_RUA_DBU = game::exe::var::text::Counter_RUA_DBU;   // "Counter_RUA_DBU"
constexpr u32 kText_Counter_RUA_DU = game::exe::var::text::Counter_RUA_DU;   // "Counter_RUA_DU"
constexpr u32 kText_Counter_RUA_MU = game::exe::var::text::Counter_RUA_MU;   // "Counter_RUA_MU"
inline Ref<Object_3>& g_E188A8 = global<Ref<Object_3>>(game::exe::var::theGame);
namespace exe {
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 Profile_GetNamedCounter(Word self, Word a1) { return callVia<s32>(k3_005097D0, game::exe::fn::files::BSP_Profile_GetNamedCounter, self, {a1}); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, game::exe::fn::message::construct, self, {a1}); }
inline s32 Session_SendMessageToSecondaryFirstPeer(Word self, Word a1) { return callVia<s32>(k3_00770AF0, game::exe::fn::planes::sendBySecondWay, self, {a1}); }
inline s32 MissionScoring_GrantAward(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_0090EDE0, game::exe::fn::mission::grantAward, self, {a1, a2, a3, a4}); }
}
}
