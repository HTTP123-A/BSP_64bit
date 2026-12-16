// xnetworka435e0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetworka435e0e_types.h"

namespace game::xnetworka435e0e {
inline Ref<OnlineStats>& g_E188A8 = global<Ref<OnlineStats>>(0xE188A8);
inline Ref<XenonSystemManager>& g_F8ABE8 = global<Ref<XenonSystemManager>>(0xF8ABE8);
namespace exe {
inline OnlineStats* cNetworkClient_StartSession(Word self) { return callVia<OnlineStats*>(k3_00A39690, 0xA39690, self); }
inline s32 cNetworkClient_EndSession(Word self) { return callVia<s32>(k3_00A396B0, 0xA396B0, self); }
inline u8 XenonSystemManager_HasSelectedUser(Word self) { return callVia<u8>(k3_00A3E510, 0xA3E510, self); }
inline s32 XenonSystemManager_GetActiveUserSlot(Word self) { return callVia<s32>(k3_00A3EAC0, 0xA3EAC0, self); }
inline u64 XenonSystemManager_GetActiveXuid(Word self) { callVia<u32>(k3_00A3EB00, 0xA3EB00, self); return bothWords(); }
inline s32 function_A43D80() { return call<s32>(0xA43D80, 0); }
inline s32 function_A44700(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00A44700, 0xA44700, self, {a1, a2, a3, a4, a5}); }
inline s32 XLiveVoice_Shutdown(Word self) { return callVia<s32>(k3_00A49270, 0xA49270, self); }
inline s32 XLiveVoice_Initialize(Word self) { return callVia<s32>(k3_00A493C0, 0xA493C0, self); }
inline s32 XLiveVoice_AddRemoteTalker(Word self, Word a1, Word a2) { return call<s32>(0xA495E0, self, {a1, a2}); }
inline s32 XLiveVoice_SetTalkerPriority(Word self, Word ebx_, Word a1, Word a2, Word a3, Word a4) { return callWith<s32>(0xA49710, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3, a4}); }
inline s32 XLiveVoice_SetTalkerGameMuteFlag(Word self, Word ebx_, Word a1, Word a2, Word a3, Word a4) { return callWith<s32>(0xA497E0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3, a4}); }
inline OnlineStats* XLiveSession_Start(Word self) { return callVia<OnlineStats*>(k3_00A49B00, 0xA49B00, self); }
inline s32 XLiveSession_End(Word self) { return callVia<s32>(k3_00A49B30, 0xA49B30, self); }
inline s32 function_A4D3F2(Word a1, Word a2, Word a3) { return call<s32>(0xA4D3F2, 0, {a1, a2, a3}); }
inline s32 XSessionStart(Word a1, Word a2, Word a3) { return call<s32>(0xA4D50C, 0, {a1, a2, a3}); }
inline s32 XSessionEnd(Word a1, Word a2) { return call<s32>(0xA4D512, 0, {a1, a2}); }
inline s32 XSessionDelete(Word a1, Word a2) { return call<s32>(0xA4D51E, 0, {a1, a2}); }
inline s32 XSessionCreate(Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8) { return call<s32>(0xA4D524, 0, {a1, a2, a3, a4, a5, a6, a7, a8}); }
inline s32 XSessionJoinLocal(Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0xA4D52A, 0, {a1, a2, a3, a4, a5}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 OnlineStats_WriteSessionStats(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11, Word a12) { return call<s32>(0x4C04C0, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12}); }
inline bool ScoreMap_SumCampaignBestScores(Word self, Word a1, Word a2, Word a3) { return callVia<bool>(k3_00920690, 0x920690, self, {a1, a2, a3}); }
}
}
