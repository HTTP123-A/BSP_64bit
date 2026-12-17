// xnetworka430e0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetworka430e0e_types.h"

namespace game::xnetworka430e0e {
inline Ref<Object_2>& g_E188A8 = global<Ref<Object_2>>(game::exe::var::theGame);
inline Ref<XenonSystemManager>& g_F8ABE8 = global<Ref<XenonSystemManager>>(game::exe::var::users);
namespace exe {
inline s32 cNetworkClient_ArbitrationRegister(Word self) { return callVia<s32>(k3_00A395E0, game::exe::fn::network::BSP_cNetworkClient_ArbitrationRegister, self); }
inline u8 XenonSystemManager_HasSelectedUser(Word self) { return callVia<u8>(k3_00A3E510, game::exe::fn::other::BSP_XenonSystemManager_HasSelectedUser, self); }
inline s32 XenonSystemManager_GetActiveUserSlot(Word self) { return callVia<s32>(k3_00A3EAC0, game::exe::fn::other::BSP_XenonSystemManager_GetActiveUserSlot, self); }
inline s32 XLiveVoice_Shutdown(Word self) { return callVia<s32>(k3_00A49270, game::exe::fn::sound::BSP_XLiveVoice_Shutdown, self); }
inline s32 XLiveVoice_Initialize(Word self) { return callVia<s32>(k3_00A493C0, game::exe::fn::sound::BSP_XLiveVoice_Initialize, self); }
inline s32 XLiveSession_FlagRestart_Provisional(Word self) { return callVia<s32>(k3_00A49A00, game::exe::fn::network::BSP_XLiveSession_FlagRestart_Provisional, self); }
inline s32 XLiveSession_ArbitrationRegister(Word self) { return callVia<s32>(k3_00A49A50, game::exe::fn::network::BSP_XLiveSession_ArbitrationRegister, self); }
inline s32 XLiveSession_TerminateXNet(Word self) { return callVia<s32>(k3_00A4A790, game::exe::fn::network::BSP_XLiveSession_TerminateXNet, self); }
inline s32 XLiveSession_Create(Word self) { return callVia<s32>(k3_00A4AC40, game::exe::fn::network::BSP_XLiveSession_Create, self); }
inline s32 XLiveHostQos_Cancel(Word self) { return callVia<s32>(k3_00A4AFD0, game::exe::fn::network::BSP_XLiveHostQos_Cancel, self); }
inline s32 XLiveSession_PollOverlapped(Word self) { return callVia<s32>(k3_00A4B1F0, game::exe::fn::network::BSP_XLiveSession_PollOverlapped, self); }
inline s32 XLiveMatchmaking_Reset(Word self) { return callVia<s32>(k3_00A4B250, game::exe::fn::network::BSP_XLiveMatchmaking_Reset, self); }
inline s32 XLiveSessionInfo_FillFromGameSetup(Word self, Word ebx_, Word a1) { return callWith<s32>(game::exe::fn::network::BSP_XLiveSessionInfo_FillFromGameSetup, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 XUserMuteListQuery(Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00A4D5E4, game::exe::fn::other::XUserMuteListQuery, 0, {a1, a2, a3, a4}); }
inline s32 function_76A700(Word self) { return callVia<s32>(k3_0076A700, game::exe::fn::network::fn_76A700, self); }
inline s32 MMultiPlayer_SetMuted(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00771630, game::exe::fn::network::BSP_MMultiPlayer_SetMuted, self, {a1, a2, a3}); }
}
}
