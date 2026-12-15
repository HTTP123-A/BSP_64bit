// xnetworka430e0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xnetworka430e0e_types.h"

namespace game::xnetworka430e0e {
inline Ref<Object_2>& g_E188A8 = global<Ref<Object_2>>(0xE188A8);
inline Ref<XenonSystemManager>& g_F8ABE8 = global<Ref<XenonSystemManager>>(0xF8ABE8);
namespace exe {
inline s32 cNetworkClient_ArbitrationRegister(Word self) { return call<s32>(0xA395E0, self); }
inline u8 XenonSystemManager_HasSelectedUser(Word self) { return call<u8>(0xA3E510, self); }
inline s32 XenonSystemManager_GetActiveUserSlot(Word self) { return call<s32>(0xA3EAC0, self); }
inline s32 XLiveVoice_Shutdown(Word self) { return call<s32>(0xA49270, self); }
inline s32 XLiveVoice_Initialize(Word self) { return call<s32>(0xA493C0, self); }
inline s32 XLiveSession_FlagRestart_Provisional(Word self) { return call<s32>(0xA49A00, self); }
inline s32 XLiveSession_ArbitrationRegister(Word self) { return call<s32>(0xA49A50, self); }
inline s32 XLiveSession_TerminateXNet(Word self) { return call<s32>(0xA4A790, self); }
inline s32 XLiveSession_Create(Word self) { return call<s32>(0xA4AC40, self); }
inline s32 XLiveHostQos_Cancel(Word self) { return call<s32>(0xA4AFD0, self); }
inline s32 XLiveSession_PollOverlapped(Word self) { return call<s32>(0xA4B1F0, self); }
inline s32 XLiveMatchmaking_Reset(Word self) { return call<s32>(0xA4B250, self); }
inline s32 XLiveSessionInfo_FillFromGameSetup(Word self, Word ebx_, Word a1) { return callWith<s32>(0xA4BB00, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 XUserMuteListQuery(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xA4D5E4, 0, {a1, a2, a3, a4}); }
inline s32 function_76A700(Word self) { return call<s32>(0x76A700, self); }
inline s32 MMultiPlayer_SetMuted(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x771630, self, {a1, a2, a3}); }
}
}
