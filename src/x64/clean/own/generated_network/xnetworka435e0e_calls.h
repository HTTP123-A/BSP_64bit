#pragma once
#include "../generated_shared_layouts/xlayouta435e0e_calls.h"

namespace game::xlayouta435e0e::exe {
inline OnlineStats* cNetworkClient_StartSession(Word self) { return callVia<OnlineStats*>(k3_00A39690, game::exe::fn::network::BSP_cNetworkClient_StartSession, self); }
inline s32 cNetworkClient_EndSession(Word self) { return callVia<s32>(k3_00A396B0, game::exe::fn::network::BSP_cNetworkClient_EndSession, self); }
inline u8 XenonSystemManager_HasSelectedUser(Word self) { return callVia<u8>(k3_00A3E510, game::exe::fn::other::BSP_XenonSystemManager_HasSelectedUser, self); }
inline s32 XenonSystemManager_GetActiveUserSlot(Word self) { return callVia<s32>(k3_00A3EAC0, game::exe::fn::other::BSP_XenonSystemManager_GetActiveUserSlot, self); }
inline u64 XenonSystemManager_GetActiveXuid(Word self) { callVia<u32>(k3_00A3EB00, game::exe::fn::other::BSP_XenonSystemManager_GetActiveXuid, self); return bothWords(); }
inline s32 function_A43D80() { return callVia<s32>(k3_00A43D80, game::exe::fn::other::fn_A43D80, 0); }
inline s32 XLiveVoice_Shutdown(Word self) { return callVia<s32>(k3_00A49270, game::exe::fn::sound::BSP_XLiveVoice_Shutdown, self); }
inline s32 XLiveVoice_Initialize(Word self) { return callVia<s32>(k3_00A493C0, game::exe::fn::sound::BSP_XLiveVoice_Initialize, self); }
inline s32 XLiveVoice_AddRemoteTalker(Word self, Word a1, Word a2) { return callVia<s32>(k3_00A495E0, game::exe::fn::sound::BSP_XLiveVoice_AddRemoteTalker, self, {a1, a2}); }
inline s32 XLiveVoice_SetTalkerPriority(Word self, Word ebx_, Word a1, Word a2, Word a3, Word a4) { return callWith<s32>(game::exe::fn::sound::BSP_XLiveVoice_SetTalkerPriority, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3, a4}); }
inline s32 XLiveVoice_SetTalkerGameMuteFlag(Word self, Word ebx_, Word a1, Word a2, Word a3, Word a4) { return callWith<s32>(game::exe::fn::sound::BSP_XLiveVoice_SetTalkerGameMuteFlag, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3, a4}); }
inline OnlineStats* XLiveSession_Start(Word self) { return callVia<OnlineStats*>(k3_00A49B00, game::exe::fn::network::BSP_XLiveSession_Start, self); }
inline s32 XLiveSession_End(Word self) { return callVia<s32>(k3_00A49B30, game::exe::fn::network::BSP_XLiveSession_End, self); }
inline s32 XSessionStart(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A4D50C, game::exe::fn::network::XSessionStart, 0, {a1, a2, a3}); }
inline s32 XSessionEnd(Word a1, Word a2) { return callVia<s32>(k3_00A4D512, game::exe::fn::network::XSessionEnd, 0, {a1, a2}); }
inline s32 XSessionDelete(Word a1, Word a2) { return callVia<s32>(k3_00A4D51E, game::exe::fn::network::XSessionDelete, 0, {a1, a2}); }
inline s32 XSessionCreate(Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8) { return callVia<s32>(k3_00A4D524, game::exe::fn::network::XSessionCreate, 0, {a1, a2, a3, a4, a5, a6, a7, a8}); }
inline s32 XSessionJoinLocal(Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00A4D52A, game::exe::fn::network::XSessionJoinLocal, 0, {a1, a2, a3, a4, a5}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline bool ScoreMap_SumCampaignBestScores(Word self, Word a1, Word a2, Word a3) { return callVia<bool>(k3_00920690, game::exe::fn::other::BSP_ScoreMap_SumCampaignBestScores, self, {a1, a2, a3}); }
}
