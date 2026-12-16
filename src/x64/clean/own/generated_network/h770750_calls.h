#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h770750_types.h"

namespace game::h770750 {
constexpr u32 kTable_Session = game::exe::var::rdata::rdata_D03124;   // table of functions
constexpr u32 kText_notsurrender = game::exe::var::text::notsurrender;   // "notsurrender"
constexpr u32 kText_surrender = game::exe::var::text::surrender;   // "surrender"
inline s32& g_E188A8 = global<s32>(game::exe::var::theGame);
inline Ref<WarningManager>& g_F8A0C4 = global<Ref<WarningManager>>(game::exe::var::missionEvents);
namespace exe {
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, game::exe::fn::message::construct, self, {a1}); }
inline s32 SessionTransport_BroadcastExcept(Word self, Word a1, Word a2) { return callVia<s32>(k3_00784790, game::exe::fn::network::BSP_SessionTransport_BroadcastExcept, self, {a1, a2}); }
inline s32 WarningManager_DispatchPlayerChannel(Word self, Word a1, Word a2) { return callVia<s32>(k3_00985920, game::exe::fn::other::BSP_WarningManager_DispatchPlayerChannel, self, {a1, a2}); }
}
}
