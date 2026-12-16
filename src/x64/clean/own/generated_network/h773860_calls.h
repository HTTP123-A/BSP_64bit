#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h773860_types.h"

namespace game::h773860 {
constexpr u32 kTable_GameSetupMessage = 0xD035CC;
inline TextList& g_E196CC = global<TextList>(0xE196CC);
inline TextList& g_E196DC = global<TextList>(0xE196DC);
inline TextList& g_E196EC = global<TextList>(0xE196EC);
inline TextList& g_E19768 = global<TextList>(0xE19768);
inline TextList& g_E19778 = global<TextList>(0xE19778);
inline TextList& g_E19788 = global<TextList>(0xE19788);
inline FlagList& g_E196FC = global<FlagList>(0xE196FC);
inline FlagList& g_E19710 = global<FlagList>(0xE19710);
inline FlagList& g_E19724 = global<FlagList>(0xE19724);
inline NumberList& g_E19738 = global<NumberList>(0xE19738);
inline NumberList& g_E19748 = global<NumberList>(0xE19748);
inline NumberList& g_E19758 = global<NumberList>(0xE19758);
namespace exe {
inline s32 STL_BitIterator_Advance(Word self, Word count) { return call<s32>(0x48D3B0, self, {count}); }
inline s32 SessionMessage_ConstructBase(Word self, Word kind) { return callVia<s32>(k3_0075B430, 0x75B430, self, {kind}); }
inline s32 SessionTransport_BroadcastExcept(Word self, Word message, Word peer) { return callVia<s32>(k3_00784790, 0x784790, self, {message, peer}); }
}
}
