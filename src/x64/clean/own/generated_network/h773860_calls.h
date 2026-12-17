#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h773860_types.h"

namespace game::h773860 {
constexpr u32 kTable_GameSetupMessage = game::exe::var::text::pDv;
inline TextList& g_E196CC = global<TextList>(game::exe::var::mission::objectiveLists);
inline TextList& g_E196DC = global<TextList>(game::exe::var::data::data_E196DC);
inline TextList& g_E196EC = global<TextList>(game::exe::var::data::data_E196EC);
inline TextList& g_E19768 = global<TextList>(game::exe::var::data::data_E19768);
inline TextList& g_E19778 = global<TextList>(game::exe::var::data::data_E19778);
inline TextList& g_E19788 = global<TextList>(game::exe::var::data::data_E19788);
inline FlagList& g_E196FC = global<FlagList>(game::exe::var::data::data_E196FC);
inline FlagList& g_E19710 = global<FlagList>(game::exe::var::data::data_E19710);
inline FlagList& g_E19724 = global<FlagList>(game::exe::var::data::data_E19724);
inline NumberList& g_E19738 = global<NumberList>(game::exe::var::data::data_E19738);
inline NumberList& g_E19748 = global<NumberList>(game::exe::var::data::data_E19748);
inline NumberList& g_E19758 = global<NumberList>(game::exe::var::data::data_E19758);
namespace exe {
inline s32 STL_BitIterator_Advance(Word self, Word count) { return callVia<s32>(k3_0048D3B0, game::exe::fn::other::STL_BitIterator_Advance_0048D3B0, self, {count}); }
inline s32 SessionMessage_ConstructBase(Word self, Word kind) { return callVia<s32>(k3_0075B430, game::exe::fn::message::construct, self, {kind}); }
inline s32 SessionTransport_BroadcastExcept(Word self, Word message, Word peer) { return callVia<s32>(k3_00784790, game::exe::fn::network::BSP_SessionTransport_BroadcastExcept, self, {message, peer}); }
}
}
