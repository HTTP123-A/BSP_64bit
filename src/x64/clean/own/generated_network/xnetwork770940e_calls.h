// xnetwork770940e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork770940e_types.h"

namespace game::xnetwork770940e {
constexpr u32 kTable_SessionMessage = 0xD0370C;   // table of functions
constexpr u32 kTable_SessionMessage09 = 0xD036F8;   // table of functions
constexpr u32 kTable_SessionMessage24 = 0xD036E4;   // table of functions
constexpr u32 kText_d_Nem_kuldom_el_mert_nincs_peerInfoja__4 = 0xD03A78;   // "###%d#Nem_kuldom_el mert nincs peerInfoja!_4 %x"
constexpr u32 kText_v = 0xD036D0;   // "@`v"
inline Ref<Object_6>& g_E188A8 = global<Ref<Object_6>>(0xE188A8);
inline Ref<Object_9>& g_E198C4 = global<Ref<Object_9>>(0xE198C4);
namespace exe {
inline s32 function_4254B0(Word eax_, Word a1, Word a2, Word a3, Word a4) { return callWith<s32>(0x4254B0, {{&Cpu::eax, eax_}}, {a1, a2, a3, a4}); }
inline s32 HudCounters_CancelCountdown(Word self) { return callVia<s32>(k3_0052AB90, 0x52AB90, self); }
inline s32 HudCounters_ShowCountdown(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0052B9B0, 0x52B9B0, self, {a1, a2, a3}); }
inline s32 MissionCountdown_Start(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x733FF0, self, {a1, a2, a3, a4, a5}); }
inline s32 MissionCountdown_Stop(Word self, Word a1) { return callVia<s32>(k3_007340A0, 0x7340A0, self, {a1}); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, 0x75B430, self, {a1}); }
inline s32 SessionMessage_COUNTDOWN_Destruct(Word self) { return callVia<s32>(k3_00766550, 0x766550, self); }
inline s32 Session_SetMode(Word self, Word a1) { return call<s32>(0x76FAD0, self, {a1}); }
inline s32 Session_SendMessageToNonlocalPeer(Word self, Word a1, Word a2) { return callVia<s32>(k3_00770B50, 0x770B50, self, {a1, a2}); }
inline bool VoiceMuteTable_IsMuted(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<bool>(k3_007786E0, 0x7786E0, self, {a1, a2, a3, a4}); }
inline s32 SessionTransport_SendLocked(Word self, Word a1, Word a2) { return callVia<s32>(k3_00783DC0, 0x783DC0, self, {a1, a2}); }
inline s32 SessionTransport_BroadcastExcept(Word self, Word a1, Word a2) { return callVia<s32>(k3_00784790, 0x784790, self, {a1, a2}); }
}
}
