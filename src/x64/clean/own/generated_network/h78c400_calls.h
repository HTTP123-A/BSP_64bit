#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h78c400_types.h"

namespace game::h78c400 {
constexpr u32 kFunction_PacketStatRecord_Reset = 0x786C40;
constexpr u32 kTable_NetworkPacketStatistics = 0xD04388;   // table of functions
namespace exe {
inline s32 CriticalSection_Create() { return callVia<s32>(k3_00BD1860, 0xBD1860, 0); }
inline s32 vector_constructor_iterator(Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00403560, 0x403560, 0, {a1, a2, a3, a4}); }
inline s32 NetworkPacketStatistics_ConstructSingletonBase(Word self) { return call<s32>(0x787B60, self); }
inline GroupNode* GroupMap_BuyHead() { return call<GroupNode*>(0x787DA0, 0); }
inline s32 MessageList_PushBack(Word self, Word a1) { return call<s32>(0x78B560, self, {a1}); }
inline s32 GroupMap_FindOrAdd(Word self, Word a1) { return callVia<s32>(k3_0078C0E0, 0x78C0E0, self, {a1}); }
}
}
