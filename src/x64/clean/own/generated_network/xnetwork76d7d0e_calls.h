// xnetwork76d7d0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork76d7d0e_types.h"

namespace game::xnetwork76d7d0e {
constexpr u32 kImport_InterlockedIncrement = game::exe::var::imports::interlockedIncrement;   // import
constexpr u32 kTable_Session = game::exe::var::rdata::rdata_D0385C;   // table of functions
constexpr u32 kTable_SessionMessageRoot = game::exe::vtable::Message;   // table of functions
constexpr u32 kText_P2P_VOICE___ClientReceiveAddRemoteVoice = game::exe::var::text::P2P_VOICE_ClientReceiveAddRemoteVoice;   // "__P2P_VOICE__   ClientReceiveAddRemoteVoice"
constexpr u32 kText_P2P_VOICE___ClientReceiveRemoveRemoteVoi = game::exe::var::text::P2P_VOICE_ClientReceiveRemoveRemoteVoice;   // "__P2P_VOICE__   ClientReceiveRemoveRemoteVoice"
constexpr u32 kText_WOICE_ERROR = game::exe::var::text::WOICE_ERROR;   // "WOICE ERROR"
inline Ref<Object_1>& g_E188A8 = global<Ref<Object_1>>(game::exe::var::theGame);
inline s32& g_F876B0 = global<s32>(game::exe::var::stepNumber);
inline Ref<Object_34>& g_F8A2FC = global<Ref<Object_34>>(game::exe::var::networkSession);
namespace exe {
inline s32* operator_new(Word a1) { return call<s32*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free_BF65AC(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 function_4254B0(Word eax_, Word a1) { return callWith<s32>(game::exe::fn::planes::complain, {{&Cpu::eax, eax_}}, {a1}); }
inline Object_17* SessionMessage_CreateFromBitStream(Word self) { return callVia<Object_17*>(k3_00768530, game::exe::fn::files::BSP_SessionMessage_CreateFromBitStream, self); }
inline Object_13* SessionMessage40_BuildMuteRemoteVoice(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<Object_13*>(k3_0076BFE0, game::exe::fn::sound::BSP_SessionMessage40_BuildMuteRemoteVoice, self, {a1, a2, a3, a4, a5}); }
inline PlayerRecord* Session_FindPlayerByXuid(Word a1, Word a2) { return callVia<PlayerRecord*>(k3_0076D7D0, game::exe::fn::network::BSP_Session_FindPlayerByXuid, 0, {a1, a2}); }
inline s32 VoiceMuteTable_SetMuted(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00778780, game::exe::fn::sound::BSP_VoiceMuteTable_SetMuted, self, {a1, a2, a3, a4}); }
inline s32 VoiceMuteTable_ClearMuted(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_007787C0, game::exe::fn::sound::BSP_VoiceMuteTable_ClearMuted, self, {a1, a2, a3, a4}); }
inline s32 function_778800() { return callVia<s32>(k3_00778800, game::exe::fn::network::fn_778800, 0); }
inline s32 function_782790(Word self, Word a1) { return callVia<s32>(k3_00782790, game::exe::fn::network::fn_782790, self, {a1}); }
inline s32 SessionTransport_BroadcastExcept(Word self, Word a1, Word a2) { return callVia<s32>(k3_00784790, game::exe::fn::network::BSP_SessionTransport_BroadcastExcept, self, {a1, a2}); }
inline s32 GamePeer_FlushMatchingRecords(Word self) { return callVia<s32>(k3_007849C0, game::exe::fn::network::BSP_GamePeer_FlushMatchingRecords, self); }
inline s32 PlayerRecord_StampVoiceTime(Word self, Word a1) { return callVia<s32>(k3_007F7490, game::exe::fn::sound::BSP_PlayerRecord_StampVoiceTime, self, {a1}); }
}
}
