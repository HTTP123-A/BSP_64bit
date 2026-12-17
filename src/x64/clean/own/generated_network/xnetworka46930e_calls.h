// xnetworka46930e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetworka46930e_types.h"

namespace game::xnetworka46930e {
constexpr u32 kFunction_A43030 = game::exe::fn::network::fn_A43030;
constexpr u32 kFunction_A44340 = game::exe::fn::network::fn_A44340;
constexpr u32 kFunction_LegacySboString_Destroy = game::exe::fn::other::BSP_LegacySboString_Destroy;
constexpr u32 kFunction_XLiveTaskStubPair_Destruct = game::exe::fn::ai::BSP_XLiveTaskStubPair_Destruct;
constexpr u32 kFunction_thunk_BSP_GameParticipantPairs_DestroyStorage = game::exe::fn::other::thunk_BSP_GameParticipantPairs_DestroyStorage;
constexpr u32 kTable_XLiveSystem = game::exe::var::rdata::rdata_D24878;   // table of functions
constexpr u32 kTable_XLiveTaskStubPair = game::exe::var::rdata::rdata_D24764;   // table of functions
inline Ref<Object_18>& g_E188A8 = global<Ref<Object_18>>(game::exe::var::theGame);
inline Ref<XenonSystemManager>& g_F8ABE8 = global<Ref<XenonSystemManager>>(game::exe::var::users);
namespace exe {
inline s32 XLiveStatsBlock_Destruct(Word self) { return callVia<s32>(k3_00994180, game::exe::fn::network::BSP_XLiveStatsBlock_Destruct, self); }
inline s32 cNetworkClient_JoinRemotePlayer(Word self, Word a1, Word a2) { return callVia<s32>(k3_00A396E0, game::exe::fn::network::BSP_cNetworkClient_JoinRemotePlayer, self, {a1, a2}); }
inline s32 cNetworkClient_JoinLocalPlayer(Word self, Word a1) { return callVia<s32>(k3_00A39C50, game::exe::fn::network::BSP_cNetworkClient_JoinLocalPlayer, self, {a1}); }
inline bool XenonSystemManager_HasSelectedUser(Word self) { return callVia<bool>(k3_00A3E510, game::exe::fn::other::BSP_XenonSystemManager_HasSelectedUser, self); }
inline s32 XenonSystemManager_GetActiveUserSlot(Word self) { return callVia<s32>(k3_00A3EAC0, game::exe::fn::other::BSP_XenonSystemManager_GetActiveUserSlot, self); }
inline s32 XenonSystemManager_GetSelectedSignInState(Word self) { return callVia<s32>(k3_00A3EAD0, game::exe::fn::other::BSP_XenonSystemManager_GetSelectedSignInState, self); }
inline s32 XenonSystemManager_GetSelectedUsername(Word self) { return callVia<s32>(k3_00A3EAE0, game::exe::fn::other::BSP_XenonSystemManager_GetSelectedUsername, self); }
inline u64 XenonSystemManager_GetActiveXuid(Word self) { callVia<u32>(k3_00A3EB00, game::exe::fn::other::BSP_XenonSystemManager_GetActiveXuid, self); return bothWords(); }
inline s32 XLiveSystem_RequestDownloadStorage(Word self) { return callVia<s32>(k3_00A3F500, game::exe::fn::network::BSP_XLiveSystem_RequestDownloadStorage, self); }
inline s32 function_A43D60() { return callVia<s32>(k3_00A43D60, game::exe::fn::other::fn_A43D60, 0); }
inline s32 function_A450B0(Word self, Word a1) { return callVia<s32>(k3_00A450B0, game::exe::fn::other::fn_A450B0, self, {a1}); }
inline s32 function_A45150(Word self, Word a1) { return callVia<s32>(k3_00A45150, game::exe::fn::other::fn_A45150, self, {a1}); }
inline s32 function_A453C0(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00A453C0, game::exe::fn::network::fn_A453C0, self, edx_, {a1, a2}); }
inline s32 function_A45510(Word self) { return callVia<s32>(k3_00A45510, game::exe::fn::network::fn_A45510, self); }
inline Object_17* function_A456D0(Word a1, Word a2, Word a3) { return callVia<Object_17*>(k3_00A456D0, game::exe::fn::network::fn_A456D0, 0, {a1, a2, a3}); }
inline s32 function_A45840(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00A45840, game::exe::fn::network::fn_A45840, self, edx_, {a1}); }
inline s32 function_A459D0(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00A459D0, game::exe::fn::network::XLiveStatRecords_InsertionSort, self, edx_, {a1}); }
inline s32 XLiveSystem_RefreshFriends(Word self) { return callVia<s32>(k3_00A45C60, game::exe::fn::network::BSP_XLiveSystem_RefreshFriends, self); }
inline Object_17* function_A45F70(Word a1, Word a2, Word a3) { return callVia<Object_17*>(k3_00A45F70, game::exe::fn::network::fn_A45F70, 0, {a1, a2, a3}); }
inline s32 function_A460E0(Word self, Word edx_) { return callRegistersVia<s32>(k3_00A460E0, game::exe::fn::network::fn_A460E0, self, edx_); }
inline s32 function_A46760(Word self, Word a1, Word a2) { return callVia<s32>(k3_00A46760, game::exe::fn::network::fn_A46760, self, {a1, a2}); }
inline s32 function_A46C30(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00A46C30, game::exe::fn::network::fn_A46C30, self, edx_, {a1}); }
inline s32 XLiveSystem_LeaveSession(Word self) { return callVia<s32>(k3_00A46D60, game::exe::fn::network::BSP_XLiveSystem_LeaveSession, self); }
inline bool XLiveSystem_Shutdown(Word self) { return callVia<bool>(k3_00A46EE0, game::exe::fn::network::BSP_XLiveSystem_Shutdown, self); }
inline bool function_A48F00() { return callVia<bool>(k3_00A48F00, game::exe::fn::network::fn_A48F00, 0); }
inline s32 XLiveVoice_Destroy(Word self) { return callVia<s32>(k3_00A493A0, game::exe::fn::sound::BSP_XLiveVoice_Destroy, self); }
inline s32 XLiveSession_JoinRemotePlayer(Word self, Word a1, Word a2) { return callVia<s32>(k3_00A49B90, game::exe::fn::network::BSP_XLiveSession_JoinRemotePlayer, self, {a1, a2}); }
inline s32 XLiveHostQos_FinishIfComplete(Word self, Word a1, Word a2) { return callVia<s32>(k3_00A4A3D0, game::exe::fn::network::BSP_XLiveHostQos_FinishIfComplete, self, {a1, a2}); }
inline s32 XLiveHostQos_Cancel(Word self) { return callVia<s32>(k3_00A4AFD0, game::exe::fn::network::BSP_XLiveHostQos_Cancel, self); }
inline s32 XLiveSession_TerminateXNet_Thunk(Word self) { return callVia<s32>(k3_00A4B020, game::exe::fn::network::BSP_XLiveSession_TerminateXNet_Thunk, self); }
inline s32 XLiveMatchmaking_Reset(Word self) { return callVia<s32>(k3_00A4B250, game::exe::fn::network::BSP_XLiveMatchmaking_Reset, self); }
inline s32 XLiveMatchmaking_BeginSearch20(Word self, Word a1, Word a2) { return callVia<s32>(k3_00A4B2A0, game::exe::fn::network::BSP_XLiveMatchmaking_BeginSearch20, self, {a1, a2}); }
inline s32 XLiveHostQos_Cancel_Copy(Word self) { return callVia<s32>(k3_00A4B410, game::exe::fn::network::BSP_XLiveHostQos_Cancel_Copy, self); }
inline s32 XLiveMatchmaking_Reset_Copy(Word self) { return callVia<s32>(k3_00A4B460, game::exe::fn::network::BSP_XLiveMatchmaking_Reset_Copy, self); }
inline s32 XLiveMatchmaking_BeginSearch(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11, Word a12) { return callVia<s32>(k3_00A4B7F0, game::exe::fn::network::BSP_XLiveMatchmaking_BeginSearch, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12}); }
inline s32 function_A4D4D0(Word a1) { return callVia<s32>(k3_00A4D4D0, game::exe::fn::network::fn_A4D4D0, 0, {a1}); }
inline s32 XOnlineCleanup() { return callVia<s32>(k3_00A4D5EA, game::exe::fn::other::XOnlineCleanup, 0); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 destroyArray(Word a1, Word a2, Word a3, Word a4) { return call<s32>(game::exe::fn::other::fn_BF7C6E, 0, {a1, a2, a3, a4}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline s32 STL_LegacySboString_CompareSubstring(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_004BEB60, game::exe::fn::other::STL_LegacySboString_CompareSubstring_004beb60, self, {a1, a2, a3, a4}); }
inline s32 function_4C1F70(Word self) { return callVia<s32>(k3_004C1F70, game::exe::fn::other::fn_4C1F70, self); }
inline s32 GameParticipantPairs_DestroyStorage(Word self) { return callVia<s32>(k3_004C5860, game::exe::fn::other::BSP_GameParticipantPairs_DestroyStorage, self); }
inline s32 STL_StringRange_Destroy_1C(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_004CE520, game::exe::fn::other::STL_StringRange_Destroy_1C, self, edx_, {a1, a2}); }
inline s32 SessionRecord_Assign(Word self, Word a1) { return callVia<s32>(k3_00571A20, game::exe::fn::network::BSP_SessionRecord_Assign, self, {a1}); }
inline s32 SessionRecord_DestroyRange(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00571AF0, game::exe::fn::network::BSP_SessionRecord_DestroyRange, self, edx_, {a1, a2}); }
inline s32 function_573490(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00573490, game::exe::fn::network::fn_573490, self, {a1, a2, a3, a4, a5}); }
inline s32 STL_List_ClearStrings(Word self) { return callVia<s32>(k3_00688780, game::exe::fn::other::STL_List_ClearStrings_00688780, self); }
inline s32 function_76A6F0(Word self, Word a1, Word a2) { return callVia<s32>(k3_0076A6F0, game::exe::fn::network::fn_76A6F0, self, {a1, a2}); }
}
}
