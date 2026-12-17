#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h78c400_types.h"

namespace game::h78c400 {
constexpr u32 kFunction_PacketStatRecord_Reset = game::exe::fn::other::BSP_PacketStatRecord_Reset;
constexpr u32 kTable_NetworkPacketStatistics = game::exe::var::rdata::rdata_D04388;   // table of functions
namespace exe {
inline s32 CriticalSection_Create() { return callVia<s32>(k3_00BD1860, game::exe::fn::effects::newLock, 0); }
inline s32 vector_constructor_iterator(Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00403560, game::exe::fn::shared::vector_constructor_iterator, 0, {a1, a2, a3, a4}); }
inline s32 NetworkPacketStatistics_ConstructSingletonBase(Word self) { return callVia<s32>(k3_00787B60, game::exe::fn::network::BSP_NetworkPacketStatistics_ConstructSingletonBa, self); }
inline GroupNode* GroupMap_BuyHead() { return callVia<GroupNode*>(k3_00787DA0, game::exe::fn::other::fn_787DA0, 0); }
inline s32 MessageList_PushBack(Word self, Word a1) { return callVia<s32>(k3_0078B560, game::exe::fn::other::fn_78B560, self, {a1}); }
inline s32 GroupMap_FindOrAdd(Word self, Word a1) { return callVia<s32>(k3_0078C0E0, game::exe::fn::network::fn_78C0E0, self, {a1}); }
}
}
