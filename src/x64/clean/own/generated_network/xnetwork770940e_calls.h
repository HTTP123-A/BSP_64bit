// xnetwork770940e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork770940e_types.h"

namespace game::xnetwork770940e {
constexpr u32 kTable_SessionMessage = game::exe::var::rdata::rdata_D0370C;   // table of functions
constexpr u32 kTable_SessionMessage09 = game::exe::var::rdata::rdata_D036F8;   // table of functions
constexpr u32 kTable_SessionMessage24 = game::exe::var::rdata::rdata_D036E4;   // table of functions
constexpr u32 kText_d_Nem_kuldom_el_mert_nincs_peerInfoja__4 = game::exe::var::text::d_Nem_kuldom_el_mert_nincs_peerInfoja_4;   // "###%d#Nem_kuldom_el mert nincs peerInfoja!_4 %x"
constexpr u32 kText_v = game::exe::var::rdata::rdata_D036D0;   // "@`v"
inline Ref<Object_6>& g_E188A8 = global<Ref<Object_6>>(game::exe::var::theGame);
inline Ref<Object_9>& g_E198C4 = global<Ref<Object_9>>(game::exe::var::view);
namespace exe {
inline s32 function_4254B0(Word eax_, Word a1, Word a2, Word a3, Word a4) { return callWith<s32>(game::exe::fn::planes::complain, {{&Cpu::eax, eax_}}, {a1, a2, a3, a4}); }
inline s32 HudCounters_CancelCountdown(Word self) { return callVia<s32>(k3_0052AB90, game::exe::fn::hudCounters::cancelCountdown, self); }
inline s32 HudCounters_ShowCountdown(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0052B9B0, game::exe::fn::hudCounters::showCountdown, self, {a1, a2, a3}); }
inline s32 MissionCountdown_Start(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00733FF0, game::exe::fn::missionCountdown::start, self, {a1, a2, a3, a4, a5}); }
inline s32 MissionCountdown_Stop(Word self, Word a1) { return callVia<s32>(k3_007340A0, game::exe::fn::missionCountdown::stop, self, {a1}); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, game::exe::fn::message::construct, self, {a1}); }
inline s32 SessionMessage_COUNTDOWN_Destruct(Word self) { return callVia<s32>(k3_00766550, game::exe::fn::network::BSP_SessionMessage_COUNTDOWN_Destruct, self); }
inline s32 Session_SetMode(Word self, Word a1) { return callVia<s32>(k3_0076FAD0, game::exe::fn::menu::setSession, self, {a1}); }
inline s32 Session_SendMessageToNonlocalPeer(Word self, Word a1, Word a2) { return callVia<s32>(k3_00770B50, game::exe::fn::mission::sendToPeer, self, {a1, a2}); }
inline bool VoiceMuteTable_IsMuted(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<bool>(k3_007786E0, game::exe::fn::sound::BSP_VoiceMuteTable_IsMuted, self, {a1, a2, a3, a4}); }
inline s32 SessionTransport_SendLocked(Word self, Word a1, Word a2) { return callVia<s32>(k3_00783DC0, game::exe::fn::network::BSP_SessionTransport_SendLocked, self, {a1, a2}); }
inline s32 SessionTransport_BroadcastExcept(Word self, Word a1, Word a2) { return callVia<s32>(k3_00784790, game::exe::fn::network::BSP_SessionTransport_BroadcastExcept, self, {a1, a2}); }
}
}
