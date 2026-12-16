// xnetwork76ba80e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork76ba80e_types.h"

namespace game::xnetwork76ba80e {
constexpr u32 kTable_Session = game::exe::var::rdata::rdata_D0300C;   // table of functions
constexpr u32 kTable_SessionMessage11 = game::exe::var::rdata::rdata_D0314C;   // table of functions
constexpr u32 kTable_SessionMessage23 = game::exe::var::rdata::rdata_D030E8;   // table of functions
constexpr u32 kTable_SessionMessage28 = game::exe::var::rdata::rdata_D030AC;   // table of functions
constexpr u32 kTable_SessionMessage40 = game::exe::var::rdata::rdata_D03264;   // table of functions
constexpr u32 kTable_SessionMessageRoot = game::exe::vtable::Message;   // table of functions
inline s32& g_E188A8 = global<s32>(game::exe::var::theGame);
inline s32& g_F89A0C = global<s32>(game::exe::var::planes::lowNumbers);
inline s32& g_F89A10 = global<s32>(game::exe::var::data::endOfFirstUnits);
inline Ref<Object_6>& g_F89A54 = global<Ref<Object_6>>(game::exe::var::data::firstUnitTable);
inline s32& g_F89A60 = global<s32>(game::exe::var::planes::highNumbers);
inline Ref<Object_5>& g_F89AA8 = global<Ref<Object_5>>(game::exe::var::data::secondUnitTable);
namespace exe {
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, game::exe::fn::message::construct, self, {a1}); }
inline s32 SessionTransport_TickCountdown(Word self, Word a1) { return callVia<s32>(k3_00782840, game::exe::fn::network::BSP_SessionTransport_TickCountdown, self, {a1}); }
inline s32 SessionTransport_BroadcastExcept(Word self, Word a1, Word a2) { return callVia<s32>(k3_00784790, game::exe::fn::network::BSP_SessionTransport_BroadcastExcept, self, {a1, a2}); }
inline s32 SessionTransport_BroadcastMessage(Word self, Word a1) { return callVia<s32>(k3_00784830, game::exe::fn::network::BSP_SessionTransport_BroadcastMessage, self, {a1}); }
inline s32 SessionTransport_FlushPeerBuffers(Word self) { return callVia<s32>(k3_007848F0, game::exe::fn::network::BSP_SessionTransport_FlushPeerBuffers, self); }
inline s32 PlayerRecord_StampVoiceTime(Word self, Word a1) { return callVia<s32>(k3_007F7490, game::exe::fn::sound::BSP_PlayerRecord_StampVoiceTime, self, {a1}); }
}
}
