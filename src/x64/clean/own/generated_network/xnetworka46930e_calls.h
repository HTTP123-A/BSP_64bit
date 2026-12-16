// xnetworka46930e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetworka46930e_types.h"

namespace game::xnetworka46930e {
constexpr u32 kFunction_A43030 = 0xA43030;
constexpr u32 kFunction_A44340 = 0xA44340;
constexpr u32 kFunction_LegacySboString_Destroy = 0x4072D0;
constexpr u32 kFunction_XLiveTaskStubPair_Destruct = 0xA43080;
constexpr u32 kFunction_thunk_BSP_GameParticipantPairs_DestroyStorage = 0x4C8BF0;
constexpr u32 kTable_XLiveSystem = 0xD24878;   // table of functions
constexpr u32 kTable_XLiveTaskStubPair = 0xD24764;   // table of functions
inline Ref<Object_18>& g_E188A8 = global<Ref<Object_18>>(0xE188A8);
inline Ref<XenonSystemManager>& g_F8ABE8 = global<Ref<XenonSystemManager>>(0xF8ABE8);
namespace exe {
inline s32 XLiveStatsBlock_Destruct(Word self) { return callVia<s32>(k3_00994180, 0x994180, self); }
inline s32 cNetworkClient_JoinRemotePlayer(Word self, Word a1, Word a2) { return callVia<s32>(k3_00A396E0, 0xA396E0, self, {a1, a2}); }
inline s32 cNetworkClient_JoinLocalPlayer(Word self, Word a1) { return call<s32>(0xA39C50, self, {a1}); }
inline bool XenonSystemManager_HasSelectedUser(Word self) { return callVia<bool>(k3_00A3E510, 0xA3E510, self); }
inline s32 XenonSystemManager_GetActiveUserSlot(Word self) { return callVia<s32>(k3_00A3EAC0, 0xA3EAC0, self); }
inline s32 XenonSystemManager_GetSelectedSignInState(Word self) { return callVia<s32>(k3_00A3EAD0, 0xA3EAD0, self); }
inline s32 XenonSystemManager_GetSelectedUsername(Word self) { return callVia<s32>(k3_00A3EAE0, 0xA3EAE0, self); }
inline u64 XenonSystemManager_GetActiveXuid(Word self) { callVia<u32>(k3_00A3EB00, 0xA3EB00, self); return bothWords(); }
inline s32 XLiveSystem_RequestDownloadStorage(Word self) { return callVia<s32>(k3_00A3F500, 0xA3F500, self); }
inline s32 function_A43D60() { return call<s32>(0xA43D60, 0); }
inline s32 function_A450B0(Word self, Word a1) { return call<s32>(0xA450B0, self, {a1}); }
inline s32 function_A45150(Word self, Word a1) { return call<s32>(0xA45150, self, {a1}); }
inline s32 function_A453C0(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00A453C0, 0xA453C0, self, edx_, {a1, a2}); }
inline s32 function_A45510(Word self) { return callVia<s32>(k3_00A45510, 0xA45510, self); }
inline Object_17* function_A456D0(Word a1, Word a2, Word a3) { return callVia<Object_17*>(k3_00A456D0, 0xA456D0, 0, {a1, a2, a3}); }
inline s32 function_A45840(Word self, Word edx_, Word a1) { return callRegisters<s32>(0xA45840, self, edx_, {a1}); }
inline s32 function_A459D0(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00A459D0, 0xA459D0, self, edx_, {a1}); }
inline s32 XLiveSystem_RefreshFriends(Word self) { return callVia<s32>(k3_00A45C60, 0xA45C60, self); }
inline Object_17* function_A45F70(Word a1, Word a2, Word a3) { return callVia<Object_17*>(k3_00A45F70, 0xA45F70, 0, {a1, a2, a3}); }
inline s32 function_A460E0(Word self, Word edx_) { return callRegistersVia<s32>(k3_00A460E0, 0xA460E0, self, edx_); }
inline s32 function_A46760(Word self, Word a1, Word a2) { return callVia<s32>(k3_00A46760, 0xA46760, self, {a1, a2}); }
inline s32 function_A46C30(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00A46C30, 0xA46C30, self, edx_, {a1}); }
inline s32 XLiveSystem_LeaveSession(Word self) { return callVia<s32>(k3_00A46D60, 0xA46D60, self); }
inline bool XLiveSystem_Shutdown(Word self) { return callVia<bool>(k3_00A46EE0, 0xA46EE0, self); }
inline bool function_A48F00() { return call<bool>(0xA48F00, 0); }
inline s32 XLiveVoice_Destroy(Word self) { return callVia<s32>(k3_00A493A0, 0xA493A0, self); }
inline s32 XLiveSession_JoinRemotePlayer(Word self, Word a1, Word a2) { return callVia<s32>(k3_00A49B90, 0xA49B90, self, {a1, a2}); }
inline s32 XLiveHostQos_FinishIfComplete(Word self, Word a1, Word a2) { return callVia<s32>(k3_00A4A3D0, 0xA4A3D0, self, {a1, a2}); }
inline s32 XLiveHostQos_Cancel(Word self) { return call<s32>(0xA4AFD0, self); }
inline s32 XLiveSession_TerminateXNet_Thunk(Word self) { return callVia<s32>(k3_00A4B020, 0xA4B020, self); }
inline s32 XLiveMatchmaking_Reset(Word self) { return callVia<s32>(k3_00A4B250, 0xA4B250, self); }
inline s32 XLiveMatchmaking_BeginSearch20(Word self, Word a1, Word a2) { return callVia<s32>(k3_00A4B2A0, 0xA4B2A0, self, {a1, a2}); }
inline s32 XLiveHostQos_Cancel_Copy(Word self) { return call<s32>(0xA4B410, self); }
inline s32 XLiveMatchmaking_Reset_Copy(Word self) { return callVia<s32>(k3_00A4B460, 0xA4B460, self); }
inline s32 XLiveMatchmaking_BeginSearch(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11, Word a12) { return callVia<s32>(k3_00A4B7F0, 0xA4B7F0, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12}); }
inline s32 function_A4D4D0(Word a1) { return call<s32>(0xA4D4D0, 0, {a1}); }
inline s32 XOnlineCleanup() { return call<s32>(0xA4D5EA, 0); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 destroyArray(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xBF7C6E, 0, {a1, a2, a3, a4}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline s32 STL_LegacySboString_CompareSubstring(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x4BEB60, self, {a1, a2, a3, a4}); }
inline s32 function_4C1F70(Word self) { return call<s32>(0x4C1F70, self); }
inline s32 GameParticipantPairs_DestroyStorage(Word self) { return call<s32>(0x4C5860, self); }
inline s32 STL_StringRange_Destroy_1C(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x4CE520, self, edx_, {a1, a2}); }
inline s32 SessionRecord_Assign(Word self, Word a1) { return callVia<s32>(k3_00571A20, 0x571A20, self, {a1}); }
inline s32 SessionRecord_DestroyRange(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00571AF0, 0x571AF0, self, edx_, {a1, a2}); }
inline s32 function_573490(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00573490, 0x573490, self, {a1, a2, a3, a4, a5}); }
inline s32 STL_List_ClearStrings(Word self) { return call<s32>(0x688780, self); }
inline s32 function_76A6F0(Word self, Word a1, Word a2) { return callVia<s32>(k3_0076A6F0, 0x76A6F0, self, {a1, a2}); }
}
}
