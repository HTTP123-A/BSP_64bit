// xnetwork76d7d0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork76d7d0e_types.h"

namespace game::xnetwork76d7d0e {
constexpr u32 kImport_InterlockedIncrement = 0xCE221C;   // import
constexpr u32 kTable_Session = 0xD0385C;   // table of functions
constexpr u32 kTable_SessionMessageRoot = 0xCE4974;   // table of functions
constexpr u32 kText_P2P_VOICE___ClientReceiveAddRemoteVoice = 0xD03964;   // "__P2P_VOICE__   ClientReceiveAddRemoteVoice"
constexpr u32 kText_P2P_VOICE___ClientReceiveRemoveRemoteVoi = 0xD03990;   // "__P2P_VOICE__   ClientReceiveRemoveRemoteVoice"
constexpr u32 kText_WOICE_ERROR = 0xD039C0;   // "WOICE ERROR"
inline Ref<Object_1>& g_E188A8 = global<Ref<Object_1>>(0xE188A8);
inline s32& g_F876B0 = global<s32>(0xF876B0);
inline Ref<Object_34>& g_F8A2FC = global<Ref<Object_34>>(0xF8A2FC);
namespace exe {
inline s32* operator_new(Word a1) { return call<s32*>(0xBF55BE, 0, {a1}); }
inline s32 free_BF65AC(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 function_4254B0(Word eax_, Word a1) { return callWith<s32>(0x4254B0, {{&Cpu::eax, eax_}}, {a1}); }
inline Object_17* SessionMessage_CreateFromBitStream(Word self) { return call<Object_17*>(0x768530, self); }
inline Object_13* SessionMessage40_BuildMuteRemoteVoice(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<Object_13*>(0x76BFE0, self, {a1, a2, a3, a4, a5}); }
inline PlayerRecord* Session_FindPlayerByXuid(Word a1, Word a2) { return callVia<PlayerRecord*>(k3_0076D7D0, 0x76D7D0, 0, {a1, a2}); }
inline s32 VoiceMuteTable_SetMuted(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00778780, 0x778780, self, {a1, a2, a3, a4}); }
inline s32 VoiceMuteTable_ClearMuted(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_007787C0, 0x7787C0, self, {a1, a2, a3, a4}); }
inline s32 function_778800() { return call<s32>(0x778800, 0); }
inline s32 function_782790(Word self, Word a1) { return callVia<s32>(k3_00782790, 0x782790, self, {a1}); }
inline s32 SessionTransport_BroadcastExcept(Word self, Word a1, Word a2) { return callVia<s32>(k3_00784790, 0x784790, self, {a1, a2}); }
inline s32 GamePeer_FlushMatchingRecords(Word self) { return call<s32>(0x7849C0, self); }
inline s32 PlayerRecord_StampVoiceTime(Word self, Word a1) { return callVia<s32>(k3_007F7490, 0x7F7490, self, {a1}); }
}
}
