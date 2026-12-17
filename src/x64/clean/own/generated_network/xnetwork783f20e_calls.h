// xnetwork783f20e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork783f20e_types.h"

namespace game::xnetwork783f20e {
constexpr u32 kImport_EnterCriticalSection = game::exe::var::imports::enterCriticalSection;   // import
constexpr u32 kImport_LeaveCriticalSection = game::exe::var::imports::leaveCriticalSection;   // import
constexpr u32 kTable_SessionMessage20 = game::exe::var::rdata::rdata_D03174;   // table of functions
constexpr u32 kTable_SessionMessageRoot = game::exe::vtable::Message;   // table of functions
constexpr u32 kText__0Ox = game::exe::var::text::n0Ox;   // "0Ox"
inline Ref<NetworkConsoleSend>& g_F8ABDC = global<Ref<NetworkConsoleSend>>(game::exe::var::data::data_F8ABDC);
namespace exe {
inline float NetworkConsoleSend_SecondsSinceChannelTimeByIpv4(Word self, Word a1) { return callFloatVia(k3_00A3BF50, game::exe::fn::network::BSP_NetworkConsoleSend_SecondsSinceChannelTimeBy, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, game::exe::fn::message::construct, self, {a1}); }
inline s32 SessionTransport_FlushTargetBuffers(Word self, Word a1) { return callVia<s32>(k3_00783490, game::exe::fn::ai::BSP_SessionTransport_FlushTargetBuffers, self, {a1}); }
inline s32 SessionTransport_SerializeMessage(Word self, Word a1, Word a2) { return callVia<s32>(k3_00783C80, game::exe::fn::network::BSP_SessionTransport_SerializeMessage, self, {a1, a2}); }
inline s32 SessionTransport_KickPeer(Word self, Word a1, Word a2) { return callVia<s32>(k3_00784B10, game::exe::fn::network::BSP_SessionTransport_KickPeer, self, {a1, a2}); }
}
}
